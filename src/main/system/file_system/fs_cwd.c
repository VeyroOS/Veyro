#include "fs.h"
#include "vfs/vfs.h"
int fs_chdir(const char *path) { return vfs_chdir(path); }
int fs_getcwdBuf(char *out,int max) { return vfs_getcwd(out,max); }
int fs_readlink(const char *path,char *out,int max) { return vfs_readlink(path,out,max); }
char *fs_getcwd(void)
{
    static char result[512];
    char full_path[512];

    if (vfs_getcwd(full_path, sizeof(full_path)) < 0)
        return 0;

    int len = 0;
    while (full_path[len] != '\0')
        len++;

    int start = len;
    int depth = 0;

    if (len == 1 && full_path[0] == '/')
    {
        result[0] = '/';
        result[1] = '\0';
        return result;
    }

    while (start > 0 && depth > 0)
    {
        while (start > 0 && full_path[start - 1] == '/')
            start--;

        while (start > 0 && full_path[start - 1] != '/')
            start--;

        depth--;
    }

    int i = 0;

    if (start == len)
    {
        result[0] = '/';
        result[1] = '\0';
        return result;
    }

    while (full_path[start] != '\0' && i < 511)
        result[i++] = full_path[start++];

    result[i] = '\0';

    return result;
}
