//
// Created by yt6441 on 23.12.2026.
//
#include "render.hpp"
#include "private.hpp"


void create_layers() {
    draw_image_file(0, 0, Z_WALLPAPER, "../../../asset/logo/1024x768/logo_1024x768.rgba");
    draw_rect(0, height - 20, width, 20, Z_BAR, rgba_t{60, 60, 250, 20});
    draw_rect(0, height - 20, width, 4, Z_BAR + 1, rgba_t{60, 60, 255, 10});
}