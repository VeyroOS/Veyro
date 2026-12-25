//
// Created by yt6441 on 14.12.2026.
//
#include "../ALL.h"
#include "INT.h"
#include "../../os/bin/terminal/commands.h"

#include "../../os/desktop/render/render.hpp"

#define OK   "\x1B[37m[\x1B[32m OK \x1B[37m]\n"
#define NA   "\x1B[37m[\x1B[33m N/A \x1B[37m]\n"
#define ERR  "\x1B[37m[\x1B[31m ERR \x1B[37m]\n"
#define WARN "\x1B[37m[\x1B[33m WARN \x1B[37m]\n"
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
    print(fs_mount_ramdisk(multiboot_addr) == 0 ? OK : ERR);

    print("screen:   ");
    print(OK);

    print("bash:     ");
    print(INT_BASH() == 0 ? OK : ERR);

    print("terminal: ");
    int term = terminal_init();   /* сообщения об ошибках печатает сама */
    print(term == TERM_OK ? OK : term == TERM_WARN ? WARN : ERR);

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
        if (DEBUG || term != TERM_OK)
            print("\n");          /* ошибки запуска не стираем */
        else
            clear_screen();
        print("F1 = text mode, F2 = graphics mode, F12 = toggle\n");
        print("graphics mode shows the desktop (drawing test: gfx-test). type help\n\n");
        /* при ошибке терминала остаёмся в тексте, чтобы её было видно */
        if (!video_set_mode(term == TERM_ERR ? 0 : DEFAULT_VIDEO_MODE)) {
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
