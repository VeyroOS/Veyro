#include "fs.h"
#include "vfs/vfs.h"
int fs_mkdir(const char *path) { return vfs_mkdir(path); }
