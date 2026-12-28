#pragma once
#include <cstddef>

struct AudGuid;
struct IAudUnk;

namespace FnvReader {
// Prefix only. The primary reader and its two DirectShow interfaces
// have different tables, but share the controlling unknown at root+4.
struct Filter { const void* table; };
struct Setup { const void* table; };
struct Prefix {
    const void* table;
    IAudUnk* controlling;
    unsigned long refs;
    Filter filter;
    Setup setup;
};
static_assert(offsetof(Prefix, controlling) == 4);
static_assert(offsetof(Prefix, filter) == 0xc);
static_assert(offsetof(Prefix, setup) == 0x10);

inline Filter* filterOf(Setup* setup) {
    auto* base = reinterpret_cast<char*>(setup) - offsetof(Prefix, setup);
    return &reinterpret_cast<Prefix*>(base)->filter;
}

long __stdcall query(Filter*, const AudGuid&, void**);
unsigned long __stdcall addRef(Filter*);
unsigned long __stdcall release(Filter*);
long __stdcall querySetup(Setup*, const AudGuid&, void**);
unsigned long __stdcall addRefSetup(Setup*);
unsigned long __stdcall releaseSetup(Setup*);
}
