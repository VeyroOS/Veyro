//
// Created by yt6441 on 25.12.2026.
//
#include "ata.h"
#include "../io/io.h"

#define ATA_DATA   0x1F0
#define ATA_SECCNT 0x1F2
#define ATA_LBA_LO 0x1F3
#define ATA_LBA_MID 0x1F4
#define ATA_LBA_HI 0x1F5
#define ATA_DRIVE  0x1F6
#define ATA_STATUS 0x1F7
#define ATA_CMD    0x1F7

#define SR_BSY 0x80
#define SR_DRQ 0x08
#define SR_ERR 0x01

static int wait_bsy(void) {
    for (int i = 0; i < 1000000; i++)
        if (!(inb(ATA_STATUS) & SR_BSY)) return 0;
    return -1;
}
static int wait_drq(void) {
    for (int i = 0; i < 1000000; i++) {
        uint8_t st = inb(ATA_STATUS);
        if (st & SR_ERR) return -1;
        if (!(st & SR_BSY) && (st & SR_DRQ)) return 0;
    }
    return -1;
}

int ata_init(void) {
    outb(ATA_DRIVE, 0xA0);
    outb(ATA_SECCNT, 0);
    outb(ATA_LBA_LO, 0);
    outb(ATA_LBA_MID, 0);
    outb(ATA_LBA_HI, 0);
    outb(ATA_CMD, 0xEC); /* IDENTIFY */
    uint8_t st = inb(ATA_STATUS);
    if (st == 0 || st == 0xFF) return -1;
    if (wait_bsy() != 0) return -1;
    if (inb(ATA_LBA_MID) || inb(ATA_LBA_HI)) return -1;
    if (wait_drq() != 0) return -1;
    for (int i = 0; i < 256; i++) (void)inw(ATA_DATA);
    return 0;
}

int ata_read_sector(uint32_t lba, uint8_t* buf) {
    if (wait_bsy()) return -1;
    outb(ATA_DRIVE, 0xE0 | ((lba >> 24) & 0x0F));
    outb(ATA_SECCNT, 1);
    outb(ATA_LBA_LO,  (uint8_t)lba);
    outb(ATA_LBA_MID, (uint8_t)(lba >> 8));
    outb(ATA_LBA_HI,  (uint8_t)(lba >> 16));
    outb(ATA_CMD, 0x20);
    if (wait_drq()) return -1;
    uint16_t* w = (uint16_t*)buf;
    for (int i = 0; i < 256; i++) w[i] = inw(ATA_DATA);
    return 0;
}

int ata_write_sector(uint32_t lba, const uint8_t* buf) {
    if (wait_bsy()) return -1;
    outb(ATA_DRIVE, 0xE0 | ((lba >> 24) & 0x0F));
    outb(ATA_SECCNT, 1);
    outb(ATA_LBA_LO,  (uint8_t)lba);
    outb(ATA_LBA_MID, (uint8_t)(lba >> 8));
    outb(ATA_LBA_HI,  (uint8_t)(lba >> 16));
    outb(ATA_CMD, 0x30);
    if (wait_drq()) return -1;
    const uint16_t* w = (const uint16_t*)buf;
    for (int i = 0; i < 256; i++) outw(ATA_DATA, w[i]);
    if (wait_bsy()) return -1;
    return 0;
}