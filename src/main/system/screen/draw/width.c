#include "internal.h"

int draw_width(void) {
    return gfx_active() ? VIDEO_GFX_WIDTH : 0;
}
