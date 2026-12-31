#pragma once

#include "NiTPointerMap.h"
#include <cstddef>

class NiObject;

// C317E0, C1B060 and the modifier remaps call A53C30 with the first map,
// not the processed-object set or a text-keyed table.
class CloningProcess
{
public:
    NiTPointerMap<NiObject*, NiObject*>* m_pCloneMap;
    NiTPointerMap<NiObject*, bool>* m_pProcessMap;
    unsigned int m_eCloneCopyMode;
    char m_bExactType;
};
static_assert(sizeof(CloningProcess) == 16);
static_assert(offsetof(CloningProcess, m_pCloneMap) == 0);
static_assert(offsetof(CloningProcess, m_pProcessMap) == 4);
