/*
 * Диспетчер видеорежимов.
 *  - ТЕКСТ: консоль (теневой буфер из print.c) рисуется в VGA 80x25.
 *  - ГРАФИКА: пустой холст для draw_*(), консоль не показывается
 *    (print() в это время пишет только в теневой буфер).
 * Смена режима = переинициализация железа (+ перерисовка консоли в текст).
 * Мышь работает только в графике: см. mouse_set_active().
 */
#include <stdint.h>
#include "screen.h"
#include "private.h"
#include "../terminal/terminal.h"
#include "../driver/mouse/private.h"
#include "fonts/font.h"

static int cur_mode = VIDEO_MODE_TEXT;

int INT_SCREEN(uint32_t multiboot_addr) {
    (void)multiboot_addr;
    font_init();
    cur_mode = VIDEO_MODE_TEXT;
    vga_text_save_font();   /* шрифт нужен и для draw_print, и для возврата в текст */
    bga_probe();
    return 1;
}

int video_gfx_available(void) { return bga_present(); }
int video_get_mode(void)      { return cur_mode; }

int video_set_mode(int mode) {
    if (mode == cur_mode) return 1;

    if (mode == VIDEO_MODE_GFX) {
        if (!bga_enable()) return 0;
        cur_mode = VIDEO_MODE_GFX;
        mouse_set_active(1);
    } else {
        mouse_set_active(0);
        bga_disable();
        vga_text_restore();
        cur_mode = VIDEO_MODE_TEXT;
        console_redraw();
        console_cursor_sync();
    }
    return 1;
}

int video_toggle(void) {
    return video_set_mode(cur_mode == VIDEO_MODE_TEXT ? VIDEO_MODE_GFX : VIDEO_MODE_TEXT);
}

void video_put_cell(int pos, uint8_t ch, uint8_t attr) {
    if (cur_mode == VIDEO_MODE_TEXT) vga_text_put(pos, ch, attr);
}

void video_scroll(void) {
    if (cur_mode == VIDEO_MODE_TEXT) vga_text_scroll();
}

void video_cursor(int visible, int pos) {
    if (cur_mode == VIDEO_MODE_TEXT) vga_text_cursor(visible, pos);
}
