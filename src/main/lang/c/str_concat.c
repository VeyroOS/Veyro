#include <stdarg.h>

/* Коды ошибок */
#define STR_OK          0
#define STR_ERR_OVERFLOW -1
#define STR_ERR_NULL    -2

/**
 * @brief Объединяет несколько строк в dest с защитой от переполнения.
 *
 * @param dest     Буфер для результата. Должен быть не NULL.
 * @param max_size Размер dest в байтах (включая '\0').
 * @param ...      Строки для объединения, завершающиеся NULL (0).
 * @return STR_OK (0) при успехе, отрицательный код при ошибке.
 *         При переполнении dest обрезается, но остаётся '\0'-terminated.
 */
int str_concat(char* dest, int max_size, ...) {
    if (dest == 0 || max_size <= 0) return STR_ERR_NULL;

    int pos = 0;
    while (pos < max_size - 1 && dest[pos] != '\0') pos++;

    va_list args;
    va_start(args, max_size);

    const char* s;
    int overflow = 0;

    while ((s = va_arg(args, const char*)) != 0) {
        if (s == 0) break;
        while (*s) {
            if (pos >= max_size - 1) {
                overflow = 1;
                break;
            }
            dest[pos++] = *s++;
        }
        if (overflow) break;
    }

    va_end(args);
    dest[pos] = '\0';

    return overflow ? STR_ERR_OVERFLOW : STR_OK;
}