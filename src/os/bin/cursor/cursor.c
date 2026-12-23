//
// Created by yt6441 on 22.12.2026.
//
#include "cursor.h"

#include "../../../main/system/driver/mouse/mouse.h"
#include "../../../main/system/screen/draw/draw.h"

#define CURSOR_Z 1000

static int layer = -1;

void cursor_update(void) {
    int x, y;
    GET_CURSOR_POS(&x, &y);
    if (layer < 0)
        layer = layer_create_image(x, y, CURSOR_Z, "../../../asset/cursor/cursor.rgba");
    else
        layer_move(layer, x, y);    /* та же позиция — ничего не перерисуется */
}
