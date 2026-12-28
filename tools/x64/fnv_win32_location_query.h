#pragma once
#include <stddef.h>

class TESForm;
class TESObjectCELL;
struct CoordinateTriple
{
    float m_f0, m_f4;
    int unk8;
    TESForm* pForm;
    bool BGSWorldLocation_IsLocationLoaded();
    TESObjectCELL* BGSWorldLocation_GetCell();
};
static_assert(offsetof(CoordinateTriple, pForm) == 0xc && sizeof(CoordinateTriple) == 0x10);
