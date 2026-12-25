//
// Created by yt6441 on 14.12.2026.
//

#ifndef OS_BASH_H
#define OS_BASH_H

typedef struct {
    char* (*input)(const char* prompt, int secret);
    void  (*echo)(const char* text);
    void  (*clear)(void);
    int   (*ls)(const char* path);   /* 0 — успех, -1 — ошибка */
    int   (*cat)(const char* path);
    int   (*cd)(const char* path);
    void  (*pwd)(void);
    int   (*ln)(const char *target, const char *linkpath);
    int   (*mkdir)(const char *path);

} bash_t;

/** Заполняет таблицу bash. 0 — все функции на месте, -1 — нет. */
int INT_BASH(void);

extern bash_t bash;

#endif
