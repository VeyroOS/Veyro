# VFS

The VFS currently exposes one backend: ext2. Platform code supplies persistent
512-byte-sector callbacks through `fs_set_block_device()`, then calls
`fs_init()` to register and mount ext2. The ext2 filesystem begins at LBA 0.

The ext2 backend is read-only in this revision. Symbolic links are transparently
followed by pathname lookup, for both absolute and relative targets. The VFS
namespace maps client paths below `/Src/os`; privileged callers may enable
`vfs_set_privileged(1)` and access `/.sys/...`.
