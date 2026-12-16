//
// Created by yt6441 on 14.12.2026.
//
#include "bash.h"
#include "../../../main/system/system.h"
#include "../../../main/system/driver/memory/memory.h"
#include "../../termenal/input.h"

char* bash_input(const char* prompt, int secret) {
    char* buf = mem_alloc(64);
    if (!buf) return 0;
    print(prompt);
    input(buf, 64, secret);
    return buf;
}

void bash_init_input(void) {
    bash.input = bash_input;
}
