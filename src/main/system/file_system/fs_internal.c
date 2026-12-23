#include "fs_internal.h"

void *fs_memcpy(void *dst, const void *src, unsigned int n) {
    unsigned char *d=(unsigned char*)dst; const unsigned char *s=(const unsigned char*)src;
    unsigned int i; for(i=0;i<n;i++) d[i]=s[i]; return dst;
}
void *fs_memset(void *dst, int value, unsigned int n) {
    unsigned char *d=(unsigned char*)dst; unsigned int i;
    for(i=0;i<n;i++) d[i]=(unsigned char)value; return dst;
}
int fs_memcmp(const void *a, const void *b, unsigned int n) {
    const unsigned char *x=(const unsigned char*)a,*y=(const unsigned char*)b;
    unsigned int i; for(i=0;i<n;i++){if(x[i]!=y[i])return (int)x[i]-(int)y[i];} return 0;
}
const char *fs_strchr(const char *s, int c) {
    while(*s){if(*s==(char)c)return s;s++;} return c==0?s:0;
}
/*
 * FAT32 filesystem core.
 * Поддерживает стандартные FAT32 BPB, короткие имена 8.3 и каталоги.
 * LFN намеренно не реализован. Для доступа к носителю нужно подключить
 * ATA/AHCI/USB-драйвер через fs_set_block_device().
 */
#include "fs_internal.h"


fs_block_read_fn dev_read;
fs_block_write_fn dev_write;
void *dev_ctx;
unsigned int part_lba, fat_lba, data_lba, total_sectors, fat_sectors;
unsigned int root_cluster, cluster_count, sectors_per_cluster;
int mounted;
fd_t fds[FD_MAX];
unsigned char secbuf[SECTOR_SIZE];


unsigned short rd16(const unsigned char *p) { return (unsigned short)(p[0] | ((unsigned short)p[1] << 8)); }

unsigned int rd32(const unsigned char *p) { return (unsigned int)p[0] | ((unsigned int)p[1]<<8) | ((unsigned int)p[2]<<16) | ((unsigned int)p[3]<<24); }

void wr16(unsigned char *p,unsigned short v){p[0]=(unsigned char)v;p[1]=(unsigned char)(v>>8);}

void wr32(unsigned char *p,unsigned int v){p[0]=(unsigned char)v;p[1]=(unsigned char)(v>>8);}

int rdsec(unsigned int lba, unsigned char *b) {
    if (!dev_read || lba >= part_lba + total_sectors) return -1;
    return dev_read(lba,b,dev_ctx)==0 ? 0 : -1;
}

int wrsec(unsigned int lba, const unsigned char *b) {
    if (!dev_write || lba >= part_lba + total_sectors) return -1;
    return dev_write(lba,b,dev_ctx)==0 ? 0 : -1;
}

unsigned int cl_lba(unsigned int c) { return data_lba + (c-2)*sectors_per_cluster; }

int valid_cluster(unsigned int c) { return c>=2 && c<cluster_count+2; }

int fat_get(unsigned int c,unsigned int *v) {
    unsigned int l=fat_lba+(c*4)/512, o=(c*4)%512;
    if (!valid_cluster(c)||rdsec(l,secbuf)!=0) return -1;
    *v=rd32(secbuf+o)&FAT_MASK; return 0;
}

int fat_set(unsigned int c,unsigned int v) {
    unsigned int l=fat_lba+(c*4)/512, o=(c*4)%512;
    if (!valid_cluster(c)||rdsec(l,secbuf)!=0) return -1;
    wr32(secbuf+o,(rd32(secbuf+o)&0xF0000000u)|(v&FAT_MASK));
    /* Update every FAT copy. */
    unsigned int copies=(data_lba-part_lba-(fat_lba-part_lba))/fat_sectors;
    for(unsigned int i=0;i<copies;i++) if(wrsec(fat_lba+i*fat_sectors+(c*4)/512,secbuf)!=0) return -1;
    return 0;
}

int next_cluster(unsigned int c,unsigned int *n) {
    if(fat_get(c,n)!=0) return -1;
    if(*n>=FAT_EOC) return 1;
    return valid_cluster(*n)?0:-1;
}

unsigned int alloc_cluster(void) {
    for(unsigned int c=2;c<cluster_count+2;c++){
        unsigned int v;
        if(fat_get(c,&v)!=0) return 0;
        if(v==0){
            if(fat_set(c,0x0FFFFFFF)!=0) return 0;
            unsigned char zero[512]={0};
            for(unsigned int s=0;s<sectors_per_cluster;s++) if(wrsec(cl_lba(c)+s,zero)!=0) return 0;
            return c;
        }
    }
    return 0;
}

void free_chain(unsigned int c) {
    unsigned int guard=0;
    while(valid_cluster(c)&&guard++<cluster_count){
        unsigned int n;
        if(next_cluster(c,&n)!=0 && n>=FAT_EOC){fat_set(c,0);break;}
        if(!valid_cluster(n)) break;
        fat_set(c,0); c=n;
    }
}

int cluster_sector(unsigned int first,unsigned int index,unsigned int *lba) {
    unsigned int c=first, hops=index/sectors_per_cluster;
    if(!valid_cluster(c)) return -1;
    while(hops--){unsigned int n;int r=next_cluster(c,&n);if(r!=0)return -1;c=n;}
    *lba=cl_lba(c)+(index%sectors_per_cluster); return 0;
}

