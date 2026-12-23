//
// Created by yt6441 on 23.12.2026.
//
#include "render.hpp"
#include "private.hpp"


void create_layers() {
    layer_create_image(0, 0, Z_WALLPAPER, "../../../asset/logo/1024x768/logo_1024x768.rgba");
    layer_create_rect(0, height - 20, width, 20, Z_BAR, rgba_t{60, 60, 250, 20});
    layer_create_rect(0, height - 20, width, 4, Z_BAR + 1, rgba_t{60, 60, 255, 10});
}