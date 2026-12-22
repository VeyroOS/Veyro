//
// Created by yt6441 on 22.12.2026.
//
#include "render.hpp"
#include "../desktop.hpp"
#include "../../../main/lang/cpp/cout.hpp"
extern "C" {
#include  "../../../main/system/screen/draw/draw.h"
}

static void bar() {

}






void render::update() {
    draw_fill_rect(0,0, width, height, rgba_t{0,0,255, 255});
    draw_image_file(0,0, "../../../asset/logo/logo_512x512.rgba");
    std::cout << "desktop.update" << std::endl;
}
extern "C" void update(void) {
    render desktop;
    desktop.update();
}