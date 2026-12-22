//
// Created by yt6441 on 22.12.2026.
//
#include "desktop.hpp"
#include "../../main/lang/cpp/cout.hpp"

extern "C" {
#include  "../../main/system/screen/draw/draw.h"
#include  "../../main/system/screen/screen.h"
}

int width = 0;
int height = 0;

static bool RUN = false;
void desktop::INT() {
    if (video_gfx_available()) {
        width = draw_width();
        height = draw_height();
        std::cout << width<< "x" << height << " ";
        RUN = true;
    }
}

int desktop::GET_RUN() {
    return RUN;
}

extern "C" int GET_RUN_DESKTOP() {
    return RUN;
}
