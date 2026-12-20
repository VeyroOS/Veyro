//
// Created by yt6441 on 20.12.2026.
//
#include "cout.hpp"
extern "C" {
#include "../../system/terminal/terminal.h"
#include "../c/lang.h"
}

namespace std {

    Endl endl;

    Cout& Cout::operator<<(const char* s) { print(s); return *this; }
    Cout& Cout::operator<<(char c) { char s[2] = {c, 0}; print(s); return *this; }
    Cout& Cout::operator<<(int v) { char b[32]; int_to_str(v, b, 10); print(b); return *this; }
    Cout& Cout::operator<<(unsigned int v) { char b[32]; int_to_str((int)v, b, 10); print(b); return *this; }
    Cout& Cout::operator<<(long v) { char b[32]; int_to_str((int)v, b, 10); print(b); return *this; }
    Cout& Cout::operator<<(Endl) { print("\n"); return *this; }

    Cout cout;

} // namespace std// namespace std