//
// Created by yt6441 on 14.12.2026.
//
#include "private.h"
int INT_BASH(void) {
    bash_init_clear();
    bash_init_echo();
    bash_init_input();
    return (bash.input && bash.echo && bash.clear) ? 0 : -1;
}



void bash_bash(char file) {
    return;
}

bash_t bash = { 0 };