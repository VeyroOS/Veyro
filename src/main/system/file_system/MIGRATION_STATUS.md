# Veyro filesystem status

- FAT32 implementation has been removed. The filesystem layer now registers
  and mounts only the ext2 backend through VFS.
- Public `fs_*` entry points forward to VFS; block-device setup remains through
  `fs_set_block_device()` followed by `fs_init()`.
- ext2 supports superblock/group/inode parsing, directory traversal, regular
  file reads, direct and indirect block mapping, and symbolic-link traversal.
  Absolute and relative symlink targets are followed, including intermediate
  path components, with a bounded traversal depth.
- ext2 remains read-only. Create/write/truncate, mkdir, unlink, rename,
  allocation bitmaps, journaling/recovery and durable sync are not implemented.
- Symlink creation and an explicit `readlink` API are not implemented.
- The platform must provide block callbacks and invoke filesystem setup.
  The ext2 filesystem is assumed to start at LBA 0 in the supplied device.
- No ext2 disk image was supplied, so mount/read/symlink behavior has not been
  runtime-tested against a real filesystem image.
