#pragma once

#include "fnv_sequence_array.h"
#include <cstddef>

class NiPoint2;
class NiColorA;

// A8FF50 / A902E0. The only slot at 0109F814 is the deleting destructor.
struct Element91950 {
    Element91950() noexcept;
    virtual ~Element91950();
    static void* operator new[](size_t) noexcept;
    static void operator delete[](void*) noexcept;
    static void operator delete(void*) noexcept;

    unsigned short vertices, sets;
    NiPoint2* points;
    NiColorA* colors;
    NiPoint2* textures;
};
static_assert(sizeof(Element91950) == 0x14 && offsetof(Element91950, vertices) == 4);
static_assert(offsetof(Element91950, points) == 8 && offsetof(Element91950, textures) == 0x10);

struct ScreenElementBlock {
    Element91950* elements;
    unsigned count;
    ScreenElementBlock* next;
};
static_assert(sizeof(ScreenElementBlock) == 12);

struct ScreenElementPool {
    ActiveArray available;
    ScreenElementBlock* blocks;
    unsigned nextBatch, initialBatch;
    void AppendItems(unsigned count);
    Element91950* Get();
    void ReleaseResources();
};
static_assert(sizeof(ScreenElementPool) == 0x18 && offsetof(ScreenElementPool, blocks) == 0x0c);
static_assert(offsetof(ScreenElementPool, nextBatch) == 0x10);

extern ScreenElementPool* g_screenElementPool; // 011F5E50
Element91950* AllocateScreenElements(unsigned count);
void __cdecl NiScreenGeometryData__SDMInit();
void __cdecl DestroyGlobalPool();
