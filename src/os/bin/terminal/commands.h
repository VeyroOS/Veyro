#ifndef OS_COMMANDS_H
#define OS_COMMANDS_H

#define TERM_OK    0   /* всё загружено */
#define TERM_WARN  1   /* часть строк command.txt пропущена */
#define TERM_ERR (-1)  /* запуск не удался: доступен только poweroff */

typedef int (*terminal_command_handler_t)(int argc, char **argv);

#ifdef __cplusplus
extern "C" {
#endif
/** Загружает команды и проверяет, что терминал может работать. */
int terminal_init(void);
void INT_TERMINAL(void);
int command(const char *text);
terminal_command_handler_t terminal_auto_resolve(const char *name);
#ifdef __cplusplus
}
#endif
#endif
