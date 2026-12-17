#ifndef OS_DRAW_H
#define OS_DRAW_H
#include <stdint.h>

/* Цвет RGBA: каждый канал 0..255 (a: 255 — непрозрачный, 0 — невидимый) */
typedef struct {
    uint8_t r, g, b, a;
} rgba_t;

/** Прочитать пиксель (x, y). Вне экрана / не графика -> {0,0,0,0}. */
rgba_t draw_get_pixel(int x, int y);

/**
 * Изменить пиксель (x, y). При a == 255 просто записывается, при a == 0
 * не меняется, при промежуточных значениях смешивается с тем, что уже там.
 */
void draw_set_pixel(int x, int y, rgba_t color);

/**
 * Графический print: рисует строку шрифтом 8x16 с левого верхнего угла
 * (x, y) цветом color, фон не трогает. '\n' переносит на следующую строку
 * к исходному x, '\t' — пробелы на 4 символа.
 */
void draw_print(int x, int y, const char* str, rgba_t color);

/** Залить прямоугольник. */
void draw_fill_rect(int x, int y, int w, int h, rgba_t color);

/** Залить весь экран. */
void draw_clear(rgba_t color);

/** Размер холста в пикселях (0, если сейчас не графика). */
int draw_width(void);
int draw_height(void);

void draw_image(int x, int y, const unsigned char* rgba, int w, int h);

#endif // OS_DRAW_H