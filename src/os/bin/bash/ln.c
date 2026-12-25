#include "bash.h"
#include "../TERMINAL.h"
#include "../../../main/system/file_system/fs.h"

int bash_ln(const char *target, const char *linkpath) {
    if (!target || !linkpath || !target[0] || !linkpath[0]) {
        print("usage: ln <target> <link>\n");
        return -1;
    }
    if (fs_symlink(target, linkpath)) {
        print("ln: cannot create link: ");
        print(linkpath);
        print(" -> ");
        print(target);
        print("\n");
        return -1;
    }
    return 0;
}

void bash_init_ln(void) {
    bash.ln = bash_ln;
}
