#include "ext2.h"
#include "../vfs/vfs.h"
typedef struct { int used; unsigned int inode,size,pos; char path[256]; } ext2_file_t;
static ext2_device_t *bound_device;
static ext2_file_t open_files[VFS_MAX_FDS];
static int copystr(char*d,const char*s){int i=0;if(!s)return -1;while(s[i]&&i<255){d[i]=s[i];i++;}if(s[i])return -1;d[i]=0;return 0;}
static int be_mount(void*c){return ext2_mount((ext2_device_t*)c);}
static int be_open(void*c,const char*p,int flags,void**h){int i;unsigned int size,ino;unsigned char type;(void)c;if(!(flags&FS_O_READ)||(flags&(FS_O_WRITE|FS_O_CREATE|FS_O_TRUNC))||ext2_stat_path(bound_device,p,&size,&ino,&type)||type!=0)return -1;for(i=0;i<VFS_MAX_FDS;i++)if(!open_files[i].used){open_files[i].used=1;open_files[i].inode=ino;open_files[i].size=size;open_files[i].pos=(flags&FS_O_APPEND)?size:0;if(copystr(open_files[i].path,p)){open_files[i].used=0;return -1;}*h=&open_files[i];return 0;}return -1;}
static int be_read(void*c,void*h,void*b,int n){ext2_file_t*f=h;unsigned int got=0;(void)c;if(!f||!f->used)return -1;if(n<0)return -1;if(ext2_read_path(bound_device,f->path,f->pos,b,(unsigned int)n,&got))return -1;f->pos+=got;return (int)got;}
static int be_write(void*c,void*h,const void*b,int n){(void)c;(void)h;(void)b;(void)n;return -1;}
static int be_close(void*c,void*h){ext2_file_t*f=h;(void)c;if(!f||!f->used)return -1;f->used=0;return 0;}
static int be_stat(void*c,const char*p,vfs_node_info_t*i){unsigned char t;(void)c;if(!i||ext2_stat_path(bound_device,p,&i->size,&i->inode,&t))return -1;i->type=t;i->attributes=0;return 0;}
static int be_list(void*c,const char*p,char*out,int n){(void)c;return ext2_list_path(bound_device,p,out,n);}
static int be_sync(void*c){return ext2_sync((ext2_device_t*)c);}
static const vfs_backend_t ext2_ops={"ext2",be_mount,be_open,be_read,be_write,be_close,0,0,0,be_list,be_stat,be_sync};
int ext2_vfs_register(ext2_device_t*dev){if(!dev||!dev->read)return -1;bound_device=dev;if(vfs_register(&ext2_ops,dev))return -1;if(vfs_set_namespace("/Src/os","/"))return -1;return 0;}
