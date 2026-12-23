//
// Created by yt6441 on 15.12.2026.
//

#include "timer.h"
#include "lang.h"
#include "../../system/driver/timer/timer.h"
#include <stdint.h>

#define MAX_TIMERS 16
#define NAME_LEN   32

typedef struct {
    int used;
    char name[NAME_LEN];
    uint64_t start_ms;
} timer_slot_t;

static timer_slot_t timers[MAX_TIMERS];

/* текущее время в миллисекундах (из вашего driver/timer) */
static uint64_t now_ms(void) {
    return timer_now_ms();   /* уже в мс */
}

int time_timer_create(const char* name) {
    if (!name) return -1;
    for (int i = 0; i < MAX_TIMERS; i++) {
        if (!timers[i].used) {
            timers[i].used = 1;
            timers[i].start_ms = now_ms();
            int j = 0;
            while (name[j] && j < NAME_LEN - 1) {
                timers[i].name[j] = name[j];
                j++;
            }
            timers[i].name[j] = '\0';
            return i;
        }
    }
    return -1;
}

long time_timer_get(int id, time_unit_t unit) {
    if (id < 0 || id >= MAX_TIMERS || !timers[id].used) return -1;
    uint32_t elapsed = (uint32_t)(now_ms() - timers[id].start_ms);  /* 32-бит */
    switch (unit) {
        case TIME_MS:   return (long)elapsed;
        case TIME_SEC:  return (long)(elapsed / 1000);
        case TIME_MIN:  return (long)(elapsed / 60000);
        case TIME_HOUR: return (long)(elapsed / 3600000);
    }
    return -1;
}

long time_timer_delete(int id) {
    if (id < 0 || id >= MAX_TIMERS || !timers[id].used) return -1;
    long elapsed = (long)(now_ms() - timers[id].start_ms);
    timers[id].used = 0;
    timers[id].name[0] = '\0';
    timers[id].start_ms = 0;
    return elapsed;   /* прошедшее в мс */
}