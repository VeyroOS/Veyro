#!/usr/bin/bash
set -e

cd "$(dirname "$0")"
cd ..

OS_NAME="Veyro"
ISO="build/${OS_NAME}.iso"
ROOTFS="rootfs.img"

# ---- ISO check ----
if [ ! -f "$ISO" ]; then
    echo "ISO not found: $ISO"
    echo "Run ./build.sh first."
    exit 1
fi

# ---- rootfs (ext2, for GRUB module) ----
if [ ! -f "$ROOTFS" ]; then
    echo "Creating ${ROOTFS} (ext2, 64M)..."
    dd if=/dev/zero of="$ROOTFS" bs=1M count=64 status=none
    mkfs.ext2 -q -F "$ROOTFS"
fi

# ---- copy rootfs into iso (if build.sh didn't) ----
if [ ! -f "iso/boot/rootfs.img" ] || [ "$ROOTFS" -nt "iso/boot/rootfs.img" ]; then
    mkdir -p iso/boot
    cp "$ROOTFS" iso/boot/rootfs.img
    echo "Rebuilding ISO with rootfs.img..."
    grub-mkrescue -o "$ISO" iso
fi

# ---- run ----
echo "Starting QEMU..."
qemu-system-i386 \
    -cdrom "$ISO" \
    -display gtk,zoom-to-fit=on \
    -vga std \
    -m 128M