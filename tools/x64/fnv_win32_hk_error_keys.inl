#include "fnv_win32_hk_error_keys.h"
#include "fnv_win32_hk_sections.h"
#include "hkMemoryRouter.h"

// @fnv 0x00626450
FnvHkErrorKeys::FnvHkErrorKeys() : FnvHkKeyMap(0) {}

// @fnv 0x00626470
void FnvHkErrorKeys::disable(int key, int value) { put(key, value); }

// @fnv 0x00626490
int FnvHkErrorKeys::get(int key, int fallback) {
    FUN_00cb1930_t view{reinterpret_cast<int*>(m_uiStandInValue), m_iValueAfterStandIn, m_iPairCount};
    return view.LookupHashEntry(key, fallback);
}

// @fnv 0x006264b0
void FnvHkErrorKeys::enable(int key) {
    hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(key);
}

// @fnv 0x006264d0
void FnvHkErrorKeys::reset() { clear(); }

// @fnv 0x006264f0
FnvHkKeyMap::~FnvHkKeyMap() { release(hkMemoryRouter::getInstance().heap()); }

// @fnv 0x00626560
FnvHkKeyMap::FnvHkKeyMap(int count) : FUN_00cb18f0_t{0, 0, -1} { reserve(count); }

// 4A4840 selects the heap at router +10. The key and value remain
// on the stack for CB1870; they are not arguments to the heap getter.
// @fnv 0x006265c0
void FnvHkKeyMap::put(int key, int value) {
    insert(hkMemoryRouter::getInstance().heap(), key, value);
}

// @fnv 0x00626600
void FnvHkKeyMap::reserve(int count) { reservePairs(hkMemoryRouter::getInstance().heap(), count); }
