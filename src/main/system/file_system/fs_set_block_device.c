#include "fs.h"
#include "ext2/ext2_vfs.h"
#include "vfs/vfs.h"

static fs_block_read_fn device_read;
static fs_block_write_fn device_write;
static void *device_context;
static unsigned int partition_lba;
static ext2_device_t ext2_device;
static int registered;

int fs_set_block_device_at(fs_block_read_fn read_fn, fs_block_write_fn write_fn,
                           void *ctx, unsigned int part_lba) {
    if (!read_fn || registered) return -1;
    device_read = read_fn;
    device_write = write_fn;
    device_context = ctx;
    partition_lba = part_lba;
    return 0;
}

int fs_set_block_device(fs_block_read_fn read_fn, fs_block_write_fn write_fn, void *ctx) {
    return fs_set_block_device_at(read_fn, write_fn, ctx, 0);
}

int fs_backend_init(void) {
    if (!device_read) return -1;
    ext2_device.read = device_read;
    ext2_device.write = device_write;
    ext2_device.ctx = device_context;
    ext2_device.part_lba = partition_lba;
    if (!registered) {
        if (ext2_vfs_register(&ext2_device) != 0) return -1;
        registered = 1;
    }
    return vfs_mount("ext2");
}
