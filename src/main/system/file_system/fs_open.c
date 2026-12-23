#include "fs_internal.h"

int fs_open(const char *path,int flags) {
    if(!mounted||!(flags&(FS_O_READ|FS_O_WRITE)))return -1;
    dirent_t e;unsigned int par=0,l=0;unsigned short o=0;
    int found=resolve(path,&e,&par,&l,&o,0);
    if(found!=1){
        if(!(flags&FS_O_CREATE))return -1;
        unsigned char nm[11];if(parent_of(path,&par,nm)!=0)return -1;
        fs_memset(&e,0,sizeof(e));fs_memcpy(e.name,nm,11);e.attr=0x20;
        if(put_entry(par,&e,&l,&o)!=0)return -1;
    } else if(e.attr&ATTR_DIR) return -1;
    if((flags&FS_O_TRUNC)&&(flags&FS_O_WRITE)){if(ent_cluster(&e))free_chain(ent_cluster(&e));set_ent_cluster(&e,0);e.size=0;if(rdsec(l,secbuf)!=0)return -1;fs_memcpy(secbuf+o,&e,32);if(wrsec(l,secbuf)!=0)return -1;}
    int fd;for(fd=0;fd<FD_MAX&&fds[fd].used;fd++);if(fd==FD_MAX)return -1;
    fds[fd]=(fd_t){1,flags,ent_cluster(&e),e.size,(flags&FS_O_APPEND)?e.size:0,l,o,e.attr};return fd;
}
