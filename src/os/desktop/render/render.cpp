//
// Created by yt6441 on 22.12.2026.
//
#include "render.hpp"
#include "../desktop.hpp"
extern "C" {
#include  "../../../main/system/screen/draw/draw.h"
}

static void bar() {

}






void render::update() {
    draw_clear(rgba_t{0,0,255, 255});
    draw_image_file(0,0, "../../../asset/logo/1024x768/");
}
extern "C" void update(void) {
    render desktop;
    desktop.update();
}