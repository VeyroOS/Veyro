//
// Created by yt6441 on 15.12.2026.
//
#include "private.h"
#include "../../main/system/screen/screen.h"
#include "../bin/LANG.h"
#include "../../CONFIGURATION.h"
#if (DEBAG)
    #include "../bin/TERMINAL.h"
#endif

void desktop_update(void) {
    #if (DEBAG)
        int t = time_timer_create("test");
    #endif
    draw_fill_rect(0, 0, draw_width(), draw_height(), (rgba_t){0, 33, 55, 255});



    #if (DEBAG)
        char buf[32];
        print(int_to_str((int)time_timer_delete(t), buf, 10));
        print("\n");
    #endif
}