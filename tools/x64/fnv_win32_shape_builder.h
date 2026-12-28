#pragma once
#include "hkReferencedObject.h"

struct FUN_00ddfb70_cls {
    int m_00, m_04;
    FUN_00ddfb70_cls* hkpShapeDisplayBuilder_hkpShapeDisplayBuilderEnvironment_hkpShapeDisplayBuilderEnvironment();
};

// DDFB80: the table at 010D8094 contains DE10B0 and the two
// hkReferencedObject virtuals. +10h caches the current raw geometry.
struct FUN_00de10b0_cls final : hkReferencedObject {
public:
    explicit FUN_00de10b0_cls(const FUN_00ddfb70_cls& environment);
    ~FUN_00de10b0_cls() override;
    static void operator delete(void*) noexcept;

    FUN_00ddfb70_cls environment;
    void* current;
};
namespace FnvPhysics {
using ShapeBuilder = FUN_00de10b0_cls;
static_assert(sizeof(FUN_00ddfb70_cls) == 8);
static_assert(sizeof(ShapeBuilder) == 0x14);
static_assert(offsetof(ShapeBuilder, environment) == 8 && offsetof(ShapeBuilder, current) == 0x10);
void buildGeometry(const void* shape, void* displayGeometries);
}

struct FUN_00ddfb80_s {
    union { FnvPhysics::ShapeBuilder builder; };
    FUN_00ddfb80_s() noexcept {}
    ~FUN_00ddfb80_s() noexcept {}
};
static_assert(sizeof(FUN_00ddfb80_s) == 0x14);
FUN_00ddfb80_s* __fastcall hkpShapeDisplayBuilder_hkpShapeDisplayBuilder(
    FUN_00ddfb80_s*, int, const void*);

struct FUN_00ddfbb0_cls {
    int unk00, unk04, unk08, unk0C;
    void* m_10;
    void ClearField10();
};
static_assert(offsetof(FUN_00ddfbb0_cls, m_10) == offsetof(FnvPhysics::ShapeBuilder, current));
