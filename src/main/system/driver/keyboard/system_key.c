//
// Created by yt6441 on 15.12.2026.
//
#include "../../screen/screen.h"
#include "../../../../os/desktop/render/render_c.h"
#include "../../../../os/desktop/GET_RUN.h"
#include "../../../../CONFIGURATION.h"
#include "../../../lang/c/bool.h"

#if (!DEFAULT_VIDEO_MODE)
#include "../../INT.h"
#endif


static void enter_desktop(void) {
    int was_gfx = video_get_mode() == VIDEO_MODE_GFX;
    if (!video_set_mode(VIDEO_MODE_GFX)) return;
#if (!DEFAULT_VIDEO_MODE)
    if (!GET_RUN_DESKTOP()) {   /* первый вход: запустить рабочий стол */
        DESKTOP_INT_DYN();
        video_redraw();
        return;
    }
#endif
    if (was_gfx) video_redraw();   /* при смене режима экран уже нарисован */
}

/* 0 — F1 (текст), 1 — F2 (графика), иначе F12 (переключить) */
void system_key(int MODE) {
    if (MODE == 0 || (MODE != 1 && video_get_mode() == VIDEO_MODE_GFX)) {
        video_set_mode(VIDEO_MODE_TEXT);
    } else {
        enter_desktop();
    }
}
