#pragma once

// Keep the original constructor symbol until its shader setup is recovered.
struct FUN_006a2a20;
extern FUN_006a2a20* DAT_011d6e2c;
FUN_006a2a20* __cdecl NavMeshRender_GetSingleton(); // 00552BA0

#include "NiPointer.h"
#include "NiTMap.h"
#include <cstddef>

class NavMesh;
class TESObjectCELL;
class NiAVObject;
class NiNode;
class NiRefObject;

struct FUN_006a2a20 {
    NiPointer<NiNode> root;
    NiPointer<NiAVObject> lines, points;
    NiPointer<NiAVObject> shapes[17];
    NiPointer<NiRefObject> lineMaterials[17], pointMaterials[17];
    float colors[17][4];
    NiPointer<NiRefObject> state, alpha;
    NiTMap<NavMesh*, NiPointer<NiNode>> meshes;
    NiTMap<TESObjectCELL*, NiPointer<NiNode>> cells;
    bool enabled;

    FUN_006a2a20();
    ~FUN_006a2a20();
    static void* operator new(size_t bytes) noexcept;
    static void operator delete(void* p) noexcept;
    void NavMeshRender_Update();
};
static_assert(sizeof(FUN_006a2a20) == 0x214);
static_assert(offsetof(FUN_006a2a20, lines) == 4 && offsetof(FUN_006a2a20, points) == 8);
static_assert(offsetof(FUN_006a2a20, shapes) == 0xc);
static_assert(offsetof(FUN_006a2a20, lineMaterials) == 0x50);
static_assert(offsetof(FUN_006a2a20, pointMaterials) == 0x94);
static_assert(offsetof(FUN_006a2a20, colors) == 0xd8);
static_assert(offsetof(FUN_006a2a20, state) == 0x1e8 && offsetof(FUN_006a2a20, alpha) == 0x1ec);
static_assert(offsetof(FUN_006a2a20, meshes) == 0x1f0 && offsetof(FUN_006a2a20, cells) == 0x200);
static_assert(offsetof(FUN_006a2a20, enabled) == 0x210);
