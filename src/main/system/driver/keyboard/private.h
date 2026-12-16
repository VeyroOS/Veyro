#ifndef OS_PRIVATE_KEYBOARD_H
#define OS_PRIVATE_KEYBOARD_H
#include <stdint.h>

/** Принять сырой скан-код (вызывается из ps2_poll). */
void keyboard_feed(uint8_t scancode);
void system_key(int MODE);
#endif // OS_PRIVATE_KEYBOARD_H
