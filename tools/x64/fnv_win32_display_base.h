#pragma once
#include "fnv_win32_display_convex.h"
#include "hkReferencedObject.h"
#include "hkGeometry.h"
#include "hkMemoryRouter.h"
#include "hkMemoryAllocator.h"

// 010CE2B4: the two display-specific methods are pure in the base.
// hkDisplayGeometry.h in the matching tree is missing +08 and +50.
struct FUN_00da2560 : hkReferencedObject {
    ~FUN_00da2560() throw() override;
    static void operator delete(void* p) noexcept { FnvPhysics::freeDisplay(p); }
    virtual void lines(hkArray<hkVector4>& out, hkMemoryAllocator& alloc) = 0;
    virtual void buildGeometry() = 0;

    hkGeometry* geometry;
    alignas(16) float transform[16];
    int type;
};
static_assert(sizeof(FUN_00da2560) == 0x60 && alignof(FUN_00da2560) == 16);
static_assert(offsetof(FUN_00da2560, geometry) == 8);
static_assert(offsetof(FUN_00da2560, transform) == 0x10);
static_assert(offsetof(FUN_00da2560, type) == 0x50);
static_assert(sizeof(hkGeometry) == 24 && offsetof(hkGeometry, m_triangles) == 12);
static_assert(sizeof(hkVector4) == 16 && sizeof(hkGeometry::Triangle) == 16);
