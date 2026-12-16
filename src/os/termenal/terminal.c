//
// Created by yt6441 on 14.12.2026.
//
#include "../SYSTEM.h"
#include "../bin/bash/bash.h"
#include "../../test/test.h"
#include "../../kernel.h"
#include "../../main/system/screen/screen.h"

void INT_TERMINAL(void) {
    char buf[256];
    char command[64];
    char* args[16];

    while (GET_RUN()) {
        print("$ ");
        input(buf, sizeof(buf), 0);

        int i = 0, c = 0;
        /* Первое слово — command */
        while (buf[i] && buf[i] != ' ' && c < 63) {
            command[c++] = buf[i++];
        }
        command[c] = '\0';

        int argc = 0;
        while (buf[i] && argc < 16) {
            while (buf[i] == ' ') i++;          /* пропускаем пробелы */
            if (!buf[i]) break;

            if (buf[i] == '"') {
                /* Аргумент в кавычках: всё до следующей " — один аргумент */
                i++;                             /* пропускаем открывающую " */
                args[argc++] = &buf[i];          /* начало аргумента */
                while (buf[i] && buf[i] != '"') i++;
                if (buf[i] == '"') buf[i++] = '\0'; /* закрываем кавычку */
            } else {
                args[argc++] = &buf[i];
                while (buf[i] && buf[i] != ' ') i++;
                if (buf[i] == ' ') buf[i++] = '\0';
            }
        }

        /* Обработка */
        if (str_equal(command, "bash-test")) {
            bash_test();
        } else if (str_equal(command, "echo")) {
            bash.echo(argc > 0 ? args[0] : "");
        } else if (str_equal(command, "mode")) {
            const char* a = argc > 0 ? args[0] : "";
            int ok = 1;
            if (a[0] == '\0') {
                print(video_get_mode() == VIDEO_MODE_GFX ? "mode: gfx\n" : "mode: text\n");
            } else if (str_equal(a, "text")) {
                ok = video_set_mode(VIDEO_MODE_TEXT);
            } else if (str_equal(a, "gfx")) {
                ok = video_set_mode(VIDEO_MODE_GFX);
            } else if (str_equal(a, "toggle")) {
                ok = video_toggle();
            } else {
                print("usage: mode [text|gfx|toggle]\n");
            }
            if (!ok) print("graphics is not available (QEMU: -vga std, Bochs: vga extension=vbe)\n");
        } else if (str_equal(command, "time")) {
            char t[12];
            print(time_now(t, TIME_HH_MM_SS));
            print("\n");
        } else if (str_equal(command, "sleep")) {
            time_sleep((unsigned int)str_to_int(argc > 0 ? args[0] : "0"));
        } else if (str_equal(command, "gfx-test")) {
            gfx_test();
        } else if (str_equal(command, "thread-test")) {
            thread_test();
        } else if (str_equal(command, "help")) {
            print("commands: help, echo, clear, time, sleep <ms>, mode [text|gfx|toggle],\n");
            print("          gfx-test, thread-test, bash-test, poweroff\n");
        } else if (str_equal(command, "poweroff")) {
            poweroff();
            break;
        } else if (str_equal(command, "clear")) {
            bash.clear();
        } else if (command[0] != '\0') {
            print("unknown: ");
            print(command);
            print("\n");
        }
    }
}