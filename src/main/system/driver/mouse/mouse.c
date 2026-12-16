#include <stdint.h>
#include "mouse.h"
#include "private.h"
#include "../ps2/ps2.h"
#include "../ps2/private.h"
#include "../../screen/screen.h"

static int inited = 0;
static int active = 0;          /* 1 только в графическом режиме */
static int mx = VIDEO_GFX_WIDTH / 2;
static int my = VIDEO_GFX_HEIGHT / 2;
static int btn_l = 0, btn_r = 0;
static uint8_t pkt[3];
static int pi = 0;

static int clamp(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void INT_MOUSE(void) {
    ps2_aux_enable(1);
    ps2_aux_write(0xF6);        /* настройки по умолчанию */
    ps2_aux_write(0xF4);        /* включить передачу пакетов */
    inited = 1;
    mouse_set_active(0);        /* стартуем в тексте -> заморожена */
}

void mouse_set_active(int on) {
    if (!inited) return;
    on = on ? 1 : 0;
    if (on == active) return;

    if (on) {
        pi = 0;
        ps2_aux_drain();
        ps2_aux_enable(1);
        active = 1;
    } else {
        active = 0;
        ps2_aux_enable(0);      /* контроллер перестаёт принимать мышь */
        ps2_aux_drain();
        pi = 0;
    }
}

void mouse_feed(uint8_t b) {
    if (!active) return;                    /* заморожена: не читаем */

    if (pi == 0 && !(b & 0x08)) return;     /* ресинхронизация: бит 3 всегда 1 */
    pkt[pi++] = b;
    if (pi < 3) return;
    pi = 0;

    if (pkt[0] & 0xC0) return;              /* переполнение — пакет выбрасываем */

    int dx = pkt[1], dy = pkt[2];
    if (pkt[0] & 0x10) dx -= 256;
    if (pkt[0] & 0x20) dy -= 256;

    mx = clamp(mx + dx, 0, VIDEO_GFX_WIDTH - 1);
    my = clamp(my - dy, 0, VIDEO_GFX_HEIGHT - 1);   /* у PS/2 ось Y вверх */
    btn_l = pkt[0] & 1;
    btn_r = (pkt[0] >> 1) & 1;
}

void GET_CURSOR_POS(int* x, int* y) {
    ps2_poll();
    if (x) *x = mx;
    if (y) *y = my;
}

void SET_CURSOR_POS(int x, int y) {
    mx = clamp(x, 0, VIDEO_GFX_WIDTH - 1);
    my = clamp(y, 0, VIDEO_GFX_HEIGHT - 1);
}

int GET_CURSOR_L(void) { ps2_poll(); return active && btn_l; }
int GET_CURSOR_R(void) { ps2_poll(); return active && btn_r; }
