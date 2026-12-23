#ifndef OS_PRIVATE_THREAD_H
#define OS_PRIVATE_THREAD_H
#include <stdint.h>

#define THREAD_STACK 16384   /* размер стека потока, байт */

/** Переключение контекста (switch.s): сохраняет esp в *old_esp, грузит new_esp. */
void thread_switch(uint32_t* old_esp, uint32_t new_esp);

#endif // OS_PRIVATE_THREAD_H
