#include "main/system/system.h"
#include "os/user/user.h"
#include "os/termenal/commands.h"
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


/**
 * @brief Точка входа ядра.
 *
 * Вызывается из boot.s после настройки стека.
 *
 * @note Не возвращает управление — завершается бесконечным циклом hlt.
 */
void kernel_main(uint32_t muliboot_addr) {
    INT_KERNEL(muliboot_addr);
    // login();          // раскомментируйте, если нужен вход
    INT_TERMINAL();

    while (RUN) {
        __asm__ volatile ("hlt");
    }
}
