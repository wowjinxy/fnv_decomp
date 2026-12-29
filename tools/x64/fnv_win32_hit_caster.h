#pragma once
#include "hkpAllCdPointCollector.h"
#include "fnv_win32_contact_ref.h"

// PC 006268B0/00626930 construct and destroy both members. 006269A0
// installs the phantom, writes the active byte and stores the group.
struct alignas(16) HitCaster
{
    hkpAllCdPointCollector collector;
    FnvContactRef phantom;
    bool active;
    unsigned group;

    static void* operator new(size_t);
    static void operator delete(void*);
    HitCaster(float radius, unsigned group);
    ~HitCaster();
    void HitCaster_Init(float radius, unsigned group);
    HitCaster* Destroy(unsigned flags);
};
static_assert(offsetof(HitCaster, phantom) == 0x3a0);
static_assert(offsetof(HitCaster, active) == 0x3a4);
static_assert(offsetof(HitCaster, group) == 0x3a8);
static_assert(sizeof(HitCaster) == 0x3b0);

HitCaster* HitCaster_GetInstance(int size, bool create);
