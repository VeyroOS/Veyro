#include "fs.h"
#include "vfs/vfs.h"
int fs_list(const char *path,char *out,int max) { return vfs_list(path,out,max); }
