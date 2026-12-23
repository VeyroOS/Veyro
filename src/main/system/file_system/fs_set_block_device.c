#include "fs_internal.h"

int fs_set_block_device(fs_block_read_fn r, fs_block_write_fn w, void *ctx) {
    if (!r || !w || mounted) return -1;
    dev_read=r; dev_write=w; dev_ctx=ctx; return 0;
}
