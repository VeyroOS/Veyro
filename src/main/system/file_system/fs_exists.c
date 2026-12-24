#include "fs.h"
#include "vfs/vfs.h"
int fs_exists(const char *path) { return vfs_exists(path); }
