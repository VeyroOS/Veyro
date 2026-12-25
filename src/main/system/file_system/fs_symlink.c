//
// Created by yt6441 on 25.12.2026.
//
#include "fs.h"
#include "vfs/vfs.h"

/*
 * Создаёт символическую ссылку: <linkpath> -> <target>.
 * Ссылка хранится как файл "<linkpath>.link", первой строкой
 * которого записан путь <target>. VFS раскрывает такие ссылки
 * при открытии, stat, chdir и т.д.
 */
int fs_symlink(const char *target, const char *linkpath) {
    return vfs_symlink(target, linkpath);
}
