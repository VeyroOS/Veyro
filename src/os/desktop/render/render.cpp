//
// Created by yt6441 on 22.12.2026.
//
#include "render.hpp"
#include "../desktop.hpp"
extern "C" {
#include  "../../../main/system/screen/draw/draw.h"
#include "../../bin/cursor/cursor.h"
}

/* порядок слоёв: обои < панель < курсор (CURSOR_Z) */
#define Z_WALLPAPER 0
#define Z_BAR       10

static void create_layers() {
    layer_create_image(0, 0, Z_WALLPAPER, "../../../asset/logo/1024x768/logo_1024x768.rgba");
    layer_create_rect(0, height - 20, width, 20, Z_BAR, rgba_t{60, 60, 250, 100});
    layer_create_rect(0, height - 20, width, 2, Z_BAR + 1, rgba_t{60, 60, 255, 50});
}

void render::update() {
    create_layers();
    cursor_update();
    comp_present();
}

extern "C" void update(void) {
    render desktop;
    desktop.update();
}

/* входа в графику экран пуст, нужен полный кадр */
extern "C" void repaint(void) {
    comp_invalidate_all();
    update();
}