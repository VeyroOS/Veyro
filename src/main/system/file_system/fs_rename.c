#include "fs.h"
#include "vfs/vfs.h"
int fs_rename(const char *a,const char *b) { return vfs_rename(a,b); }
