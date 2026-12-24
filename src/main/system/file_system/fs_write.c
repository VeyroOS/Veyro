#include "fs.h"
#include "vfs/vfs.h"
int fs_write(int fd,const void *buf,int size) { return vfs_write(fd,buf,size); }
