#pragma once
#include "hkpAllCdPointCollector.h"
#include "fnv_win32_contact_ref.h"

class FUN_00622c80
{
public:
    hkpAllCdPointCollector collector;
    FnvContactRef m_kSplatters;

    static void* operator new(size_t);
    static void operator delete(void*);
    FUN_00622c80(float value, unsigned id);
    void DecalCaster_Init(float radius, unsigned group);
    void* Destroy(unsigned flags);
};
static_assert(offsetof(FUN_00622c80, m_kSplatters) == 0x3a0);
static_assert(sizeof(FUN_00622c80) == 0x3b0);
