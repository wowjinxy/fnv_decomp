#include "fnv_win32_hk_stats.h"
#include "fnv_win32_hk_pack.h"
#include "fnv_win32_hk_classes.h"
void __cdecl hkStatisticsCollectorUtil_addClassContentsAll(void*, const hkClass*, void*);

namespace FnvHkStats {
// @fnv 0x00ddf170
Collector::Collector(const hkVtableClassRegistry* registry, int capacity)
    : hkStatisticsCollector(registry) {
    auto& heap = hkMemoryRouter::getInstance().heap();
    m14 = {nullptr, 0, int(0x80000000)};
    if (capacity) {
        m14.m_data = static_cast<char*>(heap.bufAlloc(capacity));
        m14.m_iElementCount = capacity;
        if (capacity)
            m14.m_iCapacityState = capacity;
    }
    seen.init();
    m14.setData(nullptr, 0);
}

// @fnv 0x00ddf240
Collector::~Collector() {
    seen.finish();
    auto& heap = hkMemoryRouter::getInstance().heap();
    m14.m_iElementCount = 0;
    if (!(m14.m_iCapacityState & 0x80000000u))
        heap.bufFree(m14.m_data, m14.getCapacity());
    m14 = {nullptr, 0, int(0x80000000)};
}

// @fnv 0x00ddf020
void Collector::finishObject() {
    endObject(); // +1c, not a direct pop
}

// DDF420, DDF4D0 and DDF5A0 use the same padded name format. The
// allocator query follows the used-size write and precedes name copying.
static void record(Commands& stream, char op, const char* name, const void* object,
                   int used, int allocated) {
    const int length = name ? hkString_strLen(name) + 1 : 0;
    const int padded = length + (length & 1);
    auto* out = reinterpret_cast<Command*>(_newCommand(&stream, padded));
    out->type = op;
    out->len = static_cast<unsigned char>(padded);
    out->a = static_cast<unsigned short>(used);
    out->b = allocated ? static_cast<unsigned short>(
        hkMemoryRouter::getInstance().heap().getAllocatedSize(object, allocated)) : 0;
    if (length) {
        auto* text = reinterpret_cast<char*>(out + 1);
        hkString_memCpy(text, name, length);
        if (length & 1)
            text[length] = 0;
    }
}

// @fnv 0x00ddf420
void Collector::startObject(const char* name, const void* object, int size) {
    record(m14, 'P', name, object, size, size);
}

// @fnv 0x00ddf4d0
void Collector::AddMemoryChunk(int, const char* name, const void* object, int used, int allocated) {
    if (room() && (used || allocated))
        record(m14, 'C', name, object, used, allocated);
}

// @fnv 0x00ddf5a0
void Collector::beginObject(const char* name) {
    if (room())
        record(m14, 'P', name, nullptr, 0, 0);
}

// @fnv 0x00ddf640
void Collector::endObject() {
    if (room())
        record(m14, 'p', nullptr, nullptr, 0, 0);
}

// @fnv 0x00ddfa10
void Collector::addReferencedObject(const char* name, const void* p, int flags) {
    if (!room() || !p || !seen.remember(reinterpret_cast<int>(p)))
        return;
    auto* obj = static_cast<const hkReferencedObject*>(p);
    if (!(flags & 1))
        startObject(name, obj, referencedSize(obj));
    obj->calcContentStatistics(this, findClass(obj));
    if (!(flags & 1))
        finishObject();
}

// @fnv 0x00ddfab0
void Collector::addObject(const hkClass* type, const char* name, const void* p, int flags) {
    if (!room() || !p || !seen.remember(reinterpret_cast<int>(p)))
        return;
    if (!(flags & 1))
        startObject(name, p, GetObjectSize(type));
    hkStatisticsCollectorUtil_addClassContentsAll(const_cast<void*>(p), type, this);
    if (!(flags & 1))
        finishObject();
}
}
