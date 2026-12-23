#ifndef OS_PRIVATE_SYSTEM_H
#define OS_PRIVATE_SYSTEM_H

/* ===== driver ===== */
#include "driver/driver.h"

/* ===== cursor.c ===== */

/**
 * @brief Сбрасывает курсор в позицию 0.
 *
 * Вызывается из clear_screen(). Реализована в print.c, потому что
 * переменная cursor живёт там.
 */
void reset_cursor(void);

/** Очистка теневого буфера консоли (реализация в print.c). */
void console_clear(void);

#endif // OS_PRIVATE_SYSTEM_H