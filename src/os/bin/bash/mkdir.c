#include "bash.h"
#include "../TERMINAL.h"
#include "../../../main/system/file_system/fs.h"

int bash_mkdir(const char *path) {
    if (!path || !path[0]) {
        print("usage: mkdir <directory>\n");
        return -1;
    }
    if (fs_mkdir(path)) {
        print("mkdir: cannot create directory: ");
        print(path);
        print("\n");
        return -1;
    }
    return 0;
}

void bash_init_mkdir(void) {
    bash.mkdir = bash_mkdir;
}
