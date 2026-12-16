#include <stdint.h>
#include "ps2.h"
#include "private.h"
#include "../io/io.h"
#include "../keyboard/private.h"
#include "../mouse/private.h"

#define PS2_DATA   0x60
#define PS2_STATUS 0x64
#define PS2_CMD    0x64

#define ST_OUT_FULL 0x01
#define ST_IN_FULL  0x02
#define ST_AUX      0x20

#define SPIN 200000

int ps2_wait_write(void) {
    for (int i = 0; i < SPIN; i++)
        if (!(inb(PS2_STATUS) & ST_IN_FULL)) return 1;
    return 0;
}

void ps2_aux_enable(int on) {
    if (!ps2_wait_write()) return;
    outb(PS2_CMD, on ? 0xA8 : 0xA7);
}

int ps2_aux_write(uint8_t byte) {
    if (!ps2_wait_write()) return 0;
    outb(PS2_CMD, 0xD4);                  /* следующий байт — мыши */
    if (!ps2_wait_write()) return 0;
    outb(PS2_DATA, byte);

    for (int i = 0; i < SPIN; i++) {
        if (inb(PS2_STATUS) & ST_OUT_FULL) {
            uint8_t d = inb(PS2_DATA);
            if (d == 0xFA) return 1;      /* ACK */
            if (d == 0xFE) return 0;      /* resend/ошибка */
        }
    }
    return 0;
}

void ps2_aux_drain(void) {
    for (int i = 0; i < 64; i++) {
        uint8_t st = inb(PS2_STATUS);
        if (!(st & ST_OUT_FULL) || !(st & ST_AUX)) break;
        (void)inb(PS2_DATA);
    }
}

void ps2_poll(void) {
    for (int i = 0; i < 64; i++) {
        uint8_t st = inb(PS2_STATUS);
        if (!(st & ST_OUT_FULL)) break;
        uint8_t d = inb(PS2_DATA);
        if (st & ST_AUX) mouse_feed(d);
        else             keyboard_feed(d);
    }
}
