#include "main/system/system.h"
#include "os/bin/terminal/commands.h"
#include "main/system/INT.h"
#include <stdint.h>

int RUN = 1;
void poweroff(void) {
    RUN = 0;
    __asm__ volatile ("outw %0, %1" : : "a"((unsigned short)0x2000), "Nd"((unsigned short)0x604));
    __asm__ volatile ("outw %0, %1" : : "a"((unsigned short)0x2000), "Nd"((unsigned short)0xB004));
}

int GET_RUN(void) {
    return RUN;
}



extern void (*__init_array_start[])(void);
extern void (*__init_array_end[])(void);

static void call_global_ctors(void) {
    for (void (**f)(void) = __init_array_start; f < __init_array_end; f++)
        (*f)();
}


/**
 * @brief Точка входа ядра.
 *
 * Вызывается из boot.s после настройки стека.
 *
 * @note Не возвращает управление — завершается бесконечным циклом hlt.
 */
void kernel_main(uint32_t multiboot_addr) {
    call_global_ctors();   /* конструкторы глобальных C++-объектов */
    INT_KERNEL(multiboot_addr);
    // login();          // раскомментируйте, если нужен вход
    INT_TERMINAL();

    while (RUN) {
        __asm__ volatile ("hlt");
    }
}
