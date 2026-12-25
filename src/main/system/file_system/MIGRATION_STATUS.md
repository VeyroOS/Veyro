# Veyro filesystem module status

- FAT32 implementation and FAT32-specific sources removed from this folder.
- Public fs_* entry points forward to VFS.
- ext2 is the only registered backend.
- Added fs_set_block_device_at() to select a partition start LBA; the original
  fs_set_block_device() remains and assumes the ext2 volume starts at LBA 0.
- Read-only ext2 supports directories, regular-file reads, indirect blocks,
  and bounded absolute/relative symbolic-link traversal.
- Mutating operations are intentionally unsupported: writes, create, truncate,
  mkdir, delete, rename, allocation, journal recovery and durable sync.
- The kernel must provide a sector-read callback and call fs_init().
- The supplied archive contains no disk driver or ext2 disk image, so mounting,
  boot-time integration and real-image symlink behavior cannot be certified
  from this module alone.
