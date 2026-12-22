//
// Created by yt6441 on 22.12.2026.
//
#include "render.hpp"
#include "../desktop.hpp"
extern "C" {
#include  "../../../main/system/screen/draw/draw.h"
#include "../../bin/cursor/cursor.h"
}

static void bar() {
    draw_fill_rect(0, height - 20, width, 20, rgba_t{60, 60, 250, 100});
    draw_fill_rect(0, height - 20, width, 2, rgba_t{60, 60, 255, 50});
}





void render::update() {
    draw_image_file(0,0, "../../../asset/logo/1024x768/logo_1024x768.rgba");
    bar();
    cursor_update();
}
extern "C" void update(void) {
    render desktop;
    desktop.update();
}