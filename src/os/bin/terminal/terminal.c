#include "input.h"
#include "../../../main/system/terminal/terminal.h"
#include "commands.h"
#include "../bash/bash.h"
#include "../../../main/system/file_system/fs.h"


int INT_TERMINAL(void) {
    return 1;
}

void CREAT_TERMINAL(void) {
    static char buf[255];
    char command[64];
    char* args[16];

    while (1) {
        print("[");
        print(fs_getcwd(3));
        print(" $] ");
        input(buf, 255, 0);

        int i = 0, c = 0;
        while (buf[i] && buf[i] != ' ' && c < 63) {
            command[c++] = buf[i++];
        }
        command[c] = '\0';

        int argc = 0;
        while (buf[i] && argc < 16) {
            while (buf[i] == ' ') i++;
            if (!buf[i]) break;

            args[argc++] = &buf[i];
            while (buf[i] && buf[i] != ' ') i++;
            if (buf[i] == ' ') buf[i++] = '\0';
        }

        // обработка
        if (str_equal(command, "poweroff")) {

        }
    }
}