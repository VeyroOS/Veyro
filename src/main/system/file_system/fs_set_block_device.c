#include "fs.h"
#include "ext2/ext2_vfs.h"
#include "vfs/vfs.h"
static fs_block_read_fn device_read;
static fs_block_write_fn device_write;
static void *device_context;
static ext2_device_t ext2_device;
static int registered;
int fs_set_block_device(fs_block_read_fn r, fs_block_write_fn w, void *ctx) {
    if (!r || !w || registered) return -1;
    device_read=r; device_write=w; device_context=ctx;
    return 0;
}
int fs_backend_init(void) {
    if (!device_read || !device_write) return -1;
    ext2_device.read=device_read; ext2_device.write=device_write;
    ext2_device.ctx=device_context; ext2_device.part_lba=0;
    if (!registered) { if (ext2_vfs_register(&ext2_device)) return -1; registered=1; }
    return vfs_mount("ext2");
}
