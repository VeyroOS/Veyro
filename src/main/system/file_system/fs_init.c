#include "fs.h"
char cwd[4096] = "/";
int fs_init(void) {
    return fs_backend_init();
}
