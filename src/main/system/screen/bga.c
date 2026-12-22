/*
 * Графика через Bochs VBE Extensions (BGA).
 * Работает в QEMU (-vga std) и Bochs (vga: extension=vbe), а также
 * в VirtualBox (VBoxVGA). На реальном железе не работает: там нужен
 * драйвер конкретной видеокарты.
 */
#include <stdint.h>
#include "screen.h"
#include "private.h"
#include "../driver/io/io.h"

#define BGA_INDEX 0x01CE
#define BGA_DATA  0x01CF
#define BGA_ID      0
#define BGA_XRES    1
#define BGA_YRES    2
#define BGA_BPP     3
#define BGA_ENABLE  4
#define BGA_VIRT_WIDTH 6
#define BGA_X_OFFSET   8
#define BGA_Y_OFFSET   9

#define BGA_ENABLED 0x01
#define BGA_LFB     0x40

static volatile uint32_t* fb = 0;
static int present = 0;
static int active  = 0;

static void bga_write(uint16_t idx, uint16_t val) {
    outw(BGA_INDEX, idx);
    outw(BGA_DATA, val);
}
static uint16_t bga_read(uint16_t idx) {
    outw(BGA_INDEX, idx);
    return inw(BGA_DATA);
}

/* ---------- PCI ---------- */

static uint32_t pci_addr(int bus, int dev, int fn, int off) {
    return 0x80000000u | ((uint32_t)bus << 16) | ((uint32_t)dev << 11) |
           ((uint32_t)fn << 8) | (uint32_t)(off & 0xFC);
}
static uint32_t pci_read(int bus, int dev, int fn, int off) {
    outl(0xCF8, pci_addr(bus, dev, fn, off));
    return inl(0xCFC);
}
static void pci_write(int bus, int dev, int fn, int off, uint32_t v) {
    outl(0xCF8, pci_addr(bus, dev, fn, off));
    outl(0xCFC, v);
}

int bga_probe(void) {
    present = 0;

    uint16_t id = bga_read(BGA_ID);
    if ((id & 0xFFF0) != 0xB0C0)
        return 0;

    for (int bus = 0; bus < 256; bus++) {
        for (int dev = 0; dev < 32; dev++) {
            uint32_t v = pci_read(bus, dev, 0, 0);
            if ((v & 0xFFFF) == 0xFFFF) continue;
            uint16_t vendor = v & 0xFFFF, device = v >> 16;
            if (!((vendor == 0x1234 && device == 0x1111) ||
                  (vendor == 0x80EE && device == 0xBEEF)))
                continue;

            uint32_t bar0 = pci_read(bus, dev, 0, 0x10) & ~0xFu;
            if (bar0 == 0) return 0;

            /* включить доступ к памяти устройства */
            uint32_t cmd = pci_read(bus, dev, 0, 0x04);
            pci_write(bus, dev, 0, 0x04, cmd | 0x2);

            fb = (volatile uint32_t*)(uintptr_t)bar0;
            present = 1;
            return 1;
        }
    }
    return 0;
}

int bga_present(void) { return present; }

int bga_enable(void) {
    if (!present) return 0;

    bga_write(BGA_ENABLE, 0);
    bga_write(BGA_XRES, VIDEO_GFX_WIDTH);
    bga_write(BGA_YRES, VIDEO_GFX_HEIGHT);
    bga_write(BGA_BPP, 32);
    bga_write(BGA_ENABLE, BGA_ENABLED | BGA_LFB);   /* память очищается в чёрный */
    /* строка кадра ровно VIDEO_GFX_WIDTH пикселей, вывод с начала памяти */
    bga_write(BGA_VIRT_WIDTH, VIDEO_GFX_WIDTH);
    bga_write(BGA_X_OFFSET, 0);
    bga_write(BGA_Y_OFFSET, 0);

    if (bga_read(BGA_XRES) != VIDEO_GFX_WIDTH || bga_read(BGA_YRES) != VIDEO_GFX_HEIGHT ||
        bga_read(BGA_BPP) != 32 || bga_read(BGA_VIRT_WIDTH) != VIDEO_GFX_WIDTH) {
        bga_write(BGA_ENABLE, 0);
        return 0;
    }
    active = 1;
    return 1;
}

void bga_disable(void) {
    if (present) bga_write(BGA_ENABLE, 0);
    active = 0;
}

int gfx_active(void) { return active; }
volatile uint32_t* gfx_fb(void) { return fb; }
