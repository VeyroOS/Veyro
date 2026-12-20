//
// Created by yt6441 on 14.12.2026.
//
#include "../ALL.h"

#define OK   "\x1B[37m[\x1B[32m OK \x1B[37m]\n"
#define NA   "\x1B[37m[\x1B[33m N/A \x1B[37m]\n"

void INT_KERNEL(uint32_t muliboot_addr) {
    INT_SCREEN(muliboot_addr);     /* до любого вывода: снимает шрифт, ищет BGA */
    clear_screen();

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

    print("desktop: ");
    INT_DESKTOP();
    print(GET_RUN_DESKTOP() ? OK : NA);






    if (video_gfx_available()) {
        #if (DEBAG)
            print("\n");
        #else
            clear_screen();
        #endif
        print("F1 = text mode, F2 = graphics mode, F12 = toggle\n");
        print("graphics mode is a blank canvas (see: gfx-test). type help\n\n");
        if (!video_set_mode(DEFAULT_VIDEO_MODE)) {
            video_set_mode(0);
            clear_screen();
            print("ERR\n");
            print("- graphics: ");
            print(video_gfx_available() ? OK : NA);
            print("- desktop:  ");
            print(GET_RUN_DESKTOP() ? OK : NA);
        }
        desktop_update();
    }
}
