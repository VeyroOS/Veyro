#include "screen.h"
#include "private.h"

int screen_height(void) {
    return gfx_active() ? VIDEO_GFX_HEIGHT : 0;
}
