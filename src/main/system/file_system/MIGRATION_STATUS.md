# Veyro OS filesystem migration snapshot — status

## Implemented in this snapshot
- Added a freestanding VFS backend contract, backend registry, fixed descriptor table, serialized dispatch, path translation and privilege gate.
- Added classic ext2 metadata parsing and read-only traversal: superblock validation, group descriptors, inode lookup, directory lookup/listing, file reads, direct and single/double/triple indirect block mapping.
- Added an ext2-to-VFS read-only backend adapter.
- Added `fs_sync()` as a compatibility API entry point. The existing FAT32 path has no cache-flush callback, so its current implementation only validates mounted state.
- Serialized the existing system allocator's pool mutations using an atomic spin lock. Internal allocator calls use unlocked helpers to avoid recursive-lock deadlock.
- Preserved all original project files and the original FAT32 implementation.

## Not implemented / not integrated
- This is **not** a completed FAT32-to-ext2 migration. The existing `fs_*` functions still execute the original FAT32 implementation and do not dispatch through VFS.
- ext2 is read-only. File creation, writes, truncation, mkdir, unlink, rename, bitmap allocation, metadata journaling/recovery and durable sync are not implemented.
- ext2 feature handling is conservative: unsupported incompat and selected read-only-compatible flags are rejected. This does not yet constitute a complete feature matrix.
- VFS lock currently serializes all backend calls. It prevents concurrent mutation races at this layer but is not a reader/writer lock and callbacks must not re-enter VFS.
- The ext2 backend uses a single mounted-device context and a serialized static I/O scratch buffer; it is not a multi-mount implementation.
- FAT32 sources have not yet been moved under `backends/fat32/`; that directory currently documents the pending relocation.
- Namespace translation is implemented in VFS, but the shell, desktop and Bash do not yet call VFS, so their visible root has not changed.
- No block-device provider, disk image or build scripts were present in the supplied archive. The kernel cannot automatically mount ext2 until platform code supplies callbacks and invokes `ext2_vfs_register()` followed by `vfs_mount("ext2")`.
- A hosted smoke-test harness using a mock backend verified VFS registration/mount, `/bash` → `/Src/os/bash`, denial of `/.sys/...` without privilege, and privileged `/.sys/Src/main` → `/Src/main`.
- No ext2 image was supplied and `mke2fs`/QEMU are unavailable in the environment. ext2 mount/read behavior against a real image was therefore not runtime-tested.

## Checks performed
- All 60 C translation units passed individual GCC `-std=gnu11 -ffreestanding -fno-builtin -fsyntax-only` checks.
- All 6 C++ translation units passed individual G++ `-std=gnu++17 -ffreestanding -fno-builtin -fsyntax-only` checks.
- New VFS/ext2/allocator/fs_sync sources passed GCC with `-Wall -Wextra -Werror -fsyntax-only`.
- No full kernel link, boot, emulator run, disk-image test or filesystem mutation test was performed.
