#ifndef OS_LANG_H
#define OS_LANG_H
#include "bool.h"
#include "timer.h"


/**
 * @brief Преобразует целое число в строку в заданной системе счисления.
 *
 * Поддерживает отрицательные числа (только для base 10) и bases 2..36.
 * Для base > 10 цифры 10..35 записываются как 'a'..'z'.
 *
 * @param value  Число для преобразования.
 * @param buffer Буфер для результата. Минимум 32 байта для base 2
 *               и 32-битного int (включая '\0' и знак '-').
 * @param base   Основание системы счисления (2..36).
 *               При недопустимом base в buffer пишется пустая строка.
 * @return Указатель на buffer (для цепочки вызовов).
 *
 * @note Буфер должен быть достаточно большим. Функция не проверяет
 *       его размер — ответственность на вызывающем.
 */
char* int_to_str(int value, char* buffer, int base);

/**
 * @brief Преобразует строку в целое число с защитой от мусора.
 *
 * Допускает ведущие и замыкающие пробелы, знак '+'/'-'.
 * Если после цифр (и пробелов) встречается любой другой символ,
 * возвращается 0 — это защита от "hi", "12abc", "1.5" и т.п.
 *
 * @param str Строка для преобразования. Может быть NULL.
 * @return Число или 0, если строка не является корректным целым.
 *
 * @warning Не различает "0" и "некорректная строка" — оба дают 0.
 *          Если нужно различать, используйте отдельный флаг.
 */
int str_to_int(const char* str);

/**
 * @brief Объединяет несколько строк в dest с защитой от переполнения.
 *
 * Склеивает строки, переданные после max_size, в буфер dest.
 * Список строк должен завершаться NULL (0). Если строки не помещаются
 * в max_size, буфер обрезается, но всегда остаётся '\0'-terminated.
 *
 * @param dest     Буфер для результата. Не должен быть NULL.
 * @param max_size Размер dest в байтах (включая '\0').
 * @param ...      Строки для объединения, завершающиеся NULL (0).
 * @return 0 (STR_OK) при успехе, отрицательный код при ошибке:
 *         -1 (STR_ERR_OVERFLOW) — буфер обрезан,
 *         -2 (STR_ERR_NULL) — dest == NULL или max_size <= 0.
 *
 * @warning Если забыть завершающий 0, функция продолжит читать стек
 *          и может упасть. Всегда ставьте 0 в конце.
 *
 * @code
 * char buf[64] = "";
 * int rc = str_concat(buf, sizeof(buf), "Hello, ", name, "!", 0);
 * if (rc == 0) print(buf);
 * @endcode
 */
#define STR_OK           0
#define STR_ERR_OVERFLOW -1
#define STR_ERR_NULL    -2
int str_concat(char* dest, int max_size, ...);

/**
 * @brief Сравнивает две строки на равенство.
 *
 * Возвращает 1, если строки идентичны (посимвольно до '\0'),
 * и 0 в противном случае. NULL считается не равным ничему,
 * кроме NULL.
 *
 * @param a Первая строка. Может быть NULL.
 * @param b Вторая строка. Может быть NULL.
 * @return 1 если равны, 0 если нет.
 *
 * @code
 * if (str_equal(user, "admin")) { ... }
 * @endcode
 */
int str_equal(const char* a, const char* b);

/**
 * @brief Возвращает псевдослучайное число в диапазоне [min, max].
 *
 * Источник энтропии — TSC (rdtsc) и хеш содержимого видеобуфера.
 * Используется LCG (Linear Congruential Generator) — предсказуемый,
 * но для игр достаточный.
 *
 * @param min Нижняя граница (включительно).
 * @param max Верхняя граница (включительно).
 * @return Число в [min, max]. Если min >= max — возвращает min.
 *
 * @note Для криптографии не годится: LCG предсказуем.
 * @note Два вызова подряд могут вернуть одно и то же, если TSC
 *       и видеобуфер не изменились (особенно в QEMU).
 *
 * @code
 * int secret = random_range(1, 100);
 * int dice   = random_range(1, 6);
 * @endcode
 */
int random_range(int min, int max);


/* ========================= Время ========================= */

/** Время суток. */
typedef struct {
    int hour;     /* 0..23 */
    int minute;   /* 0..59 */
    int second;   /* 0..59 */
} time_info_t;

/** Форматы для time_now(). */
#define TIME_HH_MM      0   /* "14:05"      (24 часа)         */
#define TIME_HH_MM_SS   1   /* "14:05:09"   (24 часа)         */
#define TIME_HH_MM_12   2   /* "02:05 PM"   (12 часов, AM/PM) */

/**
 * @brief Записывает текущее время в виде строки в заданном формате.
 *
 * @param buf  Буфер, минимум 12 байт.
 * @param mode TIME_HH_MM, TIME_HH_MM_SS или TIME_HH_MM_12.
 * @return buf.
 *
 * @note Время берётся из часов CMOS: в QEMU это UTC (для местного
 *       запускайте с -rtc base=localtime).
 *
 * @code
 * char t[12];
 * print(time_now(t, TIME_HH_MM));
 * @endcode
 */
char* time_now(char* buf, int mode);

/** Время суток числами. */
void time_get(time_info_t* t);

/**
 * @brief Останавливает текущий поток на ms миллисекунд.
 *
 * Пока поток «спит», другие потоки продолжают работать
 * (см. driver/thread). Если поток один — просто ждёт.
 */
void time_sleep(unsigned int ms);

#include "../../system/driver/memory/memory.h"
#endif // OS_LANG_H