#ifndef OS_RTC_H
#define OS_RTC_H
#include <stdint.h>

typedef struct {
    uint8_t hour;     /* 0..23 */
    uint8_t minute;   /* 0..59 */
    uint8_t second;   /* 0..59 */
} rtc_time_t;

/**
 * @brief Читает время из CMOS-часов.
 *
 * @note Это время аппаратных часов: в QEMU по умолчанию UTC
 *       (для местного — запуск с -rtc base=localtime).
 */
void rtc_read(rtc_time_t* t);

#endif // OS_RTC_H
