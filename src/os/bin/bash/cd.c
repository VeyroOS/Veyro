#include "bash.h"
#include "../TERMINAL.h"
#include "../../../main/system/file_system/fs.h"

int bash_cd(const char* path) {
    if (fs_chdir((path && path[0]) ? path : "/")) {
        print("cd: no such directory: "); print(path); print("\n");
        return -1;
    }
    return 0;
}

void bash_pwd(void) {
    char buf[260];
    if (fs_getcwd(buf, sizeof(buf)) == 0) print(buf);
    print("\n");
}

void bash_init_cd(void) {
    bash.cd = bash_cd;
    bash.pwd = bash_pwd;
}
