#ifndef OS_PRIVATE_PS2_H
#define OS_PRIVATE_PS2_H
#include <stdint.h>

/* Только для драйверов ps2/mouse/keyboard. */

/** Ждёт, пока контроллер сможет принять байт. 1 = ок, 0 = таймаут. */
int  ps2_wait_write(void);

/** Включить (1) / выключить (0) второй порт (мышь): команды 0xA8 / 0xA7. */
void ps2_aux_enable(int on);

/** Послать байт мыши и дождаться ACK (0xFA). 1 = ок. */
int  ps2_aux_write(uint8_t byte);

/** Выбросить накопившиеся байты МЫШИ (клавиатурные не трогает). */
void ps2_aux_drain(void);

#endif // OS_PRIVATE_PS2_H
