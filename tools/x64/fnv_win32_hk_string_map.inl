#include "fnv_win32_hk_string_map.h"
#include "fnv_win32_hk_pack.h"
#include "hkMemoryRouter.h"

int __cdecl hkString_strCmp(const char*, const char*);

namespace {
unsigned hkMapHash(const char* key) {
    unsigned h = 0;
    while (*key)
        h = h * 31u + static_cast<signed char>(*key++);
    return h & 0x7fffffffu;
}

// Each slot is a hash, a borrowed string and a value in separate lanes.
int hkMapProbe(const FnvHkStringMap& table, const char* key, unsigned hash) {
    int i = hash & table.mask;
    while (table.words[i] != ~0u) {
        if (table.words[i] == hash && !hkString_strCmp(key, table.keyAt(i)))
            break;
        i = (i + 1) & table.mask;
    }
    return i;
}
}

// @fnv 0x00d87790
void FnvHkStringMap::init(int) {
    words = static_cast<unsigned*>(hkMemoryRouter::getInstance().heap().blockAlloc(192));
    hkString_memSet(words, 0xff, 64);
    count = 0;
    mask = 15;
}

// @fnv 0x00d877d0
void FnvHkStringMap::release() {
    hkMemoryRouter::getInstance().heap().blockFree(words, 12 * (mask + 1));
}

// @fnv 0x00d87760
void FnvHkStringMap::clear() {
    hkString_memSet(words, 0xff, 4 * (mask + 1));
    count = 0;
}

// @fnv 0x00d87430
const char* FnvHkStringMap::keyAt(int i) const {
    return reinterpret_cast<const char*>(words[mask + 1 + i]);
}

// @fnv 0x00d87440
int FnvHkStringMap::valueAt(int i) const {
    return words[2 * (mask + 1) + i];
}

// @fnv 0x00d87460
void FnvHkStringMap::setValue(int i, int value) {
    words[2 * (mask + 1) + i] = value;
}

// @fnv 0x00d87480
int FnvHkStringMap::next(int i) const {
    do { ++i; } while (i <= mask && words[i] == ~0u);
    return i;
}

// @fnv 0x00d874b0
char* FnvHkStringMap::valid(char* out, int i) const {
    *out = i <= mask;
    return out;
}

// @fnv 0x00d87580
int FnvHkStringMap::find(const char* key) const {
    int i = hkMapProbe(*this, key, hkMapHash(key));
    return words[i] == ~0u ? mask + 1 : i;
}

// @fnv 0x00d87650
int FnvHkStringMap::get(const char* key, int* out) const {
    int i = find(key);
    char found;
    if (!*valid(&found, i))
        return 1;
    *out = valueAt(i);
    return 0;
}

// @fnv 0x00d87800
int FnvHkStringMap::getOrDefault(const char* key, int fallback) const {
    get(key, &fallback);
    return fallback;
}

// @fnv 0x00d87600
int FnvHkStringMap::getOrInsert(const char* key, int fallback) {
    int i = find(key);
    char found;
    if (*valid(&found, i))
        return valueAt(i);
    insert(key, fallback);
    return fallback;
}

// @fnv 0x00d874d0
void FnvHkStringMap::insert(const char* key, int value) {
    unsigned hash = hkMapHash(key);
    // Even replacement of an existing key grows a half-full table.
    if (2 * count > mask)
        resize(2 * (mask + 1));
    int i = hkMapProbe(*this, key, hash);
    if (words[i] == ~0u)
        ++count;
    words[i] = hash;
    words[mask + 1 + i] = reinterpret_cast<unsigned>(key);
    setValue(i, value);
}

// @fnv 0x00d87860
void FnvHkStringMap::resize(int capacity) {
    unsigned* old = words;
    int oldCapacity = mask + 1;
    auto& heap = hkMemoryRouter::getInstance().heap();
    words = static_cast<unsigned*>(heap.blockAlloc(12 * capacity));
    hkString_memSet(words, 0xff, 4 * capacity);
    count = 0;
    mask = capacity - 1;
    for (int i = 0; i < oldCapacity; ++i) {
        if (old[i] != ~0u)
            insert(reinterpret_cast<const char*>(old[oldCapacity + i]), old[2 * oldCapacity + i]);
    }
    heap.blockFree(old, 12 * oldCapacity);
}

// @fnv 0x00d87820
int FnvHkStringMap::remove(const char* key) {
    int i = find(key);
    char found;
    if (!*valid(&found, i))
        return 1;
    removeAt(i);
    return 0;
}

// @fnv 0x00d876a0
void FnvHkStringMap::removeAt(int index) {
    unsigned hole = index;
    --count;
    words[hole] = ~0u;
    unsigned lo = (hole - 1) & mask;
    while (words[lo] != ~0u)
        lo = (lo - 1) & mask;
    lo = (lo + 1) & mask;
    // Compact the probe run, including a run crossing slot zero.
    for (unsigned i = (hole + 1) & mask; words[i] != ~0u; i = (i + 1) & mask) {
        unsigned home = words[i] & mask;
        if (i >= lo && home > hole)
            continue;
        if (i < hole && (home > hole || home <= i))
            continue;
        if (home > hole && home < lo)
            continue;
        for (int lane = 0; lane != 3; ++lane) {
            int offset = lane * (mask + 1);
            words[offset + hole] = words[offset + i];
        }
        words[i] = ~0u;
        hole = i;
    }
}
