//
// Created by yt6441 on 22.12.2026.
//
#include "render.hpp"
#include "private.hpp"
extern "C" {
#include "../../bin/cursor/cursor.h"
}

void render::update() {
    create_layers();
    cursor_update();
    comp_present();
}

extern "C" void update(void) {
    static render desktop;
    desktop.update();
}

/* входа в графику экран пуст, нужен полный кадр */
extern "C" void repaint(void) {
    comp_invalidate_all();
    update();
}