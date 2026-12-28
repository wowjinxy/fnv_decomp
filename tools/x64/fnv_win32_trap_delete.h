#pragma once
#include <stddef.h>
#include "NiRefObject.h"

namespace FnvTrap {
struct Reference {
    NiRefObject* item;
    Reference* next;
    void clear();
};
struct Entity {
    int* table;
    unsigned fields[2];
    Reference refs;
    void cleanup();
};
static_assert(offsetof(Entity, refs) == 0xc && sizeof(Entity) == 0x14);
static_assert(sizeof(Reference) == 8);
}
