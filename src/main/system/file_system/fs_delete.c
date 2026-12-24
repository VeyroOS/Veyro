#include "fs.h"
#include "vfs/vfs.h"
int fs_delete(const char *path) { return vfs_delete(path); }
