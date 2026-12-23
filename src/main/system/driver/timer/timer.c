#include <stdint.h>
#include "timer.h"
#include "../io/io.h"
#include "../u64.h"

/*
 * Прерываний в ядре нет, поэтому время считаем опросом:
 *  - PIT канал 2 в режиме «one-shot» даёт точные короткие паузы;
 *  - по нему же один раз калибруется TSC, а дальше сроки считаются по TSC.
 */

static uint32_t tsc_per_ms = 0;

static uint64_t rdtsc64(void) {
    uint32_t lo, hi;
    __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

void timer_delay_us(uint32_t us) {
    while (us) {
        uint32_t chunk = us > 50000 ? 50000 : us;            /* макс. ~54 мс за раз */
        uint32_t ticks = chunk * 1193 + (chunk * 182) / 1000; /* 1 193 182 Гц */
        if (ticks == 0) ticks = 1;

        outb(0x61, (uint8_t)((inb(0x61) & 0xFC) | 0x01));    /* gate вкл, динамик выкл */
        outb(0x43, 0xB0);                                    /* канал 2, режим 0 */
        outb(0x42, (uint8_t)(ticks & 0xFF));
        outb(0x42, (uint8_t)(ticks >> 8));
        while (!(inb(0x61) & 0x20)) { }                      /* ждём OUT2 = 1 */

        us -= chunk;
    }
}

void INT_TIMER(void) {
    uint32_t a = (uint32_t)rdtsc64();
    timer_delay_us(10000);
    uint32_t b = (uint32_t)rdtsc64();
    tsc_per_ms = (b - a) / 10;
    if (tsc_per_ms == 0) tsc_per_ms = 1;
}

uint64_t timer_deadline_ms(uint32_t ms) {
    if (tsc_per_ms == 0) INT_TIMER();
    return rdtsc64() + (uint64_t)ms * tsc_per_ms;
}

int timer_expired(uint64_t deadline) {
    return rdtsc64() >= deadline;
}


uint64_t timer_now_ms(void) {
    if (tsc_per_ms == 0) INT_TIMER();

    uint32_t lo, hi;
    __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi));
    u64_parts tsc = { lo, hi };
    u64_parts q = u64_div32(tsc, tsc_per_ms);
    return u64_to_u64(q);
}