//
// Курсор ввода. Состояние хранится здесь, рисует его активный видеорежим
// (аппаратный курсор VGA в тексте, подчёркивание в графике).
//
#include "../private.h"
#include "../screen/screen.h"
#include "terminal.h"

static int cur_visible = 0;
static int cur_pos = 0;

void cursor_enable(void) {
    cur_visible = 1;
    video_cursor(cur_visible, cur_pos);
}

void cursor_disable(void) {
    cur_visible = 0;
    video_cursor(cur_visible, cur_pos);
}

void cursor_move(int pos) {
    cur_pos = pos;
    video_cursor(cur_visible, cur_pos);
}

void console_cursor_sync(void) {
    video_cursor(cur_visible, cur_pos);
}
