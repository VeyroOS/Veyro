FAT32 freestanding module
Each public fs_* function is implemented in its own .c file.
fs_internal.c contains shared FAT32 primitives and local memory/string routines.
No hosted C library headers or runtime functions are used.
Compile all .c files in this directory as part of the kernel build.
