//
// Created by yt6441 on 20.12.2026.
//
#include "cout.hpp"
extern "C" {
#include "../../system/terminal/terminal.h"
#include "../c/lang.h"
}

namespace {
    // Беззнаковое число -> десятичная строка (в buf минимум 12 байт).
    void utoa10(unsigned int v, char* buf) {
        char tmp[12];
        int i = 0;
        do { tmp[i++] = (char)('0' + v % 10); v /= 10; } while (v);
        int j = 0;
        while (i) buf[j++] = tmp[--i];
        buf[j] = 0;
    }
}

namespace std {

    Endl endl;

    Cout& Cout::operator<<(const char* s) { print(s ? s : "(null)"); return *this; }
    Cout& Cout::operator<<(char c) { char s[2] = {c, 0}; print(s); return *this; }
    Cout& Cout::operator<<(bool v) { print(v ? "true" : "false"); return *this; }
    Cout& Cout::operator<<(int v) { char b[34]; int_to_str(v, b, 10); print(b); return *this; }
    Cout& Cout::operator<<(unsigned int v) { char b[12]; utoa10(v, b); print(b); return *this; }
    // long / unsigned long на x86-32 имеют ту же ширину, что int / unsigned int
    Cout& Cout::operator<<(long v) { return *this << (int)v; }
    Cout& Cout::operator<<(unsigned long v) { return *this << (unsigned int)v; }
    Cout& Cout::operator<<(Endl) { print("\n"); return *this; }

    Cout cout;

} // namespace std
