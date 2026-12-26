#include "fnv_win32_hk_relocation.h"
#include "fnv_win32_hk_dup.h"
#include <cstring>

// @fnv 0x00e029d0
// hkStorageStringMap owns the keys copied by E02800. Ordinary string maps
// (in particular the packfile section index) must never take this path.
void fnvHkClearPooledStrings(FnvHkStringMap& map) {
    char valid;
    for (int i = map.first(); *map.valid(&valid, i); i = map.next(i)) {
        char* name = const_cast<char*>(map.keyAt(i));
        hkString_strFree(name, hkMemoryRouter::getInstance().heap());
    }
    map.clear();
}

// @fnv 0x00e028e0
void fnvHkReleaseRelocations(void* frame) {
    auto* bytes = static_cast<unsigned char*>(frame);
    FnvHkStringMap* pool;
    std::memcpy(&pool, bytes + offsetof(FnvHkRelocationFrame, pool), sizeof(pool));
    if (pool) {
        fnvHkClearPooledStrings(*pool);
        pool->release();
        hkMemoryRouter::getInstance().heap().blockFree(pool, sizeof(*pool));
    }
    // This is destruction, not a reusable reset. The PC leaves +30 alone.
    // Write through the original frame before callbacks, not a local copy.
    const unsigned strides[] = {8, 16, 8, 8};
    using Lane = FnvHkRelocationFrame::Lane;
    for (int i = 3; i >= 0; --i) {
        auto& heap = hkMemoryRouter::getInstance().heap();
        auto* slot = bytes + i * sizeof(Lane);
        Lane lane;
        std::memcpy(&lane, slot, sizeof(lane));
        lane.count = 0;
        std::memcpy(slot + offsetof(Lane, count), &lane.count, sizeof(lane.count));
        if (!(lane.capacity & 0x80000000u))
            heap.bufFree(lane.data, (lane.capacity & 0x3fffffffu) * strides[i]);
        lane.data = nullptr;
        lane.capacity = 0x80000000u;
        std::memcpy(slot, &lane, sizeof(lane));
    }
}
