#include <stdint.h>
#include "rtc.h"
#include "../io/io.h"

static uint8_t cmos(uint8_t reg) {
    outb(0x70, reg);
    return inb(0x71);
}

static uint8_t bcd(uint8_t v) {
    return (uint8_t)((v & 0x0F) + (v >> 4) * 10);
}

void rtc_read(rtc_time_t* t) {
    uint8_t s, m, h, s2, m2, h2;

    /* читаем, пока значения не стабилизируются и нет обновления часов */
    do {
        while (cmos(0x0A) & 0x80) { }
        s = cmos(0x00); m = cmos(0x02); h = cmos(0x04);
        while (cmos(0x0A) & 0x80) { }
        s2 = cmos(0x00); m2 = cmos(0x02); h2 = cmos(0x04);
    } while (s != s2 || m != m2 || h != h2);

    uint8_t regb = cmos(0x0B);
    int pm = 0;

    if (!(regb & 0x02)) {            /* 12-часовой формат */
        pm = h & 0x80;
        h &= 0x7F;
    }
    if (!(regb & 0x04)) {            /* BCD */
        s = bcd(s); m = bcd(m); h = bcd(h);
    }
    if (!(regb & 0x02)) {
        if (pm && h < 12) h += 12;
        if (!pm && h == 12) h = 0;
    }

    t->hour = h; t->minute = m; t->second = s;
}
