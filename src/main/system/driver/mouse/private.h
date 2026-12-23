#ifndef OS_PRIVATE_MOUSE_H
#define OS_PRIVATE_MOUSE_H
#include <stdint.h>

/* Не часть публичного API: управляется видеоподсистемой и ps2. */

/** Принять байт пакета мыши (из ps2_poll). */
void mouse_feed(uint8_t byte);

/** 1 — разморозить (графика), 0 — заморозить (текст). */
void mouse_set_active(int active);

#endif // OS_PRIVATE_MOUSE_H
