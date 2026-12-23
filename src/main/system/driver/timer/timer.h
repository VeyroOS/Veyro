#ifndef OS_TIMER_H
#define OS_TIMER_H
#include <stdint.h>

/** Инициализация: калибрует счётчик TSC по PIT (~10 мс). Звать при старте. */
void INT_TIMER(void);
uint64_t timer_now_ms(void);


/** Точная пауза (busy-wait) на PIT, в микросекундах. */
void timer_delay_us(uint32_t us);

/** Момент (в тиках TSC), наступающий через ms миллисекунд. */
uint64_t timer_deadline_ms(uint32_t ms);

/** 1, если момент deadline (из timer_deadline_ms) уже наступил. */
int timer_expired(uint64_t deadline);

#endif // OS_TIMER_H
