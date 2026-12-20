/*
 * Реестр картинок. Таблица image_table создаётся build.sh
 * (build/gen/images_table.c) из всех файлов .rgba под src/.
 */
#include "draw.h"
#include "../screen.h"
#include "../private.h"

extern const image_t image_table[];
extern const int     image_table_count;

static int eq(const char* a, const char* b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

static const char* base(const char* s) {
    const char* b = s;
    for (; *s; s++) if (*s == '/') b = s + 1;
    return b;
}

/* Убрать ведущие "/", "./", "src/" */
static const char* norm(const char* s) {
    for (;;) {
        if (s[0] == '/') s += 1;
        else if (s[0] == '.' && s[1] == '/') s += 2;
        else if (s[0] == 's' && s[1] == 'r' && s[2] == 'c' && s[3] == '/') s += 4;
        else return s;
    }
}

/* s без суффикса ".rgba" равно t без суффикса (t уже без .rgba)? */
static int eq_noext(const char* s, const char* t_noext, int t_len) {
    int i = 0;
    while (i < t_len && s[i] && s[i] == t_noext[i]) i++;
    if (i != t_len) return 0;
    return s[i] == '\0';
}

static int len_noext(const char* s) {
    int n = 0;
    while (s[n]) n++;
    if (n >= 5 && s[n-5] == '.' && s[n-4] == 'r' && s[n-3] == 'g' &&
        s[n-2] == 'b' && s[n-1] == 'a') n -= 5;
    return n;
}

static int match(const char* want, const char* have) {
    /* want с .rgba или без; have — полное имя с .rgba */
    if (eq(want, have)) return 1;
    int hl = len_noext(have);
    return eq_noext(want, have, hl);
}

const image_t* image_find(const char* path) {
    if (!path) return 0;
    path = norm(path);
    if (!*path) return 0;

    /* 1) полный путь или имя (с размером или без) */
    for (int i = 0; i < image_table_count; i++) {
        const image_t* im = &image_table[i];
        if (match(path, im->path) || match(path, im->name)) return im;
    }
    /* 2) только имя файла без каталога */
    const char* b = base(path);
    for (int i = 0; i < image_table_count; i++) {
        const image_t* im = &image_table[i];
        if (match(b, base(im->path)) || match(b, base(im->name))) return im;
    }
    return 0;
}

int image_count(void) { return image_table_count; }

const image_t* image_at(int index) {
    if (index < 0 || index >= image_table_count) return 0;
    return &image_table[index];
}

int draw_image_file(int x, int y, const char* path) {
    if (!gfx_active()) return DRAW_IMG_NO_GFX;
    const image_t* im = image_find(path);
    if (!im) return DRAW_IMG_NOT_FOUND;
    draw_image(x, y, im->rgba, im->w, im->h);
    return DRAW_IMG_OK;
}
