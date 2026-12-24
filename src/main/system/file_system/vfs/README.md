# VFS integration notes

This directory introduces a small backend registry, descriptor table, path translation and serialized dispatch. It is deliberately independent of hosted C runtime facilities.

`ext2/ext2.c` currently provides a bounded ext2 read-only implementation for classic block maps (direct and single/double/triple indirect), directory traversal, inode lookup and basic feature-flag rejection. `ext2/ext2_vfs.c` registers it as a VFS backend.

To enable it, the block-device owner must construct a persistent `ext2_device_t`, call `ext2_vfs_register(&device)`, then `vfs_mount("ext2")`. The block callbacks operate in 512-byte sectors. Configure the client namespace to `/Src/os`; privileged code can enable `vfs_set_privileged(1)` and use `/.sys/...`.

**Not yet a complete migration:** legacy `fs_*` entry points remain the original FAT32 implementation in this archive and are not yet dispatched through VFS. ext2 writes and metadata mutations are not implemented. Do not use this snapshot as a writable ext2 root filesystem.
