//
// Created by yt6441 on 14.12.2026.
//
#include "bash.h"
#include "../TERMINAL.h"

void bash_echo(const char* text) {
    print(text);
    print("\n");
}

void bash_init_echo(void) {
    bash.echo = bash_echo;
}