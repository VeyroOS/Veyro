#include "fs.h"
#include "vfs/vfs.h"
int fs_read(int fd,void *buf,int size) { return vfs_read(fd,buf,size); }
