//
// Created by yt6441 on 15.12.2026.
//

#ifndef OS_LANG_TIMER_H
#define OS_LANG_TIMER_H

typedef enum {
    TIME_MS = 0,     /* миллисекунды */
    TIME_SEC,        /* секунды */
    TIME_MIN,        /* минуты */
    TIME_HOUR        /* часы */
} time_unit_t;

/* Создаёт таймер с именем. Возвращает id (>=0) или -1. */
int  time_timer_create(const char* name);

/* Сколько прошло с создания в указанных единицах. -1 при ошибке. */
long time_timer_get(int id, time_unit_t unit);

/* Удалить таймер. Возвращает прошедшее в мс. -1 при ошибке. */
long time_timer_delete(int id);

#endif
