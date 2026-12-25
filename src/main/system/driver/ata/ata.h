//
// Created by yt6441 on 25.12.2026.
//

#ifndef OS_ATA_H
#define OS_ATA_H
#include <stdint.h>

int ata_init(void);
int ata_read_sector(uint32_t lba, uint8_t* buf);
int ata_write_sector(uint32_t lba, const uint8_t* buf);
#endif
