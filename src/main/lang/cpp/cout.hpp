#ifndef OS_COUT_H
#define OS_COUT_H

namespace std {

    struct Endl {};
    extern Endl endl;

    class Cout {
    public:
        Cout& operator<<(const char* s);
        Cout& operator<<(char c);
        Cout& operator<<(int v);
        Cout& operator<<(unsigned int v);
        Cout& operator<<(long v);
        Cout& operator<<(Endl);
    };

    extern Cout cout;

} // namespace std

#endif