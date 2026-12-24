#include "fs.h"
#include "vfs/vfs.h"
char cwd[4096] = "/";
int fs_backend_init(void);
//int fs_init(void) { return fs_backend_init(); }
int fs_init(void) {
    return 0;
}
