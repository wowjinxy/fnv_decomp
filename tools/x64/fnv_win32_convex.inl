#include "fnv_win32_display_base.h"
#include <cstring>
#include <new>

struct FUN_00de1d20 final : FUN_00da2560 {
    explicit FUN_00de1d20(int geometryAddress);
    void lines(hkArray<hkVector4>& out, hkMemoryAllocator& alloc) override;
    void buildGeometry() override { nullsub_84(); } // DE1D10 is a plain return.
};
static_assert(sizeof(FUN_00de1d20) == 0x60);

// @fnv 0x00de1d20
FUN_00de1d20::FUN_00de1d20(int geometryAddress) {
    type = 6;
    std::memset(transform, 0, sizeof(transform));
    transform[0] = transform[5] = transform[10] = 1.0f;
    geometry = reinterpret_cast<hkGeometry*>(geometryAddress);
}

void* FnvPhysics::createConvex(void* geometry) {
    auto* storage = static_cast<char*>(hkMemoryRouter::getInstance().heap().blockAlloc(0x60));
    const unsigned short bytes = sizeof(FUN_00de1d20);
    std::memcpy(storage + 4, &bytes, sizeof(bytes));
    return ::new (storage) FUN_00de1d20(reinterpret_cast<int>(geometry));
}

// DDFC30 and DE4340 have the same protocol, but cache at +10h and +0Ch.
HkDisplayConvexObj* FnvPhysics::cacheConvex(HkDisplayConvexObj*& slot, HkArrayRaw* out) {
    if (!slot) {
        auto* block = static_cast<HkArrayRaw*>(hkMemoryRouter::getInstance().heap().blockAlloc(24));
        if (block) {
            block[0] = {nullptr, 0, 0x80000000u};
            block[1] = {nullptr, 0, 0x80000000u};
        }
        slot = static_cast<HkDisplayConvexObj*>(createConvex(block));
        auto& heap = hkMemoryRouter::getInstance().heap();
        if (out->m_iArrayLength == int(out->m_uCapFlags & 0x3fffffffu))
            hkArrayUtil::_reserveMore(heap, out, 4);
        static_cast<HkDisplayConvexObj**>(out->m_pData)[out->m_iArrayLength++] = slot;
    }
    return slot;
}
