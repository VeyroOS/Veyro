# Veyro OS — Agent Instructions

## Project Overview
Minimal 32-bit x86 OS with custom kernel, terminal, graphics (Bochs VBE), threads, and C++ support (no runtime). Written in C/C++/Assembly. Uses **Zig as compiler toolchain** (`zig cc` / `zig c++`), GRUB + Multiboot, QEMU for testing.

## Build & Run

```bash
# Build (incremental by default)
./build.sh

# Full rebuild (edit FULL_REBUILD=1 in build.sh or run: FULL_REBUILD=1 ./build.sh)
./build.sh

# Run in QEMU
qemu-system-i386 -cdrom build/Veyro.iso -display gtk,zoom-to-fit=on -vga std -m 128M
```

**Requirements**: `zig` (bundled at `./zig/zig`), `python3`, `qemu-system-i386`, `grub-mkrescue`, `as` (GNU assembler).

## Build System Details

The `build.sh` script handles everything:
- **Config**: Updates `src/CONFIGURATION.h` from script variables (`OS_NAME`, `DEBUG`, `DEFAULT_VIDEO_MODE`)
- **Assets**: Auto-converts `src/**/*.rgba` (named `name_WxH.rgba`) to linked objects via `objcopy`; generates `build/gen/images_table.c`
- **Assembly** (`*.s`): `as --32`
- **C** (`*.c`): `zig cc -target x86-freestanding -ffreestanding -nostdlib -m32 -fno-builtin -mno-sse -mno-mmx`
- **C++** (`*.cpp`): `zig c++` with `-fno-exceptions -fno-rtti -fno-threadsafe-statics`
- **Link**: `zig ld.lld -m elf_i386 -T src/linker.ld` — kernel loaded at 1M, multiboot header in first 8KB
- **Multiboot check**: Python script validates header before ISO creation
- **ISO**: `grub-mkrescue` with GRUB config at `iso/boot/grub/grub.cfg`

## Key Architecture Points

| Component | Location | Notes |
|-----------|----------|-------|
| Boot entry | `src/boot.s` | Multiboot header, sets stack, calls `kernel_main` |
| Kernel entry | `src/kernel.c` | `kernel_main(uint32_t multiboot_addr)` → calls global C++ ctors → `INT_KERNEL` → `INT_TERMINAL` |
| Linker script | `src/linker.ld` | Sections: `.multiboot`, `.text`, `.rodata`, `.fonts`, `.init_array`, `.data`, `.bss` |
| Config | `src/CONFIGURATION.h` | Modified by `build.sh`; do not edit manually for `OS_NAME`, `DEBUG`, `DEFAULT_VIDEO_MODE` |
| Interrupts/IDT | `src/main/system/INT.h` | `INT_KERNEL`, `INT_TERMINAL` |
| Threading | `src/main/system/driver/thread/` | Context switch in `switch.s` |
| Graphics | `src/main/system/screen/` | VGA text + Bochs VBE (BGA); `draw/`, `bga.c`, `vga.c` |
| Filesystem | `src/main/system/file_system/` | Simple FS with block device abstraction |
| Terminal | `src/os/bin/terminal`, `src/os/bin/bash/` | Commands: `help`, `echo`, `clear`, `mode`, `time`, `sleep`, `gfx-test`, `thread-test`, `bash-test`, `poweroff` |
| Desktop/GUI | `src/os/desktop/` | C++ render, taskbar |
| Fonts | `src/main/system/screen/fonts/font/<name>/<size>.c` | Generated via `tool/font.html` |
| Images | `src/asset/` | RGBA raw format; edit via `tool/image-editor.html` |

## C++ Constraints
- No exceptions, RTTI, unwind tables, thread-safe statics
- Global constructors run via `.init_array` (called from `kernel_main`)
- Uses bundled Zig libc++ (`zig/lib/libcxx/`)

## Adding Resources

**Fonts**: Open `tool/font.html` in browser → create/edit → export `.c` → save to `src/main/system/screen/fonts/font/<name>/<size>.c` → rebuild.

**Images**: Open `tool/image-editor.html` → create/edit → export `name_WxH.rgba` → place in `src/asset/<module>/` → rebuild (auto-picked by `build.sh`).

## Debugging Tips

- `DEBUG=1` in `build.sh` (default) enables debug macros
- Serial output: QEMU `-serial stdio` captures kernel prints
- Multiboot header must be in first 8KB — verified by Python check in build
- Stack: 64KB in `.bss` (see `boot.s`)

## Common Tasks

| Task | Command |
|------|---------|
| Build & run | `./build.sh && qemu-system-i386 -cdrom build/Veyro.iso -display gtk,zoom-to-fit=on -vga std -m 128M` |
| Force full rebuild | `FULL_REBUILD=1 ./build.sh` |
| Update config only | `CONFIG_UPDATE=1 ./build.sh` |
| Edit boot config | Modify variables at top of `build.sh` |

## Gotchas

- **Do not edit `src/CONFIGURATION.h` directly** for `OS_NAME`, `DEBUG`, `DEFAULT_VIDEO_MODE` — `build.sh` overwrites them
- `.rgba` files **must** follow naming `name_WxH.rgba` and contain exactly `W*H*4` bytes
- C++ globals with constructors require `.init_array` section (handled by linker script)
- `zig/zig` is a pinned binary; update by replacing the `zig/` directory
- No standard library — all memory, string, math functions are custom (see `src/main/lang/c/`, `src/main/system/driver/runtime/`)