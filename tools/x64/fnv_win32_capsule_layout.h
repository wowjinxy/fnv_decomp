#pragma once
#include "fnv_win32_display_base.h"
#include "fnv_win32_display_capsule.h"

// The 010CE2CC table has D22DB0 (ret 8) and D22D70, not the cylinder methods.
void __stdcall nullsub_74(int, int);
class hkDisplayCapsule : public FUN_00da2560 {
public:
    void lines(hkArray<hkVector4>& out, hkMemoryAllocator& alloc) override {
        nullsub_74(reinterpret_cast<int>(&out), reinterpret_cast<int>(&alloc));
    }
    void buildGeometry() override;
    hkVector4 m_kA, m_kB;
    float m_fBoundRadius;
    int m_iA, m_iB;
};
struct FUN_00d22dc0 final : hkDisplayCapsule {
    FUN_00d22dc0(const hkVector4&, const hkVector4&, float, int, int) throw();
    static void* operator new(size_t);
    static void operator delete(void* p) noexcept { FnvPhysics::freeDisplay(p); }
};
static_assert(sizeof(FUN_00d22dc0) == 0x90 && alignof(FUN_00d22dc0) == 16);
static_assert(offsetof(hkDisplayCapsule, m_kA) == 0x60 && offsetof(hkDisplayCapsule, m_kB) == 0x70);
static_assert(offsetof(hkDisplayCapsule, m_fBoundRadius) == 0x80);
static_assert(offsetof(hkDisplayCapsule, m_iA) == 0x84 && offsetof(hkDisplayCapsule, m_iB) == 0x88);
