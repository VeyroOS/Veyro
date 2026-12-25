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
CONFIG_UPDATE=0
FULL_REBUILD=0

# [CODE]
cd "$(dirname "$0")"
mkdir -p build


if [ ! -f build/DONE.txt ]; then
    echo -e "CHECK DEPS"
    MISSING=""
    [ -x "./zig/zig" ] || command -v zig >/dev/null 2>&1 || MISSING="$MISSING zig"
    command -v python3 >/dev/null 2>&1 || MISSING="$MISSING python3"
    command -v nm >/dev/null 2>&1 || command -v llvm-nm >/dev/null 2>&1 || MISSING="$MISSING nm"
    command -v qemu-system-i386 >/dev/null 2>&1 || MISSING="$MISSING qemu"
    command -v grub-mkrescue >/dev/null 2>&1 || MISSING="$MISSING grub"
    if [ -n "$MISSING" ]; then
        echo "MISSING:$MISSING"
        exit 1
    fi
    echo "DONE" > build/DONE.txt
fi

NM=$(command -v nm || command -v llvm-nm || true)
[ -n "$NM" ] || { echo "MISSING: nm"; exit 1; }

# ---- Полная пересборка ----
if [ "$FULL_REBUILD" -ne 0 ]; then
    echo "FULL REBUILD"
    rm -rf build
    rm -f "iso/boot/$OS_NAME.bin"
    if [ "$FULL_REBUILD" -eq 1 ]; then
        sed -i -E "s|^FULL_REBUILD=.*|FULL_REBUILD=0|" "$0"
    fi
fi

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

# ---- Картинки .rgba -> вшиваются в ядро ----
# Формат: «сырой» RGBA (R,G,B,A по байту на пиксель, без сжатия).
# Размер берётся из имени: любое_имя_ШИРИНАxВЫСОТА.rgba (logo_64x32.rgba).
# Рисовать: draw_image_file(x, y, "logo"); в терминале: img <x> <y> <путь>
GEN=build/gen
mkdir -p "$GEN"
find build -name "*.rgba.o" -delete 2>/dev/null || true

IMG_LIST=$(cd src && find . -name "*.rgba" | sed 's|^\./||' | LC_ALL=C sort)
{
    echo "/* AUTO-GENERATED build.sh: не редактировать */"
    echo '#include "main/system/screen/draw/draw.h"'
    for p in $IMG_LIST; do
        sym=$(echo "$p" | sed 's/[^A-Za-z0-9]/_/g')
        echo "extern const unsigned char _binary_${sym}_start[];"
    done
    echo "const image_t image_table[] = {"
    for p in $IMG_LIST; do
        sym=$(echo "$p" | sed 's/[^A-Za-z0-9]/_/g')
        name=$(basename "$p" .rgba)
        if [[ "$name" =~ _([0-9]+)x([0-9]+)$ ]]; then
            w="${BASH_REMATCH[1]}"; h="${BASH_REMATCH[2]}"
        else
            echo "ERROR: $p: в имени нет размера (ожидается имя_ШxВ.rgba, напр. logo_64x32.rgba)" >&2
            exit 1
        fi
        size=$(stat -c %s "src/$p")
        if [ "$size" -ne $((w * h * 4)) ]; then
            echo "ERROR: $p: размер файла $size байт, а для ${w}x${h} RGBA нужно $((w * h * 4))" >&2
            exit 1
        fi
        clean="${p%_${w}x${h}.rgba}.rgba"
        echo "    { \"$p\", \"$clean\", _binary_${sym}_start, $w, $h },"
        out="build/${p}.o"
        mkdir -p "$(dirname "$out")"
        echo "RGBA $p (${w}x${h})" >&2
        (cd src && objcopy -I binary -O elf32-i386 -B i386 \
            --rename-section .data=.rodata,alloc,load,readonly,data,contents \
            "$p" "../$out")
    done
    echo "    { 0, 0, 0, 0, 0 }   /* заглушка: пустой массив в C не разрешён */"
    echo "};"
    echo "const int image_table_count = $(echo "$IMG_LIST" | grep -c . || true);"
} > "$GEN/images_table.c.tmp"
if ! cmp -s "$GEN/images_table.c.tmp" "$GEN/images_table.c" 2>/dev/null; then
    mv "$GEN/images_table.c.tmp" "$GEN/images_table.c"
    rm -f "$GEN/images_table.o"
else
    rm -f "$GEN/images_table.c.tmp"
