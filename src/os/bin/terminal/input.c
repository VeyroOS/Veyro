//
// Ввод строки в терминале (бывший main/system/terminal/input.c).
//
#include "input.h"
#include "../../../main/system/terminal/terminal.h"
#include "../../../main/system/driver/keyboard/keyboard.h"

void input(char* buffer, int max_len, int secret) {
    int i = 0;
    cursor_enable();
    cursor_move(cursor_pos());

    while (1) {
        char c = getchar();

        if (c == '\n') {
            buffer[i] = '\0';
            cursor_disable();
            print("\n");
            return;
        }
        if (c == '\b') {
            if (i > 0) {
                i--;
                print("\b");
                cursor_move(cursor_pos());
            }
        } else if (c >= 32 && i < max_len - 1) {   /* управляющие символы игнорируем */
            buffer[i++] = c;
            char s[2] = { secret ? '*' : c, '\0' };
            print(s);
            cursor_move(cursor_pos());
        }
    }
}
