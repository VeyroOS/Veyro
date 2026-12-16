//
// Created by yt6441 on 15.12.2026.
//
#include "../../screen/screen.h"
#include "../../../../os/desktop/private.h"

void system_key(int MODE) {
    if (MODE == 1) {
        video_set_mode(1);
        desktop_update();
    } else if (MODE == 0) {
        video_set_mode(0);
    } else {
        video_toggle();
    }
}