#ifndef OS_PRIVATE_SCREEN_H
#define OS_PRIVATE_SCREEN_H
#include <stdint.h>

#define CON_COLS 80
#define CON_ROWS 25

/* vga.c — аппаратный текстовый режим */
void vga_text_save_font(void);
void vga_text_restore(void);
void vga_text_put(int pos, uint8_t ch, uint8_t attr);
void vga_text_scroll(void);
void vga_text_cursor(int visible, int pos);
const uint8_t* font_glyph(uint32_t ch);       /* 16 байт, 8x16 */

/* bga.c — графика через Bochs VBE Extensions */
int  bga_probe(void);
int  bga_present(void);
int  bga_enable(void);
void bga_disable(void);
int  gfx_active(void);                       /* 1, если сейчас графика */
volatile uint32_t* gfx_fb(void);             /* framebuffer 0x00RRGGBB */

#endif // OS_PRIVATE_SCREEN_H
