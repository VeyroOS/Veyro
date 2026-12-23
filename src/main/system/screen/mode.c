/*
 * Диспетчер видеорежимов.
 *  - ТЕКСТ:   консоль (теневой буфер из print.c) рисуется в VGA 80x25.
 *  - ГРАФИКА: холст 1024x768 для draw_*(), консоль не показывается
 *             (print() в это время пишет только в теневой буфер).
 * После входа в графику экран рисует painter (см. video_set_painter).
 * Мышь работает только в графике: см. mouse_set_active().
 */
#include <stdint.h>
#include "screen.h"
#include "private.h"
#include "../terminal/terminal.h"
#include "../driver/mouse/private.h"
#include "fonts/font.h"

static int cur_mode = VIDEO_MODE_TEXT;
static void (*painter)(void) = 0;

int INT_SCREEN(uint32_t multiboot_addr) {
    (void)multiboot_addr;
    font_init();
    cur_mode = VIDEO_MODE_TEXT;
    vga_text_save_font();   /* шрифт нужен для возврата в текст */
    bga_probe();
    return 1;
}

int video_gfx_available(void) { return bga_present(); }
int video_get_mode(void)      { return cur_mode; }

void video_set_painter(void (*p)(void)) { painter = p; }

void video_redraw(void) {
    if (cur_mode == VIDEO_MODE_GFX && painter) painter();
}

static int enter_gfx(void) {
    if (!bga_enable()) {
        /* bga_enable мог успеть изменить регистры: восстанавливаем текст */
        if (bga_present()) {
            vga_text_restore();
            console_redraw();
            console_cursor_sync();
        }
        return 0;
    }
    cur_mode = VIDEO_MODE_GFX;
    mouse_set_active(1);
    video_redraw();
    return 1;
}

static int enter_text(void) {
    mouse_set_active(0);
    bga_disable();
    vga_text_restore();
    cur_mode = VIDEO_MODE_TEXT;
    console_redraw();
    console_cursor_sync();
    return 1;
}

int video_set_mode(int mode) {
    if (mode != VIDEO_MODE_TEXT && mode != VIDEO_MODE_GFX) return 0;
    if (mode == cur_mode) return 1;
    return mode == VIDEO_MODE_GFX ? enter_gfx() : enter_text();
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
