#pragma once
#include "BSTreadTransfInterpolator.h"
#include "NiFixedString.h"
#include "NiQuatTransform.h"
#include "MemoryManager.h"
#include <cstddef>

extern MemoryManager g_memoryManager;
// A433B0: two sentinel transforms and an empty interned string. The
// controller's 12-byte records and blend slots are not track entries.
class TreadTransformEntry
{
public:
    NiQuatTransform first, second;
    NiFixedString name;
    static void* operator new[](size_t bytes) { return g_memoryManager.Allocate(bytes); }
    static void operator delete[](void* p) noexcept { g_memoryManager.Deallocate(p); }
};
static_assert(sizeof(TreadTransformEntry) == 0x44 && offsetof(TreadTransformEntry, second) == 0x20);
static_assert(offsetof(TreadTransformEntry, name) == 0x40);
static_assert(sizeof(BSTreadTransfInterpolator) == 0x24);
static_assert(offsetof(BSTreadTransfInterpolator, Links) == 12 && offsetof(BSTreadTransfInterpolator, uiNumLinks) == 16);
static_assert(offsetof(BSTreadTransfInterpolator, fCurrLerp) == 20 && offsetof(BSTreadTransfInterpolator, fDiffLerp) == 24);
static_assert(offsetof(BSTreadTransfInterpolator, uiLastLerpIdx) == 28 && offsetof(BSTreadTransfInterpolator, spLerpData) == 32);
