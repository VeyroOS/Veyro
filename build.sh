#!/usr/bin/bash
set -e

# [BUILD CONFIG]
# view
OS_NAME="Veyro"

# default settings
DEFAULT_VIDEO_MODE=1

# [DEV]
DEBAG=1

# [BUILD]
CONFIG_UPDATE=0      # 0 = не трогать, 1 = обновить и сбросить в 0, 2 = обновить и оставить
FULL_REBUILD=0       # 0 = инкрементально, 1 = с нуля и сбросить в 0, 2 = с нуля и оставить

# [CODE]
cd "$(dirname "$0")"

# ---- Полная пересборка ----
if [ "$FULL_REBUILD" -ne 0 ]; then
    echo "FULL REBUILD"
    rm -rf build
    rm -f "iso/boot/$OS_NAME.bin"
    if [ "$FULL_REBUILD" -eq 1 ]; then
        sed -i -E "s|^FULL_REBUILD=.*|FULL_REBUILD=0|" "$0"
    fi
fi

mkdir -p build

# ---- Обновление CONFIGURATION.h ----
if [ "$CONFIG_UPDATE" -ne 0 ] || [ "$FULL_REBUILD" -ne 0 ]; then
    echo "UPDATE CONFIG"
    sed -i -E "s|^#define OS_NAME \".*\"|#define OS_NAME \"$OS_NAME\"|" src/CONFIGURATION.h
    sed -i -E "s|^#define DEBAG .*|#define DEBAG $DEBAG|" src/CONFIGURATION.h
    sed -i -E "s|^#define DEFAULT_VIDEO_MODE .*|#define DEFAULT_VIDEO_MODE $DEFAULT_VIDEO_MODE|" src/CONFIGURATION.h
    if [ "$CONFIG_UPDATE" -eq 1 ]; then
        sed -i -E "s|^CONFIG_UPDATE=.*|CONFIG_UPDATE=0|" "$0"
    fi
fi

# Все .rgba -> .o
#find src -name "*.rgba" | while read -r f; do
#    rel="${f#src/}"
#    out="build/${rel%.rgba}.o"
#    mkdir -p "$(dirname "$out")"
#    if [ ! -f "$out" ] || [ "$f" -nt "$out" ]; then
#        echo "OBJCOPY $f -> $out"
#        objcopy -O elf32-i386 -B i386 -I binary "$f" "$out"
#    fi
#done

# Ассемблер
while IFS= read -r -d '' f; do
    rel="${f#src/}"
    out="build/${rel%.s}.o"

    mkdir -p "$(dirname "$out")"

    if [ ! -f "$out" ] || [ "$f" -nt "$out" ]; then
        echo "AS  $f -> $out"
        as --32 "$f" -o "$out"
    fi
done < <(find src -name "*.s" -print0)

# C
while IFS= read -r -d '' f; do
    rel="${f#src/}"
    out="build/${rel%.c}.o"

    mkdir -p "$(dirname "$out")"

    if [ ! -f "$out" ] || [ "$f" -nt "$out" ]; then
        echo "CC  $f -> $out"

        ./zig/zig cc \
            -target x86-freestanding \
            -ffreestanding \
            -nostdlib \
            -m32 \
            -fno-builtin \
            -fno-sanitize=undefined \
            -Isrc \
            -Isrc/main \
            -c "$f" -o "$out"
    fi
done < <(find src -name "*.c" -print0)


# C++
while IFS= read -r -d '' f; do
    rel="${f#src/}"
    out="build/${rel%.cpp}.o"

    mkdir -p "$(dirname "$out")"

    if [ ! -f "$out" ] || [ "$f" -nt "$out" ]; then
        echo "CXX $f -> $out"

        ./zig/zig c++ \
            -target x86-freestanding \
            -ffreestanding \
            -nostdlib \
            -m32 \
            -fno-exceptions \
            -fno-rtti \
            -fno-unwind-tables \
            -fno-asynchronous-unwind-tables \
            -fno-sanitize=undefined \
            -Isrc \
            -Isrc/main \
            -c "$f" -o "$out"
    fi
done < <(find src -name "*.cpp" -print0)


# Линковка
echo "LD  build/$OS_NAME.bin"

./zig/zig ld.lld \
    -m elf_i386 \
    -z noseparate-code \
    -z max-page-size=0x1000 \
    -T src/linker.ld \
    -o "build/$OS_NAME.bin" \
    $(find build -name "*.o")

# Проверка multiboot-заголовка (как это делает GRUB)
python3 - "$OS_NAME" <<'PY'
import struct, sys
name = sys.argv[1]
path = f"build/{name}.bin"
d = open(path, "rb").read(8192)
for o in range(0, len(d) - 12, 4):
    m, f, c = struct.unpack_from("<III", d, o)
    if m == 0x1BADB002 and (m + f + c) & 0xffffffff == 0:
        print("multiboot header OK, file offset", o, "flags", hex(f))
        sys.exit(0)
print("ERROR: multiboot header not found in first 8K")
sys.exit(1)
PY

# GRUB
mkdir -p iso/boot/grub

cat > iso/boot/grub/grub.cfg << EOF
set default=0
set timeout=0

set gfxpayload=text

menuentry "$OS_NAME" {
    multiboot /boot/$OS_NAME.bin
    boot
}
EOF

# ISO
cp "build/$OS_NAME.bin" "iso/boot/$OS_NAME.bin"

echo "ISO build/$OS_NAME.iso"
grub-mkrescue -o "build/$OS_NAME.iso" iso

echo "Build successful!"