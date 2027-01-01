#pragma once

#include "ImageSpaceTexture.h"

struct ISArray
{
    void* m_vft;
    void* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void __thiscall SetSize(unsigned int size);
};

struct ISEffectBase
{
    char unk04, unk05;
    ISArray arr08, arr18, arr28;
    int unk38, unk3C, unk40, unk44, unk48, unk4C, unk50, unk54;
    ISEffectBase();
    virtual ~ISEffectBase();
};

// Keep the staging constructor's identity until its remaining virtuals are known.
// B948F2 allocates BC, BA1250 clears the flag at B8, BA15E0 doesn't set it.
struct FUN_00ba15e0 : ISEffectBase
{
    ImageSpaceTexture m_kTextureSlot0, m_kTextureSlot1, m_kTextureSlot2;
    ImageSpaceTexture m_kTextureSlot3, m_kTextureSlot4;
    int unkA8, unkAC;
    float unkB0, unkB4;
    bool m_bHeaderParsed;
    FUN_00ba15e0();
    virtual ~FUN_00ba15e0();
    void ImageSpaceEffectWaterFFT_FreeUpTextureMemory();
};
static_assert(offsetof(ISEffectBase, arr28) == 0x28);
static_assert(sizeof(FUN_00ba15e0) == 0xbc);
static_assert(offsetof(FUN_00ba15e0, m_kTextureSlot0) == 0x58);
static_assert(offsetof(FUN_00ba15e0, m_kTextureSlot1) == 0x68);
static_assert(offsetof(FUN_00ba15e0, m_kTextureSlot2) == 0x78);
static_assert(offsetof(FUN_00ba15e0, m_kTextureSlot3) == 0x88);
static_assert(offsetof(FUN_00ba15e0, m_kTextureSlot4) == 0x98);
static_assert(offsetof(FUN_00ba15e0, m_bHeaderParsed) == 0xb8);

struct FUN_00ba02f0;
extern FUN_00ba02f0* g_pBA02F0Instance;
extern FUN_00ba15e0* DAT_0120006c;
