/*
 * RAM-диск: ext2-образ (build/rootfs.img), который GRUB кладёт в память
 * строкой "module /boot/rootfs.img". Только чтение.
 */
#include <stdint.h>
#include "../fs.h"

#define MB_FLAG_MODS (1u << 3)

static const unsigned char *disk;
static unsigned int disk_sectors;

static int ramdisk_read(unsigned int lba, unsigned char out[512], void *ctx) {
    (void)ctx;
    if (lba >= disk_sectors) return -1;
    for (unsigned int i = 0; i < 512; i++) out[i] = disk[lba * 512u + i];
    return 0;
}

int fs_mount_ramdisk(unsigned int multiboot_addr) {
    const uint32_t *info = (const uint32_t *)(uintptr_t)multiboot_addr;
    const uint32_t *mod;

    if (!info || !(info[0] & MB_FLAG_MODS) || info[5] == 0) return -1; /* нет модуля */
    mod = (const uint32_t *)(uintptr_t)info[6];       /* mod_start, mod_end, ... */
    if (mod[1] <= mod[0]) return -1;
    disk = (const unsigned char *)(uintptr_t)mod[0];
    disk_sectors = (mod[1] - mod[0]) / 512u;

    if (fs_set_block_device(ramdisk_read, 0, 0)) return -1;
    return fs_init();
}
