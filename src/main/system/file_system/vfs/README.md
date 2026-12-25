# VFS

One backend: ext2 (read-only). The user namespace root "/" is `/os` inside the
image (src/os). ".." is clamped to the client root for both absolute and
relative paths. `/root` (the `os/root.link` gateway) is the only way into the
system part (src/); inside it ".." is clamped to the image root.
`<name>.link` files are followed during path lookup; see ../README.txt.
`vfs_set_privileged(1)` additionally allows absolute `/.sys/...` paths.
