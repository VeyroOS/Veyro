/*
 * Аппаратный VGA: текстовый режим 80x25, шрифт, палитра.
 *
 * Зачем столько регистров: при переходе в графику (BGA) видеопамять
 * затирается пикселями, а часть legacy-регистров VGA меняется. Поэтому
 * при возврате в текст мы сами заново программируем режим 3, шрифт и
 * палитру. Шрифт 8x16 снимается с VGA один раз при старте.
 */
#include <stdint.h>
#include "private.h"
#include "../driver/io/io.h"

static uint8_t font[256 * 16];


/* ---------- шрифт ---------- */

void vga_text_save_font(void) {
    volatile uint8_t* mem = (volatile uint8_t*)0xA0000;

    outb(0x3CE, 4); uint8_t old4 = inb(0x3CF);
    outb(0x3CE, 5); uint8_t old5 = inb(0x3CF);
    outb(0x3CE, 6); uint8_t old6 = inb(0x3CF);

    outb(0x3CE, 5); outb(0x3CF, 0x00);   /* без odd/even */
    outb(0x3CE, 6); outb(0x3CF, 0x04);   /* окно A0000, 64К */
    outb(0x3CE, 4); outb(0x3CF, 0x02);   /* читаем plane 2 (шрифт) */

    for (int c = 0; c < 256; c++)
        for (int r = 0; r < 16; r++)
            font[c * 16 + r] = mem[c * 32 + r];

    outb(0x3CE, 4); outb(0x3CF, old4);
    outb(0x3CE, 5); outb(0x3CF, old5);
    outb(0x3CE, 6); outb(0x3CF, old6);
}

static void vga_load_font(void) {
    volatile uint8_t* mem = (volatile uint8_t*)0xA0000;

    outb(0x3C4, 2); outb(0x3C5, 0x04);   /* запись только в plane 2 */
    outb(0x3C4, 4); outb(0x3C5, 0x07);   /* последовательная адресация */
    outb(0x3CE, 4); outb(0x3CF, 0x02);
    outb(0x3CE, 5); outb(0x3CF, 0x00);
    outb(0x3CE, 6); outb(0x3CF, 0x04);

    for (int c = 0; c < 256; c++) {
        for (int r = 0; r < 16; r++)  mem[c * 32 + r] = font[c * 16 + r];
        for (int r = 16; r < 32; r++) mem[c * 32 + r] = 0;
    }

    /* значения режима 3 */
    outb(0x3C4, 2); outb(0x3C5, 0x03);
    outb(0x3C4, 4); outb(0x3C5, 0x02);
    outb(0x3CE, 4); outb(0x3CF, 0x00);
    outb(0x3CE, 5); outb(0x3CF, 0x10);
    outb(0x3CE, 6); outb(0x3CF, 0x0E);
}

/* ---------- регистры режима 3 (80x25) ---------- */

static const uint8_t m3_seq[5] = { 0x03, 0x00, 0x03, 0x00, 0x02 };
static const uint8_t m3_crtc[25] = {
    0x5F, 0x4F, 0x50, 0x82, 0x55, 0x81, 0xBF, 0x1F, 0x00,
    0x4F, 0x0D, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x9C, 0x0E,
    0x8F, 0x28, 0x1F, 0x96, 0xB9, 0xA3, 0xFF
};
static const uint8_t m3_gc[9] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x0E, 0x00, 0xFF };
static const uint8_t m3_ac[21] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x14, 0x07,
    0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    0x0C, 0x00, 0x0F, 0x08, 0x00
};

/* Стандартные 16 цветов VGA (6 бит на канал) для слотов DAC,
 * на которые указывает attribute controller. */
static const uint8_t dac_slot[16] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x14, 0x07,
    0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F
};
static const uint8_t dac_rgb[16][3] = {
    { 0, 0, 0}, { 0, 0,42}, { 0,42, 0}, { 0,42,42},
    {42, 0, 0}, {42, 0,42}, {42,21, 0}, {42,42,42},
    {21,21,21}, {21,21,63}, {21,63,21}, {21,63,63},
    {63,21,21}, {63,21,63}, {63,63,21}, {63,63,63}
};

void vga_text_restore(void) {
    outb(0x3C2, 0x67);                                  /* Misc output */

    for (int i = 0; i < 5; i++) { outb(0x3C4, i); outb(0x3C5, m3_seq[i]); }

    /* разблокировать CRTC 0..7 */
    outb(0x3D4, 0x03); outb(0x3D5, inb(0x3D5) | 0x80);
    outb(0x3D4, 0x11); outb(0x3D5, inb(0x3D5) & ~0x80);
    for (int i = 0; i < 25; i++) {
        uint8_t v = m3_crtc[i];
        if (i == 0x03) v |= 0x80;
        if (i == 0x11) v &= ~0x80;
        outb(0x3D4, i); outb(0x3D5, v);
    }

    for (int i = 0; i < 9; i++) { outb(0x3CE, i); outb(0x3CF, m3_gc[i]); }

    inb(0x3DA);                                         /* сброс flip-flop */
    for (int i = 0; i < 21; i++) { outb(0x3C0, i); outb(0x3C0, m3_ac[i]); }
    inb(0x3DA);
    outb(0x3C0, 0x20);                                  /* включить видео */

    /* палитра */
    outb(0x3C6, 0xFF);
    for (int i = 0; i < 16; i++) {
        outb(0x3C8, dac_slot[i]);
        outb(0x3C9, dac_rgb[i][0]);
        outb(0x3C9, dac_rgb[i][1]);
        outb(0x3C9, dac_rgb[i][2]);
    }

    vga_load_font();
}

/* ---------- вывод ---------- */

void vga_text_put(int pos, uint8_t ch, uint8_t attr) {
    ((volatile uint16_t*)0xB8000)[pos] = (uint16_t)(ch | (attr << 8));
}

void vga_text_scroll(void) {
    volatile uint16_t* v = (volatile uint16_t*)0xB8000;
    for (int i = 0; i < CON_COLS * (CON_ROWS - 1); i++)
        v[i] = v[i + CON_COLS];
    for (int i = CON_COLS * (CON_ROWS - 1); i < CON_COLS * CON_ROWS; i++)
        v[i] = 0x0720;
}

void vga_text_cursor(int visible, int pos) {
    if (!visible) {
        outb(0x3D4, 0x0A); outb(0x3D5, 0x20);
        return;
    }
    outb(0x3D4, 0x0A); outb(0x3D5, 0x0E);
    outb(0x3D4, 0x0B); outb(0x3D5, 0x0F);
    outb(0x3D4, 0x0F); outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E); outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}
