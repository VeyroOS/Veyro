#include "fs_internal.h"

int fs_read_meta(const char *path,fs_meta_t *m){
    dirent_t e;if(!m||resolve(path,&e,0,0,0,0)!=1)return -1;
    m->size=e.size;m->is_dir=(e.attr&ATTR_DIR)?1:0;m->attributes=e.attr;return 0;
}
