#ifndef VEYRO_FS_H
#define VEYRO_FS_H

#include "../../lang/c/lang.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef int (*fs_block_read_fn)(unsigned int lba, unsigned char out[512], void *ctx);
typedef int (*fs_block_write_fn)(unsigned int lba, const unsigned char in[512], void *ctx);

#define FS_O_READ   0x01
#define FS_O_WRITE  0x02
#define FS_O_CREATE 0x04
#define FS_O_TRUNC  0x08
#define FS_O_APPEND 0x10

typedef struct {
    unsigned int size;
    unsigned char is_dir;
    unsigned char attributes;
} fs_meta_t;

int fs_set_block_device(fs_block_read_fn read_fn, fs_block_write_fn write_fn, void *ctx);
/* Same callbacks, with LBA 0 relative to the whole disk and part_lba selecting the ext2 partition. */
int fs_set_block_device_at(fs_block_read_fn read_fn, fs_block_write_fn write_fn, void *ctx, unsigned int part_lba);
int fs_backend_init(void);
int fs_init(void);
int fs_open(const char *path, int flags);
int fs_read(int fd, void *buf, int size);
int fs_write(int fd, const void *buf, int size);
int fs_close(int fd);
int fs_mkdir(const char *path);
int fs_delete(const char *path);
int fs_rename(const char *old_path, const char *new_path);
int fs_list(const char *dir, char *out, int max);
int fs_exists(const char *path);
int fs_read_meta(const char *path, fs_meta_t *meta);
int fs_sync(void);
int fs_chdir(const char *path);
int fs_getcwdBuf(char *out, int max);
int fs_readlink(const char *path, char *out, int max);
/* Монтирует ext2-образ, загруженный GRUB как multiboot-модуль. */
int fs_mount_ramdisk(unsigned int multiboot_addr);
int fs_symlink(const char *target, const char *linkpath);
char *fs_getcwd(void);

#ifdef __cplusplus
}
#endif
#endif
