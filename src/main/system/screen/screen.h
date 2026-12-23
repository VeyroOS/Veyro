#ifndef OS_SCREEN_H
#define OS_SCREEN_H
#include <stdint.h>

/* ===================== Публичный API видео ===================== */

#define VIDEO_MODE_TEXT 0   /* VGA текст 80x25 (здесь живёт консоль)        */
#define VIDEO_MODE_GFX  1   /* графика 32 бита, «чистый холст» без консоли  */

/* Разрешение графического режима */
#define VIDEO_GFX_WIDTH  1024
#define VIDEO_GFX_HEIGHT 768

/**
 * Инициализация видеоподсистемы. Вызывать ОДИН раз при старте, пока
 * экран ещё в текстовом режиме (с него снимается копия шрифта BIOS).
 * Параметр оставлен для совместимости. Возвращает 1.
 */
int INT_SCREEN(uint32_t multiboot_addr);

/* Доступна ли графика (найден Bochs/QEMU VBE-адаптер) */
int video_gfx_available(void);

/* Текущий режим: VIDEO_MODE_TEXT / VIDEO_MODE_GFX */
int video_get_mode(void);

/**
 * Переключить режим «на лету». Возвращает 1 при успехе, 0 при ошибке.
 * В текст возвращается консоль с сохранённым содержимым; графический
 * холст при каждом входе в графику чистый (чёрный).
 */
int video_set_mode(int mode);

/* Переключить в противоположный режим. */
int video_toggle(void);

/* Функция, которая заполняет экран (рабочий стол). Вызывается при каждом
 * входе в графику: холст после переключения пустой. 0 — ничего не рисовать. */
void video_set_painter(void (*painter)(void));

/* Перерисовать экран через painter (в тексте ничего не делает). */
void video_redraw(void);

/* Размер холста в пикселях (0, если сейчас не графика). */
int screen_width(void);
int screen_height(void);

/* ===== Внутреннее: бэкенд консоли (вызывается из terminal/print.c) =====
 * В графическом режиме консоль не рисуется — эти вызовы ничего не делают. */
void video_put_cell(int pos, uint8_t ch, uint8_t attr);
void video_scroll(void);
void video_cursor(int visible, int pos);

#include "draw/draw.h"

#endif
