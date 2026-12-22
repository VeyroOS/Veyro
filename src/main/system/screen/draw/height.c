#include "internal.h"

int draw_height(void) {
    return gfx_active() ? VIDEO_GFX_HEIGHT : 0;
}
