#include "fs_internal.h"

int fs_list(const char *path,char *out,int max){
    if(!out||max<0)return -1;dirent_t e;unsigned int dir;
    if(resolve(path,&e,0,0,0,0)!=1||!(e.attr&ATTR_DIR))return -1;
    dir=ent_cluster(&e);if(!dir)dir=root_cluster;
    int used=0;unsigned int c=dir,guard=0;
    while(valid_cluster(c)&&guard++<cluster_count){
        for(unsigned int si=0;si<sectors_per_cluster;si++){
            if(rdsec(cl_lba(c)+si,secbuf)!=0)return -1;
            for(int o=0;o<512;o+=32){
                dirent_t *d=(dirent_t*)(void*)(secbuf+o);
                if(!d->name[0])return used;
                if(d->name[0]==0xE5||d->attr==ATTR_LFN||(d->attr&ATTR_VOLUME))continue;
                if(d->name[0]=='.')continue;
                char name[14];int k=0;while(k<8&&d->name[k]!=' '){name[k]=(char)d->name[k];k++;}
                int ext=0;while(ext<3&&d->name[8+ext]!=' ')ext++;
                if(ext){name[k++]='.';for(int j=0;j<ext;j++)name[k++]=(char)d->name[8+j];}
                name[k]=0;
                int need=k+(used?1:0);if(used+need>max)return used;
                if(used)out[used++]='\n';fs_memcpy(out+used,name,(unsigned int)k);used+=k;
            }
        }
        unsigned int nx;int r=next_cluster(c,&nx);if(r==1)return used;if(r<0)return -1;c=nx;
    }return used;
}
