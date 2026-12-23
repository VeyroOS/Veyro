//
// Created by yt6441 on 13.12.2026.
//

/* int -> строка. Пишет в buffer, возвращает buffer. */
char* int_to_str(int value, char* buffer, int base) {
    if (base < 2 || base > 36) {
        buffer[0] = '\0';
        return buffer;
    }

    char* p = buffer;
    int negative = 0;
    unsigned int uvalue = (unsigned int)value;

    if (value < 0 && base == 10) {
        negative = 1;
        uvalue = 0u - uvalue;   /* без UB для INT_MIN */
    }

    char tmp[34];
    int i = 0;

    if (uvalue == 0) {
        tmp[i++] = '0';
    } else {
        while (uvalue > 0) {
            int digit = uvalue % base;
            tmp[i++] = (digit < 10) ? ('0' + digit) : ('a' + digit - 10);
            uvalue /= base;
        }
    }

    if (negative) {
        *p++ = '-';
    }

    while (i > 0) {
        *p++ = tmp[--i];
    }
    *p = '\0';

    return buffer;
}

/* строка -> int. Если в строке есть не-цифры — возвращает 0. */
int str_to_int(const char* str) {
    if (str == 0) return 0;

    int i = 0;
    int negative = 0;

    while (str[i] == ' ' || str[i] == '\t') i++;

    if (str[i] == '-') {
        negative = 1;
        i++;
    } else if (str[i] == '+') {
        i++;
    }

    if (str[i] < '0' || str[i] > '9') {
        return 0;
    }

    int result = 0;
    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }

    while (str[i] == ' ' || str[i] == '\t') i++;
    if (str[i] != '\0') {
        return 0;
    }

    return negative ? -result : result;
}