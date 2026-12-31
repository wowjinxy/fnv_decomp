#pragma once
#include "NiFixedString.h"
#include "NiTFixedStringMap.h"

class NiMaterial;
namespace FnvMaterials {
// 011F5E34 owns the map and its keys, never the material pointers.
using Registry = NiTFixedStringMap<NiMaterial*>;
static_assert(sizeof(Registry) == 0x10);
static_assert(offsetof(Registry, m_uiHashSize) == 4);
static_assert(offsetof(Registry, m_ppkHashTable) == 8);
static_assert(offsetof(Registry, m_kItemCount) == 12);
extern Registry* instances;
extern signed char flag; // 011F5D30
void Initialize();
void Shutdown();
NiMaterial* Find(const NiFixedString& name);
}
