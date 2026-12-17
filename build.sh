
#!/usr/bin/bash
set -e

cd "$(dirname "$0")"
mkdir -p build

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


# Линковка
echo "LD  build/Veyro.bin"

./zig/zig ld.lld \
    -m elf_i386 \
    -z noseparate-code \
    -z max-page-size=0x1000 \
    -T src/linker.ld \
    -o build/Veyro.bin \
    $(find build -name "*.o")

# Проверка multiboot-заголовка (как это делает GRUB)
python3 - <<'PY'
import struct,sys
d=open("build/Veyro.bin","rb").read(8192)
for o in range(0,len(d)-12,4):
    m,f,c=struct.unpack_from("<III",d,o)
    if m==0x1BADB002 and (m+f+c)&0xffffffff==0:
        print("multiboot header OK, file offset",o,"flags",hex(f)); sys.exit(0)
print("ERROR: multiboot header not found in first 8K"); sys.exit(1)
PY

# GRUB
mkdir -p iso/boot/grub

cat > iso/boot/grub/grub.cfg << 'EOF'
set default=0
set timeout=0

set gfxpayload=text

menuentry "Veyro" {
    multiboot /boot/Veyro.bin
    boot
}
EOF

# ISO
cp build/Veyro.bin iso/boot/Veyro.bin

echo "ISO build/Veyro.iso"
grub-mkrescue -o build/Veyro.iso iso

echo "Build successful!"
