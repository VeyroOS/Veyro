#include "fs.h"

int fs_init(void) {
    static int temp;
    temp = fs_backend_init();
    fs_chdir("/");
    return temp;
}

