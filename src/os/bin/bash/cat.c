#include "bash.h"
#include "../TERMINAL.h"
#include "../../../main/system/file_system/fs.h"

int bash_cat(const char* path) {
    char chunk[129];
    int fd, n;
    char last = '\n';

    fd = fs_open(path, FS_O_READ);
    if (fd < 0) {
        print("cat: cannot open: "); print(path); print("\n");
        return -1;
    }
    while ((n = fs_read(fd, chunk, 128)) > 0) {
        chunk[n] = 0;
        last = chunk[n-1];
        print(chunk);
    }
    fs_close(fd);
    if (last != '\n') print("\n");
    if (n < 0) { print("cat: read error\n"); return -1; }
    return 0;
}

void bash_init_cat(void) {
    bash.cat = bash_cat;
}
