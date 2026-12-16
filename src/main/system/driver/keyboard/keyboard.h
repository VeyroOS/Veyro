#ifndef OS_KEYBOARD_H
#define OS_KEYBOARD_H

/* Коды специальных клавиш, которые возвращает key_input() */
#define KEY_NONE   0
#define KEY_UP     0x101
#define KEY_DOWN   0x102
#define KEY_LEFT   0x103
#define KEY_RIGHT  0x104

/**
 * @brief Последняя нажатая клавиша (НЕ блокирует, работает в любом режиме).
 *
 * Возвращает клавишу, нажатую с момента предыдущего вызова (если нажато
 * несколько — последнюю), и забывает её. Обычные клавиши — ASCII-код
 * ('a', '\n', '\b', 27 для Esc ...), стрелки — KEY_UP/DOWN/LEFT/RIGHT.
 *
 * @return код клавиши или KEY_NONE (0), если ничего не нажимали.
 *
 * @note F1/F2/F12 обрабатываются драйвером (смена видеорежима) и сюда
 *       не попадают.
 */
int key_input(void);

/**
 * @brief Блокирующе ждёт символ (ASCII) с клавиатуры.
 *
 * Пока ждёт, отдаёт процессор другим потокам (thread_yield).
 * Стрелки и прочие не-ASCII клавиши игнорирует.
 */
char getchar(void);

#endif // OS_KEYBOARD_H
