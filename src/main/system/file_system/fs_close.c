#include "fs.h"
#include "vfs/vfs.h"
int fs_close(int fd) { return vfs_close(fd); }
