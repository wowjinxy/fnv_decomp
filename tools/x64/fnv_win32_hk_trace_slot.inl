#include "fnv_win32_hk_symbols.h"
#include <new>

namespace FnvHkTrace {
Tracer* instance; // 01269A84
alignas(Tracer) static unsigned char storage[sizeof(Tracer)]; // 01269A90
static Symbols symbols; // 01269A9C

// @fnv 0x00da2bc0
static Tracer* create() {
    // Size word remains zero in static storage; no process-exit destructor.
    return ::new (storage) Tracer(symbols);
}

Tracer* acquire() {
    if (!instance) {
        auto* current = create();
        if (instance)
            instance->removeReferenceLockUnchecked();
        instance = current;
    }
    return instance;
}

void unpublish(hkReferencedObject*) noexcept {
    if (instance)
        instance->removeReferenceLockUnchecked();
    instance = nullptr;
}

// @fnv 0x00da2b50
int Tree::read(int index, unsigned* trace, int limit) {
    int n = 0;
    while (index > 0 && n < limit) {
        trace[n++] = nodes[index].address;
        index = nodes[index].parent;
    }
    return n;
}
}
