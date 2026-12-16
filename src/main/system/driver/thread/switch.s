/* void thread_switch(uint32_t* old_esp, uint32_t new_esp) */
.section .text
.global thread_switch

thread_switch:
    mov 4(%esp), %eax        /* eax = old_esp */
    mov 8(%esp), %edx        /* edx = new_esp */
    push %ebp
    push %ebx
    push %esi
    push %edi
    mov %esp, (%eax)         /* сохранить стек текущего потока */
    mov %edx, %esp           /* перейти на стек нового */
    pop %edi
    pop %esi
    pop %ebx
    pop %ebp
    ret
