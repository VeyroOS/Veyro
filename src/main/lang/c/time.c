#include "lang.h"
#include "../../system/driver/rtc/rtc.h"
#include "../../system/driver/timer/timer.h"
#include "../../system/driver/thread/thread.h"
#include "../../system/driver/ps2/ps2.h"

void time_get(time_info_t* t) {
    rtc_time_t r;
    rtc_read(&r);
    t->hour = r.hour;
    t->minute = r.minute;
    t->second = r.second;
}

static char* put2(char* p, int v) {
    *p++ = (char)('0' + (v / 10) % 10);
    *p++ = (char)('0' + v % 10);
    return p;
}

char* time_now(char* buf, int mode) {
    time_info_t t;
    time_get(&t);
    char* p = buf;

    if (mode == TIME_HH_MM_12) {
        int h = t.hour % 12;
        if (h == 0) h = 12;
        p = put2(p, h); *p++ = ':'; p = put2(p, t.minute);
        *p++ = ' ';
        *p++ = t.hour >= 12 ? 'P' : 'A';
        *p++ = 'M';
    } else {
        p = put2(p, t.hour); *p++ = ':'; p = put2(p, t.minute);
        if (mode == TIME_HH_MM_SS) { *p++ = ':'; p = put2(p, t.second); }
    }
    *p = '\0';
    return buf;
}

void time_sleep(unsigned int ms) {
    uint64_t deadline = timer_deadline_ms(ms);
    while (!timer_expired(deadline)) {
        ps2_poll();            /* не терять пакеты мыши/клавиатуры во время сна */
        thread_yield();        /* пока спим — работают остальные потоки */
        __asm__ volatile ("pause");
    }
}
