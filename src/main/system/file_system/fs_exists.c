#include "fs_internal.h"

int fs_exists(const char *path){return resolve(path,0,0,0,0,0)==1?1:0;}
