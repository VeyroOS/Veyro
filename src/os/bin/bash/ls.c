//
// Created by yt6441 on 24.12.2026.
//
#include "bash.h"
#include "../TERMINAL.h"
#include "../../../main/system/file_system/fs.h"

#define LS_BUF  4096
#define LS_PATH 256

static int ends_with_link(const char* s) {
    int n = 0;
    while (s[n]) n++;
    return n > 5 && s[n-5] == '.' && s[n-4] == 'l' && s[n-3] == 'i' && s[n-2] == 'n' && s[n-1] == 'k';
}

static void print_entry(const char* dir, const char* name) {
    char full[LS_PATH], target[LS_PATH];
    fs_meta_t meta;
    int n = 0;

    for (int i = 0; dir[i] && n < LS_PATH - 2; i++) full[n++] = dir[i];
    if (n && full[n-1] != '/') full[n++] = '/';
    for (int i = 0; name[i] && n < LS_PATH - 1; i++) full[n++] = name[i];
    full[n] = 0;

    print(name);
    if (ends_with_link(name) && fs_readlink(full, target, sizeof(target)) == 0) {
        print(" -> ");
        print(target);
        if (fs_read_meta(full, &meta)) print("  (broken)");
    } else if (fs_read_meta(full, &meta) == 0 && meta.is_dir) {
        print("/");
    }
    print("\n");
}

int bash_ls(const char* path) {
    static char buf[LS_BUF];
    fs_meta_t meta;
    const char* dir = (path && path[0]) ? path : ".";
    int n;

    if (fs_read_meta(dir, &meta)) {
        print("ls: not found: "); print(dir); print("\n");
        return -1;
    }
    if (!meta.is_dir) { print(dir); print("\n"); return 0; }

    n = fs_list(dir, buf, LS_BUF - 1);
    if (n < 0) { print("ls: error\n"); return -1; }
    buf[n] = 0;
    for (int start = 0, i = 0; n && i <= n; i++) {
        if (buf[i] == '\n' || buf[i] == 0) {
            buf[i] = 0;
            print_entry(dir, buf + start);
            start = i + 1;
        }
    }
    return 0;
}


void bash_init_ls(void)
{
    bash.ls = bash_ls;
}
