#include <stdint.h>
#include "thread.h"
#include "private.h"

enum { T_FREE = 0, T_READY, T_ZOMBIE };

typedef struct {
    uint32_t  esp;
    int       state;
    thread_fn fn;
    void*     arg;
} thr_t;

static thr_t th[THREAD_MAX];
static uint8_t stacks[THREAD_MAX][THREAD_STACK] __attribute__((aligned(16)));
static int cur = 0;
static int ready = 0;

static void ensure_init(void) {
    if (ready) return;
    ready = 1;
    th[0].state = T_READY;       /* основной поток работает на стеке ядра */
    cur = 0;
}

void INT_THREAD(void) {
    ensure_init();
}

static void reap(void) {
    for (int i = 1; i < THREAD_MAX; i++)
        if (th[i].state == T_ZOMBIE && i != cur) th[i].state = T_FREE;
}

static void thread_entry(void) {
    thr_t* t = &th[cur];
    t->fn(t->arg);
    thread_exit();
}

int thread_create(thread_fn fn, void* arg) {
    ensure_init();
    if (!fn) return -1;

    for (int i = 1; i < THREAD_MAX; i++) {
        if (th[i].state != T_FREE) continue;

        uint32_t* sp = (uint32_t*)(stacks[i] + THREAD_STACK);
        *--sp = 0;                          /* «адрес возврата» для thread_entry */
        *--sp = (uint32_t)thread_entry;     /* куда сделает ret thread_switch */
        *--sp = 0;                          /* ebp */
        *--sp = 0;                          /* ebx */
        *--sp = 0;                          /* esi */
        *--sp = 0;                          /* edi */

        th[i].esp   = (uint32_t)sp;
        th[i].fn    = fn;
        th[i].arg   = arg;
        th[i].state = T_READY;
        return i;
    }
    return -1;
}

void thread_yield(void) {
    ensure_init();

    int next = cur;
    for (int k = 1; k <= THREAD_MAX; k++) {
        int n = (cur + k) % THREAD_MAX;
        if (th[n].state == T_READY) { next = n; break; }
    }
    if (next == cur) return;

    int prev = cur;
    cur = next;
    thread_switch(&th[prev].esp, th[next].esp);
    reap();                                  /* продолжили выполнение после переключения */
}

void thread_exit(void) {
    ensure_init();
    if (cur == 0) return;
    th[cur].state = T_ZOMBIE;
    for (;;) thread_yield();                 /* зомби больше не выбирается */
}

int thread_kill(int id) {
    ensure_init();
    if (id <= 0 || id >= THREAD_MAX || th[id].state != T_READY) return -1;
    if (id == cur) { thread_exit(); return 0; }
    th[id].state = T_FREE;
    return 0;
}

int thread_current(void) { return cur; }

int thread_alive(int id) {
    ensure_init();
    return id >= 0 && id < THREAD_MAX && th[id].state == T_READY;
}
