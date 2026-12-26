#include "fnv_win32_hk_snapshot.h"
#include "fnv_win32_hk_format.h"
#include "fnv_win32_hk_tracer.h"
#include <cstring>
#include <new>
#ifndef _WINDOWS_
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace FnvHkTrace {
struct Allocation {
    int trace, size;
    unsigned char buffer;
};
struct Pair {
    unsigned key;
    Allocation value;
};
static_assert(sizeof(Pair) == 16 && offsetof(Pair, value) == 4 && offsetof(Allocation, buffer) == 8);

struct AllocationMap {
    Pair* pairs;
    unsigned flags;
    int mask;

    int count() const { return flags & 0x7fffffff; }
    unsigned hash(unsigned key) const { return ((key >> 4) * 0x9e3779b1u) & mask; }
    int insert(hkMemoryAllocator& heap, unsigned key, Allocation value);
    int find(unsigned key) const;
    void remove(unsigned slot);
    void grow(hkMemoryAllocator& heap, int slots);
    void release(hkMemoryAllocator& heap);
};
static_assert(sizeof(AllocationMap) == 12 && offsetof(AllocationMap, mask) == 8);

// @fnv 0x00d5f480
int AllocationMap::insert(hkMemoryAllocator& heap, unsigned key, Allocation value) {
    if (int(flags * 2u) > mask)
        grow(heap, 2 * (mask + 1));
    unsigned i = hash(key);
    while (pairs[i].key != ~0u && pairs[i].key != key)
        i = (i + 1) & mask;
    const int fresh = pairs[i].key == ~0u;
    flags += fresh;
    pairs[i] = {key, value};
    return fresh;
}

// @fnv 0x00d5f520
int AllocationMap::find(unsigned key) const {
    if (mask > 0)
        for (unsigned i = hash(key); pairs[i].key != ~0u; i = (i + 1) & mask)
            if (pairs[i].key == key) return i;
    return mask + 1;
}

// @fnv 0x00d5f570
void AllocationMap::remove(unsigned empty) {
    --flags;
    pairs[empty].key = ~0u;
    unsigned first = (empty - 1) & mask;
    while (pairs[first].key != ~0u)
        first = (first - 1) & mask;
    first = (first + 1) & mask;
    for (unsigned i = (empty + 1) & mask; pairs[i].key != ~0u; i = (i + 1) & mask) {
        const unsigned home = hash(pairs[i].key);
        if ((i >= first && home > empty) || (i < empty && (home > empty || home <= i))
            || (home > empty && home < first))
            continue;
        pairs[empty] = pairs[i];
        pairs[i].key = ~0u;
        empty = i;
    }
}

// D5F640 clears keys via DC3980, retaining only the borrowed-storage bit.
// @fnv 0x00d5f640
void AllocationMap::release(hkMemoryAllocator& heap) {
    for (int i = 0; i <= mask; ++i) pairs[i].key = ~0u;
    flags &= 0x80000000u;
    if (!flags) heap.blockFree(pairs, (mask + 1) * sizeof(Pair));
}

// @fnv 0x00d5f670
void AllocationMap::grow(hkMemoryAllocator& heap, int slots) {
    const auto old = *this;
    if (slots < 8) slots = 8;
    pairs = static_cast<Pair*>(heap.blockAlloc(slots * sizeof(Pair)));
    for (int i = 0; i < slots; ++i) pairs[i].key = ~0u;
    mask = slots - 1;
    flags = 0;
    for (int i = 0; i <= old.mask; ++i)
        if (old.pairs[i].key != ~0u)
            insert(heap, old.pairs[i].key, old.pairs[i].value);
    if (!(old.flags & 0x80000000u))
        heap.blockFree(old.pairs, (old.mask + 1) * sizeof(Pair));
}

class LeakDetector final : public hkMemoryAllocator {
public:
    Tracer* tracer;
    Tree tree;
    CRITICAL_SECTION lock;
    hkMemoryAllocator *child, *debug;
    FnvHavok::ErrorReport output;
    void* context;
    AllocationMap* map;
    int used;

    // Embedded at +AB8h in CD0A60. The owner calls quit separately.
    LeakDetector();
    ~LeakDetector() override;
    void init(hkMemoryAllocator*, hkMemoryAllocator*, FnvHavok::ErrorReport, void*);
    void quit();
    void danger(const char*, unsigned, const Allocation&);
    void* checkedAlloc(int, int);
    void checkedFree(int, void*, int);
    int snapshot(hkDebugMemorySnapshot*);
    void* blockAlloc(int n) override;
    void blockFree(void* p, int n) override;
    void* bufAlloc(int& n) override;
    void bufFree(void* p, int n) override;
    void* bufRealloc(void*, int, int&) override;
    void getMemoryStatistics(MemoryStatistics& s) override;
    int getAllocatedSize(const void* p, int n) override;
};
static_assert(sizeof(LeakDetector) == 0x48 && offsetof(LeakDetector, tracer) == 4 &&
              offsetof(LeakDetector, tree) == 8 && offsetof(LeakDetector, lock) == 0x18 &&
              offsetof(LeakDetector, child) == 0x30 && offsetof(LeakDetector, debug) == 0x34 &&
              offsetof(LeakDetector, output) == 0x38 && offsetof(LeakDetector, map) == 0x40 &&
              offsetof(LeakDetector, used) == 0x44);

LeakDetector::LeakDetector() : tree{nullptr, 0, int(0x80000000u), nullptr} {
    InitializeCriticalSectionAndSpinCount(&lock, 0);
}
LeakDetector::~LeakDetector() { DeleteCriticalSection(&lock); }

// @fnv 0x00d5f260
void* LeakDetector::blockAlloc(int n) { return checkedAlloc(0, n); }
// @fnv 0x00d5f270
void LeakDetector::blockFree(void* p, int n) { checkedFree(0, p, n); }
// @fnv 0x00d5f290
void* LeakDetector::bufAlloc(int& n) { return checkedAlloc(1, n); }
// @fnv 0x00d5f2b0
void LeakDetector::bufFree(void* p, int n) { checkedFree(1, p, n); }
// @fnv 0x00d5ee60
void LeakDetector::getMemoryStatistics(MemoryStatistics& s) { child->getMemoryStatistics(s); }
// @fnv 0x00d5ee70
int LeakDetector::getAllocatedSize(const void* p, int n) { return child->getAllocatedSize(p, n); }

// @fnv 0x00d5ee80
void LeakDetector::init(hkMemoryAllocator* base, hkMemoryAllocator* diagnostic,
                        FnvHavok::ErrorReport report, void* user) {
    child = base;
    debug = diagnostic;
    output = report;
    context = user;
    used = 0;
    tracer = acquire();
    tracer->addReferenceLockUnchecked();
    void* p = debug->blockAlloc(sizeof(AllocationMap));
    tree.allocator = debug;
    map = p ? ::new (p) AllocationMap{nullptr, 0, -1} : nullptr;
}

// @fnv 0x00d5f0a0
void* LeakDetector::checkedAlloc(int isBuffer, int bytes) {
    EnterCriticalSection(&lock);
    void* p = child->blockAlloc(bytes);
    used += child->getAllocatedSize(p, bytes);
    unsigned frames[32];
    int id = tracer ? tree.insert(frames, tracer->capture(frames, 32)) : 0;
    map->insert(*debug, reinterpret_cast<unsigned>(p), {id, bytes, static_cast<unsigned char>(isBuffer != 0)});
    LeaveCriticalSection(&lock);
    return p;
}

// @fnv 0x00d5f150
void LeakDetector::checkedFree(int, void* p, int bytes) {
    EnterCriticalSection(&lock);
    if (!p || !bytes) {
        if (p || bytes) {
            output(p ? "Given zero bytes to free with an nonnull address\n"
                     : "Given nonzero bytes to free with an null address\n", context);
            __debugbreak();
        }
        LeaveCriticalSection(&lock);
        return;
    }
    unsigned key = reinterpret_cast<unsigned>(p);
    int index = map->find(key);
    if (index > map->mask) {
        output("Freeing block not from this allocator", context);
        __debugbreak();
    }
    const auto info = map->pairs[index].value;
    if (info.size != bytes) {
        danger("Freeing block of incorrect size", key, info);
        __debugbreak();
    }
    map->remove(index);
    used -= child->getAllocatedSize(p, bytes);
    child->blockFree(p, bytes);
    LeaveCriticalSection(&lock);
}

// @fnv 0x00d5f2d0
void* LeakDetector::bufRealloc(void* old, int previous, int& requested) {
    void* replacement = checkedAlloc(1, requested);
    std::memmove(replacement, old, requested < previous ? requested : previous);
    checkedFree(1, old, previous);
    return replacement;
}

// @fnv 0x00d5edc0
void LeakDetector::danger(const char* message, unsigned ptr, const Allocation& info) {
    char buf[256];
    hkString_snprintf(buf, 256, "\nAddress=0x%p size=%i\n", reinterpret_cast<void*>(ptr), info.size);
    output(message, context);
    output(buf, context);
    unsigned frames[32];
    int n = tree.read(info.trace, frames, 32);
    tracer->dump(frames, n, output, context);
    output("-------------------------------------------------------------------\n\n", context);
}

// @fnv 0x00d5f320
void LeakDetector::quit() {
    if (map->count()) {
        output("**************************************************************\n"
               "* Begin hkLeakDetectorAllocator                              *\n"
               "**************************************************************\n", context);
        for (int i = 0; i <= map->mask; ++i) {
            auto entry = map->pairs + i;
            if (entry->key == ~0u) continue;
            const auto info = entry->value;
            danger("Memory Leaked:\n", entry->key, info);
        }
        char buf[256];
        hkString_snprintf(buf, 256, "\n%i leaks found\n", map->count());
        output(buf, context);
        output("**************************************************************\n"
               "* End hkLeadDetectorAllocator                                *\n"
               "**************************************************************\n", context);
        __debugbreak();
    }
    tree.count = 0;
    if (tree.capacity >= 0)
        tree.allocator->bufFree(tree.nodes, (tree.capacity & 0x3fffffff) * sizeof(Node));
    tree = {nullptr, 0, int(0x80000000u), nullptr};
    map->release(*debug);
    debug->blockFree(map, sizeof(AllocationMap));
    tracer->removeReference();
}

// @fnv 0x00d5ef20
int LeakDetector::snapshot(hkDebugMemorySnapshot* out) {
    EnterCriticalSection(&lock);
    out->FreeBuffers();
    auto* records = map;
    const int count = records->count();
    if (count) {
        out->m_numPointers = count;
        int bytes = count * sizeof(SnapshotAllocationInfo);
        out->m_info = static_cast<SnapshotAllocationInfo*>(hkMemoryRouter::getInstance().debug().blockAlloc(bytes));
        std::memset(out->m_info, 0, bytes);
        out->m_pointers = static_cast<unsigned*>(hkMemoryRouter::getInstance().debug().blockAlloc(count * sizeof(unsigned)));
        auto& router = hkMemoryRouter::getInstance();
        int n = 0;
        for (int i = 0; i <= records->mask; ++i) {
            const auto& pair = records->pairs[i];
            if (pair.key == ~0u) continue;
            auto& result = out->m_info[n];
            out->m_pointers[n++] = pair.key;
            result.depth = tree.read(pair.value.trace, result.trace, 16);
            result.size = pair.value.size;
            router.heap().getAllocatedSize(reinterpret_cast<void*>(pair.key), result.size);
        }
    }
    LeaveCriticalSection(&lock);
    return 0;
}
}
