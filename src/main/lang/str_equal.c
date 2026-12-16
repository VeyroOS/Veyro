//
// Created by yt6441 on 14.12.2026.
//
// Сравнение двух C-строк (возвращает 1/true, если равны)
int str_equal(const char* a, const char* b) {
    while (*a && (*a == *b)) {
        a++;
        b++;
    }
    return *a == *b;
}
