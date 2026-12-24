#include "fs.h"
#include "vfs/vfs.h"
int fs_open(const char *path,int flags) { return vfs_open(path,flags); }
