//
// Консоль: теневой буфер 80x25 + вывод в активный видеорежим.
//
#include <stdint.h>
#include "terminal.h"
#include "../private.h"
#include "../screen/screen.h"
#include "../screen/private.h"

#define BLANK ((uint16_t)(0x0700 | ' '))

static uint16_t cells[CON_COLS * CON_ROWS];
static int cursor = 0;
static uint8_t attr = 0x07;

/* ANSI-парсер */
static int esc_state = 0;           /* 0 обычный, 1 после ESC, 2 внутри CSI */
static int esc_p[4];
static int esc_n = 0;

/* ANSI-цвет (0..7) -> VGA-цвет */
static const uint8_t ansi2vga[8] = { 0, 4, 2, 6, 1, 5, 3, 7 };

uint16_t console_cell(int pos) {
    if (pos < 0 || pos >= CON_COLS * CON_ROWS) return BLANK;
    return cells[pos];
}

void console_redraw(void) {
    for (int i = 0; i < CON_COLS * CON_ROWS; i++)
        video_put_cell(i, (uint8_t)(cells[i] & 0xFF), (uint8_t)(cells[i] >> 8));
}

static void put_cell(int pos, char ch, uint8_t a) {
    cells[pos] = (uint16_t)(((uint16_t)a << 8) | (uint8_t)ch);
    video_put_cell(pos, (uint8_t)ch, a);
}

static void scroll(void) {
    for (int i = 0; i < CON_COLS * (CON_ROWS - 1); i++)
        cells[i] = cells[i + CON_COLS];
    for (int i = CON_COLS * (CON_ROWS - 1); i < CON_COLS * CON_ROWS; i++)
        cells[i] = BLANK;
    cursor -= CON_COLS;
    video_scroll();
}

static void sgr(int p) {
    if (p == 0)                 attr = 0x07;
    else if (p == 1)            attr |= 0x08;
    else if (p >= 30 && p <= 37) attr = (uint8_t)((attr & 0xF0) | ansi2vga[p - 30]);
    else if (p == 39)           attr = (uint8_t)((attr & 0xF0) | 0x07);
    else if (p >= 40 && p <= 47) attr = (uint8_t)((attr & 0x0F) | (ansi2vga[p - 40] << 4));
    else if (p == 49)           attr &= 0x0F;
    else if (p >= 90 && p <= 97) attr = (uint8_t)((attr & 0xF0) | ansi2vga[p - 90] | 0x08);
}

static void put_char(char c) {
    if (c == '\n') {
        do {
            put_cell(cursor, ' ', 0x07);
            cursor++;
            if (cursor >= CON_COLS * CON_ROWS) scroll();
        } while (cursor % CON_COLS != 0);
    } else if (c == '\b') {
        if (cursor > 0) {
            cursor--;
            put_cell(cursor, ' ', 0x07);
        }
    } else if (c == '\t') {
        do {
            put_cell(cursor, ' ', attr);
            cursor++;
            if (cursor >= CON_COLS * CON_ROWS) scroll();
        } while (cursor % 8 != 0);
    } else {
        put_cell(cursor, c, attr);
        cursor++;
        if (cursor >= CON_COLS * CON_ROWS) scroll();
    }
}

void print(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];

        if (esc_state == 1) {
            if (c == '[') { esc_state = 2; esc_n = 0; esc_p[0] = 0; }
            else          esc_state = 0;
            continue;
        }
        if (esc_state == 2) {
            if (c >= '0' && c <= '9') {
                esc_p[esc_n] = esc_p[esc_n] * 10 + (c - '0');
            } else if (c == ';') {
                if (esc_n < 3) { esc_n++; esc_p[esc_n] = 0; }
            } else {
                if (c == 'm')
                    for (int k = 0; k <= esc_n; k++) sgr(esc_p[k]);
                esc_state = 0;
            }
            continue;
        }
        if (c == 27) { esc_state = 1; continue; }

        put_char(c);
    }
}

void console_clear(void) {
    for (int i = 0; i < CON_COLS * CON_ROWS; i++) cells[i] = BLANK;
    cursor = 0;
    console_redraw();
}

void reset_cursor(void) {
    cursor = 0;
}

int cursor_pos(void) {
    return cursor;
}
