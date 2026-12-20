//
// Created by yt6441 on 14.12.2026.
//
#include "../SYSTEM.h"
#include "../../main/system/screen/screen.h"
#include "private.h"
static bool RUN = false;

int GET_RUN_DESKTOP(void) {
    return !RUN;
}

void INT_DESKTOP(void) {
    int HEIGHT = draw_height();
    int WIDTH = draw_width();
    if (HEIGHT != 0 || WIDTH !=0) {
        desktop_update();
        RUN = true;
    }
}