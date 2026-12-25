# Veyro filesystem module status

- Backend: read-only ext2 on a RAM disk loaded by GRUB as a multiboot module.
- Namespace: "/" is src/os; ".." is clamped to the client root. "/root" (os/root.link) is the gateway into src/.
- "<name>.link" text files work as links; native ext2 symlinks are also followed.
- Not implemented: writes, create, truncate, mkdir, delete, rename, sync.
