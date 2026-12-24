Veyro filesystem layer

The only filesystem backend in this tree is ext2. Public fs_* calls are
forwarded through the VFS to the ext2 backend. FAT32 support and its cluster,
BPB, FAT-table and 8.3-name implementation have been removed.

The platform block-device driver must call fs_set_block_device(read, write,
ctx), then fs_init(). The callbacks use 512-byte sectors and the ext2
filesystem is expected to begin at LBA 0. This snapshot currently supports
read-only ext2 access. File creation, writes, mkdir, unlink and rename return
an error until ext2 metadata allocation and mutation are implemented.

Symbolic links are followed during path lookup (absolute and relative targets,
including links in intermediate path components). Symlink creation and
readlink are not exposed by the current public API.
