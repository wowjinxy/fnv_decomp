#pragma once
#include "fnv_win32_hk_tracer.h"

namespace FnvHkTrace {
// DA2990 asks for a 24-byte IMAGEHLP_SYMBOL header with the name
// starting at +14h, and a 24-byte IMAGEHLP_LINE64 with a 64-bit address.
struct Symbol {
    unsigned size, address, symbolSize, flags, maxNameLength;
    char name[2028];
};
struct Line {
    unsigned size;
    void* key;
    unsigned lineNumber;
    const char* fileName;
    unsigned __int64 address;
};
static_assert(sizeof(Symbol) == 2048 && offsetof(Symbol, name) == 20 && sizeof(Line) == 24);

struct Symbols {
    void* module;
    int state;
    int (__stdcall *initialize)(void*, const char*, int);
    int (__stdcall *refresh)(void*);
    unsigned long (__stdcall *getOptions)();
    unsigned long (__stdcall *setOptions)(unsigned long);
    int (__stdcall *symbol)(void*, unsigned, unsigned*, Symbol*);
    // DA2840 resolves the next three but DA2B20 does not call them.
    void (__stdcall *walk)();
    void (__stdcall *functionTable)();
    void (__stdcall *moduleBase)();
    int (__stdcall *line)(void*, unsigned __int64, unsigned*, Line*);
    int (__stdcall *cleanup)(void*);
    void open();
};
static_assert(sizeof(Symbols) == 0x30 && offsetof(Symbols, refresh) == 0xc);
static_assert(offsetof(Symbols, symbol) == 0x18 && offsetof(Symbols, line) == 0x28);
static_assert(offsetof(Symbols, cleanup) == 0x2c);
}
