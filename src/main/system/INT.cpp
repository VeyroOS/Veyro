//
// Created by yt6441 on 14.12.2026.
//
#include "../ALL.h"
#include "INT.h"

#include "../../os/desktop/render/render.hpp"

#define OK   "\x1B[37m[\x1B[32m OK \x1B[37m]\n"
#define NA   "\x1B[37m[\x1B[33m N/A \x1B[37m]\n"
#define DYN  "\x1B[37m[\x1B[36m DYN \x1B[37m]\n"
desktop desktop;
#if (!DEFAULT_VIDEO_MODE)
    extern "C" void DESKTOP_INT_DYN(void) {
        if (video_gfx_available()) {
            print("\rdesktop:  ");
            video_set_mode(1);
            desktop.INT();
            print(desktop.GET_RUN() ? DYN : NA);
        }
    }
#endif


void INT_KERNEL(uint32_t multiboot_addr) {
    INT_SCREEN(multiboot_addr);     /* до любого вывода: снимает шрифт, ищет BGA */
    clear_screen();

    print("file system: ");
    fs_init();
    print(OK);

    print("screen:   ");
    print(OK);

    print("bash:     ");
    INT_BASH();
    print(OK);

    print("graphics: ");
    print(video_gfx_available() ? OK : NA);

    print("mouse:    ");
    INT_MOUSE();
    print(OK);

    print("timer:    ");
    INT_TIMER();
    print(OK);

    print("threads:  ");
    INT_THREAD();
    print(OK);

    #if (DEFAULT_VIDEO_MODE)
        print("desktop:  ");
        video_set_mode(1);
        desktop.INT();
        print(desktop.GET_RUN() ? OK : NA);
    #endif







    if (video_gfx_available()) {
        #if (DEBUG)
            print("\n");
        #else
            clear_screen();
        #endif
        print("F1 = text mode, F2 = graphics mode, F12 = toggle\n");
        print("graphics mode shows the desktop (drawing test: gfx-test). type help\n\n");
        if (!video_set_mode(DEFAULT_VIDEO_MODE)) {
            video_set_mode(0);
            clear_screen();
            print("ERR\n");
            print("- graphics: ");
            print(video_gfx_available() ? OK : NA);
            print("- desktop:  ");
            print(desktop.GET_RUN() ? OK : NA);
        }
        video_redraw();   /* нарисовать рабочий стол поверх чистого холста */
    }
}
