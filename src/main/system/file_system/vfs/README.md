# VFS

One backend: ext2 (read-only). The user namespace root "/" is `/os` inside the
image (src/os). Relative paths may climb up to the image root (src/).
`<name>.link` files are followed during path lookup; see ../README.txt.
`vfs_set_privileged(1)` additionally allows absolute `/.sys/...` paths.
