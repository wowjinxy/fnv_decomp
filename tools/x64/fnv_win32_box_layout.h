#pragma once
#include "fnv_win32_display_base.h"
#include "fnv_win32_display_box.h"

// PC table 010D8100: common release, two reference slots, DE2050, DE2190.
struct alignas(16) DE1F50Vector4 { __m128 m_vComponents; };
class FUN_00de1f50 final : public FUN_00da2560 {
public:
    DE1F50Vector4 m_vector;

    explicit FUN_00de1f50(const DE1F50Vector4&);
    void lines(hkArray<hkVector4>& out, hkMemoryAllocator& alloc) override;
    void buildGeometry() override;
};
static_assert(offsetof(FUN_00de1f50, m_vector) == 0x60);
static_assert(sizeof(FUN_00de1f50) == 0x70);
