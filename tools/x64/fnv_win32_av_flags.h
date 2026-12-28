#pragma once

// PC 0043B370: NiAVObject bit operations, not a TaskQueueInterface field.
struct FUN_0043b370_cls
{
    char pad[0x30];
    unsigned int flags;
    void NiAVObject_SetBit(bool set, unsigned int m);
};
static_assert(offsetof(FUN_0043b370_cls, flags) == 0x30);
