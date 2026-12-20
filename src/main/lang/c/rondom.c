//
// Created by yt6441 on 13.12.2026.
//

/**
 * @brief Возвращает псевдослучайное число в диапазоне [min, max].
 *
 * Источник энтропии — TSC (rdtsc) + содержимое видеобуфера.
 * Используется LCG (Linear Congruential Generator) — предсказуемый,
 * но для игр достаточный.
 *
 * @param min Нижняя граница (включительно).
 * @param max Верхняя граница (включительно).
 * @return Число в [min, max]. Если min > max — возвращает min.
 */
int random_range(int min, int max) {
    if (min >= max) return min;

    /* TSC — 64-битный счётчик процессора */
    unsigned int lo, hi;
    __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi));
    unsigned int tsc = lo ^ hi;

    /* Видеобуфер — сколько символов не пробелов */
    volatile char* video = (volatile char*) 0xB8000;
    unsigned int video_hash = 0;
    for (int i = 0; i < 80 * 25; i++) {
        if (video[i * 2] != ' ') {
            video_hash = video_hash * 31 + video[i * 2];
        }
    }

    /* LCG: seed = (seed * a + c) mod m */
    static unsigned int seed = 0;
    seed ^= tsc ^ video_hash;
    seed = seed * 1103515245 + 12345;

    /* Приводим к диапазону [min, max] */
    unsigned int range = (unsigned int)(max - min + 1);
    return min + (int)(seed % range);
}