int name83(const char *s,unsigned char out[11]) {
    int i=0,base=0,ext=0,after=0;
    for(int k=0;k<11;k++) out[k]=' ';
    if(!s||!*s) return -1;
    while(*s && *s!='/'){
        char c=*s++;
        if(c=='.'){if(after||base==0){return -1;}after=1;continue;}
        if(c>='a'&&c<='z')c=(char)(c-'a'+'A');
        if(c<0x21||c>0x7E||fs_strchr("\"*+,/:;<=>?[\\]|",c))return -1;
        if(!after){if(base>=8)return -1;out[base++]=(unsigned char)c;}
        else {if(ext>=3)return -1;out[8+ext++]=(unsigned char)c;}
        i++;
    }
    return base?0:-1;
}

int dir_find(unsigned int dir,const unsigned char nm[11],dirent_t *e,unsigned int *elba,unsigned short *eoff) {
    unsigned int c=dir,guard=0;
    while(valid_cluster(c)&&guard++<cluster_count){
        for(unsigned int si=0;si<sectors_per_cluster;si++){
            unsigned int l=cl_lba(c)+si;if(rdsec(l,secbuf)!=0)return -1;
            for(int o=0;o<512;o+=32){
                dirent_t *d=(dirent_t*)(void*)(secbuf+o);
                if(d->name[0]==0)return 0;
                if(d->name[0]==0xE5||d->attr==ATTR_LFN||(d->attr&ATTR_VOLUME))continue;
                if(!fs_memcmp(d->name,nm,11)){if(e)fs_memcpy(e,d,32);if(elba)*elba=l;if(eoff)*eoff=(unsigned short)o;return 1;}
            }
        }
        unsigned int n;int r=next_cluster(c,&n);if(r==1)return 0;if(r<0)return -1;c=n;
    }
    return 0;
}

int resolve(const char *path,dirent_t *e,unsigned int *parent,unsigned int *elba,unsigned short *eoff,unsigned char want_parent) {
    if(!mounted||!path)return -1;
    const char *p=skip_slash(path);unsigned int dir=root_cluster;
    if(!*p){if(want_parent)return -1;if(e){fs_memset(e,0,sizeof(*e));e->attr=ATTR_DIR;e->cluster_lo=(unsigned short)dir;e->cluster_hi=(unsigned short)(dir>>16);}return 1;}
    for(;;){
        char part[13];int n=0;
        while(*p&&*p!='/'){if(n>=12)return -1;part[n++]=*p++;}
        part[n]=0;p=skip_slash(p);
        unsigned char nm[11];if(name83(part,nm)!=0)return -1;
        if(!*p && want_parent){if(parent)*parent=dir;if(e){fs_memset(e,0,sizeof(*e));fs_memcpy(e->name,nm,11);}return 1;}
        dirent_t found;unsigned int l;unsigned short o;
        int r=dir_find(dir,nm,&found,&l,&o);if(r!=1)return -1;
        if(!*p){if(e)*e=found;if(parent)*parent=dir;if(elba)*elba=l;if(eoff)*eoff=o;return 1;}
        if(!(found.attr&ATTR_DIR))return -1;
        dir=((unsigned int)found.cluster_hi<<16)|found.cluster_lo;
        if(!valid_cluster(dir))return -1;
    }
}

int dir_slot(unsigned int dir,unsigned int *lba,unsigned short *off) {
    unsigned int c=dir,guard=0;
    while(valid_cluster(c)&&guard++<cluster_count){
        for(unsigned int si=0;si<sectors_per_cluster;si++){
            unsigned int l=cl_lba(c)+si;if(rdsec(l,secbuf)!=0)return -1;
            for(int o=0;o<512;o+=32)if(secbuf[o]==0||secbuf[o]==0xE5){*lba=l;*off=(unsigned short)o;return 0;}
        }
        unsigned int n;int r=next_cluster(c,&n);
        if(r==1){unsigned int nn=alloc_cluster();if(!nn||fat_set(c,nn)!=0)return -1;c=nn;}
        else if(r<0)return -1;else c=n;
    }
    return -1;
}

int put_entry(unsigned int dir,const dirent_t *e,unsigned int *l,unsigned short *o) {
    if(dir_slot(dir,l,o)!=0||rdsec(*l,secbuf)!=0)return -1;
    fs_memcpy(secbuf+*o,e,32);return wrsec(*l,secbuf);
}

unsigned int ent_cluster(const dirent_t *e){return ((unsigned int)e->cluster_hi<<16)|e->cluster_lo;}

void set_ent_cluster(dirent_t *e,unsigned int c){e->cluster_hi=(unsigned short)(c>>16);e->cluster_lo=(unsigned short)c;}

int erase_entry(unsigned int l,unsigned short o){if(rdsec(l,secbuf)!=0)return -1;secbuf[o]=0xE5;return wrsec(l,secbuf);}

int parent_of(const char *path,unsigned int *parent,unsigned char nm[11]) {
    dirent_t tmp; if(resolve(path,&tmp,parent,0,0,1)!=1)return -1;fs_memcpy(nm,tmp.name,11);return 0;
}

const char *skip_slash(const char *p){while(*p=='/')p++;return p;}
