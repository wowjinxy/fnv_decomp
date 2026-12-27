#pragma once

#include <cstddef>
#include "BGSIdleCollection.h"
#include "TESPackage.h"

// 004799F0 receives only the collection, in ECX.
void __fastcall BGSIdleCollection_Save(BGSIdleCollection*);
static_assert(sizeof(BGSIdleCollection) == 0x10);
static_assert(offsetof(TESPackage, pIdleCollection) == 0x34);

namespace FnvIdle
{
    // 005F36F0 in package save: same offset as the unrelated TES interior.
    inline BGSIdleCollection* __fastcall Collection(const TESPackage* package)
    {
        return reinterpret_cast<BGSIdleCollection*>(package->pIdleCollection);
    }
}
