#pragma once
#include "fnv_win32_hk_ptr_lookup.h"
#include "fnv_win32_hk_sections.h"
#include "hkMemoryRouter.h"

namespace FnvHkStats {
// Stream collector +20: interleaved keys/values. Both object walks mark
// the object before visiting it so recursive references stop at the lookup.
struct Seen : FUN_00cb18f0_t {
    void init() {
        m_uiStandInValue = 0;
        m_iValueAfterStandIn = 0;
        m_iPairCount = -1;
        rehash(hkMemoryRouter::getInstance().heap(), 8);
    }
    bool remember(int object) {
        FUN_00cb1930_t view{reinterpret_cast<int*>(m_uiStandInValue), m_iValueAfterStandIn, m_iPairCount};
        if (view.LookupHashEntry(object, 0))
            return false;
        insert(hkMemoryRouter::getInstance().heap(), object, 1);
        return true;
    }
    void finish() {
        release(hkMemoryRouter::getInstance().heap());
        // PC A29680 after CB1A90 is just a return.
    }
};
static_assert(sizeof(Seen) == 12);
}
