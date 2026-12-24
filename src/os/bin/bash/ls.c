//
// Created by yt6441 on 24.12.2026.
//
#include "bash.h"
#include "../TERMINAL.h"
#include "../../../main/system/file_system/fs.h"

extern char cwd[4096];

void bash_ls(void) {
    char buf[1024];
    int n = fs_list(cwd, buf, sizeof(buf));
    if (n < 0) {
        print("ls: error\n");
        return;
    }
    print(buf);
    print("\n");
}


void bash_init_ls(void)
{
    bash.ls = bash_ls;
}
