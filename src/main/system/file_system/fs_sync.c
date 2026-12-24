#include "fs.h"
#include "vfs/vfs.h"
int fs_sync(void) { return vfs_sync(); }
