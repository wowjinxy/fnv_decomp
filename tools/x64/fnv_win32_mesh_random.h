#pragma once
#include <cstddef>

// PC D5D660 advances only the second word. Keep the provider's existing
// ABI and let each caller use its own aligned vector representation.
struct FUN_00d5d660_cls {
    int m_i00;
    int m_i04;
    void __thiscall NextFloat4(float* pOut);
};
static_assert(sizeof(FUN_00d5d660_cls) == 8 && offsetof(FUN_00d5d660_cls, m_i04) == 4);
