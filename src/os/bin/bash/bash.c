//
// Created by yt6441 on 14.12.2026.
//
#include "private.h"
void INT_BASH(void) {
    bash_init_clear();
    bash_init_echo();
    bash_init_input();
    bash_init_ls();
}


void bash_bash(char file) {
    return;
}

bash_t bash = { 0, 0, 0 };