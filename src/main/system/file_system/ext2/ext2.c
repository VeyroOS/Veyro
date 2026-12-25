#include "ext2.h"
#define EXT2_MAGIC 0xEF53u
#define EXT2_INODE_DIR 0x4000u
#define EXT2_INODE_REG 0x8000u
#define EXT2_INODE_LNK 0xA000u
#define EXT2_INCOMPAT_FILETYPE 0x0002u
#define EXT2_INCOMPAT_RECOVER 0x0004u
#define EXT2_INCOMPAT_JOURNAL_DEV 0x0008u
#define EXT2_INCOMPAT_META_BG 0x0010u
#define EXT2_RO_COMPAT_HUGE_FILE 0x0008u
#define EXT2_RO_COMPAT_GDT_CSUM 0x0010u
#define EXT2_RO_COMPAT_DIR_NLINK 0x0020u
#define EXT2_RO_COMPAT_EXTRA_ISIZE 0x0040u
#define EXT2_RO_COMPAT_BIGALLOC 0x0200u
#define EXT2_RO_COMPAT_METADATA_CSUM 0x0400u
typedef struct { unsigned int inodes_count,blocks_count,r_blocks_count,free_blocks_count,free_inodes_count,first_data_block,log_block_size,log_frag_size,blocks_per_group,frags_per_group,inodes_per_group,mtime,wtime; unsigned short mount_count,max_mount_count,magic,state,errors,minor_rev_level; unsigned int lastcheck,checkinterval,creator_os,rev_level; unsigned short def_resuid,def_resgid; unsigned int first_ino; unsigned short inode_size,block_group_nr; unsigned int feature_compat,feature_incompat,feature_ro_compat; } __attribute__((packed)) ext2_super_prefix_t;
typedef struct { unsigned int block_bitmap,inode_bitmap,inode_table; unsigned short free_blocks_count,free_inodes_count,used_dirs_count,pad; unsigned char reserved[12]; } __attribute__((packed)) ext2_group_t;
typedef struct { unsigned short mode,uid; unsigned int size,atime,ctime,mtime,dtime; unsigned short gid,links_count; unsigned int blocks,flags,osd1; unsigned int block[15]; unsigned int generation,file_acl,dir_acl,faddr; unsigned char osd2[12]; } __attribute__((packed)) ext2_inode_t;
typedef struct { unsigned int inode; unsigned short rec_len; unsigned char name_len,file_type; } __attribute__((packed)) ext2_dirhead_t;
static unsigned int r16(const unsigned char*p){return p[0]|((unsigned int)p[1]<<8);}
static unsigned int r32(const unsigned char*p){return r16(p)|(r16(p+2)<<16);}
static void cp(void*d,const void*s,unsigned int n){unsigned char*a=d;const unsigned char*b=s;while(n--)*a++=*b++;}
static int eq(const char*a,const char*b){while(*a&&*b&&*a==*b){a++;b++;}return *a==*b;}
static unsigned int sl(const char*s){unsigned int n=0;while(s&&s[n])n++;return n;}
static unsigned int block_size;
static unsigned int blocks_per_group,inodes_per_group,inode_size,groups_count,first_data;
static unsigned int total_blocks,total_inodes;
static int mounted;
static ext2_device_t *device;
static unsigned char super_raw[1024];
static unsigned char io_buf[4096];
static volatile int ext2_lock=0;
static void lock(void){while(__sync_lock_test_and_set(&ext2_lock,1)){}}
static void unlock(void){__sync_lock_release(&ext2_lock);}
static int rd_block(unsigned int b,unsigned char*out){unsigned int i,base,sectors;if(!mounted||!device||!device->read||b>=total_blocks)return -1;sectors=block_size/512;if(b>(0xFFFFFFFFu-device->part_lba)/sectors)return -1;base=device->part_lba+(b*sectors);for(i=0;i<block_size/512;i++)if(device->read(base+i,out+i*512,device->ctx))return -1;return 0;}
static int get_group(unsigned int g,ext2_group_t*out){unsigned int table=block_size==1024?2:1,off=g*sizeof(ext2_group_t),blk=table+off/block_size;if(rd_block(blk,io_buf))return -1;cp(out,io_buf+off%block_size,sizeof(*out));return 0;}
static int get_inode(unsigned int ino,ext2_inode_t*out){unsigned int g,idx,table,blk,off;ext2_group_t gd;if(!ino||ino>total_inodes)return -1;g=(ino-1)/inodes_per_group;idx=(ino-1)%inodes_per_group;if(get_group(g,&gd))return -1;table=gd.inode_table;off=idx*inode_size;blk=table+off/block_size;off%=block_size;if(rd_block(blk,io_buf))return -1;cp(out,io_buf+off,sizeof(*out));return 0;}
static int map_block(const ext2_inode_t*in,unsigned int logical,unsigned int*out){unsigned int n=block_size/4,idx,b1,b2,b3;if(logical<12){*out=in->block[logical];return 0;}logical-=12;if(logical<n){idx=logical;b1=in->block[12];if(!b1){*out=0;return 0;}if(rd_block(b1,io_buf))return -1;*out=r32(io_buf+idx*4);return 0;}logical-=n;if(logical<n*n){b1=in->block[13];if(!b1){*out=0;return 0;}if(rd_block(b1,io_buf))return -1;idx=logical/n;b2=r32(io_buf+idx*4);if(!b2){*out=0;return 0;}if(rd_block(b2,io_buf))return -1;*out=r32(io_buf+(logical%n)*4);return 0;}logical-=n*n;if(logical>=n*n*n)return -1;b1=in->block[14];if(!b1){*out=0;return 0;}if(rd_block(b1,io_buf))return -1;idx=logical/(n*n);b2=r32(io_buf+idx*4);if(!b2){*out=0;return 0;}if(rd_block(b2,io_buf))return -1;b3=r32(io_buf+((logical/n)%n)*4);if(!b3){*out=0;return 0;}if(rd_block(b3,io_buf))return -1;*out=r32(io_buf+(logical%n)*4);return 0;}
static int inode_read(const ext2_inode_t*in,unsigned int off,void*out,unsigned int n){unsigned int done=0,blk,bo,take;unsigned char *d=out;if(off>=in->size)return 0;if(n>in->size-off)n=in->size-off;while(done<n){if(map_block(in,(off+done)/block_size,&blk))return -1;bo=(off+done)%block_size;take=block_size-bo;if(take>n-done)take=n-done;if(!blk){unsigned int j;for(j=0;j<take;j++)d[done+j]=0;}else{if(rd_block(blk,io_buf))return -1;cp(d+done,io_buf+bo,take);}done+=take;}return (int)done;}
static int lookup_depth(const char*path,ext2_inode_t*out,unsigned int*ino_out,unsigned int depth){
 unsigned int cur=2,pos=0,len=sl(path),ino;ext2_inode_t dir,child;char part[256],resolved[1024];
 if(!path||path[0]!='/'||depth>8||len>=sizeof(resolved))return -1;
 resolved[0]='/';resolved[1]=0;if(get_inode(cur,&dir))return -1;
 while(pos<len){unsigned int start,n;while(path[pos]=='/')pos++;if(pos>=len)break;start=pos;while(path[pos]&&path[pos]!='/')pos++;n=pos-start;
  if(!n||n>=sizeof(part)||!(dir.mode&EXT2_INODE_DIR))return -1;
  cp(part,path+start,n);part[n]=0;
  unsigned int off=0;int found=0;while(off<dir.size){unsigned char block[4096];unsigned int lbn=off/block_size,phys,bo=off%block_size;if(map_block(&dir,lbn,&phys)||!phys||rd_block(phys,block))return -1;
   while(bo<block_size&&off<dir.size){ext2_dirhead_t*h=(ext2_dirhead_t*)(void*)(block+bo);if(h->rec_len<8||h->rec_len%4||bo+h->rec_len>block_size||h->name_len>h->rec_len-8)return -1;
    if(h->inode&&h->name_len==n){unsigned int j;for(j=0;j<n&&block[bo+8+j]==(unsigned char)part[j];j++);if(j==n){ino=h->inode;found=1;break;}}
    bo+=h->rec_len;off+=h->rec_len;
   }if(found)break;if(bo>=block_size)off=((off/block_size)+1)*block_size;
  }
  if(!found||get_inode(ino,&child))return -1;
  if((child.mode&0xF000u)==EXT2_INODE_LNK){
   char target[1024],next[1024];unsigned int tlen=child.size,remain=len-pos,k=0;
   if(!tlen||tlen>=sizeof(target)||tlen+remain+2>=sizeof(next))return -1;
   if(child.blocks==0 && tlen<=sizeof(child.block))cp(target,(const unsigned char*)child.block,tlen);
   else if(inode_read(&child,0,target,tlen)!=(int)tlen)return -1;
   target[tlen]=0;if(target[0]!='/'){
    unsigned int rlen=sl(resolved);if(rlen+tlen+remain+3>=sizeof(next))return -1;
    cp(next,resolved,rlen);k=rlen;if(k>1)next[k++]='/';
   }
   if(target[0]=='/')k=0;
   cp(next+k,target,tlen);k+=tlen;
   if(remain){if(k&&next[k-1]!='/')next[k++]='/';cp(next+k,path+pos,remain);k+=remain;}
   next[k]=0;return lookup_depth(next,out,ino_out,depth+1);
  }
  dir=child;cur=ino;
  if(sl(resolved)+n+2>=sizeof(resolved))return -1;
  unsigned int rl=sl(resolved);if(rl>1)resolved[rl++]='/';cp(resolved+rl,part,n);resolved[rl+n]=0;
 }
 if(out)*out=dir;
 if(ino_out)*ino_out=cur;
 return 0;
}
static int lookup(const char*path,ext2_inode_t*out,unsigned int*ino_out){return lookup_depth(path,out,ino_out,0);}
int ext2_mount(ext2_device_t*dev){unsigned int incompat,ro,rev;if(!dev||!dev->read)return -1;lock();device=dev;if(dev->read(dev->part_lba+2,super_raw,dev->ctx)||dev->read(dev->part_lba+3,super_raw+512,dev->ctx)){mounted=0;unlock();return -1;}if(r16(super_raw+56)!=EXT2_MAGIC){mounted=0;unlock();return -1;}total_inodes=r32(super_raw);total_blocks=r32(super_raw+4);first_data=r32(super_raw+20);blocks_per_group=r32(super_raw+32);inodes_per_group=r32(super_raw+40);rev=r32(super_raw+76);inode_size=rev? r16(super_raw+88):128;if(r32(super_raw+24)>2){mounted=0;unlock();return -1;}block_size=1024u<<r32(super_raw+24);incompat=r32(super_raw+96);ro=r32(super_raw+100);if((block_size!=1024&&block_size!=2048&&block_size!=4096)||!blocks_per_group||!inodes_per_group||inode_size<128||inode_size>block_size||total_blocks==0||first_data>=total_blocks){mounted=0;unlock();return -1;}if(incompat&~EXT2_INCOMPAT_FILETYPE){mounted=0;unlock();return -1;}/* These RO-compatible features require checksum/extent-aware code not implemented here. */if(ro&(EXT2_RO_COMPAT_HUGE_FILE|EXT2_RO_COMPAT_GDT_CSUM|EXT2_RO_COMPAT_DIR_NLINK|EXT2_RO_COMPAT_EXTRA_ISIZE|EXT2_RO_COMPAT_BIGALLOC|EXT2_RO_COMPAT_METADATA_CSUM)){mounted=0;unlock();return -1;}groups_count=(total_blocks-first_data+blocks_per_group-1)/blocks_per_group;if(!groups_count||groups_count>65536){mounted=0;unlock();return -1;}mounted=1;unlock();return 0;}
int ext2_stat_path(ext2_device_t*dev,const char*p,unsigned int*size,unsigned int*ino,unsigned char*type){ext2_inode_t in;int r;(void)dev;lock();r=lookup(p,&in,ino);if(!r){if(size)*size=in.size;if(type)*type=(in.mode&EXT2_INODE_DIR)?1:((in.mode&EXT2_INODE_REG)?0:2);}unlock();return r;}
int ext2_read_path(ext2_device_t*dev,const char*p,unsigned int off,void*buf,unsigned int n,unsigned int*got){ext2_inode_t in;int r;(void)dev;if(!buf&&n)return -1;lock();r=lookup(p,&in,0);if(!r&&!(in.mode&EXT2_INODE_REG))r=-1;if(!r)r=inode_read(&in,off,buf,n);if(got)*got=r>0?(unsigned int)r:0;unlock();return r<0?r:0;}
int ext2_list_path(ext2_device_t*dev,const char*p,char*out,int max){ext2_inode_t in;unsigned int off=0,used=0;int result=-1;(void)dev;if(!out||max<0)return -1;lock();if(lookup(p,&in,0)||!(in.mode&EXT2_INODE_DIR))goto done;while(off<in.size){unsigned int phys,bo=off%block_size;if(map_block(&in,off/block_size,&phys)||!phys||rd_block(phys,io_buf))goto done;while(bo<block_size&&off<in.size){ext2_dirhead_t*h=(ext2_dirhead_t*)(void*)(io_buf+bo);unsigned int j;if(h->rec_len<8||h->rec_len%4||bo+h->rec_len>block_size||h->name_len>h->rec_len-8)goto done;if(h->inode&&h->name_len&&!(h->name_len==1&&io_buf[bo+8]=='.')&&!(h->name_len==2&&io_buf[bo+8]=='.'&&io_buf[bo+9]=='.')){unsigned int need=h->name_len+(used?1:0);if(used+need>(unsigned int)max){result=(int)used;goto done;}if(used)out[used++]='\n';for(j=0;j<h->name_len;j++)out[used++]=(char)io_buf[bo+8+j];}bo+=h->rec_len;off+=h->rec_len;}if(bo>=block_size)off=((off/block_size)+1)*block_size;}result=(int)used;done:unlock();return result;}
int ext2_sync(ext2_device_t*dev){(void)dev;return 0;}
