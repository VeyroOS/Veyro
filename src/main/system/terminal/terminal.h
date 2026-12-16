#ifndef OS_TERMINAL_H
#define OS_TERMINAL_H
#include <stdint.h>

/**
 * @brief Выводит строку в консоль (80x25).
 *
 * Поддерживает '\n', '\b', '\t' и ANSI SGR-цвета (\x1B[31m, \x1B[0m ...).
 * Пишет в теневой буфер и в активный видеорежим (текст или графика).
 */
void print(const char* str);

/** @brief Очищает консоль и сбрасывает курсор в позицию 0. */
void clear_screen(void);

/* ---- курсор ввода (аппаратный в тексте; в графике консоли нет) ---- */

/** Включает курсор ввода. */
void cursor_enable(void);

/** Выключает курсор ввода. */
void cursor_disable(void);

/** Показывает курсор в позиции pos (0..1999 для 80x25). */
void cursor_move(int pos);

/** Текущая позиция вывода консоли (0..1999). */
int cursor_pos(void);

/* ---- для видеодрайвера ---- */

/** Ячейка теневого буфера: младший байт — символ, старший — атрибут. */
uint16_t console_cell(int pos);

/** Перерисовать весь теневой буфер (в текстовом режиме). */
void console_redraw(void);

/** Заново показать курсор в текущем режиме. */
void console_cursor_sync(void);

#endif // OS_TERMINAL_H
