//
// Created by yt6441 on 14.12.2026.
//
#include "private.h"
int INT_BASH(void) {
    bash_init_clear();
    bash_init_echo();
    bash_init_input();
    bash_init_ls();
    bash_init_cat();
    bash_init_cd();
    bash_init_ln();
    bash_init_mkdir();
    return (bash.input && bash.echo && bash.clear && bash.ls &&
            bash.cat && bash.cd && bash.pwd && bash.ln && bash.mkdir) ? 0 : -1;
}



void bash_bash(char file) {
    return;
}

bash_t bash = { 0 };