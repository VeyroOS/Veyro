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

/**
 * Нарисовать «сырую» картинку RGBA (4 байта на пиксель: R,G,B,A, без сжатия,
 * строки сверху вниз) с левым верхним углом в (x, y). Альфа учитывается,
 * части за пределами экрана обрезаются.
 */
void draw_image(int x, int y, const unsigned char* rgba, int w, int h);

/* ===================== Картинки из .rgba-файлов =====================
 * Любой файл  src/.../имя_ШxВ.rgba  при сборке (build.sh) вшивается в ядро.
 * Размер берётся из имени файла: logo_64x32.rgba = 64x32 пикселя
 * (в самом .rgba размера нет, это просто массив пикселей).
 */
typedef struct {
    const char*          path;   /* путь от src/, напр. "os/img/logo_64x32.rgba" */
    const char*          name;   /* то же без размера: "os/img/logo.rgba"       */
    const unsigned char* rgba;
    int                  w, h;
} image_t;

#define DRAW_IMG_OK         0
#define DRAW_IMG_NO_GFX    -1   /* сейчас не графический режим */
#define DRAW_IMG_NOT_FOUND -2   /* такого .rgba нет в ядре     */

/**
 * Найти картинку по пути. Подойдёт любой из вариантов:
 * "os/img/logo_64x32.rgba", "os/img/logo", "logo_64x32.rgba", "logo".
 * Возвращает NULL, если не найдена (или имя неоднозначно не проверяется:
 * берётся первая подходящая).
 */
const image_t* image_find(const char* path);

/** Количество вшитых картинок и доступ по номеру (для списка). */
int            image_count(void);
const image_t* image_at(int index);

/** Нарисовать картинку по пути: draw_image_file(10, 20, "logo"). */
int draw_image_file(int x, int y, const char* path);

#include "layer.h"

#endif // OS_DRAW_H