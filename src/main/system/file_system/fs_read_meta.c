#include "fs.h"
#include "vfs/vfs.h"
int fs_read_meta(const char *path,fs_meta_t *meta) {
    vfs_node_info_t info; if (!meta || vfs_stat(path,&info)) return -1;
    meta->size=info.size; meta->is_dir=(info.type==1); meta->attributes=info.attributes; return 0;
}
