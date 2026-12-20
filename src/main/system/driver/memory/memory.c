//
// Created by yt6441 on 14.12.2026.
//

#define POOL_SIZE       (4 * 1024 * 1024)   /* 4 МБ */
#define ALIGN           8
#define MIN_SPLIT       16

typedef struct block {
    int size;            /* размер данных (без заголовка) */
    int free;            /* 1 = свободен */
    struct block* next;  /* следующий блок */
    int magic;           /* защита от двойного free / чужого указателя;
                            заодно дополняет заголовок до 16 байт, чтобы
                            данные были выровнены по 8 (иначе 12 байт) */
} block;
#define BLOCK_MAGIC 0xB10C4B10

static char pool[POOL_SIZE] __attribute__((aligned(16)));
static block* head = 0;

/* Выравнивание */
static int align_up(int n) {
    return (n + ALIGN - 1) & ~(ALIGN - 1);
}

/* Инициализация пула при первом вызове */
static void mem_init(void) {
    if (head) return;
    head = (block*) pool;
    head->size = POOL_SIZE - sizeof(block);
    head->free = 1;
    head->next = 0;
    head->magic = BLOCK_MAGIC;
}

/* Слияние свободных блоков */
static void merge_free(void) {
    block* b = head;
    while (b && b->next) {
        if (b->free && b->next->free) {
            b->size += sizeof(block) + b->next->size;
            b->next = b->next->next;
        } else {
            b = b->next;
        }
    }
}

void* mem_alloc(int size) {
    if (size <= 0) return 0;
    mem_init();

    size = align_up(size);

    block* b = head;
    while (b) {
        if (b->free && b->size >= size) {
            /* Разбиение, если остаток достаточно большой */
            if (b->size >= size + (int)sizeof(block) + MIN_SPLIT) {
                block* rest = (block*)((char*)(b + 1) + size);
                rest->size = b->size - size - sizeof(block);
                rest->free = 1;
                rest->next = b->next;
                rest->magic = BLOCK_MAGIC;
                b->next = rest;
                b->size = size;
            }
            b->free = 0;
            return (void*)(b + 1);
        }
        b = b->next;
    }
    return 0;   /* нет места */
}

void mem_free(void* ptr) {
    if (!ptr) return;
    block* b = (block*)ptr - 1;
    if (b->magic != BLOCK_MAGIC || b->free) return;  /* чужой указатель / double free */
    b->free = 1;
    merge_free();
}

void* mem_realloc(void* ptr, int new_size) {
    if (!ptr) return mem_alloc(new_size);
    if (new_size <= 0) { mem_free(ptr); return 0; }

    new_size = align_up(new_size);
    block* b = (block*)ptr - 1;
    if (b->magic != BLOCK_MAGIC) return 0;

    if (b->size >= new_size) return ptr;  /* уже хватает */

    /* Пробуем расширить за счёт следующего свободного */
    if (b->next && b->next->free &&
        b->size + (int)sizeof(block) + b->next->size >= new_size) {
        b->size += sizeof(block) + b->next->size;
        b->next = b->next->next;
        return ptr;
    }

    /* Иначе — новый блок + копирование + free */
    void* new_ptr = mem_alloc(new_size);
    if (!new_ptr) return 0;

    char* src = (char*)ptr;
    char* dst = (char*)new_ptr;
    for (int i = 0; i < b->size; i++) dst[i] = src[i];

    mem_free(ptr);
    return new_ptr;
}

void* mem_calloc(int count, int size) {
    if (count <= 0 || size <= 0) return 0;
    if (count > POOL_SIZE / size) return 0;   /* переполнение count*size */
    int total = count * size;
    void* p = mem_alloc(total);
    if (!p) return 0;
    char* c = (char*)p;
    for (int i = 0; i < total; i++) c[i] = 0;
    return p;
}

char* mem_strdup(const char* s) {
    if (!s) return 0;
    int len = 0;
    while (s[len]) len++;
    char* p = mem_alloc(len + 1);
    if (!p) return 0;
    for (int i = 0; i <= len; i++) p[i] = s[i];
    return p;
}

int mem_used(void) {
    mem_init();
    int total = 0;
    block* b = head;
    while (b) {
        if (!b->free) total += b->size;
        b = b->next;
    }
    return total;
}

int mem_total(void) {
    return POOL_SIZE;
}

void mem_zero(void* buffer, int size) {
    volatile char* p = (volatile char*)buffer;
    for (int i = 0; i < size; i++) p[i] = 0;
}