#pragma once
#include <stddef.h>
class TESObjectREFR;

struct RadioReferenceData
{
    void Copy(RadioReferenceData*);
    void Endian();
    float fRadius;
    int m_iIntegerValue;
    float m_fValueBeforeRadioReference;
    TESObjectREFR* m_pRadioReference;
};
static_assert(sizeof(RadioReferenceData) == 0x10);
static_assert(offsetof(RadioReferenceData, fRadius) == 0);
static_assert(offsetof(RadioReferenceData, m_iIntegerValue) == 4);
static_assert(offsetof(RadioReferenceData, m_fValueBeforeRadioReference) == 8);
static_assert(offsetof(RadioReferenceData, m_pRadioReference) == 0x0c);
