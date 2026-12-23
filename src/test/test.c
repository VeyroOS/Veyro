//
// Created by yt6441 on 14.12.2026.
//
#include <stdint.h>
#include "../main/system/terminal/terminal.h"
#include "../main/lang/c/lang.h"
#include "../main/system/screen/screen.h"
#include "../main/system/driver/mouse/mouse.h"
#include "../main/system/driver/keyboard/keyboard.h"
#include "../main/system/driver/thread/thread.h"
#include "../os/bin/bash/bash.h"
#include "test.h"

void bash_test(void) {
    print("bash test: \n");
    bash.echo("test");
    bash.echo(bash.input("test: ", 0));
    bash.echo(bash.input("clear: ", 0));
    bash.clear();
}

/* ---------- gfx_test ---------- */

/* Заливка сразу на экран, без слоя. */
static void fill(int x, int y, int w, int h, rgba_t color) {
    for (int j = y; j < y + h; j++)
        for (int i = x; i < x + w; i++)
            draw_set_pixel(i, j, color);
}

void gfx_test(void) {
    if (!video_set_mode(VIDEO_MODE_GFX)) {
        print("graphics is not available (QEMU: -vga std, Bochs: vga extension=vbe)\n");
        return;
    }

    rgba_t black = {0, 0, 0, 255};
    rgba_t white = {255, 255, 255, 255};
    rgba_t grey  = {160, 170, 190, 255};
    rgba_t red   = {255, 60, 60, 255};
    rgba_t green = {60, 255, 60, 255};
    rgba_t glass = {60, 120, 255, 128};     /* полупрозрачный */

    comp_pause(1);      /* рабочий стол не должен рисовать поверх теста */
    draw_clear(black);
    draw_print(16, 16, "gfx-test: move the mouse, press L/R buttons", white);
    draw_print(16, 36, "any key or F1 = back to text mode", grey);

    /* прозрачность: полупрозрачный синий поверх белой полосы */
    fill(16, 70, 200, 20, white);
    fill(16, 70, 100, 20, glass);
    draw_print(16, 96, "alpha blend: left half = 50% blue over white", grey);

    int ox = -1, oy = -1;
    while (video_get_mode() == VIDEO_MODE_GFX) {
        int k = key_input();
        if (k) break;

        int x, y;
        GET_CURSOR_POS(&x, &y);
        int l = GET_CURSOR_L();
        int r = GET_CURSOR_R();

        if (x != ox || y != oy) {
            if (ox >= 0) fill(ox - 4, oy - 4, 9, 9, black);   /* стереть старый */
            ox = x; oy = y;
        }
        fill(x - 4, y - 4, 9, 9, l ? red : (r ? green : white));

        /* статус */
        char a[16], b[16], t[12], line[64] = "";
        str_concat(line, sizeof(line), "x=", int_to_str(x, a, 10), " y=", int_to_str(y, b, 10),
                   " L=", l ? "1" : "0", " R=", r ? "1" : "0", "   ", 0);
        fill(16, 130, 400, 16, black);
        draw_print(16, 130, line, white);

        fill(VIDEO_GFX_WIDTH - 80, 16, 72, 16, black);
        draw_print(VIDEO_GFX_WIDTH - 80, 16, time_now(t, TIME_HH_MM_SS), white);

        time_sleep(10);
    }

    video_set_mode(VIDEO_MODE_TEXT);
    comp_pause(0);
}

/* ---------- thread_test ---------- */

static void worker(void* arg) {
    int step = (int)(uintptr_t)arg;
    for (int i = 1; i <= 5; i++) {
        char b[16];
        print("  [thread] tick ");
        print(int_to_str(i, b, 10));
        print("\n");
        time_sleep(step);
    }
    print("  [thread] done (exits by return)\n");
}

void thread_test(void) {
    int id = thread_create(worker, (void*)(uintptr_t)500);
    if (id < 0) { print("no free threads\n"); return; }

    char b[16];
    print("thread created, id=");
    print(int_to_str(id, b, 10));
    print("\n");

    for (int i = 1; i <= 8; i++) {
        print("[main] ");
        print(int_to_str(i, b, 10));
        print(thread_alive(id) ? "  (thread alive)\n" : "  (thread finished)\n");
        time_sleep(400);
    }
}
