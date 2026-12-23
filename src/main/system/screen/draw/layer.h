#ifndef OS_LAYER_H
#define OS_LAYER_H
/* Подключается из draw.h (нужен rgba_t). */

/*
 * Слои и частичная перерисовка.
 *
 * Слой — прямоугольник на экране с порядком z: чем больше z, тем выше.
 * При равном z выше тот, что создан позже. Любое изменение слоя помечает
 * его область «грязной»; comp_present() собирает только грязные области
 * в заднем буфере и копирует их на экран (без мерцания).
 *
 * Прямые вызовы draw_* вне paint-функции по-прежнему пишут сразу на экран,
 * и композитор затрёт их, когда будет перерисовывать это место.
 */

#define LAYER_MAX 32

/*
 * Своя отрисовка слоя. (x, y) — левый верхний угол слоя на экране.
 * Внутри можно вызывать любые draw_*: всё лишнее обрезается. Функция
 * должна только рисовать: без yield, опроса ввода и изменения слоёв.
 */
typedef void (*layer_paint_fn)(int x, int y, void* arg);

/* draw_rect и layer_create_* возвращают id слоя или -1. */
int draw_rect         (int x, int y, int w, int h, int z, rgba_t color);   /* слой-прямоугольник */
int draw_image_file(int x, int y, int z, const char* path);
int layer_create_paint(int x, int y, int w, int h, int z, layer_paint_fn fn, void* arg);
void layer_destroy(int id);

void layer_move(int id, int x, int y);
void layer_set_z(int id, int z);
void layer_show(int id, int visible);
void layer_set_color(int id, rgba_t color);     /* только для rect */
void layer_invalidate(int id);                  /* содержимое paint-слоя изменилось */

/* Пометить область экрана для перерисовки. */
void comp_invalidate(int x, int y, int w, int h);
void comp_invalidate_all(void);

/* Перерисовать грязные области. Если изменений нет — ничего не делает. */
void comp_present(void);

/* 1 — не трогать экран (его занял кто-то другой), 0 — вернуть рабочий стол. */
void comp_pause(int on);

#endif // OS_LAYER_H
