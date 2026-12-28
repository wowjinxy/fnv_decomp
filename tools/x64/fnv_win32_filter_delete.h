#pragma once
#include <stddef.h>

// Prefix shared by E48A80 and CFA860. Other fields of the live filters
// are outside this destruction view; in particular this is NOT the size
// to pass to the heap.
class hkReferencedObject;
namespace FnvFilter {
struct Prefix {
    int* primary;
    unsigned short size;
    short references;
    int* collidable;
    int* collection;
    int* rayCollection;
    int* ray;
};
static_assert(sizeof(Prefix) == 0x18 && offsetof(Prefix, size) == 4);
static_assert(offsetof(Prefix, collidable) == 8 && offsetof(Prefix, collection) == 12);
static_assert(offsetof(Prefix, rayCollection) == 16 && offsetof(Prefix, ray) == 20);

struct Group : Prefix {
    void InitGroupFilterPointers();
    Group* destroy(unsigned flags);
};
struct Null : Prefix {
    void destruct();
    Null* destroy(unsigned flags);
};

struct ListenerPrefix : Prefix {
    unsigned int padding[6];
    int* listener;
};
static_assert(offsetof(ListenerPrefix, listener) == 0x30);
struct Constrained : ListenerPrefix {
    hkReferencedObject* reference;
    void destruct();
    Constrained* destroy(unsigned flags);
};
static_assert(offsetof(Constrained, reference) == 0x34);
struct Disabled : ListenerPrefix {
    void destruct();
    Disabled* destroy(unsigned flags);
};

// Each secondary entry is called with the corresponding interior address.
// Keep distinct entries per owner even when the adjustment is the same.
template<class Owner, size_t Offset> struct Entry {
    Owner* destroy(unsigned flags) {
        auto* base = reinterpret_cast<unsigned char*>(this) - Offset;
        return reinterpret_cast<Owner*>(base)->destroy(flags);
    }
};
}
