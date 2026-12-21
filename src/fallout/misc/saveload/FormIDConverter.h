// fallout/misc/saveload/FormIDConverter.h: declares FormIDConverter
#ifndef FNV_BGSSAVELOADFORMIDMAP_H
#define FNV_BGSSAVELOADFORMIDMAP_H

#include "../../../../include/NiTMap.h"
#include <stddef.h>




// Save/load form-ID remapping table: forward map (formID -> save index),
// reverse map (save index -> formID) and the next index to hand out.
// pdb: class BGSSaveLoadFormIDMap, size 0x24, 3 members
class BGSSaveLoadFormIDMap // src: XBOX_RETAIL_PDB 0x00846b60 (first retail link of 2 high-tier links to its methods; old: FormIDConverter)
{
  public:
    NiTMap<unsigned int, unsigned int> FormIDToIndexMap;  // +0x0 // src: XBOX_RETAIL_PDB +0x0 (old: m_kSourceToTargetFormIDMap)
    NiTMap<unsigned int, unsigned int> IndexToFormIDMap;  // +0x10 // src: XBOX_RETAIL_PDB +0x10 (old: m_kTargetToSourceFormIDMap)
    unsigned int iCurrentIndex;                                          // +0x20 // src: XBOX_RETAIL_PDB +0x20 (old: m_uiFormIDCount)

    BGSSaveLoadFormIDMap(unsigned int iBucketCount);
    ~BGSSaveLoadFormIDMap();
    void Clear();
    unsigned int AddFormID(unsigned int aiFormID);
    unsigned int GetFormID(unsigned int aiFormIDIndex);
};

static_assert(sizeof(void*) != 4 || sizeof(BGSSaveLoadFormIDMap) == 0x24, "Win32 form ID map");
static_assert(sizeof(void*) != 4 || offsetof(BGSSaveLoadFormIDMap, IndexToFormIDMap) == 0x10, "Win32 reverse map");
static_assert(sizeof(void*) != 4 || offsetof(BGSSaveLoadFormIDMap, iCurrentIndex) == 0x20, "Win32 next index");
static_assert(sizeof(void*) != 4 || sizeof(NiTMap<unsigned, unsigned>) == 0x10, "Win32 scalar map");

#endif
