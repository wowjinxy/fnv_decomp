#pragma once

#include <cstddef>

class NiObject;
template<class, class> class NiTPointerMap;

extern int DAT_011f4300;
void __cdecl NiObjectNET_SetCopyType(int);
int __cdecl NiObjectNET_GetDefaultCopyType();
char __cdecl NiObjectNET_GetDefaultAppendCharacter();

// 004AD0C0: the second table tracks processing, not cloned objects.
// This is the common prefix only. BSCloningProcess has three extra floats.
struct FnvCloneState
{
    NiTPointerMap<NiObject*, NiObject*>* m_pCloneMap;
    NiTPointerMap<NiObject*, bool>* m_pProcessMap;
    int m_eCloneCopyMode;
    char m_cAppendChar;

    void Initialize(unsigned int hashSize);
    void Release();
};

static_assert(sizeof(FnvCloneState) == 0x10);
static_assert(offsetof(FnvCloneState, m_pCloneMap) == 0);
static_assert(offsetof(FnvCloneState, m_pProcessMap) == 4);
static_assert(offsetof(FnvCloneState, m_eCloneCopyMode) == 8);
static_assert(offsetof(FnvCloneState, m_cAppendChar) == 0xC);

struct FnvCloneMaps : FnvCloneState
{
    explicit FnvCloneMaps(unsigned int n) { Initialize(n); }
    ~FnvCloneMaps() { Release(); }
    FnvCloneMaps(const FnvCloneMaps&) = delete;
    FnvCloneMaps& operator=(const FnvCloneMaps&) = delete;
};
static_assert(sizeof(FnvCloneMaps) == 0x10);
