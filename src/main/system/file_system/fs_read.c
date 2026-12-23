#include "fs_internal.h"

int fs_read(int fd,void *buf,int size) {
    if(fd<0||fd>=FD_MAX||!fds[fd].used||!(fds[fd].flags&FS_O_READ)||!buf||size<0)return -1;
    fd_t *f=&fds[fd];if((unsigned int)size>f->size-f->pos)size=(int)(f->size-f->pos);
    int done=0;while(done<size){
        if(!f->first)return done;
        unsigned int secidx=f->pos/512,lba;if(cluster_sector(f->first,secidx,&lba)!=0)return done?done:-1;
        if(rdsec(lba,secbuf)!=0)return done?done:-1;
        int off=(int)(f->pos%512),n=512-off;if(n>size-done)n=size-done;
        fs_memcpy((unsigned char*)buf+done,secbuf+off,(unsigned int)n);done+=n;f->pos+=(unsigned int)n;
    }return done;
}
