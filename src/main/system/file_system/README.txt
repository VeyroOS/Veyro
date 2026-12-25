Veyro filesystem module — ext2 only

The FAT32 implementation has been removed. The public fs_* API forwards to
the VFS, whose only registered filesystem backend is ext2.

Integration:
  1. The disk driver must provide a 512-byte-sector read callback.
  2. Call fs_set_block_device(read, write, ctx) if the ext2 volume begins at
     device LBA 0, or fs_set_block_device_at(read, write, ctx, partition_lba)
     if it begins at a nonzero LBA. The write callback may be NULL because
     this ext2 implementation is read-only.
  3. Call fs_init() after the block device is ready.
  4. Use paths rooted at the ext2 filesystem root, e.g. "/etc/config".

Implemented: ext2 superblock/group/inode parsing, directories, regular-file
reads, direct/single/double/triple indirect blocks, absolute and relative
symbolic-link traversal (including intermediate path components), VFS
descriptors and path namespace hooks. Symlink traversal is depth-limited.

Read-only limitation: fs_open accepts read-only opens. fs_write, create,
truncate, mkdir, delete and rename return errors. ext2 allocation, metadata
updates, journaling/recovery, readlink and symlink creation are not
implemented. fs_sync does not perform a disk flush.

The filesystem code does not choose a disk or mount itself: the kernel must
initialize its block driver, supply callbacks and call fs_init(). The ext2
volume must already exist on the selected device/partition.
