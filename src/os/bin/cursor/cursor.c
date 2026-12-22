//
// Created by yt6441 on 22.12.2026.
//
#include "cursor.h"

#include "../../../main/system/driver/mouse/mouse.h"
#include "../../../main/system/screen/draw/draw.h"

static int x = 0;
static int y = 0;
void cursor_update(void) {
    GET_CURSOR_POS(&x,&y);
    draw_image_file(x, y, "../../../asset/cursor/cursor.rgba");
}