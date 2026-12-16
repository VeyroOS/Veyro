//
// Created by yt6441 on 14.12.2026.
//
#include "bash.h"
#include "../TERMINAL.h"

void bash_clear(void) {
    clear_screen();
}

void bash_init_clear(void) {
    bash.clear = bash_clear;
}