#include "fs_internal.h"

int fs_write(int fd,const void *buf,int size) {
    if(fd<0||fd>=FD_MAX||!fds[fd].used||!(fds[fd].flags&FS_O_WRITE)||(!buf&&size)||size<0)return -1;
    fd_t *f=&fds[fd];int done=0;
    while(done<size){
        unsigned int secidx=f->pos/512,lba;
        if(!f->first){f->first=alloc_cluster();if(!f->first)return done?done:-1;}
        /* Ensure the chain is long enough for this logical sector. */
        unsigned int c=f->first,hops=secidx/sectors_per_cluster;
        while(hops--){unsigned int nx;int r=next_cluster(c,&nx);if(r==1){nx=alloc_cluster();if(!nx||fat_set(c,nx)!=0)return done?done:-1;}else if(r<0)return done?done:-1;c=nx;}
        lba=cl_lba(c)+(secidx%sectors_per_cluster);
        if(rdsec(lba,secbuf)!=0)return done?done:-1;
        int off=(int)(f->pos%512),n=512-off;if(n>size-done)n=size-done;
        fs_memcpy(secbuf+off,(const unsigned char*)buf+done,(unsigned int)n);
        if(wrsec(lba,secbuf)!=0)return done?done:-1;
        done+=n;f->pos+=(unsigned int)n;if(f->pos>f->size)f->size=f->pos;
    }
    if(rdsec(f->parent_lba,secbuf)!=0)return done?done:-1;
    dirent_t *e=(dirent_t*)(void*)(secbuf+f->entry_off);set_ent_cluster(e,f->first);e->size=f->size;
    if(wrsec(f->parent_lba,secbuf)!=0)return done?done:-1;
    return done;
}
