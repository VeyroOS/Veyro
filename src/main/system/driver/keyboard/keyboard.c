//
// Created by yt6441 on 13.12.2026.
//
#include <stdint.h>
#include "keyboard.h"
#include "private.h"
#include "../ps2/ps2.h"
#include "../thread/thread.h"


/* Normal — без модификаторов (турецкая Q, ASCII) */
static const char keymap[128] = {
    0,  27, '1','2','3','4','5','6','7','8','9','0','*','-','\b',
    '\t','q','w','e','r','t','y','u', 0, 'o','p', 0, 0, '\n',
    0,  'a','s','d','f','g','h','j','k','l', 0, 'i','"',
    0,  '\\','z','x','c','v','b','n','m', 0, 0, '.',
    0,  '*', 0, ' ',
};

/* Shift */
static const char keymap_shift[128] = {
    0,  27, '!','\'','^','+','%','&','/','(',')','=','?','_','\b',
    '\t','Q','W','E','R','T','Y','U', 0, 'O','P', 0, 0, '\n',
    0,  'A','S','D','F','G','H','J','K','L', 0, 'I','"',
    0,  '|','Z','X','C','V','B','N','M', 0, 0, ':',
    0,  '*', 0, ' ',
};

/* AltGr (правый Alt) */
static const char keymap_altgr[128] = {
    0,  27, '>','#','$','-','{','[',']','}','\\','|','\b',
    '\t','@','-','-','-','-','-','-','-','-','-', 0, 0, '\n',
    0,  '-','-','-','-','-','-','-','-','-', 0, '-','-',
    0,  '`','-','-','-','-','-','-','-','-','-','-',
    0,  '*', 0, ' ',
};



static int e0 = 0, shift = 0, caps = 0, altgr = 0;
static int last_key = 0;

void keyboard_feed(uint8_t sc) {
    if (sc == 0xE0) { e0 = 1; return; }
    if (sc == 0xE1) { return; }                 /* Pause — игнорируем */

    int release = sc & 0x80;
    uint8_t code = sc & 0x7F;

    if (e0) {                                   /* расширенные клавиши */
        e0 = 0;
        if (code == 0x38) { altgr = !release; return; }   /* правый Alt */
        if (release) return;
        switch (code) {
            case 0x48: last_key = KEY_UP;    break;
            case 0x50: last_key = KEY_DOWN;  break;
            case 0x4B: last_key = KEY_LEFT;  break;
            case 0x4D: last_key = KEY_RIGHT; break;
            default: break;
        }
        return;
    }

    if (code == 0x2A || code == 0x36) { shift = !release; return; }
    if (release) return;

    /* Горячие клавиши видеорежима: F1 текст, F2 графика, F12 переключить */
    if (code == 0x3B) {system_key(0); return; }
    if (code == 0x3C) {system_key(1); return; }
    if (code == 0x58) {system_key(3); return; }

    if (code == 0x3A) { caps = !caps; return; }

    char c;
    if (altgr)             c = keymap_altgr[code];
    else if (shift ^ caps) c = keymap_shift[code];
    else                   c = keymap[code];
    if (c) last_key = (unsigned char)c;
}

int key_input(void) {
    ps2_poll();
    int k = last_key;
    last_key = 0;
    return k;
}

char getchar(void) {
    for (;;) {
        int k = key_input();
        if (k > 0 && k < 256) return (char)k;
        thread_yield();
        __asm__ volatile ("pause");
    }
}
