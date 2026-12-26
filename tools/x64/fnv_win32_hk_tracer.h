#pragma once
#include "hkReferencedObject.h"
#include "fnv_native_havok_base.h"

namespace FnvHkTrace {
struct Symbols;
struct Tracer : hkReferencedObject {
    Symbols* functions;
    explicit Tracer(Symbols&);
    ~Tracer() override;
    static void operator delete(void*) noexcept;
    void refresh();
    int capture(unsigned* trace, int maximum);
    void dump(const unsigned* trace, int count, FnvHavok::ErrorReport callback, void* user);
};
static_assert(sizeof(Tracer) == 12 && offsetof(Tracer, functions) == 8);
extern Tracer* instance;
Tracer* acquire();
void unpublish(hkReferencedObject*) noexcept;

struct Node {
    unsigned address;
    int parent, child, sibling;
};
static_assert(sizeof(Node) == 16);
}

class hkMemoryAllocator;
namespace FnvHkTrace {
struct Tree {
    Node* nodes;
    int count, capacity;
    hkMemoryAllocator* allocator;
    int insert(const unsigned* trace, int depth);
    int read(int index, unsigned* trace, int limit);
    int capture(Tracer*);
};
static_assert(sizeof(Tree) == 16 && offsetof(Tree, allocator) == 12);
}
