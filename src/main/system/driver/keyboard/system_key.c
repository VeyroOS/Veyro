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


void system_key(int MODE) {
    if (MODE == 1) {
        video_set_mode(1);
        #if (!DEFAULT_VIDEO_MODE)
            if (GET_RUN_DESKTOP()) {
                update();
            } else {
                    DESKTOP_INT_DYN();
                    update();
            }
        #else
            update();
        #endif
    } else if (MODE == 0) {
        video_set_mode(0);
    } else {
        video_toggle();
    }
}