fi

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
            -mno-sse -mno-mmx \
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
            -fno-threadsafe-statics \
            -mno-sse -mno-mmx \
            -fno-sanitize=undefined \
            -Isrc \
            -Isrc/main \
            -c "$f" -o "$out"
    fi
done < <(find src -name "*.cpp" -print0)


# Таблица картинок (build/gen/images_table.c)
if [ ! -f "$GEN/images_table.o" ]; then
    echo "CC  $GEN/images_table.c"
    ./zig/zig cc \
        -target x86-freestanding \
        -ffreestanding \
        -nostdlib \
        -m32 \
        -fno-builtin \
        -mno-sse -mno-mmx \
        -fno-sanitize=undefined \
        -Isrc \
        -Isrc/main \
        -c "$GEN/images_table.c" -o "$GEN/images_table.o"
fi

# Автоматическая таблица команд bash_cmd_<name> -> bash.<name>.
python3 tool/gen_terminal_commands.py "$GEN/terminal_commands.c" "$NM" build
if [ ! -f "$GEN/terminal_commands.o" ] || [ "$GEN/terminal_commands.c" -nt "$GEN/terminal_commands.o" ]; then
    echo "CC  $GEN/terminal_commands.c"
    ./zig/zig cc \
        -target x86-freestanding \
        -ffreestanding \
        -nostdlib \
        -m32 \
        -fno-builtin \
        -mno-sse -mno-mmx \
        -fno-sanitize=undefined \
        -Isrc \
        -Isrc/main \
        -c "$GEN/terminal_commands.c" -o "$GEN/terminal_commands.o"
fi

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

# ---- Файловая система: *.md *.txt *.link *.app из src/ -> build/rootfs -> ext2 ----
MKE2FS=$(command -v mke2fs || echo /usr/sbin/mke2fs)
[ -x "$MKE2FS" ] || { echo "MISSING: mke2fs (пакет e2fsprogs)"; exit 1; }

ROOTFS=build/rootfs
rm -rf "$ROOTFS" build/rootfs.img iso/src
mkdir -p "$ROOTFS"
# каталоги src/os нужны все, даже пустые (например /home)
while IFS= read -r -d '' d; do
    mkdir -p "$ROOTFS/$d"
done < <(cd src && find os -type d -print0)
while IFS= read -r -d '' f; do
    f="${f#./}"
    mkdir -p "$ROOTFS/$(dirname "$f")"
    cp "src/$f" "$ROOTFS/$f"
    echo "FS  $f"
done < <(cd src && find . -type f \( -name "*.md" -o -name "*.txt" -o -name "*.link" -o -name "*.app" \) -print0)

# размер образа в КБ: содержимое с запасом; inode: по числу файлов с запасом
FS_KB=$(( $(du -sk "$ROOTFS" | cut -f1) * 2 + 1024 ))
FS_INODES=$(( $(find "$ROOTFS" | wc -l) * 2 + 64 ))
# только те возможности ext2, которые умеет читать ядро
"$MKE2FS" -q -F -t ext2 -O none,filetype -b 1024 -I 128 -N "$FS_INODES" \
    -d "$ROOTFS" build/rootfs.img "$FS_KB"
# служебный lost+found системе не нужен (debugfs из того же пакета e2fsprogs)
DEBUGFS=$(command -v debugfs || echo /usr/sbin/debugfs)
[ -x "$DEBUGFS" ] && "$DEBUGFS" -w -R "rmdir lost+found" build/rootfs.img >/dev/null 2>&1 || true

# GRUB
mkdir -p iso/boot/grub

[ -f iso/boot/grub/white_logo.png ] || cp src/asset/logo/white_logo.png iso/boot/grub/white_logo.png
cat > iso/boot/grub/grub.cfg << EOF
set default=0
set timeout=3

insmod all_video
insmod gfxterm
insmod png

set gfxmode=640x480, 1024x768, auto
set gfxpayload=keep

terminal_output gfxterm
background_image /boot/grub/white_logo.png

menuentry "$OS_NAME" {
    multiboot /boot/$OS_NAME.bin
    module /boot/rootfs.img
    boot
}
EOF


# ISO
cp "build/$OS_NAME.bin" "iso/boot/$OS_NAME.bin"
cp build/rootfs.img iso/boot/rootfs.img
# те же файлы видны и просто на диске .iso, в папке /src
mkdir -p iso/src
cp -r "$ROOTFS"/. iso/src/

echo "ISO build/$OS_NAME.iso"
grub-mkrescue -o "build/$OS_NAME.iso" iso

echo "Build successful!"