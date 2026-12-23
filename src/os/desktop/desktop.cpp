//
// Created by yt6441 on 22.12.2026.
//
#include "desktop.hpp"
#include "../../main/lang/cpp/cout.hpp"

extern "C" {
#include  "../../main/system/screen/draw/draw.h"
#include  "../../main/system/screen/screen.h"
#include  "render/render_c.h"
#include "../../main/system/driver/thread/thread.h"
#include "render/render_c.h"
}

int width = 0;
int height = 0;

extern "C" void render_thread(void* arg) {
    (void)arg;
    for (;;) {
        update();
        thread_yield();
    }
}

static bool RUN = false;
void desktop::INT() {
    if (video_gfx_available()) {
        width = screen_width();
        height = screen_height();
        std::cout << width << "x" << height << " ";
        RUN = true;
        video_set_painter(repaint);
        thread_create(render_thread, 0);   // ← вот это
    }
}
int desktop::GET_RUN() {
    return RUN;
}

extern "C" int GET_RUN_DESKTOP() {
    return RUN;
}



