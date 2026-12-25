#include "fs.h"
#include "vfs/vfs.h"
int fs_chdir(const char *path) { return vfs_chdir(path); }
int fs_getcwd(char *out,int max) { return vfs_getcwd(out,max); }
int fs_readlink(const char *path,char *out,int max) { return vfs_readlink(path,out,max); }
