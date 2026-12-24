//
// Created by yt6441 on 14.12.2026.
//

#ifndef OS_BASH_H
#define OS_BASH_H

typedef struct {
    char* (*input)(const char* prompt, int secret);
    void  (*echo)(const char* text);
    void  (*clear)(void);
    void  (*ls)(void);
} bash_t;

void INT_BASH(void);

extern bash_t bash;

#endif
