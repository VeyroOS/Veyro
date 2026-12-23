#include "screen.h"
#include "private.h"

int screen_width(void) {
    return gfx_active() ? VIDEO_GFX_WIDTH : 0;
}
