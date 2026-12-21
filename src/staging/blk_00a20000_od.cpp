#include "../../include/FnvFloatConstants.h"
#include "../../include/BSStringT.h"

// src/staging/blk_00a20000_od.cpp - STAGING unit created 2026-10-16 by stage_units.py for functions with no attributed unit
// (128 KB address window, od code style). Not a real source path: move functions to their real units once identified.

#include "../../include/NiAllocator.h"
#include "../../include/Setting.h"
#include "../../include/SettingCollectionList.h"

struct FUN_00a23a30_Class
{
    unsigned int GetField1B08();
};

// @fnv 0x00a23a30
unsigned int FUN_00a23a30_Class::GetField1B08()
{
    return *(unsigned int*)((char*)this + 0x1b08);
}

struct FUN_00a25bf0_class
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int m_50;
    int m_54;
    int m_58;
    int m_5c;
    int m_60;
    int m_64;
    int m_68;
    char UpdateState_00a25bf0(int a);
};

// @fnv 0x00a25bf0
// src: GUESS 0x00a25bf0 (confidence: low)
char FUN_00a25bf0_class::UpdateState_00a25bf0(int aiUnused)
{
    char b = ((const char*)this)[m_68];
    return b;
}

struct FUN_00a25d50_Class
{
    unsigned int GetField14278();
};

// @fnv 0x00a25d50
unsigned int FUN_00a25d50_Class::GetField14278()
{
    return *(unsigned int*)((char*)this + 0x14278);
}

struct _FILETIME;
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const _FILETIME*, const _FILETIME*);

// @fnv 0x00a25e00
// PC 00a25e11: return the signed comparison of two inline file times.
long __cdecl CompareRecordFileTimes(const void* left, const void* right)
{
    return CompareFileTime(reinterpret_cast<const _FILETIME*>(static_cast<const char*>(left) + 4),
                           reinterpret_cast<const _FILETIME*>(static_cast<const char*>(right) + 4));
}

struct FUN_00a24f10_Class
{
    unsigned int Controls_GetKeybind(unsigned int i);
};
// Reads three bytes at offsets 0x1b94, 0x1bb0 and 0x1be8 indexed by i and packs them into a 24-bit value (high, mid, low).
// @fnv 0x00a24f10
// src: COMMUNITY 0x00a24f10
unsigned int FUN_00a24f10_Class::Controls_GetKeybind(unsigned int uiIndex)
{
    unsigned int v = (unsigned char)((char*)this + uiIndex)[0x1b94] << 0x10;
    v |= (unsigned char)((char*)this + uiIndex)[0x1bb0] << 8;
    v |= (unsigned char)((char*)this + uiIndex)[0x1be8];
    return v;
}

extern int DAT_00ff0000;

struct FUN_00a24f60_Class
{
    void Controls_SetKeybind(int a, unsigned int b);
};

// Writes the three bytes of b into three byte arrays at offsets 0x1b94, 0x1bb0 and 0x1be8 relative to this plus a.
// @fnv 0x00a24f60
// src: COMMUNITY 0x00a24f60
void FUN_00a24f60_Class::Controls_SetKeybind(int aiIndex, unsigned int b)
{
    *(char*)((char*)this + aiIndex + 0x1b94) = (char)((b & (unsigned int)&DAT_00ff0000) >> 0x10);
    *(char*)((char*)this + aiIndex + 0x1bb0) = (char)((b & 0xff00) >> 8);
    *(char*)((char*)this + aiIndex + 0x1be8) = (char)(b & 0xff);
}

struct InputManager
{
    void Controls_ClearUserAction(int);
    void Controls_ClearUserActions();
};
// Calls FUN_00a25410 for each index from 0 to 27.
// @fnv 0x00a253d0
// src: XBOX_PDB 0x00a253d0
// pdb: Controls::ClearUserActions | XControls.obj | retail, upstream name already matches, high
// pdb locals: n
void InputManager::Controls_ClearUserActions()
{
    for (int i = 0; i < 28; ++i)
        Controls_ClearUserAction(i);
}

struct FUN_00a24080_Class
{
    unsigned int GetFlagForType(int a);
};
extern unsigned short DAT_011f35bc;
extern unsigned short DAT_011f35ac;
struct FUN_00a25560_Class
{
    void UpdateGlobalMaskedBits(int a);
};
// Computes a mask from a, clears those bits in DAT_011f35bc, then sets them from DAT_011f35ac.
// @fnv 0x00a25560
// src: GUESS 0x00a25560 (confidence: medium)
void FUN_00a25560_Class::UpdateGlobalMaskedBits(int a)
{
    unsigned int v = ((FUN_00a24080_Class*)this)->GetFlagForType(a);
    DAT_011f35bc &= ~v;
    DAT_011f35bc |= DAT_011f35ac & v;
}

extern bool DAT_011f35c8;
struct FUN_00a269f0_Class
{
    void ReadTwoShorts(int);
};
struct FUN_00a257c0_Class
{
    void Controls_Poll(float v);
};
// @fnv 0x00a257c0
// src: COMMUNITY 0x00a257c0
// pdb: Controls::Poll | XControls.obj | retail, upstream name already matches, high
// pdb params: fTime, bDoSwapsOnDisconnect, bClearOnSwap
// pdb locals: uiTime
void FUN_00a257c0_Class::Controls_Poll(float afValue)
{
    if (DAT_011f35c8 && *(unsigned char*)((char*)this + 0x1b88))
    {
        int i = (int)(afValue * 1000.0);
        ((FUN_00a269f0_Class**)((char*)this + 0x1b80))[0]->ReadTwoShorts(i);
    }
}

struct FUN_00a26010_Class
{
    unsigned char return_1_3();
    int m_50;
    int m_68;
    void AddEntry(int a);
};
// If FUN_00a26010() is true and a is nonzero, stores a and m_68 into the slot at index m_50, then increments m_50.
// @fnv 0x00a25c20
void FUN_00a26010_Class::AddEntry(int aiValue)
{
    if (return_1_3() && aiValue)
    {
        *(int*)((char*)this + 0x2c + *(int*)((char*)this + 0x50) * 8) = aiValue;
        *(int*)((char*)this + 0x28 + *(int*)((char*)this + 0x50) * 8) = *(int*)((char*)this + 0x68);
        *(int*)((char*)this + 0x50) = *(int*)((char*)this + 0x50) + 1;
    }
}

struct FUN_00a25d80_Class
{
    char nullsub_306();
};
// @fnv 0x00a25d80
// src: COMMUNITY 0x00a25d80
char FUN_00a25d80_Class::nullsub_306()
{
    return 0;
}

struct FUN_00a25dc0_Class
{
    void nullsub_303(int a);
};

// @fnv 0x00a25dc0
// src: COMMUNITY 0x00a25dc0
void FUN_00a25dc0_Class::nullsub_303(int a)
{}

struct FUN_00a25dd0_Class
{
    void nullsub_302(int a);
};
// @fnv 0x00a25dd0
// src: COMMUNITY 0x00a25dd0
void FUN_00a25dd0_Class::nullsub_302(int a)
{}

struct FUN_00a25fb0_Class
{
    void nullsub_299(int a, int b);
};
// @fnv 0x00a25fb0
// src: COMMUNITY 0x00a25fb0
void FUN_00a25fb0_Class::nullsub_299(int a, int b)
{}

struct FUN_00a232d0_Class
{
    unsigned int GetFlag(int a, int b);
};
// Reads the 32-bit flags word at this+0x18b4 indexed by a and returns the bit selected by b (1-6), or 0 for other b.
// @fnv 0x00a232d0
// pdb: Controls::SetCurrentController | XControls.obj | debug, object-file run extension, low
// pdb params: aiIndex
unsigned int FUN_00a232d0_Class::GetFlag(int aiIndex, int aiBit)
{
    switch (aiBit)
    {
    case 1:
        return (*(unsigned int*)((char*)this + 0x18b4 + aiIndex * 8)) & 1;
    case 2:
        return (*(unsigned int*)((char*)this + 0x18b4 + aiIndex * 8)) & 2;
    case 3:
        return (*(unsigned int*)((char*)this + 0x18b4 + aiIndex * 8)) & 4;
    case 4:
        return (*(unsigned int*)((char*)this + 0x18b4 + aiIndex * 8)) & 8;
    case 5:
        return (*(unsigned int*)((char*)this + 0x18b4 + aiIndex * 8)) & 16;
    case 6:
        return (*(unsigned int*)((char*)this + 0x18b4 + aiIndex * 8)) & 32;
    default:
        return 0;
    }
}

struct FUN_00a24eb0_Class
{
    void Controls_RemoveDuplicateControls(int a, int b);
};
// Scans the 28-byte block at offset 0x1b94 + a*0x1c and replaces every byte equal to b with 0xff.
// @fnv 0x00a24eb0
// src: COMMUNITY 0x00a24eb0
void FUN_00a24eb0_Class::Controls_RemoveDuplicateControls(int aiBlockIndex, int b)
{
    for (int i = 0; i < 0x1c; i++)
        if (((unsigned char*)this)[aiBlockIndex * 0x1c + i + 0x1b94] == b)
            ((unsigned char*)this)[aiBlockIndex * 0x1c + i + 0x1b94] = 0xff;
}

struct FUN_00a26480_class
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    unsigned short m_14;
    unsigned short m_16;
    unsigned short m_18;
    unsigned short m_1a;
    unsigned int ComputeValue_00a26480(FUN_00a26480_class* p, unsigned short n);
};

// @fnv 0x00a26480
// src: GUESS 0x00a26480 (confidence: low)
unsigned int FUN_00a26480_class::ComputeValue_00a26480(FUN_00a26480_class* pData, unsigned short usMultiplier)
{
    unsigned short q;
    if (!*(int*)((char*)pData + 0x14))
        return 0;
    q = (unsigned short)((pData->m_1a - pData->m_18) / pData->m_14);
    return q * usMultiplier;
}

struct FUN_00a264d0_Class
{
    unsigned int ComputeScaledRatio(unsigned short* p, unsigned short v);
};

// @fnv 0x00a264d0
unsigned int FUN_00a264d0_Class::ComputeScaledRatio(unsigned short* pData, unsigned short usValue)
{
    if (!*(int*)((char*)pData + 0x1c))
        return 0;
    unsigned short r = (*(unsigned short*)((char*)pData + 0x22) - *(unsigned short*)((char*)pData + 0x20)) /
                       *(unsigned short*)((char*)pData + 0x1c);
    return r * usValue;
}

struct FUN_00a26310_Class
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    void XRumbleControl_InitRumble(int a, FUN_00a26480_class* b);
};

// @fnv 0x00a26310
// src: COMMUNITY 0x00a26310
void FUN_00a26310_Class::XRumbleControl_InitRumble(int a, FUN_00a26480_class* b)
{
    if (a == 0)
    {
        m_18 = 0;
        m_1c = 0;
        if (b->m_0c == 0)
            b->m_0c = b->m_08;
        m_04 = (int)b;
        m_0c = b->m_08;
        m_10 = *(int*)((char*)b + 0x14);
        m_14 = *(int*)((char*)b + 0x1c);
        b->m_1a = b->m_00;
        *(unsigned short*)((char*)b + 0x20) = b->m_00;
    }
    else
    {
        m_2c = 0;
        m_30 = 0;
        if (b->m_0c == 0)
            b->m_0c = b->m_08;
        m_08 = (int)b;
        m_20 = b->m_08;
        m_24 = *(int*)((char*)b + 0x14);
        m_28 = *(int*)((char*)b + 0x1c);
        b->m_1a = b->m_00;
        *(unsigned short*)((char*)b + 0x20) = b->m_00;
    }
}


struct FUN_00a22640_Class
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    ::BSStringT<char> m_38;
    void ProcessState_00a22640();
};
// @fnv 0x00a22640
// src: GUESS 0x00a22640 (confidence: low)
void FUN_00a22640_Class::ProcessState_00a22640()
{
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    m_38.Set(0, 0);
}

struct FUN_00a24b70_Class
{
    unsigned char m_00[4];
    unsigned int m_04;
    unsigned char m_08[0x1b8c];
    unsigned char m_1b94[0x70];

    void Controls_InitDefaultKeybinds(int param);
};

// @fnv 0x00a24b70
// src: COMMUNITY 0x00a24b70
void FUN_00a24b70_Class::Controls_InitDefaultKeybinds(int param)
{
    for (int i = 0; i < 0x1c; ++i)
    {
        if (param < 4)
        {
            m_1b94[param * 0x1c + i] = 0xff;
        }
        else
        {
            for (int jRow = 0; jRow < 4; ++jRow)
            {
                m_1b94[jRow * 0x1c + i] = 0xff;
            }
        }
    }

    if (param == 0 || param == 4)
    {
        m_1b94[0x00] = 0x11;
        m_1b94[0x01] = 0x1f;
        m_1b94[0x02] = 0x1e;
        m_1b94[0x03] = 0x20;
        m_1b94[0x05] = 0x12;
        m_1b94[0x06] = 0x38;
        m_1b94[0x07] = 0x13;
        m_1b94[0x08] = 0x1d;
        m_1b94[0x09] = 0x2a;
        m_1b94[0x0a] = 0x3a;
        m_1b94[0x0b] = 0x10;
        m_1b94[0x0c] = 0x39;
        m_1b94[0x0d] = 0x21;
        m_1b94[0x0f] = 0x14;
        m_1b94[0x0e] = 0x0f;
        m_1b94[0x10] = 0x2f;
        m_1b94[0x11] = 0x02;
        m_1b94[0x12] = 0x03;
        m_1b94[0x13] = 0x04;
        m_1b94[0x14] = 0x05;
        m_1b94[0x15] = 0x06;
        m_1b94[0x16] = 0x07;
        m_1b94[0x17] = 0x08;
        m_1b94[0x18] = 0x09;
        m_1b94[0x19] = 0x3f;
        m_1b94[0x1a] = 0x43;
        m_1b94[0x1b] = 0x2c;
    }

    if (param == 1 || param == 4)
    {
        m_1b94[0x20] = 0x00;
        m_1b94[0x22] = 0x01;
        m_1b94[0x29] = 0x02;
    }

    if ((param == 2 || param == 4) && (m_04 & 1))
    {
        m_1b94[0x40] = 0x00;
        m_1b94[0x44] = 0x01;
        m_1b94[0x3f] = 0x02;
        m_1b94[0x3d] = 0x03;
        m_1b94[0x46] = 0x04;
        m_1b94[0x45] = 0x05;
        m_1b94[0x53] = 0x07;
        m_1b94[0x3e] = 0x08;
        m_1b94[0x3c] = 0x09;
        m_1b94[0x47] = 0x0a;
        m_1b94[0x4a] = 0x20;
        m_1b94[0x49] = 0x21;
        m_1b94[0x4b] = 0x22;
        m_1b94[0x4c] = 0x23;
        m_1b94[0x4d] = 0x24;
        m_1b94[0x4e] = 0x25;
        m_1b94[0x4f] = 0x26;
        m_1b94[0x50] = 0x27;
    }

    if (param == 3 || param == 4)
    {
        m_1b94[0x54] = 0x13;
        m_1b94[0x55] = 0x14;
        m_1b94[0x56] = 0x17;
        m_1b94[0x57] = 0x16;
        m_1b94[0x5c] = 0x08;
        m_1b94[0x60] = 0x0d;
        m_1b94[0x5b] = 0x0c;
        m_1b94[0x59] = 0x0a;
        m_1b94[0x62] = 0x0b;
        m_1b94[0x61] = 0x0f;
        m_1b94[0x6f] = 0x09;
        m_1b94[0x5a] = 0x10;
        m_1b94[0x58] = 0x11;
        m_1b94[0x63] = 0x07;
        m_1b94[0x64] = 0x0e;
        m_1b94[0x66] = 0x01;
    }
}

struct FUN_00a25d70_Class
{
    unsigned int nullsub_307();
};

// @fnv 0x00a25d70
// src: COMMUNITY 0x00a25d70
unsigned int FUN_00a25d70_Class::nullsub_307()
{
    return 0;
}

struct FUN_00a25da0_Class
{
    char nullsub_304();
};
// @fnv 0x00a25da0
// src: COMMUNITY 0x00a25da0
char FUN_00a25da0_Class::nullsub_304()
{
    return 0;
}

void* _memmove(void* dst, const void* src, unsigned int count);

struct FUN_00a25e20_Class
{
    void UpdateFields_00a25e20(int* a, int* b, void* src);
};

// @fnv 0x00a25e20
// src: GUESS 0x00a25e20 (confidence: low)
void FUN_00a25e20_Class::UpdateFields_00a25e20(int* a, int* b, void* src)
{
    int size = 4;
    int* dst2 = (int*)*a;
    _memmove(dst2, &src, size);
    *b += size;
    *a += size;
}

void* __cdecl _memmove(void* dst, const void* src, unsigned int count);

struct FUN_00a25e70_Class
{
    void UpdateState_00a25e70(int* a, int* b, int src);
};

// @fnv 0x00a25e70
// src: GUESS 0x00a25e70 (confidence: low)
void FUN_00a25e70_Class::UpdateState_00a25e70(int* apBufferPtr, int* b, int aiValue)
{
    int count = 1;
    int* dst = (int*)*apBufferPtr;
    _memmove(dst, &aiValue, count);
    *b += count;
    *apBufferPtr += count;
}

void* _memmove(void* dst, const void* src, unsigned int count);

struct FUN_00a25ec0_Class
{
    void UpdateFields_00a25ec0(int* a, int* b, void* src);
};

// @fnv 0x00a25ec0
// src: GUESS 0x00a25ec0 (confidence: low)
void FUN_00a25ec0_Class::UpdateFields_00a25ec0(int* a, int* b, void* src)
{
    int* dst;
    int size_2 = 4;
    dst = (int*)*a;
    _memmove(dst, &src, size_2);
    *b = *b + size_2;
    *a = *a + size_2;
}

void* _memmove(void* dst, const void* src, unsigned int n);

struct FUN_00a25f10_Class
{
    void CopyBytesToBuffer(int* a, int* b, void* src);
};

// @fnv 0x00a25f10
void FUN_00a25f10_Class::CopyBytesToBuffer(int* pBufferPtr, int* b, void* src)
{
    int nA = 2;
    void* dst = (void*)*pBufferPtr;
    _memmove(dst, &src, nA);
    *b += nA;
    *pBufferPtr += nA;
}

struct FUN_00a26220_Class
{
    unsigned int ProcessAndReturnValue_00a26220();
    unsigned int FUN_00a26240();
};
// @fnv 0x00a26220
// src: GUESS 0x00a26220 (confidence: low)
unsigned int FUN_00a26220_Class::ProcessAndReturnValue_00a26220()
{
    int a;
    int b;
    int c;
    return FUN_00a26240();
}

extern "C" __declspec(dllimport) unsigned int __stdcall GetTickCount();
struct FUN_00a262d0_Class
{
    unsigned int m_00;
    unsigned int m_04;
    unsigned int m_08;
    unsigned int m_0c;
    unsigned int m_10;
    unsigned int m_14;
    unsigned int m_18;
    unsigned int m_1c;
    unsigned int m_20;
    unsigned int m_24;
    unsigned int m_28;
    unsigned int m_2c;
    unsigned int m_30;
    unsigned int m_34;
    unsigned int m_38;
    FUN_00a262d0_Class(unsigned int a);
};
// Stores the given value in m_00 and records the current tick count in m_38.
// @fnv 0x00a262d0
FUN_00a262d0_Class::FUN_00a262d0_Class(unsigned int auiValue)
{
    m_00 = auiValue;
    m_38 = GetTickCount();
}

extern unsigned char DAT_011f35ae;
extern unsigned char DAT_011f35af;
extern unsigned char DAT_011f35be;
extern unsigned char DAT_011f35bf;
extern short DAT_011f35b0;
extern short DAT_011f35b2;

struct FUN_00a23e10_Class : public FUN_00a24080_Class
{
    int Controls_GetControllerButton(int param1, int param2);
};

// @fnv 0x00a23e10
// src: COMMUNITY 0x00a23e10
int FUN_00a23e10_Class::Controls_GetControllerButton(int param1, int param2)
{
    if (!DAT_011f35c8)
        return 0;

    bool bSuccess9 = false;
    unsigned int uFlags6 = 0;

    switch (param1)
    {
    case 0x13:
        if (DAT_011f35b2 > 0x1ea9)
            bSuccess9 = true;
        break;

    case 0x14:
        if (DAT_011f35b2 < -0x1ea9)
            bSuccess9 = true;
        break;

    case 0x16:
        if (DAT_011f35b0 > 0x1ea9)
            bSuccess9 = true;
        break;

    case 0x17:
        if (DAT_011f35b0 < -0x1ea9)
            bSuccess9 = true;
        break;

    default:
        uFlags6 = GetFlagForType(param1);
        break;
    }

    if (param1 == 0x10)
    {
        switch (param2)
        {
        case 0:
            if (DAT_011f35ae > 0)
                bSuccess9 = true;
            break;

        case 1:
            if (DAT_011f35ae > 0 && DAT_011f35be == 0)
                bSuccess9 = true;
            break;

        case 2:
            if (DAT_011f35ae == 0 && DAT_011f35be > 0)
                bSuccess9 = true;
            break;

        case 3:
            if (DAT_011f35ae != DAT_011f35be)
                bSuccess9 = true;
            break;
        }
    }
    else if (param1 == 0x11)
    {
        switch (param2)
        {
        case 0:
            if (DAT_011f35af > 0)
                bSuccess9 = true;
            break;

        case 1:
            if (DAT_011f35af > 0 && DAT_011f35bf == 0)
                bSuccess9 = true;
            break;

        case 2:
            if (DAT_011f35af == 0 && DAT_011f35bf > 0)
                bSuccess9 = true;
            break;

        case 3:
            if (DAT_011f35af != DAT_011f35bf)
                bSuccess9 = true;
            break;
        }
    }
    else if (!bSuccess9)
    {
        unsigned int uiAcValue = DAT_011f35ac & uFlags6;
        unsigned int uiBcValue = DAT_011f35bc & uFlags6;

        switch (param2)
        {
        case 0:
            if (uiAcValue != 0)
                bSuccess9 = true;
            break;

        case 1:
            if (uiBcValue == 0 && uiAcValue != 0)
                bSuccess9 = true;
            break;

        case 2:
            if (uiAcValue == 0 && uiBcValue != 0)
                bSuccess9 = true;
            break;

        case 3:
            if (uiAcValue != uiBcValue)
                bSuccess9 = true;
            break;
        }
    }

    return bSuccess9;
}

struct InputDevice
{
    virtual unsigned long __stdcall QueryInterface() = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual unsigned long __stdcall GetCapabilities() = 0;
    virtual unsigned long __stdcall EnumObjects() = 0;
    virtual unsigned long __stdcall GetProperty() = 0;
    virtual unsigned long __stdcall SetProperty() = 0;
    virtual unsigned long __stdcall Acquire() = 0;
    virtual unsigned long __stdcall Unacquire() = 0;
};
struct InputInterface
{
    virtual unsigned long __stdcall QueryInterface() = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

extern NiAllocator DAT_011f6238;

struct InputManagerClose
{
    unsigned int unk00;
    unsigned int flags;
    InputInterface* directInput;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    InputDevice* keyboard;
    InputDevice* mouse;
    void __thiscall SetEnabled(int);
    void __thiscall ShutdownInput();
};
// @fnv 0x00a22bf0
// pdb: Controls::RemapTo | XControls.obj | retail, object-file run extension, low
// pdb params: eAction, eNewButton
// pdb locals: eOldAction, iy, ix, eOldButton
void InputManagerClose::ShutdownInput()
{
    if (flags & 1)
    {
        SetEnabled(0);
    }
    if (keyboard)
    {
        keyboard->Unacquire();
        keyboard->Release();
    }
    if (mouse)
    {
        mouse->Unacquire();
        mouse->Release();
    }
    directInput->Release();
    if (*(void**)((char*)this + 0x1b84))
    {
        void* buffer = *(void**)((char*)this + 0x1b84);
        DAT_011f6238.Deallocate(buffer);
    }
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(
    const char* lpAppName, const char* lpKeyName, const char* lpDefault, char* lpReturnedString, unsigned long nSize,
    const char* lpFileName);
extern "C" long __cdecl strtol(const char* str, char** endptr, int base);
extern "C" int __cdecl strcpy_s(char* dst, unsigned int size, const char* src);
extern "C" int __cdecl strcat_s(char* dst, unsigned int size, const char* src);

extern char DAT_01202fa0[];
extern const char* DAT_011a2ff8;
extern const char* DAT_011a7e60[];

struct ControlsIniLoader : public FUN_00a24f60_Class
{
    void LoadControlsFromIni();
};

// Builds the Controls INI path, then for each of 28 key names reads its hex value and passes the index and parsed value to FUN_00a24f60.
// @fnv 0x00a22ef0
void ControlsIniLoader::LoadControlsFromIni()
{
    char path2[0x104];
    int i6;
    unsigned long size_2;
    char value3[0x40];
    unsigned int key;
    char* end;
    const char* iniName;
    strcpy_s(path2, 0x104, DAT_01202fa0);
    iniName = DAT_011a2ff8;
    strcat_s(path2, 0x104, iniName);
    for (i6 = 0; i6 < 28; i6++)
    {
        size_2 = 0x40;
        if (GetPrivateProfileStringA("Controls", DAT_011a7e60[i6], 0, value3, size_2, path2))
        {
            end = 0;
            key = strtol(value3, &end, 16);
            Controls_SetKeybind(i6, key);
        }
    }
}

// FUN_00a232c0 : an empty __thiscall member function (an /Od build).
struct FnvEmpty_00a232c0
{
    void nullsub_1();
};

// @fnv 0x00a232c0
// src: COMMUNITY 0x00a232c0
void FnvEmpty_00a232c0::nullsub_1()
{}

struct ButtonDevice
{
    unsigned int unk0000;
    unsigned int unk0004;
    unsigned int unk0008;
    unsigned int unk000c;
    unsigned int unk0010;
    unsigned int unk0014;
    unsigned int unk0018;
    unsigned int unk001c;
    unsigned int unk0020;
    unsigned int unk0024;
    unsigned int unk0028;
    unsigned int unk002c;
    unsigned int unk0030;
    unsigned int unk0034;
    unsigned int unk0038;
    unsigned int unk003c;
    unsigned int unk0040;
    unsigned int unk0044;
    unsigned int unk0048;
    unsigned int unk004c;
    unsigned int unk0050;
    unsigned int unk0054;
    unsigned int unk0058;
    unsigned int unk005c;
    unsigned int unk0060;
    unsigned int unk0064;
    unsigned int unk0068;
    unsigned int unk006c;
    unsigned int unk0070;
    unsigned int unk0074;
    unsigned int unk0078;
    unsigned int unk007c;
    unsigned int unk0080;
    unsigned int unk0084;
    unsigned int unk0088;
    unsigned int unk008c;
    unsigned int unk0090;
    unsigned int unk0094;
    unsigned int unk0098;
    unsigned int unk009c;
    unsigned int unk00a0;
    unsigned int unk00a4;
    unsigned int unk00a8;
    unsigned int unk00ac;
    unsigned int unk00b0;
    unsigned int unk00b4;
    unsigned int unk00b8;
    unsigned int unk00bc;
    unsigned int unk00c0;
    unsigned int unk00c4;
    unsigned int unk00c8;
    unsigned int unk00cc;
    unsigned int unk00d0;
    unsigned int unk00d4;
    unsigned int unk00d8;
    unsigned int unk00dc;
    unsigned int unk00e0;
    unsigned int unk00e4;
    unsigned int unk00e8;
    unsigned int unk00ec;
    unsigned int unk00f0;
    unsigned int unk00f4;
    unsigned int unk00f8;
    unsigned int unk00fc;
    unsigned int unk0100;
    unsigned int unk0104;
    unsigned int unk0108;
    unsigned int unk010c;
    unsigned int unk0110;
    unsigned int unk0114;
    unsigned int unk0118;
    unsigned int unk011c;
    unsigned int unk0120;
    unsigned int unk0124;
    unsigned int unk0128;
    unsigned int unk012c;
    unsigned int unk0130;
    unsigned int unk0134;
    unsigned int unk0138;
    unsigned int unk013c;
    unsigned int unk0140;
    unsigned int unk0144;
    unsigned int unk0148;
    unsigned int unk014c;
    unsigned int unk0150;
    unsigned int unk0154;
    unsigned int unk0158;
    unsigned int unk015c;
    unsigned int unk0160;
    unsigned int unk0164;
    unsigned int unk0168;
    unsigned int unk016c;
    unsigned int unk0170;
    unsigned int unk0174;
    unsigned int unk0178;
    unsigned int unk017c;
    unsigned int unk0180;
    unsigned int unk0184;
    unsigned int unk0188;
    unsigned int unk018c;
    unsigned int unk0190;
    unsigned int unk0194;
    unsigned int unk0198;
    unsigned int unk019c;
    unsigned int unk01a0;
    unsigned int unk01a4;
    unsigned int unk01a8;
    unsigned int unk01ac;
    unsigned int unk01b0;
    unsigned int unk01b4;
    unsigned int unk01b8;
    unsigned int unk01bc;
    unsigned int unk01c0;
    unsigned int unk01c4;
    unsigned int unk01c8;
    unsigned int unk01cc;
    unsigned int unk01d0;
    unsigned int unk01d4;
    unsigned int unk01d8;
    unsigned int unk01dc;
    unsigned int unk01e0;
    unsigned int unk01e4;
    unsigned int unk01e8;
    unsigned int unk01ec;
    unsigned int unk01f0;
    unsigned int unk01f4;
    unsigned int unk01f8;
    unsigned int unk01fc;
    unsigned int unk0200;
    unsigned int unk0204;
    unsigned int unk0208;
    unsigned int unk020c;
    unsigned int unk0210;
    unsigned int unk0214;
    unsigned int unk0218;
    unsigned int unk021c;
    unsigned int unk0220;
    unsigned int unk0224;
    unsigned int unk0228;
    unsigned int unk022c;
    unsigned int unk0230;
    unsigned int unk0234;
    unsigned int unk0238;
    unsigned int unk023c;
    unsigned int unk0240;
    unsigned int unk0244;
    unsigned int unk0248;
    unsigned int unk024c;
    unsigned int unk0250;
    unsigned int unk0254;
    unsigned int unk0258;
    unsigned int unk025c;
    unsigned int unk0260;
    unsigned int unk0264;
    unsigned int unk0268;
    unsigned int unk026c;
    unsigned int unk0270;
    unsigned int unk0274;
    unsigned int unk0278;
    unsigned int unk027c;
    unsigned int unk0280;
    unsigned int unk0284;
    unsigned int unk0288;
    unsigned int unk028c;
    unsigned int unk0290;
    unsigned int unk0294;
    unsigned int unk0298;
    unsigned int unk029c;
    unsigned int unk02a0;
    unsigned int unk02a4;
    unsigned int unk02a8;
    unsigned int unk02ac;
    unsigned int unk02b0;
    unsigned int unk02b4;
    unsigned int unk02b8;
    unsigned int unk02bc;
    unsigned int unk02c0;
    unsigned int unk02c4;
    unsigned int unk02c8;
    unsigned int unk02cc;
    unsigned int unk02d0;
    unsigned int unk02d4;
    unsigned int unk02d8;
    unsigned int unk02dc;
    unsigned int unk02e0;
    unsigned int unk02e4;
    unsigned int unk02e8;
    unsigned int unk02ec;
    unsigned int unk02f0;
    unsigned int unk02f4;
    unsigned int unk02f8;
    unsigned int unk02fc;
    unsigned int unk0300;
    unsigned int unk0304;
    unsigned int unk0308;
    unsigned int unk030c;
    unsigned int unk0310;
    unsigned int unk0314;
    unsigned int unk0318;
    unsigned int unk031c;
    unsigned int unk0320;
    unsigned int unk0324;
    unsigned int unk0328;
    unsigned int unk032c;
    unsigned int unk0330;
    unsigned int unk0334;
    unsigned int unk0338;
    unsigned int unk033c;
    unsigned int unk0340;
    unsigned int unk0344;
    unsigned int unk0348;
    unsigned int unk034c;
    unsigned int unk0350;
    unsigned int unk0354;
    unsigned int unk0358;
    unsigned int unk035c;
    unsigned int unk0360;
    unsigned int unk0364;
    unsigned int unk0368;
    unsigned int unk036c;
    unsigned int unk0370;
    unsigned int unk0374;
    unsigned int unk0378;
    unsigned int unk037c;
    unsigned int unk0380;
    unsigned int unk0384;
    unsigned int unk0388;
    unsigned int unk038c;
    unsigned int unk0390;
    unsigned int unk0394;
    unsigned int unk0398;
    unsigned int unk039c;
    unsigned int unk03a0;
    unsigned int unk03a4;
    unsigned int unk03a8;
    unsigned int unk03ac;
    unsigned int unk03b0;
    unsigned int unk03b4;
    unsigned int unk03b8;
    unsigned int unk03bc;
    unsigned int unk03c0;
    unsigned int unk03c4;
    unsigned int unk03c8;
    unsigned int unk03cc;
    unsigned int unk03d0;
    unsigned int unk03d4;
    unsigned int unk03d8;
    unsigned int unk03dc;
    unsigned int unk03e0;
    unsigned int unk03e4;
    unsigned int unk03e8;
    unsigned int unk03ec;
    unsigned int unk03f0;
    unsigned int unk03f4;
    unsigned int unk03f8;
    unsigned int unk03fc;
    unsigned int unk0400;
    unsigned int unk0404;
    unsigned int unk0408;
    unsigned int unk040c;
    unsigned int unk0410;
    unsigned int unk0414;
    unsigned int unk0418;
    unsigned int unk041c;
    unsigned int unk0420;
    unsigned int unk0424;
    unsigned int unk0428;
    unsigned int unk042c;
    unsigned int unk0430;
    unsigned int unk0434;
    unsigned int unk0438;
    unsigned int unk043c;
    unsigned int unk0440;
    unsigned int unk0444;
    unsigned int unk0448;
    unsigned int unk044c;
    unsigned int unk0450;
    unsigned int unk0454;
    unsigned int unk0458;
    unsigned int unk045c;
    unsigned int unk0460;
    unsigned int unk0464;
    unsigned int unk0468;
    unsigned int unk046c;
    unsigned int unk0470;
    unsigned int unk0474;
    unsigned int unk0478;
    unsigned int unk047c;
    unsigned int unk0480;
    unsigned int unk0484;
    unsigned int unk0488;
    unsigned int unk048c;
    unsigned int unk0490;
    unsigned int unk0494;
    unsigned int unk0498;
    unsigned int unk049c;
    unsigned int unk04a0;
    unsigned int unk04a4;
    unsigned int unk04a8;
    unsigned int unk04ac;
    unsigned int unk04b0;
    unsigned int unk04b4;
    unsigned int unk04b8;
    unsigned int unk04bc;
    unsigned int unk04c0;
    unsigned int unk04c4;
    unsigned int unk04c8;
    unsigned int unk04cc;
    unsigned int unk04d0;
    unsigned int unk04d4;
    unsigned int unk04d8;
    unsigned int unk04dc;
    unsigned int unk04e0;
    unsigned int unk04e4;
    unsigned int unk04e8;
    unsigned int unk04ec;
    unsigned int unk04f0;
    unsigned int unk04f4;
    unsigned int unk04f8;
    unsigned int unk04fc;
    unsigned int unk0500;
    unsigned int unk0504;
    unsigned int unk0508;
    unsigned int unk050c;
    unsigned int unk0510;
    unsigned int unk0514;
    unsigned int unk0518;
    unsigned int unk051c;
    unsigned int unk0520;
    unsigned int unk0524;
    unsigned int unk0528;
    unsigned int unk052c;
    unsigned int unk0530;
    unsigned int unk0534;
    unsigned int unk0538;
    unsigned int unk053c;
    unsigned int unk0540;
    unsigned int unk0544;
    unsigned int unk0548;
    unsigned int unk054c;
    unsigned int unk0550;
    unsigned int unk0554;
    unsigned int unk0558;
    unsigned int unk055c;
    unsigned int unk0560;
    unsigned int unk0564;
    unsigned int unk0568;
    unsigned int unk056c;
    unsigned int unk0570;
    unsigned int unk0574;
    unsigned int unk0578;
    unsigned int unk057c;
    unsigned int unk0580;
    unsigned int unk0584;
    unsigned int unk0588;
    unsigned int unk058c;
    unsigned int unk0590;
    unsigned int unk0594;
    unsigned int unk0598;
    unsigned int unk059c;
    unsigned int unk05a0;
    unsigned int unk05a4;
    unsigned int unk05a8;
    unsigned int unk05ac;
    unsigned int unk05b0;
    unsigned int unk05b4;
    unsigned int unk05b8;
    unsigned int unk05bc;
    unsigned int unk05c0;
    unsigned int unk05c4;
    unsigned int unk05c8;
    unsigned int unk05cc;
    unsigned int unk05d0;
    unsigned int unk05d4;
    unsigned int unk05d8;
    unsigned int unk05dc;
    unsigned int unk05e0;
    unsigned int unk05e4;
    unsigned int unk05e8;
    unsigned int unk05ec;
    unsigned int unk05f0;
    unsigned int unk05f4;
    unsigned int unk05f8;
    unsigned int unk05fc;
    unsigned int unk0600;
    unsigned int unk0604;
    unsigned int unk0608;
    unsigned int unk060c;
    unsigned int unk0610;
    unsigned int unk0614;
    unsigned int unk0618;
    unsigned int unk061c;
    unsigned int unk0620;
    unsigned int unk0624;
    unsigned int unk0628;
    unsigned int unk062c;
    unsigned int unk0630;
    unsigned int unk0634;
    unsigned int unk0638;
    unsigned int unk063c;
    unsigned int unk0640;
    unsigned int unk0644;
    unsigned int unk0648;
    unsigned int unk064c;
    unsigned int unk0650;
    unsigned int unk0654;
    unsigned int unk0658;
    unsigned int unk065c;
    unsigned int unk0660;
    unsigned int unk0664;
    unsigned int unk0668;
    unsigned int unk066c;
    unsigned int unk0670;
    unsigned int unk0674;
    unsigned int unk0678;
    unsigned int unk067c;
    unsigned int unk0680;
    unsigned int unk0684;
    unsigned int unk0688;
    unsigned int unk068c;
    unsigned int unk0690;
    unsigned int unk0694;
    unsigned int unk0698;
    unsigned int unk069c;
    unsigned int unk06a0;
    unsigned int unk06a4;
    unsigned int unk06a8;
    unsigned int unk06ac;
    unsigned int unk06b0;
    unsigned int unk06b4;
    unsigned int unk06b8;
    unsigned int unk06bc;
    unsigned int unk06c0;
    unsigned int unk06c4;
    unsigned int unk06c8;
    unsigned int unk06cc;
    unsigned int unk06d0;
    unsigned int unk06d4;
    unsigned int unk06d8;
    unsigned int unk06dc;
    unsigned int unk06e0;
    unsigned int unk06e4;
    unsigned int unk06e8;
    unsigned int unk06ec;
    unsigned int unk06f0;
    unsigned int unk06f4;
    unsigned int unk06f8;
    unsigned int unk06fc;
    unsigned int unk0700;
    unsigned int unk0704;
    unsigned int unk0708;
    unsigned int unk070c;
    unsigned int unk0710;
    unsigned int unk0714;
    unsigned int unk0718;
    unsigned int unk071c;
    unsigned int unk0720;
    unsigned int unk0724;
    unsigned int unk0728;
    unsigned int unk072c;
    unsigned int unk0730;
    unsigned int unk0734;
    unsigned int unk0738;
    unsigned int unk073c;
    unsigned int unk0740;
    unsigned int unk0744;
    unsigned int unk0748;
    unsigned int unk074c;
    unsigned int unk0750;
    unsigned int unk0754;
    unsigned int unk0758;
    unsigned int unk075c;
    unsigned int unk0760;
    unsigned int unk0764;
    unsigned int unk0768;
    unsigned int unk076c;
    unsigned int unk0770;
    unsigned int unk0774;
    unsigned int unk0778;
    unsigned int unk077c;
    unsigned int unk0780;
    unsigned int unk0784;
    unsigned int unk0788;
    unsigned int unk078c;
    unsigned int unk0790;
    unsigned int unk0794;
    unsigned int unk0798;
    unsigned int unk079c;
    unsigned int unk07a0;
    unsigned int unk07a4;
    unsigned int unk07a8;
    unsigned int unk07ac;
    unsigned int unk07b0;
    unsigned int unk07b4;
    unsigned int unk07b8;
    unsigned int unk07bc;
    unsigned int unk07c0;
    unsigned int unk07c4;
    unsigned int unk07c8;
    unsigned int unk07cc;
    unsigned int unk07d0;
    unsigned int unk07d4;
    unsigned int unk07d8;
    unsigned int unk07dc;
    unsigned int unk07e0;
    unsigned int unk07e4;
    unsigned int unk07e8;
    unsigned int unk07ec;
    unsigned int unk07f0;
    unsigned int unk07f4;
    unsigned int unk07f8;
    unsigned int unk07fc;
    unsigned int unk0800;
    unsigned int unk0804;
    unsigned int unk0808;
    unsigned int unk080c;
    unsigned int unk0810;
    unsigned int unk0814;
    unsigned int unk0818;
    unsigned int unk081c;
    unsigned int unk0820;
    unsigned int unk0824;
    unsigned int unk0828;
    unsigned int unk082c;
    unsigned int unk0830;
    unsigned int unk0834;
    unsigned int unk0838;
    unsigned int unk083c;
    unsigned int unk0840;
    unsigned int unk0844;
    unsigned int unk0848;
    unsigned int unk084c;
    unsigned int unk0850;
    unsigned int unk0854;
    unsigned int unk0858;
    unsigned int unk085c;
    unsigned int unk0860;
    unsigned int unk0864;
    unsigned int unk0868;
    unsigned int unk086c;
    unsigned int unk0870;
    unsigned int unk0874;
    unsigned int unk0878;
    unsigned int unk087c;
    unsigned int unk0880;
    unsigned int unk0884;
    unsigned int unk0888;
    unsigned int unk088c;
    unsigned int unk0890;
    unsigned int unk0894;
    unsigned int unk0898;
    unsigned int unk089c;
    unsigned int unk08a0;
    unsigned int unk08a4;
    unsigned int unk08a8;
    unsigned int unk08ac;
    unsigned int unk08b0;
    unsigned int unk08b4;
    unsigned int unk08b8;
    unsigned int unk08bc;
    unsigned int unk08c0;
    unsigned int unk08c4;
    unsigned int unk08c8;
    unsigned int unk08cc;
    unsigned int unk08d0;
    unsigned int unk08d4;
    unsigned int unk08d8;
    unsigned int unk08dc;
    unsigned int unk08e0;
    unsigned int unk08e4;
    unsigned int unk08e8;
    unsigned int unk08ec;
    unsigned int unk08f0;
    unsigned int unk08f4;
    unsigned int unk08f8;
    unsigned int unk08fc;
    unsigned int unk0900;
    unsigned int unk0904;
    unsigned int unk0908;
    unsigned int unk090c;
    unsigned int unk0910;
    unsigned int unk0914;
    unsigned int unk0918;
    unsigned int unk091c;
    unsigned int unk0920;
    unsigned int unk0924;
    unsigned int unk0928;
    unsigned int unk092c;
    unsigned int unk0930;
    unsigned int unk0934;
    unsigned int unk0938;
    unsigned int unk093c;
    unsigned int unk0940;
    unsigned int unk0944;
    unsigned int unk0948;
    unsigned int unk094c;
    unsigned int unk0950;
    unsigned int unk0954;
    unsigned int unk0958;
    unsigned int unk095c;
    unsigned int unk0960;
    unsigned int unk0964;
    unsigned int unk0968;
    unsigned int unk096c;
    unsigned int unk0970;
    unsigned int unk0974;
    unsigned int unk0978;
    unsigned int unk097c;
    unsigned int unk0980;
    unsigned int unk0984;
    unsigned int unk0988;
    unsigned int unk098c;
    unsigned int unk0990;
    unsigned int unk0994;
    unsigned int unk0998;
    unsigned int unk099c;
    unsigned int unk09a0;
    unsigned int unk09a4;
    unsigned int unk09a8;
    unsigned int unk09ac;
    unsigned int unk09b0;
    unsigned int unk09b4;
    unsigned int unk09b8;
    unsigned int unk09bc;
    unsigned int unk09c0;
    unsigned int unk09c4;
    unsigned int unk09c8;
    unsigned int unk09cc;
    unsigned int unk09d0;
    unsigned int unk09d4;
    unsigned int unk09d8;
    unsigned int unk09dc;
    unsigned int unk09e0;
    unsigned int unk09e4;
    unsigned int unk09e8;
    unsigned int unk09ec;
    unsigned int unk09f0;
    unsigned int unk09f4;
    unsigned int unk09f8;
    unsigned int unk09fc;
    unsigned int unk0a00;
    unsigned int unk0a04;
    unsigned int unk0a08;
    unsigned int unk0a0c;
    unsigned int unk0a10;
    unsigned int unk0a14;
    unsigned int unk0a18;
    unsigned int unk0a1c;
    unsigned int unk0a20;
    unsigned int unk0a24;
    unsigned int unk0a28;
    unsigned int unk0a2c;
    unsigned int unk0a30;
    unsigned int unk0a34;
    unsigned int unk0a38;
    unsigned int unk0a3c;
    unsigned int unk0a40;
    unsigned int unk0a44;
    unsigned int unk0a48;
    unsigned int unk0a4c;
    unsigned int unk0a50;
    unsigned int unk0a54;
    unsigned int unk0a58;
    unsigned int unk0a5c;
    unsigned int unk0a60;
    unsigned int unk0a64;
    unsigned int unk0a68;
    unsigned int unk0a6c;
    unsigned int unk0a70;
    unsigned int unk0a74;
    unsigned int unk0a78;
    unsigned int unk0a7c;
    unsigned int unk0a80;
    unsigned int unk0a84;
    unsigned int unk0a88;
    unsigned int unk0a8c;
    unsigned int unk0a90;
    unsigned int unk0a94;
    unsigned int unk0a98;
    unsigned int unk0a9c;
    unsigned int unk0aa0;
    unsigned int unk0aa4;
    unsigned int unk0aa8;
    unsigned int unk0aac;
    unsigned int unk0ab0;
    unsigned int unk0ab4;
    unsigned int unk0ab8;
    unsigned int unk0abc;
    unsigned int unk0ac0;
    unsigned int unk0ac4;
    unsigned int unk0ac8;
    unsigned int unk0acc;
    unsigned int unk0ad0;
    unsigned int unk0ad4;
    unsigned int unk0ad8;
    unsigned int unk0adc;
    unsigned int unk0ae0;
    unsigned int unk0ae4;
    unsigned int unk0ae8;
    unsigned int unk0aec;
    unsigned int unk0af0;
    unsigned int unk0af4;
    unsigned int unk0af8;
    unsigned int unk0afc;
    unsigned int unk0b00;
    unsigned int unk0b04;
    unsigned int unk0b08;
    unsigned int unk0b0c;
    unsigned int unk0b10;
    unsigned int unk0b14;
    unsigned int unk0b18;
    unsigned int unk0b1c;
    unsigned int unk0b20;
    unsigned int unk0b24;
    unsigned int unk0b28;
    unsigned int unk0b2c;
    unsigned int unk0b30;
    unsigned int unk0b34;
    unsigned int unk0b38;
    unsigned int unk0b3c;
    unsigned int unk0b40;
    unsigned int unk0b44;
    unsigned int unk0b48;
    unsigned int unk0b4c;
    unsigned int unk0b50;
    unsigned int unk0b54;
    unsigned int unk0b58;
    unsigned int unk0b5c;
    unsigned int unk0b60;
    unsigned int unk0b64;
    unsigned int unk0b68;
    unsigned int unk0b6c;
    unsigned int unk0b70;
    unsigned int unk0b74;
    unsigned int unk0b78;
    unsigned int unk0b7c;
    unsigned int unk0b80;
    unsigned int unk0b84;
    unsigned int unk0b88;
    unsigned int unk0b8c;
    unsigned int unk0b90;
    unsigned int unk0b94;
    unsigned int unk0b98;
    unsigned int unk0b9c;
    unsigned int unk0ba0;
    unsigned int unk0ba4;
    unsigned int unk0ba8;
    unsigned int unk0bac;
    unsigned int unk0bb0;
    unsigned int unk0bb4;
    unsigned int unk0bb8;
    unsigned int unk0bbc;
    unsigned int unk0bc0;
    unsigned int unk0bc4;
    unsigned int unk0bc8;
    unsigned int unk0bcc;
    unsigned int unk0bd0;
    unsigned int unk0bd4;
    unsigned int unk0bd8;
    unsigned int unk0bdc;
    unsigned int unk0be0;
    unsigned int unk0be4;
    unsigned int unk0be8;
    unsigned int unk0bec;
    unsigned int unk0bf0;
    unsigned int unk0bf4;
    unsigned int unk0bf8;
    unsigned int unk0bfc;
    unsigned int unk0c00;
    unsigned int unk0c04;
    unsigned int unk0c08;
    unsigned int unk0c0c;
    unsigned int unk0c10;
    unsigned int unk0c14;
    unsigned int unk0c18;
    unsigned int unk0c1c;
    unsigned int unk0c20;
    unsigned int unk0c24;
    unsigned int unk0c28;
    unsigned int unk0c2c;
    unsigned int unk0c30;
    unsigned int unk0c34;
    unsigned int unk0c38;
    unsigned int unk0c3c;
    unsigned int unk0c40;
    unsigned int unk0c44;
    unsigned int unk0c48;
    unsigned int unk0c4c;
    unsigned int unk0c50;
    unsigned int unk0c54;
    unsigned int unk0c58;
    unsigned int unk0c5c;
    unsigned int unk0c60;
    unsigned int unk0c64;
    unsigned int unk0c68;
    unsigned int unk0c6c;
    unsigned int unk0c70;
    unsigned int unk0c74;
    unsigned int unk0c78;
    unsigned int unk0c7c;
    unsigned int unk0c80;
    unsigned int unk0c84;
    unsigned int unk0c88;
    unsigned int unk0c8c;
    unsigned int unk0c90;
    unsigned int unk0c94;
    unsigned int unk0c98;
    unsigned int unk0c9c;
    unsigned int unk0ca0;
    unsigned int unk0ca4;
    unsigned int unk0ca8;
    unsigned int unk0cac;
    unsigned int unk0cb0;
    unsigned int unk0cb4;
    unsigned int unk0cb8;
    unsigned int unk0cbc;
    unsigned int unk0cc0;
    unsigned int unk0cc4;
    unsigned int unk0cc8;
    unsigned int unk0ccc;
    unsigned int unk0cd0;
    unsigned int unk0cd4;
    unsigned int unk0cd8;
    unsigned int unk0cdc;
    unsigned int unk0ce0;
    unsigned int unk0ce4;
    unsigned int unk0ce8;
    unsigned int unk0cec;
    unsigned int unk0cf0;
    unsigned int unk0cf4;
    unsigned int unk0cf8;
    unsigned int unk0cfc;
    unsigned int unk0d00;
    unsigned int unk0d04;
    unsigned int unk0d08;
    unsigned int unk0d0c;
    unsigned int unk0d10;
    unsigned int unk0d14;
    unsigned int unk0d18;
    unsigned int unk0d1c;
    unsigned int unk0d20;
    unsigned int unk0d24;
    unsigned int unk0d28;
    unsigned int unk0d2c;
    unsigned int unk0d30;
    unsigned int unk0d34;
    unsigned int unk0d38;
    unsigned int unk0d3c;
    unsigned int unk0d40;
    unsigned int unk0d44;
    unsigned int unk0d48;
    unsigned int unk0d4c;
    unsigned int unk0d50;
    unsigned int unk0d54;
    unsigned int unk0d58;
    unsigned int unk0d5c;
    unsigned int unk0d60;
    unsigned int unk0d64;
    unsigned int unk0d68;
    unsigned int unk0d6c;
    unsigned int unk0d70;
    unsigned int unk0d74;
    unsigned int unk0d78;
    unsigned int unk0d7c;
    unsigned int unk0d80;
    unsigned int unk0d84;
    unsigned int unk0d88;
    unsigned int unk0d8c;
    unsigned int unk0d90;
    unsigned int unk0d94;
    unsigned int unk0d98;
    unsigned int unk0d9c;
    unsigned int unk0da0;
    unsigned int unk0da4;
    unsigned int unk0da8;
    unsigned int unk0dac;
    unsigned int unk0db0;
    unsigned int unk0db4;
    unsigned int unk0db8;
    unsigned int unk0dbc;
    unsigned int unk0dc0;
    unsigned int unk0dc4;
    unsigned int unk0dc8;
    unsigned int unk0dcc;
    unsigned int unk0dd0;
    unsigned int unk0dd4;
    unsigned int unk0dd8;
    unsigned int unk0ddc;
    unsigned int unk0de0;
    unsigned int unk0de4;
    unsigned int unk0de8;
    unsigned int unk0dec;
    unsigned int unk0df0;
    unsigned int unk0df4;
    unsigned int unk0df8;
    unsigned int unk0dfc;
    unsigned int unk0e00;
    unsigned int unk0e04;
    unsigned int unk0e08;
    unsigned int unk0e0c;
    unsigned int unk0e10;
    unsigned int unk0e14;
    unsigned int unk0e18;
    unsigned int unk0e1c;
    unsigned int unk0e20;
    unsigned int unk0e24;
    unsigned int unk0e28;
    unsigned int unk0e2c;
    unsigned int unk0e30;
    unsigned int unk0e34;
    unsigned int unk0e38;
    unsigned int unk0e3c;
    unsigned int unk0e40;
    unsigned int unk0e44;
    unsigned int unk0e48;
    unsigned int unk0e4c;
    unsigned int unk0e50;
    unsigned int unk0e54;
    unsigned int unk0e58;
    unsigned int unk0e5c;
    unsigned int unk0e60;
    unsigned int unk0e64;
    unsigned int unk0e68;
    unsigned int unk0e6c;
    unsigned int unk0e70;
    unsigned int unk0e74;
    unsigned int unk0e78;
    unsigned int unk0e7c;
    unsigned int unk0e80;
    unsigned int unk0e84;
    unsigned int unk0e88;
    unsigned int unk0e8c;
    unsigned int unk0e90;
    unsigned int unk0e94;
    unsigned int unk0e98;
    unsigned int unk0e9c;
    unsigned int unk0ea0;
    unsigned int unk0ea4;
    unsigned int unk0ea8;
    unsigned int unk0eac;
    unsigned int unk0eb0;
    unsigned int unk0eb4;
    unsigned int unk0eb8;
    unsigned int unk0ebc;
    unsigned int unk0ec0;
    unsigned int unk0ec4;
    unsigned int unk0ec8;
    unsigned int unk0ecc;
    unsigned int unk0ed0;
    unsigned int unk0ed4;
    unsigned int unk0ed8;
    unsigned int unk0edc;
    unsigned int unk0ee0;
    unsigned int unk0ee4;
    unsigned int unk0ee8;
    unsigned int unk0eec;
    unsigned int unk0ef0;
    unsigned int unk0ef4;
    unsigned int unk0ef8;
    unsigned int unk0efc;
    unsigned int unk0f00;
    unsigned int unk0f04;
    unsigned int unk0f08;
    unsigned int unk0f0c;
    unsigned int unk0f10;
    unsigned int unk0f14;
    unsigned int unk0f18;
    unsigned int unk0f1c;
    unsigned int unk0f20;
    unsigned int unk0f24;
    unsigned int unk0f28;
    unsigned int unk0f2c;
    unsigned int unk0f30;
    unsigned int unk0f34;
    unsigned int unk0f38;
    unsigned int unk0f3c;
    unsigned int unk0f40;
    unsigned int unk0f44;
    unsigned int unk0f48;
    unsigned int unk0f4c;
    unsigned int unk0f50;
    unsigned int unk0f54;
    unsigned int unk0f58;
    unsigned int unk0f5c;
    unsigned int unk0f60;
    unsigned int unk0f64;
    unsigned int unk0f68;
    unsigned int unk0f6c;
    unsigned int unk0f70;
    unsigned int unk0f74;
    unsigned int unk0f78;
    unsigned int unk0f7c;
    unsigned int unk0f80;
    unsigned int unk0f84;
    unsigned int unk0f88;
    unsigned int unk0f8c;
    unsigned int unk0f90;
    unsigned int unk0f94;
    unsigned int unk0f98;
    unsigned int unk0f9c;
    unsigned int unk0fa0;
    unsigned int unk0fa4;
    unsigned int unk0fa8;
    unsigned int unk0fac;
    unsigned int unk0fb0;
    unsigned int unk0fb4;
    unsigned int unk0fb8;
    unsigned int unk0fbc;
    unsigned int unk0fc0;
    unsigned int unk0fc4;
    unsigned int unk0fc8;
    unsigned int unk0fcc;
    unsigned int unk0fd0;
    unsigned int unk0fd4;
    unsigned int unk0fd8;
    unsigned int unk0fdc;
    unsigned int unk0fe0;
    unsigned int unk0fe4;
    unsigned int unk0fe8;
    unsigned int unk0fec;
    unsigned int unk0ff0;
    unsigned int unk0ff4;
    unsigned int unk0ff8;
    unsigned int unk0ffc;
    unsigned int unk1000;
    unsigned int unk1004;
    unsigned int unk1008;
    unsigned int unk100c;
    unsigned int unk1010;
    unsigned int unk1014;
    unsigned int unk1018;
    unsigned int unk101c;
    unsigned int unk1020;
    unsigned int unk1024;
    unsigned int unk1028;
    unsigned int unk102c;
    unsigned int unk1030;
    unsigned int unk1034;
    unsigned int unk1038;
    unsigned int unk103c;
    unsigned int unk1040;
    unsigned int unk1044;
    unsigned int unk1048;
    unsigned int unk104c;
    unsigned int unk1050;
    unsigned int unk1054;
    unsigned int unk1058;
    unsigned int unk105c;
    unsigned int unk1060;
    unsigned int unk1064;
    unsigned int unk1068;
    unsigned int unk106c;
    unsigned int unk1070;
    unsigned int unk1074;
    unsigned int unk1078;
    unsigned int unk107c;
    unsigned int unk1080;
    unsigned int unk1084;
    unsigned int unk1088;
    unsigned int unk108c;
    unsigned int unk1090;
    unsigned int unk1094;
    unsigned int unk1098;
    unsigned int unk109c;
    unsigned int unk10a0;
    unsigned int unk10a4;
    unsigned int unk10a8;
    unsigned int unk10ac;
    unsigned int unk10b0;
    unsigned int unk10b4;
    unsigned int unk10b8;
    unsigned int unk10bc;
    unsigned int unk10c0;
    unsigned int unk10c4;
    unsigned int unk10c8;
    unsigned int unk10cc;
    unsigned int unk10d0;
    unsigned int unk10d4;
    unsigned int unk10d8;
    unsigned int unk10dc;
    unsigned int unk10e0;
    unsigned int unk10e4;
    unsigned int unk10e8;
    unsigned int unk10ec;
    unsigned int unk10f0;
    unsigned int unk10f4;
    unsigned int unk10f8;
    unsigned int unk10fc;
    unsigned int unk1100;
    unsigned int unk1104;
    unsigned int unk1108;
    unsigned int unk110c;
    unsigned int unk1110;
    unsigned int unk1114;
    unsigned int unk1118;
    unsigned int unk111c;
    unsigned int unk1120;
    unsigned int unk1124;
    unsigned int unk1128;
    unsigned int unk112c;
    unsigned int unk1130;
    unsigned int unk1134;
    unsigned int unk1138;
    unsigned int unk113c;
    unsigned int unk1140;
    unsigned int unk1144;
    unsigned int unk1148;
    unsigned int unk114c;
    unsigned int unk1150;
    unsigned int unk1154;
    unsigned int unk1158;
    unsigned int unk115c;
    unsigned int unk1160;
    unsigned int unk1164;
    unsigned int unk1168;
    unsigned int unk116c;
    unsigned int unk1170;
    unsigned int unk1174;
    unsigned int unk1178;
    unsigned int unk117c;
    unsigned int unk1180;
    unsigned int unk1184;
    unsigned int unk1188;
    unsigned int unk118c;
    unsigned int unk1190;
    unsigned int unk1194;
    unsigned int unk1198;
    unsigned int unk119c;
    unsigned int unk11a0;
    unsigned int unk11a4;
    unsigned int unk11a8;
    unsigned int unk11ac;
    unsigned int unk11b0;
    unsigned int unk11b4;
    unsigned int unk11b8;
    unsigned int unk11bc;
    unsigned int unk11c0;
    unsigned int unk11c4;
    unsigned int unk11c8;
    unsigned int unk11cc;
    unsigned int unk11d0;
    unsigned int unk11d4;
    unsigned int unk11d8;
    unsigned int unk11dc;
    unsigned int unk11e0;
    unsigned int unk11e4;
    unsigned int unk11e8;
    unsigned int unk11ec;
    unsigned int unk11f0;
    unsigned int unk11f4;
    unsigned int unk11f8;
    unsigned int unk11fc;
    unsigned int unk1200;
    unsigned int unk1204;
    unsigned int unk1208;
    unsigned int unk120c;
    unsigned int unk1210;
    unsigned int unk1214;
    unsigned int unk1218;
    unsigned int unk121c;
    unsigned int unk1220;
    unsigned int unk1224;
    unsigned int unk1228;
    unsigned int unk122c;
    unsigned int unk1230;
    unsigned int unk1234;
    unsigned int unk1238;
    unsigned int unk123c;
    unsigned int unk1240;
    unsigned int unk1244;
    unsigned int unk1248;
    unsigned int unk124c;
    unsigned int unk1250;
    unsigned int unk1254;
    unsigned int unk1258;
    unsigned int unk125c;
    unsigned int unk1260;
    unsigned int unk1264;
    unsigned int unk1268;
    unsigned int unk126c;
    unsigned int unk1270;
    unsigned int unk1274;
    unsigned int unk1278;
    unsigned int unk127c;
    unsigned int unk1280;
    unsigned int unk1284;
    unsigned int unk1288;
    unsigned int unk128c;
    unsigned int unk1290;
    unsigned int unk1294;
    unsigned int unk1298;
    unsigned int unk129c;
    unsigned int unk12a0;
    unsigned int unk12a4;
    unsigned int unk12a8;
    unsigned int unk12ac;
    unsigned int unk12b0;
    unsigned int unk12b4;
    unsigned int unk12b8;
    unsigned int unk12bc;
    unsigned int unk12c0;
    unsigned int unk12c4;
    unsigned int unk12c8;
    unsigned int unk12cc;
    unsigned int unk12d0;
    unsigned int unk12d4;
    unsigned int unk12d8;
    unsigned int unk12dc;
    unsigned int unk12e0;
    unsigned int unk12e4;
    unsigned int unk12e8;
    unsigned int unk12ec;
    unsigned int unk12f0;
    unsigned int unk12f4;
    unsigned int unk12f8;
    unsigned int unk12fc;
    unsigned int unk1300;
    unsigned int unk1304;
    unsigned int unk1308;
    unsigned int unk130c;
    unsigned int unk1310;
    unsigned int unk1314;
    unsigned int unk1318;
    unsigned int unk131c;
    unsigned int unk1320;
    unsigned int unk1324;
    unsigned int unk1328;
    unsigned int unk132c;
    unsigned int unk1330;
    unsigned int unk1334;
    unsigned int unk1338;
    unsigned int unk133c;
    unsigned int unk1340;
    unsigned int unk1344;
    unsigned int unk1348;
    unsigned int unk134c;
    unsigned int unk1350;
    unsigned int unk1354;
    unsigned int unk1358;
    unsigned int unk135c;
    unsigned int unk1360;
    unsigned int unk1364;
    unsigned int unk1368;
    unsigned int unk136c;
    unsigned int unk1370;
    unsigned int unk1374;
    unsigned int unk1378;
    unsigned int unk137c;
    unsigned int unk1380;
    unsigned int unk1384;
    unsigned int unk1388;
    unsigned int unk138c;
    unsigned int unk1390;
    unsigned int unk1394;
    unsigned int unk1398;
    unsigned int unk139c;
    unsigned int unk13a0;
    unsigned int unk13a4;
    unsigned int unk13a8;
    unsigned int unk13ac;
    unsigned int unk13b0;
    unsigned int unk13b4;
    unsigned int unk13b8;
    unsigned int unk13bc;
    unsigned int unk13c0;
    unsigned int unk13c4;
    unsigned int unk13c8;
    unsigned int unk13cc;
    unsigned int unk13d0;
    unsigned int unk13d4;
    unsigned int unk13d8;
    unsigned int unk13dc;
    unsigned int unk13e0;
    unsigned int unk13e4;
    unsigned int unk13e8;
    unsigned int unk13ec;
    unsigned int unk13f0;
    unsigned int unk13f4;
    unsigned int unk13f8;
    unsigned int unk13fc;
    unsigned int unk1400;
    unsigned int unk1404;
    unsigned int unk1408;
    unsigned int unk140c;
    unsigned int unk1410;
    unsigned int unk1414;
    unsigned int unk1418;
    unsigned int unk141c;
    unsigned int unk1420;
    unsigned int unk1424;
    unsigned int unk1428;
    unsigned int unk142c;
    unsigned int unk1430;
    unsigned int unk1434;
    unsigned int unk1438;
    unsigned int unk143c;
    unsigned int unk1440;
    unsigned int unk1444;
    unsigned int unk1448;
    unsigned int unk144c;
    unsigned int unk1450;
    unsigned int unk1454;
    unsigned int unk1458;
    unsigned int unk145c;
    unsigned int unk1460;
    unsigned int unk1464;
    unsigned int unk1468;
    unsigned int unk146c;
    unsigned int unk1470;
    unsigned int unk1474;
    unsigned int unk1478;
    unsigned int unk147c;
    unsigned int unk1480;
    unsigned int unk1484;
    unsigned int unk1488;
    unsigned int unk148c;
    unsigned int unk1490;
    unsigned int unk1494;
    unsigned int unk1498;
    unsigned int unk149c;
    unsigned int unk14a0;
    unsigned int unk14a4;
    unsigned int unk14a8;
    unsigned int unk14ac;
    unsigned int unk14b0;
    unsigned int unk14b4;
    unsigned int unk14b8;
    unsigned int unk14bc;
    unsigned int unk14c0;
    unsigned int unk14c4;
    unsigned int unk14c8;
    unsigned int unk14cc;
    unsigned int unk14d0;
    unsigned int unk14d4;
    unsigned int unk14d8;
    unsigned int unk14dc;
    unsigned int unk14e0;
    unsigned int unk14e4;
    unsigned int unk14e8;
    unsigned int unk14ec;
    unsigned int unk14f0;
    unsigned int unk14f4;
    unsigned int unk14f8;
    unsigned int unk14fc;
    unsigned int unk1500;
    unsigned int unk1504;
    unsigned int unk1508;
    unsigned int unk150c;
    unsigned int unk1510;
    unsigned int unk1514;
    unsigned int unk1518;
    unsigned int unk151c;
    unsigned int unk1520;
    unsigned int unk1524;
    unsigned int unk1528;
    unsigned int unk152c;
    unsigned int unk1530;
    unsigned int unk1534;
    unsigned int unk1538;
    unsigned int unk153c;
    unsigned int unk1540;
    unsigned int unk1544;
    unsigned int unk1548;
    unsigned int unk154c;
    unsigned int unk1550;
    unsigned int unk1554;
    unsigned int unk1558;
    unsigned int unk155c;
    unsigned int unk1560;
    unsigned int unk1564;
    unsigned int unk1568;
    unsigned int unk156c;
    unsigned int unk1570;
    unsigned int unk1574;
    unsigned int unk1578;
    unsigned int unk157c;
    unsigned int unk1580;
    unsigned int unk1584;
    unsigned int unk1588;
    unsigned int unk158c;
    unsigned int unk1590;
    unsigned int unk1594;
    unsigned int unk1598;
    unsigned int unk159c;
    unsigned int unk15a0;
    unsigned int unk15a4;
    unsigned int unk15a8;
    unsigned int unk15ac;
    unsigned int unk15b0;
    unsigned int unk15b4;
    unsigned int unk15b8;
    unsigned int unk15bc;
    unsigned int unk15c0;
    unsigned int unk15c4;
    unsigned int unk15c8;
    unsigned int unk15cc;
    unsigned int unk15d0;
    unsigned int unk15d4;
    unsigned int unk15d8;
    unsigned int unk15dc;
    unsigned int unk15e0;
    unsigned int unk15e4;
    unsigned int unk15e8;
    unsigned int unk15ec;
    unsigned int unk15f0;
    unsigned int unk15f4;
    unsigned int unk15f8;
    unsigned int unk15fc;
    unsigned int unk1600;
    unsigned int unk1604;
    unsigned int unk1608;
    unsigned int unk160c;
    unsigned int unk1610;
    unsigned int unk1614;
    unsigned int unk1618;
    unsigned int unk161c;
    unsigned int unk1620;
    unsigned int unk1624;
    unsigned int unk1628;
    unsigned int unk162c;
    unsigned int unk1630;
    unsigned int unk1634;
    unsigned int unk1638;
    unsigned int unk163c;
    unsigned int unk1640;
    unsigned int unk1644;
    unsigned int unk1648;
    unsigned int unk164c;
    unsigned int unk1650;
    unsigned int unk1654;
    unsigned int unk1658;
    unsigned int unk165c;
    unsigned int unk1660;
    unsigned int unk1664;
    unsigned int unk1668;
    unsigned int unk166c;
    unsigned int unk1670;
    unsigned int unk1674;
    unsigned int unk1678;
    unsigned int unk167c;
    unsigned int unk1680;
    unsigned int unk1684;
    unsigned int unk1688;
    unsigned int unk168c;
    unsigned int unk1690;
    unsigned int unk1694;
    unsigned int unk1698;
    unsigned int unk169c;
    unsigned int unk16a0;
    unsigned int unk16a4;
    unsigned int unk16a8;
    unsigned int unk16ac;
    unsigned int unk16b0;
    unsigned int unk16b4;
    unsigned int unk16b8;
    unsigned int unk16bc;
    unsigned int unk16c0;
    unsigned int unk16c4;
    unsigned int unk16c8;
    unsigned int unk16cc;
    unsigned int unk16d0;
    unsigned int unk16d4;
    unsigned int unk16d8;
    unsigned int unk16dc;
    unsigned int unk16e0;
    unsigned int unk16e4;
    unsigned int unk16e8;
    unsigned int unk16ec;
    unsigned int unk16f0;
    unsigned int unk16f4;
    unsigned int unk16f8;
    unsigned int unk16fc;
    unsigned int unk1700;
    unsigned int unk1704;
    unsigned int unk1708;
    unsigned int unk170c;
    unsigned int unk1710;
    unsigned int unk1714;
    unsigned int unk1718;
    unsigned int unk171c;
    unsigned int unk1720;
    unsigned int unk1724;
    unsigned int unk1728;
    unsigned int unk172c;
    unsigned int unk1730;
    unsigned int unk1734;
    unsigned int unk1738;
    unsigned int unk173c;
    unsigned int unk1740;
    unsigned int unk1744;
    unsigned int unk1748;
    unsigned int unk174c;
    unsigned int unk1750;
    unsigned int unk1754;
    unsigned int unk1758;
    unsigned int unk175c;
    unsigned int unk1760;
    unsigned int unk1764;
    unsigned int unk1768;
    unsigned int unk176c;
    unsigned int unk1770;
    unsigned int unk1774;
    unsigned int unk1778;
    unsigned int unk177c;
    unsigned int unk1780;
    unsigned int unk1784;
    unsigned int unk1788;
    unsigned int unk178c;
    unsigned int unk1790;
    unsigned int unk1794;
    unsigned int unk1798;
    unsigned int unk179c;
    unsigned int unk17a0;
    unsigned int unk17a4;
    unsigned int unk17a8;
    unsigned int unk17ac;
    unsigned int unk17b0;
    unsigned int unk17b4;
    unsigned int unk17b8;
    unsigned int unk17bc;
    unsigned int unk17c0;
    unsigned int unk17c4;
    unsigned int unk17c8;
    unsigned int unk17cc;
    unsigned int unk17d0;
    unsigned int unk17d4;
    unsigned int unk17d8;
    unsigned int unk17dc;
    unsigned int unk17e0;
    unsigned int unk17e4;
    unsigned int unk17e8;
    unsigned int unk17ec;
    unsigned int unk17f0;
    unsigned int unk17f4;
    unsigned int unk17f8;
    unsigned int unk17fc;
    unsigned int unk1800;
    unsigned int unk1804;
    unsigned int unk1808;
    unsigned int unk180c;
    unsigned int unk1810;
    unsigned int unk1814;
    unsigned int unk1818;
    unsigned int unk181c;
    unsigned int unk1820;
    unsigned int unk1824;
    unsigned int unk1828;
    unsigned int unk182c;
    unsigned int unk1830;
    unsigned int unk1834;
    unsigned int unk1838;
    unsigned int unk183c;
    unsigned int unk1840;
    unsigned int unk1844;
    unsigned int unk1848;
    unsigned int unk184c;
    unsigned int unk1850;
    unsigned int unk1854;
    unsigned int unk1858;
    unsigned int unk185c;
    unsigned int unk1860;
    unsigned int unk1864;
    unsigned int unk1868;
    unsigned int unk186c;
    unsigned int unk1870;
    unsigned int unk1874;
    unsigned int unk1878;
    unsigned int unk187c;
    unsigned int unk1880;
    unsigned int unk1884;
    unsigned int unk1888;
    unsigned int unk188c;
    unsigned int unk1890;
    unsigned int unk1894;
    unsigned int unk1898;
    unsigned int unk189c;
    unsigned int unk18a0;
    unsigned int unk18a4;
    unsigned int unk18a8;
    unsigned int unk18ac;
    unsigned int unk18b0;
    unsigned int unk18b4;
    unsigned int unk18b8;
    unsigned int unk18bc;
    unsigned int unk18c0;
    unsigned int unk18c4;
    unsigned int unk18c8;
    unsigned int unk18cc;
    unsigned int unk18d0;
    unsigned int unk18d4;
    unsigned int unk18d8;
    unsigned int unk18dc;
    unsigned int unk18e0;
    unsigned int unk18e4;
    unsigned int unk18e8;
    unsigned int unk18ec;
    unsigned int unk18f0;
    unsigned int unk18f4;
    unsigned int unk18f8;
    unsigned int unk18fc;
    unsigned int unk1900;
    unsigned int unk1904;
    unsigned int unk1908;
    unsigned int unk190c;
    unsigned int unk1910;
    unsigned int unk1914;
    unsigned int unk1918;
    unsigned int unk191c;
    unsigned int unk1920;
    unsigned int unk1924;
    unsigned int unk1928;
    unsigned int unk192c;
    unsigned int unk1930;
    unsigned int unk1934;
    unsigned int unk1938;
    unsigned int unk193c;
    unsigned int unk1940;
    unsigned int unk1944;
    unsigned int unk1948;
    unsigned int unk194c;
    unsigned int unk1950;
    unsigned int unk1954;
    unsigned int unk1958;
    unsigned int unk195c;
    unsigned int unk1960;
    unsigned int unk1964;
    unsigned int unk1968;
    unsigned int unk196c;
    unsigned int unk1970;
    unsigned int unk1974;
    unsigned int unk1978;
    unsigned int unk197c;
    unsigned int unk1980;
    unsigned int unk1984;
    unsigned int unk1988;
    unsigned int unk198c;
    unsigned int unk1990;
    unsigned int unk1994;
    unsigned int unk1998;
    unsigned int unk199c;
    unsigned int unk19a0;
    unsigned int unk19a4;
    unsigned int unk19a8;
    unsigned int unk19ac;
    unsigned int unk19b0;
    unsigned int unk19b4;
    unsigned int unk19b8;
    unsigned int unk19bc;
    unsigned int unk19c0;
    unsigned int unk19c4;
    unsigned int unk19c8;
    unsigned int unk19cc;
    unsigned int unk19d0;
    unsigned int unk19d4;
    unsigned int unk19d8;
    unsigned int unk19dc;
    unsigned int unk19e0;
    unsigned int unk19e4;
    unsigned int unk19e8;
    unsigned int unk19ec;
    unsigned int unk19f0;
    unsigned int unk19f4;
    unsigned int unk19f8;
    unsigned int unk19fc;
    unsigned int unk1a00;
    unsigned int unk1a04;
    unsigned int unk1a08;
    unsigned int unk1a0c;
    unsigned int unk1a10;
    unsigned int unk1a14;
    unsigned int unk1a18;
    unsigned int unk1a1c;
    unsigned int unk1a20;
    unsigned int unk1a24;
    unsigned int unk1a28;
    unsigned int unk1a2c;
    unsigned int unk1a30;
    unsigned int unk1a34;
    unsigned int unk1a38;
    unsigned int unk1a3c;
    unsigned int unk1a40;
    unsigned int unk1a44;
    unsigned int unk1a48;
    unsigned int unk1a4c;
    unsigned int unk1a50;
    unsigned int unk1a54;
    unsigned int unk1a58;
    unsigned int unk1a5c;
    unsigned int unk1a60;
    unsigned int unk1a64;
    unsigned int unk1a68;
    unsigned int unk1a6c;
    unsigned int unk1a70;
    unsigned int unk1a74;
    unsigned int unk1a78;
    unsigned int unk1a7c;
    unsigned int unk1a80;
    unsigned int unk1a84;
    unsigned int unk1a88;
    unsigned int unk1a8c;
    unsigned int unk1a90;
    unsigned int unk1a94;
    unsigned int unk1a98;
    unsigned int unk1a9c;
    unsigned int unk1aa0;
    unsigned int unk1aa4;
    unsigned int unk1aa8;
    unsigned int unk1aac;
    unsigned int unk1ab0;
    unsigned int unk1ab4;
    unsigned int unk1ab8;
    unsigned int unk1abc;
    unsigned int unk1ac0;
    unsigned int unk1ac4;
    unsigned int unk1ac8;
    unsigned int unk1acc;
    unsigned int unk1ad0;
    unsigned int unk1ad4;
    unsigned int unk1ad8;
    unsigned int unk1adc;
    unsigned int unk1ae0;
    unsigned int unk1ae4;
    unsigned int unk1ae8;
    unsigned int unk1aec;
    unsigned int unk1af0;
    unsigned int unk1af4;
    unsigned int unk1af8;
    unsigned int unk1afc;
    unsigned int unk1b00;
    unsigned int unk1b04;
    unsigned int unk1b08;
    unsigned int unk1b0c;
    unsigned int unk1b10;
    unsigned int unk1b14;
    unsigned int unk1b18;
    unsigned int unk1b1c;
    unsigned int unk1b20;
    unsigned int unk1b24;
    unsigned int unk1b28;
    int wheel;
    unsigned char buttons[20];
    unsigned char previous[8];
    int swapped;
    unsigned int unk1b50, unk1b54;
    unsigned char clicks[8];
    int Controls_GetMouseButton(int button, unsigned int query);
};
// Checks the button state against the requested query (held, pressed, released, changed, clicked) and returns 1 if it matches, 0 otherwise.
// @fnv 0x00a23a50
// src: XBOX_PDB 0x00a23a50
int ButtonDevice::Controls_GetMouseButton(int button, unsigned int query)
{
    int result = 0;
    if (button == 8 || button == 9)
    {
        if (button == 8 && wheel > 0)
            return 1;
        else if (button == 9 && wheel < 0)
            return 1;
        return 0;
    }
    if (button == 0 && swapped)
        button = 1;
    else if (button == 1 && swapped)
        button = 0;
    switch (query)
    {
    case 0:
        if (buttons[button] & 0x80)
            result = 1;
        break;
    case 1:
        if (!(previous[button] & 0x80) && (buttons[button] & 0x80))
            result = 1;
        break;
    case 2:
        if (!(buttons[button] & 0x80) && (previous[button] & 0x80))
            result = 1;
        break;
    case 3:
        if ((buttons[button] & 0x80) != (previous[button] & 0x80))
            result = 1;
        break;
    case 4:
        if (button >= 0 && button <= 7 && clicks[button])
            result = 1;
        break;
    }
    return result;
}

extern unsigned char DAT_011f35ae;
extern unsigned char DAT_011f35af;
extern short DAT_011f35b0;
extern short DAT_011f35b2;

class A23D40Input : public FUN_00a24080_Class
{
  public:
    void HandleInputKey(int iKey);
};

// @fnv 0x00a23d40
void A23D40Input::HandleInputKey(int iKey)
{
    if (!DAT_011f35c8)
        return;
    switch (iKey)
    {
    case 0x13:
        DAT_011f35b2 = 0x7fff;
        break;
    case 0x14:
        DAT_011f35b2 = -0x7fff;
        break;
    case 0x16:
        DAT_011f35b0 = 0x7fff;
        break;
    case 0x17:
        DAT_011f35b0 = -0x7fff;
        break;
    case 0x10:
        DAT_011f35ae = 0xff;
        break;
    case 0x11:
        DAT_011f35af = 0xff;
        break;
    default:
        if (iKey < 0x1d)
        {
            unsigned int uiMask = GetFlagForType(iKey);
            DAT_011f35ac |= uiMask;
        }
        break;
    }
}

class A24080Property
{
  public:
    int unk00;

    unsigned int GetFlagForType(int iType);
};

// Maps an iType value to a bit flag via a switch and returns it, or 0 for unmapped types.
// @fnv 0x00a24080
unsigned int A24080Property::GetFlagForType(int iType)
{
    unsigned int uiFlag = 0;
    switch (iType)
    {
    case 1:
        uiFlag = 0x1;
        break;
    case 2:
        uiFlag = 0x2;
        break;
    case 5:
        uiFlag = 0x4;
        break;
    case 4:
        uiFlag = 0x8;
        break;
    case 6:
        uiFlag = 0x10;
        break;
    case 7:
        uiFlag = 0x20;
        break;
    case 8:
        uiFlag = 0x40;
        break;
    case 9:
        uiFlag = 0x80;
        break;
    case 15:
        uiFlag = 0x100;
        break;
    case 14:
        uiFlag = 0x200;
        break;
    case 10:
        uiFlag = 0x1000;
        break;
    case 11:
        uiFlag = 0x2000;
        break;
    case 12:
        uiFlag = 0x4000;
        break;
    case 13:
        uiFlag = 0x8000;
        break;
    }
    return uiFlag;
}

struct FUN_00a25180_cls
{
    void Controls_RemoveDuplicateControls(int a, int b);
    void Controls_SetActionMapping(int a1, int a2, unsigned char a3);
};

// Skips the write for a2==0 with a3 in {0xb7,1,0x29}; otherwise calls FUN_00a24eb0(a2,a3) and stores a3 at this + a2*0x1c + a1 + 0x1b94.
// @fnv 0x00a25180
// src: COMMUNITY 0x00a25180
void FUN_00a25180_cls::Controls_SetActionMapping(int aiOffset, int a2, unsigned char a3)
{
    if (a2 == 0 && (a3 == 0xb7 || a3 == 1 || a3 == 0x29))
    {
        return;
    }
    Controls_RemoveDuplicateControls(a2, a3);
    *((unsigned char*)this + (a2 * 0x1c + aiOffset) + 0x1b94) = a3;
}

struct InputHandler
{
    int m_0000;
    int m_0004;
    int m_0008;
    int m_000c;
    int m_0010;
    int m_0014;
    int m_0018;
    int m_001c;
    int m_0020;
    int m_0024;
    int m_0028;
    int m_002c;
    int m_0030;
    int m_0034;
    int m_0038;
    int m_003c;
    int m_0040;
    int m_0044;
    int m_0048;
    int m_004c;
    int m_0050;
    int m_0054;
    int m_0058;
    int m_005c;
    int m_0060;
    int m_0064;
    int m_0068;
    int m_006c;
    int m_0070;
    int m_0074;
    int m_0078;
    int m_007c;
    int m_0080;
    int m_0084;
    int m_0088;
    int m_008c;
    int m_0090;
    int m_0094;
    int m_0098;
    int m_009c;
    int m_00a0;
    int m_00a4;
    int m_00a8;
    int m_00ac;
    int m_00b0;
    int m_00b4;
    int m_00b8;
    int m_00bc;
    int m_00c0;
    int m_00c4;
    int m_00c8;
    int m_00cc;
    int m_00d0;
    int m_00d4;
    int m_00d8;
    int m_00dc;
    int m_00e0;
    int m_00e4;
    int m_00e8;
    int m_00ec;
    int m_00f0;
    int m_00f4;
    int m_00f8;
    int m_00fc;
    int m_0100;
    int m_0104;
    int m_0108;
    int m_010c;
    int m_0110;
    int m_0114;
    int m_0118;
    int m_011c;
    int m_0120;
    int m_0124;
    int m_0128;
    int m_012c;
    int m_0130;
    int m_0134;
    int m_0138;
    int m_013c;
    int m_0140;
    int m_0144;
    int m_0148;
    int m_014c;
    int m_0150;
    int m_0154;
    int m_0158;
    int m_015c;
    int m_0160;
    int m_0164;
    int m_0168;
    int m_016c;
    int m_0170;
    int m_0174;
    int m_0178;
    int m_017c;
    int m_0180;
    int m_0184;
    int m_0188;
    int m_018c;
    int m_0190;
    int m_0194;
    int m_0198;
    int m_019c;
    int m_01a0;
    int m_01a4;
    int m_01a8;
    int m_01ac;
    int m_01b0;
    int m_01b4;
    int m_01b8;
    int m_01bc;
    int m_01c0;
    int m_01c4;
    int m_01c8;
    int m_01cc;
    int m_01d0;
    int m_01d4;
    int m_01d8;
    int m_01dc;
    int m_01e0;
    int m_01e4;
    int m_01e8;
    int m_01ec;
    int m_01f0;
    int m_01f4;
    int m_01f8;
    int m_01fc;
    int m_0200;
    int m_0204;
    int m_0208;
    int m_020c;
    int m_0210;
    int m_0214;
    int m_0218;
    int m_021c;
    int m_0220;
    int m_0224;
    int m_0228;
    int m_022c;
    int m_0230;
    int m_0234;
    int m_0238;
    int m_023c;
    int m_0240;
    int m_0244;
    int m_0248;
    int m_024c;
    int m_0250;
    int m_0254;
    int m_0258;
    int m_025c;
    int m_0260;
    int m_0264;
    int m_0268;
    int m_026c;
    int m_0270;
    int m_0274;
    int m_0278;
    int m_027c;
    int m_0280;
    int m_0284;
    int m_0288;
    int m_028c;
    int m_0290;
    int m_0294;
    int m_0298;
    int m_029c;
    int m_02a0;
    int m_02a4;
    int m_02a8;
    int m_02ac;
    int m_02b0;
    int m_02b4;
    int m_02b8;
    int m_02bc;
    int m_02c0;
    int m_02c4;
    int m_02c8;
    int m_02cc;
    int m_02d0;
    int m_02d4;
    int m_02d8;
    int m_02dc;
    int m_02e0;
    int m_02e4;
    int m_02e8;
    int m_02ec;
    int m_02f0;
    int m_02f4;
    int m_02f8;
    int m_02fc;
    int m_0300;
    int m_0304;
    int m_0308;
    int m_030c;
    int m_0310;
    int m_0314;
    int m_0318;
    int m_031c;
    int m_0320;
    int m_0324;
    int m_0328;
    int m_032c;
    int m_0330;
    int m_0334;
    int m_0338;
    int m_033c;
    int m_0340;
    int m_0344;
    int m_0348;
    int m_034c;
    int m_0350;
    int m_0354;
    int m_0358;
    int m_035c;
    int m_0360;
    int m_0364;
    int m_0368;
    int m_036c;
    int m_0370;
    int m_0374;
    int m_0378;
    int m_037c;
    int m_0380;
    int m_0384;
    int m_0388;
    int m_038c;
    int m_0390;
    int m_0394;
    int m_0398;
    int m_039c;
    int m_03a0;
    int m_03a4;
    int m_03a8;
    int m_03ac;
    int m_03b0;
    int m_03b4;
    int m_03b8;
    int m_03bc;
    int m_03c0;
    int m_03c4;
    int m_03c8;
    int m_03cc;
    int m_03d0;
    int m_03d4;
    int m_03d8;
    int m_03dc;
    int m_03e0;
    int m_03e4;
    int m_03e8;
    int m_03ec;
    int m_03f0;
    int m_03f4;
    int m_03f8;
    int m_03fc;
    int m_0400;
    int m_0404;
    int m_0408;
    int m_040c;
    int m_0410;
    int m_0414;
    int m_0418;
    int m_041c;
    int m_0420;
    int m_0424;
    int m_0428;
    int m_042c;
    int m_0430;
    int m_0434;
    int m_0438;
    int m_043c;
    int m_0440;
    int m_0444;
    int m_0448;
    int m_044c;
    int m_0450;
    int m_0454;
    int m_0458;
    int m_045c;
    int m_0460;
    int m_0464;
    int m_0468;
    int m_046c;
    int m_0470;
    int m_0474;
    int m_0478;
    int m_047c;
    int m_0480;
    int m_0484;
    int m_0488;
    int m_048c;
    int m_0490;
    int m_0494;
    int m_0498;
    int m_049c;
    int m_04a0;
    int m_04a4;
    int m_04a8;
    int m_04ac;
    int m_04b0;
    int m_04b4;
    int m_04b8;
    int m_04bc;
    int m_04c0;
    int m_04c4;
    int m_04c8;
    int m_04cc;
    int m_04d0;
    int m_04d4;
    int m_04d8;
    int m_04dc;
    int m_04e0;
    int m_04e4;
    int m_04e8;
    int m_04ec;
    int m_04f0;
    int m_04f4;
    int m_04f8;
    int m_04fc;
    int m_0500;
    int m_0504;
    int m_0508;
    int m_050c;
    int m_0510;
    int m_0514;
    int m_0518;
    int m_051c;
    int m_0520;
    int m_0524;
    int m_0528;
    int m_052c;
    int m_0530;
    int m_0534;
    int m_0538;
    int m_053c;
    int m_0540;
    int m_0544;
    int m_0548;
    int m_054c;
    int m_0550;
    int m_0554;
    int m_0558;
    int m_055c;
    int m_0560;
    int m_0564;
    int m_0568;
    int m_056c;
    int m_0570;
    int m_0574;
    int m_0578;
    int m_057c;
    int m_0580;
    int m_0584;
    int m_0588;
    int m_058c;
    int m_0590;
    int m_0594;
    int m_0598;
    int m_059c;
    int m_05a0;
    int m_05a4;
    int m_05a8;
    int m_05ac;
    int m_05b0;
    int m_05b4;
    int m_05b8;
    int m_05bc;
    int m_05c0;
    int m_05c4;
    int m_05c8;
    int m_05cc;
    int m_05d0;
    int m_05d4;
    int m_05d8;
    int m_05dc;
    int m_05e0;
    int m_05e4;
    int m_05e8;
    int m_05ec;
    int m_05f0;
    int m_05f4;
    int m_05f8;
    int m_05fc;
    int m_0600;
    int m_0604;
    int m_0608;
    int m_060c;
    int m_0610;
    int m_0614;
    int m_0618;
    int m_061c;
    int m_0620;
    int m_0624;
    int m_0628;
    int m_062c;
    int m_0630;
    int m_0634;
    int m_0638;
    int m_063c;
    int m_0640;
    int m_0644;
    int m_0648;
    int m_064c;
    int m_0650;
    int m_0654;
    int m_0658;
    int m_065c;
    int m_0660;
    int m_0664;
    int m_0668;
    int m_066c;
    int m_0670;
    int m_0674;
    int m_0678;
    int m_067c;
    int m_0680;
    int m_0684;
    int m_0688;
    int m_068c;
    int m_0690;
    int m_0694;
    int m_0698;
    int m_069c;
    int m_06a0;
    int m_06a4;
    int m_06a8;
    int m_06ac;
    int m_06b0;
    int m_06b4;
    int m_06b8;
    int m_06bc;
    int m_06c0;
    int m_06c4;
    int m_06c8;
    int m_06cc;
    int m_06d0;
    int m_06d4;
    int m_06d8;
    int m_06dc;
    int m_06e0;
    int m_06e4;
    int m_06e8;
    int m_06ec;
    int m_06f0;
    int m_06f4;
    int m_06f8;
    int m_06fc;
    int m_0700;
    int m_0704;
    int m_0708;
    int m_070c;
    int m_0710;
    int m_0714;
    int m_0718;
    int m_071c;
    int m_0720;
    int m_0724;
    int m_0728;
    int m_072c;
    int m_0730;
    int m_0734;
    int m_0738;
    int m_073c;
    int m_0740;
    int m_0744;
    int m_0748;
    int m_074c;
    int m_0750;
    int m_0754;
    int m_0758;
    int m_075c;
    int m_0760;
    int m_0764;
    int m_0768;
    int m_076c;
    int m_0770;
    int m_0774;
    int m_0778;
    int m_077c;
    int m_0780;
    int m_0784;
    int m_0788;
    int m_078c;
    int m_0790;
    int m_0794;
    int m_0798;
    int m_079c;
    int m_07a0;
    int m_07a4;
    int m_07a8;
    int m_07ac;
    int m_07b0;
    int m_07b4;
    int m_07b8;
    int m_07bc;
    int m_07c0;
    int m_07c4;
    int m_07c8;
    int m_07cc;
    int m_07d0;
    int m_07d4;
    int m_07d8;
    int m_07dc;
    int m_07e0;
    int m_07e4;
    int m_07e8;
    int m_07ec;
    int m_07f0;
    int m_07f4;
    int m_07f8;
    int m_07fc;
    int m_0800;
    int m_0804;
    int m_0808;
    int m_080c;
    int m_0810;
    int m_0814;
    int m_0818;
    int m_081c;
    int m_0820;
    int m_0824;
    int m_0828;
    int m_082c;
    int m_0830;
    int m_0834;
    int m_0838;
    int m_083c;
    int m_0840;
    int m_0844;
    int m_0848;
    int m_084c;
    int m_0850;
    int m_0854;
    int m_0858;
    int m_085c;
    int m_0860;
    int m_0864;
    int m_0868;
    int m_086c;
    int m_0870;
    int m_0874;
    int m_0878;
    int m_087c;
    int m_0880;
    int m_0884;
    int m_0888;
    int m_088c;
    int m_0890;
    int m_0894;
    int m_0898;
    int m_089c;
    int m_08a0;
    int m_08a4;
    int m_08a8;
    int m_08ac;
    int m_08b0;
    int m_08b4;
    int m_08b8;
    int m_08bc;
    int m_08c0;
    int m_08c4;
    int m_08c8;
    int m_08cc;
    int m_08d0;
    int m_08d4;
    int m_08d8;
    int m_08dc;
    int m_08e0;
    int m_08e4;
    int m_08e8;
    int m_08ec;
    int m_08f0;
    int m_08f4;
    int m_08f8;
    int m_08fc;
    int m_0900;
    int m_0904;
    int m_0908;
    int m_090c;
    int m_0910;
    int m_0914;
    int m_0918;
    int m_091c;
    int m_0920;
    int m_0924;
    int m_0928;
    int m_092c;
    int m_0930;
    int m_0934;
    int m_0938;
    int m_093c;
    int m_0940;
    int m_0944;
    int m_0948;
    int m_094c;
    int m_0950;
    int m_0954;
    int m_0958;
    int m_095c;
    int m_0960;
    int m_0964;
    int m_0968;
    int m_096c;
    int m_0970;
    int m_0974;
    int m_0978;
    int m_097c;
    int m_0980;
    int m_0984;
    int m_0988;
    int m_098c;
    int m_0990;
    int m_0994;
    int m_0998;
    int m_099c;
    int m_09a0;
    int m_09a4;
    int m_09a8;
    int m_09ac;
    int m_09b0;
    int m_09b4;
    int m_09b8;
    int m_09bc;
    int m_09c0;
    int m_09c4;
    int m_09c8;
    int m_09cc;
    int m_09d0;
    int m_09d4;
    int m_09d8;
    int m_09dc;
    int m_09e0;
    int m_09e4;
    int m_09e8;
    int m_09ec;
    int m_09f0;
    int m_09f4;
    int m_09f8;
    int m_09fc;
    int m_0a00;
    int m_0a04;
    int m_0a08;
    int m_0a0c;
    int m_0a10;
    int m_0a14;
    int m_0a18;
    int m_0a1c;
    int m_0a20;
    int m_0a24;
    int m_0a28;
    int m_0a2c;
    int m_0a30;
    int m_0a34;
    int m_0a38;
    int m_0a3c;
    int m_0a40;
    int m_0a44;
    int m_0a48;
    int m_0a4c;
    int m_0a50;
    int m_0a54;
    int m_0a58;
    int m_0a5c;
    int m_0a60;
    int m_0a64;
    int m_0a68;
    int m_0a6c;
    int m_0a70;
    int m_0a74;
    int m_0a78;
    int m_0a7c;
    int m_0a80;
    int m_0a84;
    int m_0a88;
    int m_0a8c;
    int m_0a90;
    int m_0a94;
    int m_0a98;
    int m_0a9c;
    int m_0aa0;
    int m_0aa4;
    int m_0aa8;
    int m_0aac;
    int m_0ab0;
    int m_0ab4;
    int m_0ab8;
    int m_0abc;
    int m_0ac0;
    int m_0ac4;
    int m_0ac8;
    int m_0acc;
    int m_0ad0;
    int m_0ad4;
    int m_0ad8;
    int m_0adc;
    int m_0ae0;
    int m_0ae4;
    int m_0ae8;
    int m_0aec;
    int m_0af0;
    int m_0af4;
    int m_0af8;
    int m_0afc;
    int m_0b00;
    int m_0b04;
    int m_0b08;
    int m_0b0c;
    int m_0b10;
    int m_0b14;
    int m_0b18;
    int m_0b1c;
    int m_0b20;
    int m_0b24;
    int m_0b28;
    int m_0b2c;
    int m_0b30;
    int m_0b34;
    int m_0b38;
    int m_0b3c;
    int m_0b40;
    int m_0b44;
    int m_0b48;
    int m_0b4c;
    int m_0b50;
    int m_0b54;
    int m_0b58;
    int m_0b5c;
    int m_0b60;
    int m_0b64;
    int m_0b68;
    int m_0b6c;
    int m_0b70;
    int m_0b74;
    int m_0b78;
    int m_0b7c;
    int m_0b80;
    int m_0b84;
    int m_0b88;
    int m_0b8c;
    int m_0b90;
    int m_0b94;
    int m_0b98;
    int m_0b9c;
    int m_0ba0;
    int m_0ba4;
    int m_0ba8;
    int m_0bac;
    int m_0bb0;
    int m_0bb4;
    int m_0bb8;
    int m_0bbc;
    int m_0bc0;
    int m_0bc4;
    int m_0bc8;
    int m_0bcc;
    int m_0bd0;
    int m_0bd4;
    int m_0bd8;
    int m_0bdc;
    int m_0be0;
    int m_0be4;
    int m_0be8;
    int m_0bec;
    int m_0bf0;
    int m_0bf4;
    int m_0bf8;
    int m_0bfc;
    int m_0c00;
    int m_0c04;
    int m_0c08;
    int m_0c0c;
    int m_0c10;
    int m_0c14;
    int m_0c18;
    int m_0c1c;
    int m_0c20;
    int m_0c24;
    int m_0c28;
    int m_0c2c;
    int m_0c30;
    int m_0c34;
    int m_0c38;
    int m_0c3c;
    int m_0c40;
    int m_0c44;
    int m_0c48;
    int m_0c4c;
    int m_0c50;
    int m_0c54;
    int m_0c58;
    int m_0c5c;
    int m_0c60;
    int m_0c64;
    int m_0c68;
    int m_0c6c;
    int m_0c70;
    int m_0c74;
    int m_0c78;
    int m_0c7c;
    int m_0c80;
    int m_0c84;
    int m_0c88;
    int m_0c8c;
    int m_0c90;
    int m_0c94;
    int m_0c98;
    int m_0c9c;
    int m_0ca0;
    int m_0ca4;
    int m_0ca8;
    int m_0cac;
    int m_0cb0;
    int m_0cb4;
    int m_0cb8;
    int m_0cbc;
    int m_0cc0;
    int m_0cc4;
    int m_0cc8;
    int m_0ccc;
    int m_0cd0;
    int m_0cd4;
    int m_0cd8;
    int m_0cdc;
    int m_0ce0;
    int m_0ce4;
    int m_0ce8;
    int m_0cec;
    int m_0cf0;
    int m_0cf4;
    int m_0cf8;
    int m_0cfc;
    int m_0d00;
    int m_0d04;
    int m_0d08;
    int m_0d0c;
    int m_0d10;
    int m_0d14;
    int m_0d18;
    int m_0d1c;
    int m_0d20;
    int m_0d24;
    int m_0d28;
    int m_0d2c;
    int m_0d30;
    int m_0d34;
    int m_0d38;
    int m_0d3c;
    int m_0d40;
    int m_0d44;
    int m_0d48;
    int m_0d4c;
    int m_0d50;
    int m_0d54;
    int m_0d58;
    int m_0d5c;
    int m_0d60;
    int m_0d64;
    int m_0d68;
    int m_0d6c;
    int m_0d70;
    int m_0d74;
    int m_0d78;
    int m_0d7c;
    int m_0d80;
    int m_0d84;
    int m_0d88;
    int m_0d8c;
    int m_0d90;
    int m_0d94;
    int m_0d98;
    int m_0d9c;
    int m_0da0;
    int m_0da4;
    int m_0da8;
    int m_0dac;
    int m_0db0;
    int m_0db4;
    int m_0db8;
    int m_0dbc;
    int m_0dc0;
    int m_0dc4;
    int m_0dc8;
    int m_0dcc;
    int m_0dd0;
    int m_0dd4;
    int m_0dd8;
    int m_0ddc;
    int m_0de0;
    int m_0de4;
    int m_0de8;
    int m_0dec;
    int m_0df0;
    int m_0df4;
    int m_0df8;
    int m_0dfc;
    int m_0e00;
    int m_0e04;
    int m_0e08;
    int m_0e0c;
    int m_0e10;
    int m_0e14;
    int m_0e18;
    int m_0e1c;
    int m_0e20;
    int m_0e24;
    int m_0e28;
    int m_0e2c;
    int m_0e30;
    int m_0e34;
    int m_0e38;
    int m_0e3c;
    int m_0e40;
    int m_0e44;
    int m_0e48;
    int m_0e4c;
    int m_0e50;
    int m_0e54;
    int m_0e58;
    int m_0e5c;
    int m_0e60;
    int m_0e64;
    int m_0e68;
    int m_0e6c;
    int m_0e70;
    int m_0e74;
    int m_0e78;
    int m_0e7c;
    int m_0e80;
    int m_0e84;
    int m_0e88;
    int m_0e8c;
    int m_0e90;
    int m_0e94;
    int m_0e98;
    int m_0e9c;
    int m_0ea0;
    int m_0ea4;
    int m_0ea8;
    int m_0eac;
    int m_0eb0;
    int m_0eb4;
    int m_0eb8;
    int m_0ebc;
    int m_0ec0;
    int m_0ec4;
    int m_0ec8;
    int m_0ecc;
    int m_0ed0;
    int m_0ed4;
    int m_0ed8;
    int m_0edc;
    int m_0ee0;
    int m_0ee4;
    int m_0ee8;
    int m_0eec;
    int m_0ef0;
    int m_0ef4;
    int m_0ef8;
    int m_0efc;
    int m_0f00;
    int m_0f04;
    int m_0f08;
    int m_0f0c;
    int m_0f10;
    int m_0f14;
    int m_0f18;
    int m_0f1c;
    int m_0f20;
    int m_0f24;
    int m_0f28;
    int m_0f2c;
    int m_0f30;
    int m_0f34;
    int m_0f38;
    int m_0f3c;
    int m_0f40;
    int m_0f44;
    int m_0f48;
    int m_0f4c;
    int m_0f50;
    int m_0f54;
    int m_0f58;
    int m_0f5c;
    int m_0f60;
    int m_0f64;
    int m_0f68;
    int m_0f6c;
    int m_0f70;
    int m_0f74;
    int m_0f78;
    int m_0f7c;
    int m_0f80;
    int m_0f84;
    int m_0f88;
    int m_0f8c;
    int m_0f90;
    int m_0f94;
    int m_0f98;
    int m_0f9c;
    int m_0fa0;
    int m_0fa4;
    int m_0fa8;
    int m_0fac;
    int m_0fb0;
    int m_0fb4;
    int m_0fb8;
    int m_0fbc;
    int m_0fc0;
    int m_0fc4;
    int m_0fc8;
    int m_0fcc;
    int m_0fd0;
    int m_0fd4;
    int m_0fd8;
    int m_0fdc;
    int m_0fe0;
    int m_0fe4;
    int m_0fe8;
    int m_0fec;
    int m_0ff0;
    int m_0ff4;
    int m_0ff8;
    int m_0ffc;
    int m_1000;
    int m_1004;
    int m_1008;
    int m_100c;
    int m_1010;
    int m_1014;
    int m_1018;
    int m_101c;
    int m_1020;
    int m_1024;
    int m_1028;
    int m_102c;
    int m_1030;
    int m_1034;
    int m_1038;
    int m_103c;
    int m_1040;
    int m_1044;
    int m_1048;
    int m_104c;
    int m_1050;
    int m_1054;
    int m_1058;
    int m_105c;
    int m_1060;
    int m_1064;
    int m_1068;
    int m_106c;
    int m_1070;
    int m_1074;
    int m_1078;
    int m_107c;
    int m_1080;
    int m_1084;
    int m_1088;
    int m_108c;
    int m_1090;
    int m_1094;
    int m_1098;
    int m_109c;
    int m_10a0;
    int m_10a4;
    int m_10a8;
    int m_10ac;
    int m_10b0;
    int m_10b4;
    int m_10b8;
    int m_10bc;
    int m_10c0;
    int m_10c4;
    int m_10c8;
    int m_10cc;
    int m_10d0;
    int m_10d4;
    int m_10d8;
    int m_10dc;
    int m_10e0;
    int m_10e4;
    int m_10e8;
    int m_10ec;
    int m_10f0;
    int m_10f4;
    int m_10f8;
    int m_10fc;
    int m_1100;
    int m_1104;
    int m_1108;
    int m_110c;
    int m_1110;
    int m_1114;
    int m_1118;
    int m_111c;
    int m_1120;
    int m_1124;
    int m_1128;
    int m_112c;
    int m_1130;
    int m_1134;
    int m_1138;
    int m_113c;
    int m_1140;
    int m_1144;
    int m_1148;
    int m_114c;
    int m_1150;
    int m_1154;
    int m_1158;
    int m_115c;
    int m_1160;
    int m_1164;
    int m_1168;
    int m_116c;
    int m_1170;
    int m_1174;
    int m_1178;
    int m_117c;
    int m_1180;
    int m_1184;
    int m_1188;
    int m_118c;
    int m_1190;
    int m_1194;
    int m_1198;
    int m_119c;
    int m_11a0;
    int m_11a4;
    int m_11a8;
    int m_11ac;
    int m_11b0;
    int m_11b4;
    int m_11b8;
    int m_11bc;
    int m_11c0;
    int m_11c4;
    int m_11c8;
    int m_11cc;
    int m_11d0;
    int m_11d4;
    int m_11d8;
    int m_11dc;
    int m_11e0;
    int m_11e4;
    int m_11e8;
    int m_11ec;
    int m_11f0;
    int m_11f4;
    int m_11f8;
    int m_11fc;
    int m_1200;
    int m_1204;
    int m_1208;
    int m_120c;
    int m_1210;
    int m_1214;
    int m_1218;
    int m_121c;
    int m_1220;
    int m_1224;
    int m_1228;
    int m_122c;
    int m_1230;
    int m_1234;
    int m_1238;
    int m_123c;
    int m_1240;
    int m_1244;
    int m_1248;
    int m_124c;
    int m_1250;
    int m_1254;
    int m_1258;
    int m_125c;
    int m_1260;
    int m_1264;
    int m_1268;
    int m_126c;
    int m_1270;
    int m_1274;
    int m_1278;
    int m_127c;
    int m_1280;
    int m_1284;
    int m_1288;
    int m_128c;
    int m_1290;
    int m_1294;
    int m_1298;
    int m_129c;
    int m_12a0;
    int m_12a4;
    int m_12a8;
    int m_12ac;
    int m_12b0;
    int m_12b4;
    int m_12b8;
    int m_12bc;
    int m_12c0;
    int m_12c4;
    int m_12c8;
    int m_12cc;
    int m_12d0;
    int m_12d4;
    int m_12d8;
    int m_12dc;
    int m_12e0;
    int m_12e4;
    int m_12e8;
    int m_12ec;
    int m_12f0;
    int m_12f4;
    int m_12f8;
    int m_12fc;
    int m_1300;
    int m_1304;
    int m_1308;
    int m_130c;
    int m_1310;
    int m_1314;
    int m_1318;
    int m_131c;
    int m_1320;
    int m_1324;
    int m_1328;
    int m_132c;
    int m_1330;
    int m_1334;
    int m_1338;
    int m_133c;
    int m_1340;
    int m_1344;
    int m_1348;
    int m_134c;
    int m_1350;
    int m_1354;
    int m_1358;
    int m_135c;
    int m_1360;
    int m_1364;
    int m_1368;
    int m_136c;
    int m_1370;
    int m_1374;
    int m_1378;
    int m_137c;
    int m_1380;
    int m_1384;
    int m_1388;
    int m_138c;
    int m_1390;
    int m_1394;
    int m_1398;
    int m_139c;
    int m_13a0;
    int m_13a4;
    int m_13a8;
    int m_13ac;
    int m_13b0;
    int m_13b4;
    int m_13b8;
    int m_13bc;
    int m_13c0;
    int m_13c4;
    int m_13c8;
    int m_13cc;
    int m_13d0;
    int m_13d4;
    int m_13d8;
    int m_13dc;
    int m_13e0;
    int m_13e4;
    int m_13e8;
    int m_13ec;
    int m_13f0;
    int m_13f4;
    int m_13f8;
    int m_13fc;
    int m_1400;
    int m_1404;
    int m_1408;
    int m_140c;
    int m_1410;
    int m_1414;
    int m_1418;
    int m_141c;
    int m_1420;
    int m_1424;
    int m_1428;
    int m_142c;
    int m_1430;
    int m_1434;
    int m_1438;
    int m_143c;
    int m_1440;
    int m_1444;
    int m_1448;
    int m_144c;
    int m_1450;
    int m_1454;
    int m_1458;
    int m_145c;
    int m_1460;
    int m_1464;
    int m_1468;
    int m_146c;
    int m_1470;
    int m_1474;
    int m_1478;
    int m_147c;
    int m_1480;
    int m_1484;
    int m_1488;
    int m_148c;
    int m_1490;
    int m_1494;
    int m_1498;
    int m_149c;
    int m_14a0;
    int m_14a4;
    int m_14a8;
    int m_14ac;
    int m_14b0;
    int m_14b4;
    int m_14b8;
    int m_14bc;
    int m_14c0;
    int m_14c4;
    int m_14c8;
    int m_14cc;
    int m_14d0;
    int m_14d4;
    int m_14d8;
    int m_14dc;
    int m_14e0;
    int m_14e4;
    int m_14e8;
    int m_14ec;
    int m_14f0;
    int m_14f4;
    int m_14f8;
    int m_14fc;
    int m_1500;
    int m_1504;
    int m_1508;
    int m_150c;
    int m_1510;
    int m_1514;
    int m_1518;
    int m_151c;
    int m_1520;
    int m_1524;
    int m_1528;
    int m_152c;
    int m_1530;
    int m_1534;
    int m_1538;
    int m_153c;
    int m_1540;
    int m_1544;
    int m_1548;
    int m_154c;
    int m_1550;
    int m_1554;
    int m_1558;
    int m_155c;
    int m_1560;
    int m_1564;
    int m_1568;
    int m_156c;
    int m_1570;
    int m_1574;
    int m_1578;
    int m_157c;
    int m_1580;
    int m_1584;
    int m_1588;
    int m_158c;
    int m_1590;
    int m_1594;
    int m_1598;
    int m_159c;
    int m_15a0;
    int m_15a4;
    int m_15a8;
    int m_15ac;
    int m_15b0;
    int m_15b4;
    int m_15b8;
    int m_15bc;
    int m_15c0;
    int m_15c4;
    int m_15c8;
    int m_15cc;
    int m_15d0;
    int m_15d4;
    int m_15d8;
    int m_15dc;
    int m_15e0;
    int m_15e4;
    int m_15e8;
    int m_15ec;
    int m_15f0;
    int m_15f4;
    int m_15f8;
    int m_15fc;
    int m_1600;
    int m_1604;
    int m_1608;
    int m_160c;
    int m_1610;
    int m_1614;
    int m_1618;
    int m_161c;
    int m_1620;
    int m_1624;
    int m_1628;
    int m_162c;
    int m_1630;
    int m_1634;
    int m_1638;
    int m_163c;
    int m_1640;
    int m_1644;
    int m_1648;
    int m_164c;
    int m_1650;
    int m_1654;
    int m_1658;
    int m_165c;
    int m_1660;
    int m_1664;
    int m_1668;
    int m_166c;
    int m_1670;
    int m_1674;
    int m_1678;
    int m_167c;
    int m_1680;
    int m_1684;
    int m_1688;
    int m_168c;
    int m_1690;
    int m_1694;
    int m_1698;
    int m_169c;
    int m_16a0;
    int m_16a4;
    int m_16a8;
    int m_16ac;
    int m_16b0;
    int m_16b4;
    int m_16b8;
    int m_16bc;
    int m_16c0;
    int m_16c4;
    int m_16c8;
    int m_16cc;
    int m_16d0;
    int m_16d4;
    int m_16d8;
    int m_16dc;
    int m_16e0;
    int m_16e4;
    int m_16e8;
    int m_16ec;
    int m_16f0;
    int m_16f4;
    int m_16f8;
    int m_16fc;
    int m_1700;
    int m_1704;
    int m_1708;
    int m_170c;
    int m_1710;
    int m_1714;
    int m_1718;
    int m_171c;
    int m_1720;
    int m_1724;
    int m_1728;
    int m_172c;
    int m_1730;
    int m_1734;
    int m_1738;
    int m_173c;
    int m_1740;
    int m_1744;
    int m_1748;
    int m_174c;
    int m_1750;
    int m_1754;
    int m_1758;
    int m_175c;
    int m_1760;
    int m_1764;
    int m_1768;
    int m_176c;
    int m_1770;
    int m_1774;
    int m_1778;
    int m_177c;
    int m_1780;
    int m_1784;
    int m_1788;
    int m_178c;
    int m_1790;
    int m_1794;
    int m_1798;
    int m_179c;
    int m_17a0;
    int m_17a4;
    int m_17a8;
    int m_17ac;
    int m_17b0;
    int m_17b4;
    int m_17b8;
    int m_17bc;
    int m_17c0;
    int m_17c4;
    int m_17c8;
    int m_17cc;
    int m_17d0;
    int m_17d4;
    int m_17d8;
    int m_17dc;
    int m_17e0;
    int m_17e4;
    int m_17e8;
    int m_17ec;
    int m_17f0;
    int m_17f4;
    int m_17f8;
    int m_17fc;
    int m_1800;
    int m_1804;
    int m_1808;
    int m_180c;
    int m_1810;
    int m_1814;
    int m_1818;
    int m_181c;
    int m_1820;
    int m_1824;
    int m_1828;
    int m_182c;
    int m_1830;
    int m_1834;
    int m_1838;
    int m_183c;
    int m_1840;
    int m_1844;
    int m_1848;
    int m_184c;
    int m_1850;
    int m_1854;
    int m_1858;
    int m_185c;
    int m_1860;
    int m_1864;
    int m_1868;
    int m_186c;
    int m_1870;
    int m_1874;
    int m_1878;
    int m_187c;
    int m_1880;
    int m_1884;
    int m_1888;
    int m_188c;
    int m_1890;
    int m_1894;
    int m_1898;
    int m_189c;
    int m_18a0;
    int m_18a4;
    int m_18a8;
    int m_18ac;
    int m_18b0;
    int m_18b4;
    int m_18b8;
    int m_18bc;
    int m_18c0;
    int m_18c4;
    int m_18c8;
    int m_18cc;
    int m_18d0;
    int m_18d4;
    int m_18d8;
    int m_18dc;
    int m_18e0;
    int m_18e4;
    int m_18e8;
    int m_18ec;
    int m_18f0;
    int m_18f4;
    int m_18f8;
    int m_18fc;
    int m_1900;
    int m_1904;
    int m_1908;
    int m_190c;
    int m_1910;
    int m_1914;
    int m_1918;
    int m_191c;
    int m_1920;
    int m_1924;
    int m_1928;
    int m_192c;
    int m_1930;
    int m_1934;
    int m_1938;
    int m_193c;
    int m_1940;
    int m_1944;
    int m_1948;
    int m_194c;
    int m_1950;
    int m_1954;
    int m_1958;
    int m_195c;
    int m_1960;
    int m_1964;
    int m_1968;
    int m_196c;
    int m_1970;
    int m_1974;
    int m_1978;
    int m_197c;
    int m_1980;
    int m_1984;
    int m_1988;
    int m_198c;
    int m_1990;
    int m_1994;
    int m_1998;
    int m_199c;
    int m_19a0;
    int m_19a4;
    int m_19a8;
    int m_19ac;
    int m_19b0;
    int m_19b4;
    int m_19b8;
    int m_19bc;
    int m_19c0;
    int m_19c4;
    int m_19c8;
    int m_19cc;
    int m_19d0;
    int m_19d4;
    int m_19d8;
    int m_19dc;
    int m_19e0;
    int m_19e4;
    int m_19e8;
    int m_19ec;
    int m_19f0;
    int m_19f4;
    int m_19f8;
    int m_19fc;
    int m_1a00;
    int m_1a04;
    int m_1a08;
    int m_1a0c;
    int m_1a10;
    int m_1a14;
    int m_1a18;
    int m_1a1c;
    int m_1a20;
    int m_1a24;
    int m_1a28;
    int m_1a2c;
    int m_1a30;
    int m_1a34;
    int m_1a38;
    int m_1a3c;
    int m_1a40;
    int m_1a44;
    int m_1a48;
    int m_1a4c;
    int m_1a50;
    int m_1a54;
    int m_1a58;
    int m_1a5c;
    int m_1a60;
    int m_1a64;
    int m_1a68;
    int m_1a6c;
    int m_1a70;
    int m_1a74;
    int m_1a78;
    int m_1a7c;
    int m_1a80;
    int m_1a84;
    int m_1a88;
    int m_1a8c;
    int m_1a90;
    int m_1a94;
    int m_1a98;
    int m_1a9c;
    int m_1aa0;
    int m_1aa4;
    int m_1aa8;
    int m_1aac;
    int m_1ab0;
    int m_1ab4;
    int m_1ab8;
    int m_1abc;
    int m_1ac0;
    int m_1ac4;
    int m_1ac8;
    int m_1acc;
    int m_1ad0;
    int m_1ad4;
    int m_1ad8;
    int m_1adc;
    int m_1ae0;
    int m_1ae4;
    int m_1ae8;
    int m_1aec;
    int m_1af0;
    int m_1af4;
    int m_1af8;
    int m_1afc;
    int m_1b00;
    int m_1b04;
    int m_1b08;
    int m_1b0c;
    int m_1b10;
    int m_1b14;
    int m_1b18;
    int m_1b1c;
    int m_1b20;
    int m_1b24;
    int m_1b28;
    int m_1b2c;
    int m_1b30;
    int m_1b34;
    int m_1b38;
    int m_1b3c;
    int m_1b40;
    int m_1b44;
    int m_1b48;
    int m_1b4c;
    int m_1b50;
    int m_1b54;
    int m_1b58;
    int m_1b5c;
    int m_1b60;
    int m_1b64;
    int m_1b68;
    int m_1b6c;
    int m_1b70;
    int m_1b74;
    int m_1b78;
    int m_1b7c;
    int m_1b80;
    int m_1b84;
    int m_1b88;
    int m_1b8c;
    unsigned char m_1b90;
    unsigned char m_1b91;

    void HasResourceWithLookupValueOne(unsigned int* out);
    void Controls_SetActionMapping(int index, int flags, unsigned char state);
    int Controls_GetMouseButton(int index, int flags);
    bool HandleInput(int key);
};

// @fnv 0x00a251e0
bool InputHandler::HandleInput(int key)
{
    unsigned int v = 0;
    int i;

    if (key != -1)
        this->m_1b8c = key;
    this->HasResourceWithLookupValueOne(&v);
    if (v != 0)
    {
        this->Controls_SetActionMapping(this->m_1b8c, 0, (unsigned char)v);
        this->m_1b90 = 0;
        this->m_1b91 = 1;
        return true;
    }
    for (i = 1; i <= 3; i++)
    {
        if (this->Controls_GetMouseButton(i, 1))
        {
            v = i;
            this->Controls_SetActionMapping(this->m_1b8c, 1, (unsigned char)i);
            this->m_1b90 = 0;
            this->m_1b91 = 1;
            return true;
        }
    }
    this->m_1b91 = 0;
    this->m_1b90 = 1;
    return false;
}

class SpawnedObject
{
  public:
    virtual void __stdcall v00();
    virtual void __stdcall v04();
    virtual void __stdcall v08();
    virtual void __stdcall v0C();
    virtual void __stdcall v10(int a0, void* a1, void* a2, int a3);
    virtual void __stdcall v14();
    virtual void __stdcall v18();
    virtual void __stdcall v1C();
    virtual void __stdcall v20();
};

struct FUN_00a252d0_cls
{
    int unk00;
    unsigned int m_flags;
    SpawnedObject* m_08;
    SpawnedObject* m_0C[0x18e8 / 4];
    int m_18F4;

    void SetEnabled(unsigned char enable);
};

void __cdecl FUN_00ec61c0(void* dst, int value, unsigned int size);
void DIEnumDevicesCallback();

// @fnv 0x00a252d0
void FUN_00a252d0_cls::SetEnabled(unsigned char enable)
{
    if (enable != 0)
    {
        m_flags |= 1;
        m_08->v10(0, (void*)DIEnumDevicesCallback, this, 1);
        if (m_18F4 == 0)
        {
            m_flags &= 0xfffffffe;
        }
        return;
    }
    for (int i = 0; i < m_18F4; i++)
    {
        m_0C[i]->v20();
        m_0C[i]->v08();
    }
    m_flags &= 0xfffffffe;
    m_18F4 = 0;
    FUN_00ec61c0((char*)this + 0x34, 0, 0x500);
}

struct FUN_00a25810_Target
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
};

struct FUN_00a25810_Class
{
    void ResetTargetState();
};

extern "C" void __stdcall XInputManager_KillRumbles(int, unsigned short*);

// If the byte at offset 0x1b88 is set, clears fields 0x0c and 0x20 of the target at 0x1b80 and calls FUN_00ee820a with a zeroed two-short struct.
// @fnv 0x00a25810
void FUN_00a25810_Class::ResetTargetState()
{
    if (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0x1b88))
    {
        struct Values
        {
            unsigned short m_00;
            unsigned short m_04;
        };

        Values zeroValues;
        zeroValues.m_00 = 0;
        zeroValues.m_04 = 0;

        FUN_00a25810_Target* target = *reinterpret_cast<FUN_00a25810_Target**>(reinterpret_cast<char*>(this) + 0x1b80);

        target->m_0c = 0;
        target->m_20 = 0;
        XInputManager_KillRumbles(0, &zeroValues.m_00);
    }
}

// FUN_00a25870 - returns the flag byte stored in the global at 0x011f3630.
// The module is an unoptimised (/Od) build, so even this one-liner keeps the
// full frame: push ebp / mov ebp,esp / mov al,[g] / pop ebp / ret.
extern unsigned char DAT_011f3630;

// @fnv 0x00a25870
// src: GUESS 0x00a25870 (confidence: low)
unsigned char Runtime_GetDAT011f3630()
{
    return DAT_011f3630;
}

void* __cdecl _fnv_zlib_memset(void* dst, int val, unsigned int size);
struct InputPair
{
    int unk00;
    int unk04;
};
struct FUN_00a259b0
{
    unsigned char keys[4];
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char buf08[0x1c];
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    unsigned char unk84;
    unsigned char unk85;
    unsigned char unk86;
    unsigned char unk87;
    unsigned char unk88;
    unsigned char unk89;
    unsigned char unk8a;
    unsigned char unk8b;
    unsigned char buf8c[0x320];
    InputPair unk3ac;
    int unk3b4;
    unsigned char buf3b8[0x13ec0];
    int unk14278;
    FUN_00a259b0();
};

// Zeroes the object's buffers and key array, then sets default flag and index fields to their initial values.
// @fnv 0x00a259b0
// pdb: XGamerProfile::ReadSettings | XGamerProfile.obj | retail, object-file run extension, low
// pdb note: debug build links it to XGamerProfile::XGamerProfile
// pdb params: apData, awSize
// pdb locals: ffloat, bbool, pdifficultySetting, pdata, uint, pkillcamSetting, iint, psetting
FUN_00a259b0::FUN_00a259b0()
{
    int i;
    InputPair& pair = unk3ac;
    pair.unk00 = 0;
    pair.unk04 = 0;
    for (i = 0; i < 4; i++)
        keys[i] = 0;
    unk68 = 0;
    unk04 = 0;
    _fnv_zlib_memset(buf08, 0, 0x1c);
    unk24 = 0;
    unk50 = 0;
    unk6c = 0;
    unk70 = 0;
    unk64 = 0;
    unk74 = 1;
    unk78 = 1;
    unk80 = -1;
    unk7c = -1;
    unk84 = 1;
    unk85 = 1;
    unk86 = 0;
    unk87 = 1;
    unk88 = 0;
    _fnv_zlib_memset(buf3b8, 0, 0x13ec0);
    _fnv_zlib_memset(buf8c, 0, 0x320);
    unk14278 = 0;
    unk3b4 = 0;
}

struct FUN_00a25bc0_Class
{
    void nullsub_313();
};

// @fnv 0x00a25bc0
// src: COMMUNITY 0x00a25bc0
void FUN_00a25bc0_Class::nullsub_313()
{}

struct FUN_00a25bd0_cls
{
    int unk00;
    void nullsub_312();
};

// @fnv 0x00a25bd0
// src: COMMUNITY 0x00a25bd0
void FUN_00a25bd0_cls::nullsub_312()
{}

struct S
{
    void nullsub_311();
};
// @fnv 0x00a25be0
// src: COMMUNITY 0x00a25be0
void S::nullsub_311()
{}

extern int* DAT_011f63a8;
extern int DAT_011f3638;
extern int DAT_011f363c;
extern int DAT_01202800;

struct S_00a25c80_Class
{
    int m_00;
    unsigned char m_04;
    unsigned char m_05;
    unsigned char m_06;
    unsigned char m_07;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int m_50;
    int m_54;
    int m_58;
    int m_5c;
    int m_60;
    int m_64;
    int m_68;
    unsigned char m_6c;
    unsigned char m_6d;
    unsigned char m_6e;
    unsigned char m_6f;
    unsigned char m_70;
    unsigned char m_71;
    unsigned char m_72;
    unsigned char m_73;
    unsigned char m_74;
    unsigned char m_75;
    unsigned char m_76;
    unsigned char m_77;
    unsigned char m_78;
    unsigned char m_79;
    unsigned char m_7a;
    unsigned char m_7b;
    unsigned char m_7c;
    unsigned char m_7d;
    unsigned char m_7e;
    unsigned char m_7f;
    unsigned char m_80;
    unsigned char m_81;
    unsigned char m_82;
    unsigned char m_83;
    unsigned char m_84;
    unsigned char m_85;
    unsigned char m_86;
    unsigned char m_87;
    void ProcessAndReturnValue_00a25c80();
};

// @fnv 0x00a25c80
// src: GUESS 0x00a25c80 (confidence: low)
void S_00a25c80_Class::ProcessAndReturnValue_00a25c80()
{
    if (!(*(reinterpret_cast<unsigned char*>(this) + this->m_68) != 0 &&
          *(reinterpret_cast<unsigned char*>(this) + 4) != 0 &&
          reinterpret_cast<FUN_00a26010_Class*>(this)->return_1_3() != 0))
    {
        return;
    }
    {
        int* unused = DAT_011f63a8;
        if (this->m_87 == 0)
        {
            int* p = ((int*)&DAT_011f3638) ? &DAT_011f363c : (DAT_01202800 = 0, &DAT_01202800);
            if (*p != 0)
            {
                int* q = ((int*)&DAT_011f3638) ? &DAT_011f363c : (DAT_01202800 = 0, &DAT_01202800);
                (void)q;
            }
        }
    }
}

struct FUN_00a25d30_Class
{
    void nullsub_310();
};

// @fnv 0x00a25d30
// src: COMMUNITY 0x00a25d30
void FUN_00a25d30_Class::nullsub_310()
{}

struct FUN_00a25d40_cls
{
    int unk00;
    void nullsub_309();
};

// @fnv 0x00a25d40
// src: COMMUNITY 0x00a25d40
void FUN_00a25d40_cls::nullsub_309()
{}

struct FUN_00a25d90_cls
{
    int m_00;
    void nullsub_305();
};

// @fnv 0x00a25d90
// src: COMMUNITY 0x00a25d90
void FUN_00a25d90_cls::nullsub_305()
{}

struct FUN_00a25db0_cls
{
    int unk00;
    void nullsub_297();
};

// @fnv 0x00a25db0
// src: COMMUNITY 0x00a25db0
void FUN_00a25db0_cls::nullsub_297()
{}

struct FUN_00a25de0_Class
{
    void nullsub_301();
};

// @fnv 0x00a25de0
// src: COMMUNITY 0x00a25de0
void FUN_00a25de0_Class::nullsub_301()
{}

struct FUN_00a25df0_cls
{
    int unk00;
    void nullsub_300();
};

// @fnv 0x00a25df0
// src: COMMUNITY 0x00a25df0
void FUN_00a25df0_cls::nullsub_300()
{}

void __cdecl FUN_00ec44d0(int a, int b, int c);

class FUN_00a25f60_cls
{
  public:
    void UpdateFields_00a25f60(int* p1, int* p2, int p3, int p4);
};

// @fnv 0x00a25f60
// src: GUESS 0x00a25f60 (confidence: low)
void FUN_00a25f60_cls::UpdateFields_00a25f60(int* p1, int* p2, int aiArg, int aiDelta)
{
    int value = *p1;
    FUN_00ec44d0(value, aiArg, aiDelta);
    *p2 = *p2 + aiDelta;
    *p1 = *p1 + aiDelta;
}

struct FUN_00a26300_Class
{
    void nullsub_298();
};

// @fnv 0x00a26300
// src: COMMUNITY 0x00a26300
void FUN_00a26300_Class::nullsub_298()
{}

struct FUN_00a26410_arg
{
    unsigned int m_00;
    unsigned int m_04;
};

struct FUN_00a26a50_Class
{
    unsigned short UpdateState_00a26a50(FUN_00a26410_arg* a, unsigned int b);
};

struct FUN_00a26410_cls : FUN_00a26a50_Class
{
    unsigned short ClampOrDispatchValue(FUN_00a26410_arg* a, unsigned int b);
};

// @fnv 0x00a26410
unsigned short FUN_00a26410_cls::ClampOrDispatchValue(FUN_00a26410_arg* a, unsigned int uiValue)
{
    unsigned short value = 0;
    unsigned int unk08;
    unsigned int unk0c;
    switch (a->m_04)
    {
    case 0:
        value = (unsigned short)(a->m_00 > 0xffff ? 0xffff : a->m_00);
        break;
    case 1:
        value = this->UpdateState_00a26a50(a, uiValue);
        break;
    }
    return value;
}

struct FUN_00a26520_Class
{
    void UpdateWaveChannel(int a, short* b, int c);
};

void __stdcall XInputManager_KillRumbles(int a, short* b);

struct TwoShorts
{
    short x;
    short y;
};

// If a >= 1, reads two shorts via UpdateWaveChannel for indices 0 and 1, then passes them to FUN_00ee820a with the object's first int.
// @fnv 0x00a269f0
void FUN_00a269f0_Class::ReadTwoShorts(int a)
{
    if (a >= 1)
    {
        TwoShorts s = {0, 0};
        ((FUN_00a26520_Class*)this)->UpdateWaveChannel(0, &s.x, a);
        ((FUN_00a26520_Class*)this)->UpdateWaveChannel(1, &s.x, a);
        XInputManager_KillRumbles(*(int*)this, &s.x);
    }
}

extern const double DAT_01023128;
extern const double DAT_01011590;

double __cdecl FUN_00eca060(double v);

struct FUN_00a26a50_cls
{
    unsigned short UpdateState_00a26a50(unsigned int* p, unsigned int angle);
};

// Computes a scaled value from *p and angle, then returns *p when angle mod 360 is in [0,180), otherwise 0.
// @fnv 0x00a26a50
// src: GUESS 0x00a26a50 (confidence: low)
unsigned short FUN_00a26a50_cls::UpdateState_00a26a50(unsigned int* puiValue, unsigned int angle)
{
    unsigned short usResult;
    usResult = (unsigned short)((double)*puiValue * (FUN_00eca060((double)angle * DAT_01023128) + DAT_01012070) /
                                DAT_01011590);
    int iRemainder = angle % 360;
    if (iRemainder >= 0 && iRemainder < 180)
    {
        usResult = *(unsigned short*)puiValue;
    }
    else
    {
        usResult = 0;
    }
    return usResult;
}

struct Scratch
{
    unsigned int packetNumber;
    unsigned short buttons;
    unsigned char leftTrigger, rightTrigger;
    short leftX, leftY, rightX, rightY;
};
extern Scratch DAT_011f35a8;
extern Scratch DAT_011f35b8;
int __stdcall XInputGetState_009f996e(int user, Scratch* state);

struct PollingDevice
{
    virtual long __stdcall QueryInterface() = 0;
    virtual long __stdcall AddRef() = 0;
    virtual long __stdcall Release() = 0;
    virtual long __stdcall GetCapabilities() = 0;
    virtual long __stdcall EnumObjects() = 0;
    virtual long __stdcall GetProperty() = 0;
    virtual long __stdcall SetProperty() = 0;
    virtual long __stdcall Acquire() = 0;
    virtual long __stdcall Unacquire() = 0;
    virtual long __stdcall GetDeviceState(unsigned int size, void* state) = 0;
    virtual long __stdcall GetDeviceData() = 0;
    virtual long __stdcall SetDataFormat() = 0;
    virtual long __stdcall SetEventNotification() = 0;
    virtual long __stdcall SetCooperativeLevel() = 0;
    virtual long __stdcall GetObjectInfo() = 0;
    virtual long __stdcall GetDeviceInfo() = 0;
    virtual long __stdcall RunControlPanel() = 0;
    virtual long __stdcall Initialize() = 0;
    virtual long __stdcall CreateEffect() = 0;
    virtual long __stdcall EnumEffects() = 0;
    virtual long __stdcall GetEffectInfo() = 0;
    virtual long __stdcall GetForceFeedbackState() = 0;
    virtual long __stdcall SendForceFeedbackCommand() = 0;
    virtual long __stdcall EnumCreatedEffectObjects() = 0;
    virtual long __stdcall Escape() = 0;
    virtual long __stdcall Poll() = 0;
};
struct DeviceStatePair
{
    unsigned char current[80];
    unsigned char previous[80];
};
struct InputPoller : InputHandler
{
    void Controls_UpdateValues();
};
// @fnv 0x00a23010
// src: COMMUNITY 0x00a23010
void InputPoller::Controls_UpdateValues()
{
    int i;
    long result;
    DAT_011f35b8 = DAT_011f35a8;
    if (XInputGetState_009f996e(0, &DAT_011f35a8) == 0 && *(unsigned char*)&m_0000 == 0)
        DAT_011f35c8 = true;
    else
        DAT_011f35c8 = false;
    for (i = 0; i < m_18f4; i++)
    {
        _memmove(reinterpret_cast<DeviceStatePair*>(&m_0034)[i].previous,
                 reinterpret_cast<DeviceStatePair*>(&m_0034)[i].current, 80);
        result = reinterpret_cast<PollingDevice**>(&m_000c)[i]->Acquire();
        if (result == 0 || result == 1)
        {
            reinterpret_cast<PollingDevice**>(&m_000c)[i]->Poll();
            reinterpret_cast<PollingDevice**>(&m_000c)[i]->GetDeviceState(
                80, reinterpret_cast<DeviceStatePair*>(&m_0034)[i].current);
        }
        else
        {
            FUN_00ec61c0(reinterpret_cast<DeviceStatePair*>(&m_0034)[i].current, 0, 80);
        }
    }
    if (m_002c)
    {
        _memmove(&m_19f8, &m_18f8, 256);
        result = reinterpret_cast<PollingDevice*>(m_002c)->Acquire();
        if (result == 0 || result == 1)
        {
            reinterpret_cast<PollingDevice*>(m_002c)->Poll();
            reinterpret_cast<PollingDevice*>(m_002c)->GetDeviceState(256, &m_18f8);
        }
        else
        {
            FUN_00ec61c0(&m_18f8, 0, 256);
        }
    }
    if (m_0030)
    {
        _memmove(&m_1b38, &m_1b24, 20);
        FUN_00ec61c0(&m_1b58, 0, 8);
        result = reinterpret_cast<PollingDevice*>(m_0030)->Acquire();
        if (result == 0 || result == 1)
        {
            reinterpret_cast<PollingDevice*>(m_0030)->Poll();
            reinterpret_cast<PollingDevice*>(m_0030)->GetDeviceState(20, &m_1b24);
        }
        else
        {
            FUN_00ec61c0(&m_1b24, 0, 20);
        }
        reinterpret_cast<FnvEmpty_00a232c0*>(this)->nullsub_1();
    }
}

struct RumbleEvent
{
    unsigned int time;
    int value;
    int a;
    int b;
    unsigned char state;
    int next;
    int unk18;
    int prev;
    int unk20;
};
struct EventQueue
{
    int unk00;
    int unk04;
    int unk08;
    int countA;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int countB;
    void Add(int, RumbleEvent*);
};
struct EventMemory
{
    void* Allocate(unsigned int);
};
extern EventMemory _g_memoryManager;
extern "C" void* __cdecl fnv_zlib_memset(void*, int, unsigned int);
extern "C" void __stdcall XInputManager_KillRumbles(int, unsigned short*);
struct Controller
{
    int unk0000;
    int unk0004;
    int unk0008;
    int unk000c;
    int unk0010;
    int unk0014;
    int unk0018;
    int unk001c;
    int unk0020;
    int unk0024;
    int unk0028;
    int unk002c;
    int unk0030;
    int unk0034;
    int unk0038;
    int unk003c;
    int unk0040;
    int unk0044;
    int unk0048;
    int unk004c;
    int unk0050;
    int unk0054;
    int unk0058;
    int unk005c;
    int unk0060;
    int unk0064;
    int unk0068;
    int unk006c;
    int unk0070;
    int unk0074;
    int unk0078;
    int unk007c;
    int unk0080;
    int unk0084;
    int unk0088;
    int unk008c;
    int unk0090;
    int unk0094;
    int unk0098;
    int unk009c;
    int unk00a0;
    int unk00a4;
    int unk00a8;
    int unk00ac;
    int unk00b0;
    int unk00b4;
    int unk00b8;
    int unk00bc;
    int unk00c0;
    int unk00c4;
    int unk00c8;
    int unk00cc;
    int unk00d0;
    int unk00d4;
    int unk00d8;
    int unk00dc;
    int unk00e0;
    int unk00e4;
    int unk00e8;
    int unk00ec;
    int unk00f0;
    int unk00f4;
    int unk00f8;
    int unk00fc;
    int unk0100;
    int unk0104;
    int unk0108;
    int unk010c;
    int unk0110;
    int unk0114;
    int unk0118;
    int unk011c;
    int unk0120;
    int unk0124;
    int unk0128;
    int unk012c;
    int unk0130;
    int unk0134;
    int unk0138;
    int unk013c;
    int unk0140;
    int unk0144;
    int unk0148;
    int unk014c;
    int unk0150;
    int unk0154;
    int unk0158;
    int unk015c;
    int unk0160;
    int unk0164;
    int unk0168;
    int unk016c;
    int unk0170;
    int unk0174;
    int unk0178;
    int unk017c;
    int unk0180;
    int unk0184;
    int unk0188;
    int unk018c;
    int unk0190;
    int unk0194;
    int unk0198;
    int unk019c;
    int unk01a0;
    int unk01a4;
    int unk01a8;
    int unk01ac;
    int unk01b0;
    int unk01b4;
    int unk01b8;
    int unk01bc;
    int unk01c0;
    int unk01c4;
    int unk01c8;
    int unk01cc;
    int unk01d0;
    int unk01d4;
    int unk01d8;
    int unk01dc;
    int unk01e0;
    int unk01e4;
    int unk01e8;
    int unk01ec;
    int unk01f0;
    int unk01f4;
    int unk01f8;
    int unk01fc;
    int unk0200;
    int unk0204;
    int unk0208;
    int unk020c;
    int unk0210;
    int unk0214;
    int unk0218;
    int unk021c;
    int unk0220;
    int unk0224;
    int unk0228;
    int unk022c;
    int unk0230;
    int unk0234;
    int unk0238;
    int unk023c;
    int unk0240;
    int unk0244;
    int unk0248;
    int unk024c;
    int unk0250;
    int unk0254;
    int unk0258;
    int unk025c;
    int unk0260;
    int unk0264;
    int unk0268;
    int unk026c;
    int unk0270;
    int unk0274;
    int unk0278;
    int unk027c;
    int unk0280;
    int unk0284;
    int unk0288;
    int unk028c;
    int unk0290;
    int unk0294;
    int unk0298;
    int unk029c;
    int unk02a0;
    int unk02a4;
    int unk02a8;
    int unk02ac;
    int unk02b0;
    int unk02b4;
    int unk02b8;
    int unk02bc;
    int unk02c0;
    int unk02c4;
    int unk02c8;
    int unk02cc;
    int unk02d0;
    int unk02d4;
    int unk02d8;
    int unk02dc;
    int unk02e0;
    int unk02e4;
    int unk02e8;
    int unk02ec;
    int unk02f0;
    int unk02f4;
    int unk02f8;
    int unk02fc;
    int unk0300;
    int unk0304;
    int unk0308;
    int unk030c;
    int unk0310;
    int unk0314;
    int unk0318;
    int unk031c;
    int unk0320;
    int unk0324;
    int unk0328;
    int unk032c;
    int unk0330;
    int unk0334;
    int unk0338;
    int unk033c;
    int unk0340;
    int unk0344;
    int unk0348;
    int unk034c;
    int unk0350;
    int unk0354;
    int unk0358;
    int unk035c;
    int unk0360;
    int unk0364;
    int unk0368;
    int unk036c;
    int unk0370;
    int unk0374;
    int unk0378;
    int unk037c;
    int unk0380;
    int unk0384;
    int unk0388;
    int unk038c;
    int unk0390;
    int unk0394;
    int unk0398;
    int unk039c;
    int unk03a0;
    int unk03a4;
    int unk03a8;
    int unk03ac;
    int unk03b0;
    int unk03b4;
    int unk03b8;
    int unk03bc;
    int unk03c0;
    int unk03c4;
    int unk03c8;
    int unk03cc;
    int unk03d0;
    int unk03d4;
    int unk03d8;
    int unk03dc;
    int unk03e0;
    int unk03e4;
    int unk03e8;
    int unk03ec;
    int unk03f0;
    int unk03f4;
    int unk03f8;
    int unk03fc;
    int unk0400;
    int unk0404;
    int unk0408;
    int unk040c;
    int unk0410;
    int unk0414;
    int unk0418;
    int unk041c;
    int unk0420;
    int unk0424;
    int unk0428;
    int unk042c;
    int unk0430;
    int unk0434;
    int unk0438;
    int unk043c;
    int unk0440;
    int unk0444;
    int unk0448;
    int unk044c;
    int unk0450;
    int unk0454;
    int unk0458;
    int unk045c;
    int unk0460;
    int unk0464;
    int unk0468;
    int unk046c;
    int unk0470;
    int unk0474;
    int unk0478;
    int unk047c;
    int unk0480;
    int unk0484;
    int unk0488;
    int unk048c;
    int unk0490;
    int unk0494;
    int unk0498;
    int unk049c;
    int unk04a0;
    int unk04a4;
    int unk04a8;
    int unk04ac;
    int unk04b0;
    int unk04b4;
    int unk04b8;
    int unk04bc;
    int unk04c0;
    int unk04c4;
    int unk04c8;
    int unk04cc;
    int unk04d0;
    int unk04d4;
    int unk04d8;
    int unk04dc;
    int unk04e0;
    int unk04e4;
    int unk04e8;
    int unk04ec;
    int unk04f0;
    int unk04f4;
    int unk04f8;
    int unk04fc;
    int unk0500;
    int unk0504;
    int unk0508;
    int unk050c;
    int unk0510;
    int unk0514;
    int unk0518;
    int unk051c;
    int unk0520;
    int unk0524;
    int unk0528;
    int unk052c;
    int unk0530;
    int unk0534;
    int unk0538;
    int unk053c;
    int unk0540;
    int unk0544;
    int unk0548;
    int unk054c;
    int unk0550;
    int unk0554;
    int unk0558;
    int unk055c;
    int unk0560;
    int unk0564;
    int unk0568;
    int unk056c;
    int unk0570;
    int unk0574;
    int unk0578;
    int unk057c;
    int unk0580;
    int unk0584;
    int unk0588;
    int unk058c;
    int unk0590;
    int unk0594;
    int unk0598;
    int unk059c;
    int unk05a0;
    int unk05a4;
    int unk05a8;
    int unk05ac;
    int unk05b0;
    int unk05b4;
    int unk05b8;
    int unk05bc;
    int unk05c0;
    int unk05c4;
    int unk05c8;
    int unk05cc;
    int unk05d0;
    int unk05d4;
    int unk05d8;
    int unk05dc;
    int unk05e0;
    int unk05e4;
    int unk05e8;
    int unk05ec;
    int unk05f0;
    int unk05f4;
    int unk05f8;
    int unk05fc;
    int unk0600;
    int unk0604;
    int unk0608;
    int unk060c;
    int unk0610;
    int unk0614;
    int unk0618;
    int unk061c;
    int unk0620;
    int unk0624;
    int unk0628;
    int unk062c;
    int unk0630;
    int unk0634;
    int unk0638;
    int unk063c;
    int unk0640;
    int unk0644;
    int unk0648;
    int unk064c;
    int unk0650;
    int unk0654;
    int unk0658;
    int unk065c;
    int unk0660;
    int unk0664;
    int unk0668;
    int unk066c;
    int unk0670;
    int unk0674;
    int unk0678;
    int unk067c;
    int unk0680;
    int unk0684;
    int unk0688;
    int unk068c;
    int unk0690;
    int unk0694;
    int unk0698;
    int unk069c;
    int unk06a0;
    int unk06a4;
    int unk06a8;
    int unk06ac;
    int unk06b0;
    int unk06b4;
    int unk06b8;
    int unk06bc;
    int unk06c0;
    int unk06c4;
    int unk06c8;
    int unk06cc;
    int unk06d0;
    int unk06d4;
    int unk06d8;
    int unk06dc;
    int unk06e0;
    int unk06e4;
    int unk06e8;
    int unk06ec;
    int unk06f0;
    int unk06f4;
    int unk06f8;
    int unk06fc;
    int unk0700;
    int unk0704;
    int unk0708;
    int unk070c;
    int unk0710;
    int unk0714;
    int unk0718;
    int unk071c;
    int unk0720;
    int unk0724;
    int unk0728;
    int unk072c;
    int unk0730;
    int unk0734;
    int unk0738;
    int unk073c;
    int unk0740;
    int unk0744;
    int unk0748;
    int unk074c;
    int unk0750;
    int unk0754;
    int unk0758;
    int unk075c;
    int unk0760;
    int unk0764;
    int unk0768;
    int unk076c;
    int unk0770;
    int unk0774;
    int unk0778;
    int unk077c;
    int unk0780;
    int unk0784;
    int unk0788;
    int unk078c;
    int unk0790;
    int unk0794;
    int unk0798;
    int unk079c;
    int unk07a0;
    int unk07a4;
    int unk07a8;
    int unk07ac;
    int unk07b0;
    int unk07b4;
    int unk07b8;
    int unk07bc;
    int unk07c0;
    int unk07c4;
    int unk07c8;
    int unk07cc;
    int unk07d0;
    int unk07d4;
    int unk07d8;
    int unk07dc;
    int unk07e0;
    int unk07e4;
    int unk07e8;
    int unk07ec;
    int unk07f0;
    int unk07f4;
    int unk07f8;
    int unk07fc;
    int unk0800;
    int unk0804;
    int unk0808;
    int unk080c;
    int unk0810;
    int unk0814;
    int unk0818;
    int unk081c;
    int unk0820;
    int unk0824;
    int unk0828;
    int unk082c;
    int unk0830;
    int unk0834;
    int unk0838;
    int unk083c;
    int unk0840;
    int unk0844;
    int unk0848;
    int unk084c;
    int unk0850;
    int unk0854;
    int unk0858;
    int unk085c;
    int unk0860;
    int unk0864;
    int unk0868;
    int unk086c;
    int unk0870;
    int unk0874;
    int unk0878;
    int unk087c;
    int unk0880;
    int unk0884;
    int unk0888;
    int unk088c;
    int unk0890;
    int unk0894;
    int unk0898;
    int unk089c;
    int unk08a0;
    int unk08a4;
    int unk08a8;
    int unk08ac;
    int unk08b0;
    int unk08b4;
    int unk08b8;
    int unk08bc;
    int unk08c0;
    int unk08c4;
    int unk08c8;
    int unk08cc;
    int unk08d0;
    int unk08d4;
    int unk08d8;
    int unk08dc;
    int unk08e0;
    int unk08e4;
    int unk08e8;
    int unk08ec;
    int unk08f0;
    int unk08f4;
    int unk08f8;
    int unk08fc;
    int unk0900;
    int unk0904;
    int unk0908;
    int unk090c;
    int unk0910;
    int unk0914;
    int unk0918;
    int unk091c;
    int unk0920;
    int unk0924;
    int unk0928;
    int unk092c;
    int unk0930;
    int unk0934;
    int unk0938;
    int unk093c;
    int unk0940;
    int unk0944;
    int unk0948;
    int unk094c;
    int unk0950;
    int unk0954;
    int unk0958;
    int unk095c;
    int unk0960;
    int unk0964;
    int unk0968;
    int unk096c;
    int unk0970;
    int unk0974;
    int unk0978;
    int unk097c;
    int unk0980;
    int unk0984;
    int unk0988;
    int unk098c;
    int unk0990;
    int unk0994;
    int unk0998;
    int unk099c;
    int unk09a0;
    int unk09a4;
    int unk09a8;
    int unk09ac;
    int unk09b0;
    int unk09b4;
    int unk09b8;
    int unk09bc;
    int unk09c0;
    int unk09c4;
    int unk09c8;
    int unk09cc;
    int unk09d0;
    int unk09d4;
    int unk09d8;
    int unk09dc;
    int unk09e0;
    int unk09e4;
    int unk09e8;
    int unk09ec;
    int unk09f0;
    int unk09f4;
    int unk09f8;
    int unk09fc;
    int unk0a00;
    int unk0a04;
    int unk0a08;
    int unk0a0c;
    int unk0a10;
    int unk0a14;
    int unk0a18;
    int unk0a1c;
    int unk0a20;
    int unk0a24;
    int unk0a28;
    int unk0a2c;
    int unk0a30;
    int unk0a34;
    int unk0a38;
    int unk0a3c;
    int unk0a40;
    int unk0a44;
    int unk0a48;
    int unk0a4c;
    int unk0a50;
    int unk0a54;
    int unk0a58;
    int unk0a5c;
    int unk0a60;
    int unk0a64;
    int unk0a68;
    int unk0a6c;
    int unk0a70;
    int unk0a74;
    int unk0a78;
    int unk0a7c;
    int unk0a80;
    int unk0a84;
    int unk0a88;
    int unk0a8c;
    int unk0a90;
    int unk0a94;
    int unk0a98;
    int unk0a9c;
    int unk0aa0;
    int unk0aa4;
    int unk0aa8;
    int unk0aac;
    int unk0ab0;
    int unk0ab4;
    int unk0ab8;
    int unk0abc;
    int unk0ac0;
    int unk0ac4;
    int unk0ac8;
    int unk0acc;
    int unk0ad0;
    int unk0ad4;
    int unk0ad8;
    int unk0adc;
    int unk0ae0;
    int unk0ae4;
    int unk0ae8;
    int unk0aec;
    int unk0af0;
    int unk0af4;
    int unk0af8;
    int unk0afc;
    int unk0b00;
    int unk0b04;
    int unk0b08;
    int unk0b0c;
    int unk0b10;
    int unk0b14;
    int unk0b18;
    int unk0b1c;
    int unk0b20;
    int unk0b24;
    int unk0b28;
    int unk0b2c;
    int unk0b30;
    int unk0b34;
    int unk0b38;
    int unk0b3c;
    int unk0b40;
    int unk0b44;
    int unk0b48;
    int unk0b4c;
    int unk0b50;
    int unk0b54;
    int unk0b58;
    int unk0b5c;
    int unk0b60;
    int unk0b64;
    int unk0b68;
    int unk0b6c;
    int unk0b70;
    int unk0b74;
    int unk0b78;
    int unk0b7c;
    int unk0b80;
    int unk0b84;
    int unk0b88;
    int unk0b8c;
    int unk0b90;
    int unk0b94;
    int unk0b98;
    int unk0b9c;
    int unk0ba0;
    int unk0ba4;
    int unk0ba8;
    int unk0bac;
    int unk0bb0;
    int unk0bb4;
    int unk0bb8;
    int unk0bbc;
    int unk0bc0;
    int unk0bc4;
    int unk0bc8;
    int unk0bcc;
    int unk0bd0;
    int unk0bd4;
    int unk0bd8;
    int unk0bdc;
    int unk0be0;
    int unk0be4;
    int unk0be8;
    int unk0bec;
    int unk0bf0;
    int unk0bf4;
    int unk0bf8;
    int unk0bfc;
    int unk0c00;
    int unk0c04;
    int unk0c08;
    int unk0c0c;
    int unk0c10;
    int unk0c14;
    int unk0c18;
    int unk0c1c;
    int unk0c20;
    int unk0c24;
    int unk0c28;
    int unk0c2c;
    int unk0c30;
    int unk0c34;
    int unk0c38;
    int unk0c3c;
    int unk0c40;
    int unk0c44;
    int unk0c48;
    int unk0c4c;
    int unk0c50;
    int unk0c54;
    int unk0c58;
    int unk0c5c;
    int unk0c60;
    int unk0c64;
    int unk0c68;
    int unk0c6c;
    int unk0c70;
    int unk0c74;
    int unk0c78;
    int unk0c7c;
    int unk0c80;
    int unk0c84;
    int unk0c88;
    int unk0c8c;
    int unk0c90;
    int unk0c94;
    int unk0c98;
    int unk0c9c;
    int unk0ca0;
    int unk0ca4;
    int unk0ca8;
    int unk0cac;
    int unk0cb0;
    int unk0cb4;
    int unk0cb8;
    int unk0cbc;
    int unk0cc0;
    int unk0cc4;
    int unk0cc8;
    int unk0ccc;
    int unk0cd0;
    int unk0cd4;
    int unk0cd8;
    int unk0cdc;
    int unk0ce0;
    int unk0ce4;
    int unk0ce8;
    int unk0cec;
    int unk0cf0;
    int unk0cf4;
    int unk0cf8;
    int unk0cfc;
    int unk0d00;
    int unk0d04;
    int unk0d08;
    int unk0d0c;
    int unk0d10;
    int unk0d14;
    int unk0d18;
    int unk0d1c;
    int unk0d20;
    int unk0d24;
    int unk0d28;
    int unk0d2c;
    int unk0d30;
    int unk0d34;
    int unk0d38;
    int unk0d3c;
    int unk0d40;
    int unk0d44;
    int unk0d48;
    int unk0d4c;
    int unk0d50;
    int unk0d54;
    int unk0d58;
    int unk0d5c;
    int unk0d60;
    int unk0d64;
    int unk0d68;
    int unk0d6c;
    int unk0d70;
    int unk0d74;
    int unk0d78;
    int unk0d7c;
    int unk0d80;
    int unk0d84;
    int unk0d88;
    int unk0d8c;
    int unk0d90;
    int unk0d94;
    int unk0d98;
    int unk0d9c;
    int unk0da0;
    int unk0da4;
    int unk0da8;
    int unk0dac;
    int unk0db0;
    int unk0db4;
    int unk0db8;
    int unk0dbc;
    int unk0dc0;
    int unk0dc4;
    int unk0dc8;
    int unk0dcc;
    int unk0dd0;
    int unk0dd4;
    int unk0dd8;
    int unk0ddc;
    int unk0de0;
    int unk0de4;
    int unk0de8;
    int unk0dec;
    int unk0df0;
    int unk0df4;
    int unk0df8;
    int unk0dfc;
    int unk0e00;
    int unk0e04;
    int unk0e08;
    int unk0e0c;
    int unk0e10;
    int unk0e14;
    int unk0e18;
    int unk0e1c;
    int unk0e20;
    int unk0e24;
    int unk0e28;
    int unk0e2c;
    int unk0e30;
    int unk0e34;
    int unk0e38;
    int unk0e3c;
    int unk0e40;
    int unk0e44;
    int unk0e48;
    int unk0e4c;
    int unk0e50;
    int unk0e54;
    int unk0e58;
    int unk0e5c;
    int unk0e60;
    int unk0e64;
    int unk0e68;
    int unk0e6c;
    int unk0e70;
    int unk0e74;
    int unk0e78;
    int unk0e7c;
    int unk0e80;
    int unk0e84;
    int unk0e88;
    int unk0e8c;
    int unk0e90;
    int unk0e94;
    int unk0e98;
    int unk0e9c;
    int unk0ea0;
    int unk0ea4;
    int unk0ea8;
    int unk0eac;
    int unk0eb0;
    int unk0eb4;
    int unk0eb8;
    int unk0ebc;
    int unk0ec0;
    int unk0ec4;
    int unk0ec8;
    int unk0ecc;
    int unk0ed0;
    int unk0ed4;
    int unk0ed8;
    int unk0edc;
    int unk0ee0;
    int unk0ee4;
    int unk0ee8;
    int unk0eec;
    int unk0ef0;
    int unk0ef4;
    int unk0ef8;
    int unk0efc;
    int unk0f00;
    int unk0f04;
    int unk0f08;
    int unk0f0c;
    int unk0f10;
    int unk0f14;
    int unk0f18;
    int unk0f1c;
    int unk0f20;
    int unk0f24;
    int unk0f28;
    int unk0f2c;
    int unk0f30;
    int unk0f34;
    int unk0f38;
    int unk0f3c;
    int unk0f40;
    int unk0f44;
    int unk0f48;
    int unk0f4c;
    int unk0f50;
    int unk0f54;
    int unk0f58;
    int unk0f5c;
    int unk0f60;
    int unk0f64;
    int unk0f68;
    int unk0f6c;
    int unk0f70;
    int unk0f74;
    int unk0f78;
    int unk0f7c;
    int unk0f80;
    int unk0f84;
    int unk0f88;
    int unk0f8c;
    int unk0f90;
    int unk0f94;
    int unk0f98;
    int unk0f9c;
    int unk0fa0;
    int unk0fa4;
    int unk0fa8;
    int unk0fac;
    int unk0fb0;
    int unk0fb4;
    int unk0fb8;
    int unk0fbc;
    int unk0fc0;
    int unk0fc4;
    int unk0fc8;
    int unk0fcc;
    int unk0fd0;
    int unk0fd4;
    int unk0fd8;
    int unk0fdc;
    int unk0fe0;
    int unk0fe4;
    int unk0fe8;
    int unk0fec;
    int unk0ff0;
    int unk0ff4;
    int unk0ff8;
    int unk0ffc;
    int unk1000;
    int unk1004;
    int unk1008;
    int unk100c;
    int unk1010;
    int unk1014;
    int unk1018;
    int unk101c;
    int unk1020;
    int unk1024;
    int unk1028;
    int unk102c;
    int unk1030;
    int unk1034;
    int unk1038;
    int unk103c;
    int unk1040;
    int unk1044;
    int unk1048;
    int unk104c;
    int unk1050;
    int unk1054;
    int unk1058;
    int unk105c;
    int unk1060;
    int unk1064;
    int unk1068;
    int unk106c;
    int unk1070;
    int unk1074;
    int unk1078;
    int unk107c;
    int unk1080;
    int unk1084;
    int unk1088;
    int unk108c;
    int unk1090;
    int unk1094;
    int unk1098;
    int unk109c;
    int unk10a0;
    int unk10a4;
    int unk10a8;
    int unk10ac;
    int unk10b0;
    int unk10b4;
    int unk10b8;
    int unk10bc;
    int unk10c0;
    int unk10c4;
    int unk10c8;
    int unk10cc;
    int unk10d0;
    int unk10d4;
    int unk10d8;
    int unk10dc;
    int unk10e0;
    int unk10e4;
    int unk10e8;
    int unk10ec;
    int unk10f0;
    int unk10f4;
    int unk10f8;
    int unk10fc;
    int unk1100;
    int unk1104;
    int unk1108;
    int unk110c;
    int unk1110;
    int unk1114;
    int unk1118;
    int unk111c;
    int unk1120;
    int unk1124;
    int unk1128;
    int unk112c;
    int unk1130;
    int unk1134;
    int unk1138;
    int unk113c;
    int unk1140;
    int unk1144;
    int unk1148;
    int unk114c;
    int unk1150;
    int unk1154;
    int unk1158;
    int unk115c;
    int unk1160;
    int unk1164;
    int unk1168;
    int unk116c;
    int unk1170;
    int unk1174;
    int unk1178;
    int unk117c;
    int unk1180;
    int unk1184;
    int unk1188;
    int unk118c;
    int unk1190;
    int unk1194;
    int unk1198;
    int unk119c;
    int unk11a0;
    int unk11a4;
    int unk11a8;
    int unk11ac;
    int unk11b0;
    int unk11b4;
    int unk11b8;
    int unk11bc;
    int unk11c0;
    int unk11c4;
    int unk11c8;
    int unk11cc;
    int unk11d0;
    int unk11d4;
    int unk11d8;
    int unk11dc;
    int unk11e0;
    int unk11e4;
    int unk11e8;
    int unk11ec;
    int unk11f0;
    int unk11f4;
    int unk11f8;
    int unk11fc;
    int unk1200;
    int unk1204;
    int unk1208;
    int unk120c;
    int unk1210;
    int unk1214;
    int unk1218;
    int unk121c;
    int unk1220;
    int unk1224;
    int unk1228;
    int unk122c;
    int unk1230;
    int unk1234;
    int unk1238;
    int unk123c;
    int unk1240;
    int unk1244;
    int unk1248;
    int unk124c;
    int unk1250;
    int unk1254;
    int unk1258;
    int unk125c;
    int unk1260;
    int unk1264;
    int unk1268;
    int unk126c;
    int unk1270;
    int unk1274;
    int unk1278;
    int unk127c;
    int unk1280;
    int unk1284;
    int unk1288;
    int unk128c;
    int unk1290;
    int unk1294;
    int unk1298;
    int unk129c;
    int unk12a0;
    int unk12a4;
    int unk12a8;
    int unk12ac;
    int unk12b0;
    int unk12b4;
    int unk12b8;
    int unk12bc;
    int unk12c0;
    int unk12c4;
    int unk12c8;
    int unk12cc;
    int unk12d0;
    int unk12d4;
    int unk12d8;
    int unk12dc;
    int unk12e0;
    int unk12e4;
    int unk12e8;
    int unk12ec;
    int unk12f0;
    int unk12f4;
    int unk12f8;
    int unk12fc;
    int unk1300;
    int unk1304;
    int unk1308;
    int unk130c;
    int unk1310;
    int unk1314;
    int unk1318;
    int unk131c;
    int unk1320;
    int unk1324;
    int unk1328;
    int unk132c;
    int unk1330;
    int unk1334;
    int unk1338;
    int unk133c;
    int unk1340;
    int unk1344;
    int unk1348;
    int unk134c;
    int unk1350;
    int unk1354;
    int unk1358;
    int unk135c;
    int unk1360;
    int unk1364;
    int unk1368;
    int unk136c;
    int unk1370;
    int unk1374;
    int unk1378;
    int unk137c;
    int unk1380;
    int unk1384;
    int unk1388;
    int unk138c;
    int unk1390;
    int unk1394;
    int unk1398;
    int unk139c;
    int unk13a0;
    int unk13a4;
    int unk13a8;
    int unk13ac;
    int unk13b0;
    int unk13b4;
    int unk13b8;
    int unk13bc;
    int unk13c0;
    int unk13c4;
    int unk13c8;
    int unk13cc;
    int unk13d0;
    int unk13d4;
    int unk13d8;
    int unk13dc;
    int unk13e0;
    int unk13e4;
    int unk13e8;
    int unk13ec;
    int unk13f0;
    int unk13f4;
    int unk13f8;
    int unk13fc;
    int unk1400;
    int unk1404;
    int unk1408;
    int unk140c;
    int unk1410;
    int unk1414;
    int unk1418;
    int unk141c;
    int unk1420;
    int unk1424;
    int unk1428;
    int unk142c;
    int unk1430;
    int unk1434;
    int unk1438;
    int unk143c;
    int unk1440;
    int unk1444;
    int unk1448;
    int unk144c;
    int unk1450;
    int unk1454;
    int unk1458;
    int unk145c;
    int unk1460;
    int unk1464;
    int unk1468;
    int unk146c;
    int unk1470;
    int unk1474;
    int unk1478;
    int unk147c;
    int unk1480;
    int unk1484;
    int unk1488;
    int unk148c;
    int unk1490;
    int unk1494;
    int unk1498;
    int unk149c;
    int unk14a0;
    int unk14a4;
    int unk14a8;
    int unk14ac;
    int unk14b0;
    int unk14b4;
    int unk14b8;
    int unk14bc;
    int unk14c0;
    int unk14c4;
    int unk14c8;
    int unk14cc;
    int unk14d0;
    int unk14d4;
    int unk14d8;
    int unk14dc;
    int unk14e0;
    int unk14e4;
    int unk14e8;
    int unk14ec;
    int unk14f0;
    int unk14f4;
    int unk14f8;
    int unk14fc;
    int unk1500;
    int unk1504;
    int unk1508;
    int unk150c;
    int unk1510;
    int unk1514;
    int unk1518;
    int unk151c;
    int unk1520;
    int unk1524;
    int unk1528;
    int unk152c;
    int unk1530;
    int unk1534;
    int unk1538;
    int unk153c;
    int unk1540;
    int unk1544;
    int unk1548;
    int unk154c;
    int unk1550;
    int unk1554;
    int unk1558;
    int unk155c;
    int unk1560;
    int unk1564;
    int unk1568;
    int unk156c;
    int unk1570;
    int unk1574;
    int unk1578;
    int unk157c;
    int unk1580;
    int unk1584;
    int unk1588;
    int unk158c;
    int unk1590;
    int unk1594;
    int unk1598;
    int unk159c;
    int unk15a0;
    int unk15a4;
    int unk15a8;
    int unk15ac;
    int unk15b0;
    int unk15b4;
    int unk15b8;
    int unk15bc;
    int unk15c0;
    int unk15c4;
    int unk15c8;
    int unk15cc;
    int unk15d0;
    int unk15d4;
    int unk15d8;
    int unk15dc;
    int unk15e0;
    int unk15e4;
    int unk15e8;
    int unk15ec;
    int unk15f0;
    int unk15f4;
    int unk15f8;
    int unk15fc;
    int unk1600;
    int unk1604;
    int unk1608;
    int unk160c;
    int unk1610;
    int unk1614;
    int unk1618;
    int unk161c;
    int unk1620;
    int unk1624;
    int unk1628;
    int unk162c;
    int unk1630;
    int unk1634;
    int unk1638;
    int unk163c;
    int unk1640;
    int unk1644;
    int unk1648;
    int unk164c;
    int unk1650;
    int unk1654;
    int unk1658;
    int unk165c;
    int unk1660;
    int unk1664;
    int unk1668;
    int unk166c;
    int unk1670;
    int unk1674;
    int unk1678;
    int unk167c;
    int unk1680;
    int unk1684;
    int unk1688;
    int unk168c;
    int unk1690;
    int unk1694;
    int unk1698;
    int unk169c;
    int unk16a0;
    int unk16a4;
    int unk16a8;
    int unk16ac;
    int unk16b0;
    int unk16b4;
    int unk16b8;
    int unk16bc;
    int unk16c0;
    int unk16c4;
    int unk16c8;
    int unk16cc;
    int unk16d0;
    int unk16d4;
    int unk16d8;
    int unk16dc;
    int unk16e0;
    int unk16e4;
    int unk16e8;
    int unk16ec;
    int unk16f0;
    int unk16f4;
    int unk16f8;
    int unk16fc;
    int unk1700;
    int unk1704;
    int unk1708;
    int unk170c;
    int unk1710;
    int unk1714;
    int unk1718;
    int unk171c;
    int unk1720;
    int unk1724;
    int unk1728;
    int unk172c;
    int unk1730;
    int unk1734;
    int unk1738;
    int unk173c;
    int unk1740;
    int unk1744;
    int unk1748;
    int unk174c;
    int unk1750;
    int unk1754;
    int unk1758;
    int unk175c;
    int unk1760;
    int unk1764;
    int unk1768;
    int unk176c;
    int unk1770;
    int unk1774;
    int unk1778;
    int unk177c;
    int unk1780;
    int unk1784;
    int unk1788;
    int unk178c;
    int unk1790;
    int unk1794;
    int unk1798;
    int unk179c;
    int unk17a0;
    int unk17a4;
    int unk17a8;
    int unk17ac;
    int unk17b0;
    int unk17b4;
    int unk17b8;
    int unk17bc;
    int unk17c0;
    int unk17c4;
    int unk17c8;
    int unk17cc;
    int unk17d0;
    int unk17d4;
    int unk17d8;
    int unk17dc;
    int unk17e0;
    int unk17e4;
    int unk17e8;
    int unk17ec;
    int unk17f0;
    int unk17f4;
    int unk17f8;
    int unk17fc;
    int unk1800;
    int unk1804;
    int unk1808;
    int unk180c;
    int unk1810;
    int unk1814;
    int unk1818;
    int unk181c;
    int unk1820;
    int unk1824;
    int unk1828;
    int unk182c;
    int unk1830;
    int unk1834;
    int unk1838;
    int unk183c;
    int unk1840;
    int unk1844;
    int unk1848;
    int unk184c;
    int unk1850;
    int unk1854;
    int unk1858;
    int unk185c;
    int unk1860;
    int unk1864;
    int unk1868;
    int unk186c;
    int unk1870;
    int unk1874;
    int unk1878;
    int unk187c;
    int unk1880;
    int unk1884;
    int unk1888;
    int unk188c;
    int unk1890;
    int unk1894;
    int unk1898;
    int unk189c;
    int unk18a0;
    int unk18a4;
    int unk18a8;
    int unk18ac;
    int unk18b0;
    int unk18b4;
    int unk18b8;
    int unk18bc;
    int unk18c0;
    int unk18c4;
    int unk18c8;
    int unk18cc;
    int unk18d0;
    int unk18d4;
    int unk18d8;
    int unk18dc;
    int unk18e0;
    int unk18e4;
    int unk18e8;
    int unk18ec;
    int unk18f0;
    int unk18f4;
    int unk18f8;
    int unk18fc;
    int unk1900;
    int unk1904;
    int unk1908;
    int unk190c;
    int unk1910;
    int unk1914;
    int unk1918;
    int unk191c;
    int unk1920;
    int unk1924;
    int unk1928;
    int unk192c;
    int unk1930;
    int unk1934;
    int unk1938;
    int unk193c;
    int unk1940;
    int unk1944;
    int unk1948;
    int unk194c;
    int unk1950;
    int unk1954;
    int unk1958;
    int unk195c;
    int unk1960;
    int unk1964;
    int unk1968;
    int unk196c;
    int unk1970;
    int unk1974;
    int unk1978;
    int unk197c;
    int unk1980;
    int unk1984;
    int unk1988;
    int unk198c;
    int unk1990;
    int unk1994;
    int unk1998;
    int unk199c;
    int unk19a0;
    int unk19a4;
    int unk19a8;
    int unk19ac;
    int unk19b0;
    int unk19b4;
    int unk19b8;
    int unk19bc;
    int unk19c0;
    int unk19c4;
    int unk19c8;
    int unk19cc;
    int unk19d0;
    int unk19d4;
    int unk19d8;
    int unk19dc;
    int unk19e0;
    int unk19e4;
    int unk19e8;
    int unk19ec;
    int unk19f0;
    int unk19f4;
    int unk19f8;
    int unk19fc;
    int unk1a00;
    int unk1a04;
    int unk1a08;
    int unk1a0c;
    int unk1a10;
    int unk1a14;
    int unk1a18;
    int unk1a1c;
    int unk1a20;
    int unk1a24;
    int unk1a28;
    int unk1a2c;
    int unk1a30;
    int unk1a34;
    int unk1a38;
    int unk1a3c;
    int unk1a40;
    int unk1a44;
    int unk1a48;
    int unk1a4c;
    int unk1a50;
    int unk1a54;
    int unk1a58;
    int unk1a5c;
    int unk1a60;
    int unk1a64;
    int unk1a68;
    int unk1a6c;
    int unk1a70;
    int unk1a74;
    int unk1a78;
    int unk1a7c;
    int unk1a80;
    int unk1a84;
    int unk1a88;
    int unk1a8c;
    int unk1a90;
    int unk1a94;
    int unk1a98;
    int unk1a9c;
    int unk1aa0;
    int unk1aa4;
    int unk1aa8;
    int unk1aac;
    int unk1ab0;
    int unk1ab4;
    int unk1ab8;
    int unk1abc;
    int unk1ac0;
    int unk1ac4;
    int unk1ac8;
    int unk1acc;
    int unk1ad0;
    int unk1ad4;
    int unk1ad8;
    int unk1adc;
    int unk1ae0;
    int unk1ae4;
    int unk1ae8;
    int unk1aec;
    int unk1af0;
    int unk1af4;
    int unk1af8;
    int unk1afc;
    int unk1b00;
    int unk1b04;
    int unk1b08;
    int unk1b0c;
    int unk1b10;
    int unk1b14;
    int unk1b18;
    int unk1b1c;
    int unk1b20;
    int unk1b24;
    int unk1b28;
    int unk1b2c;
    int unk1b30;
    int unk1b34;
    int unk1b38;
    int unk1b3c;
    int unk1b40;
    int unk1b44;
    int unk1b48;
    int unk1b4c;
    int unk1b50;
    int unk1b54;
    int unk1b58;
    int unk1b5c;
    int unk1b60;
    int unk1b64;
    int unk1b68;
    int unk1b6c;
    int unk1b70;
    int unk1b74;
    int unk1b78;
    int unk1b7c;
    EventQueue* queue;
    int unk1b84;
    unsigned char enabled;
    void Controls_Rumble(float leftMotor, float rightMotor, int timeInMillis, int iWavelength, int aRumblePattern, unsigned char abAlternate, bool bOverride);
};
// If enabled and (when forced or the queue is empty) allocates a RumbleEvent, fills it from the arguments, adds it to the queue twice, and sends the motor speeds.
// @fnv 0x00a255b0
// src: XBOX_PDB 0x00a255b0
// pdb: Controls::Rumble | XControls.obj | debug, upstream name already matches, high
// pdb params: leftMotor, rightMotor, timeInMillis, iWavelength, aRumblePattern, abAlternate, bOverride
void Controller::Controls_Rumble(float leftMotor, float rightMotor, int timeInMillis, int iWavelength, int aRumblePattern, unsigned char abAlternate, bool bOverride)
{
    if (!enabled)
        return;
    if (!bOverride)
    {
        EventQueue* InvokeFifthVirtualFunction = queue;
        if (InvokeFifthVirtualFunction->countA + InvokeFifthVirtualFunction->countB)
            return;
    }
    unsigned int size = 36;
    void* memory = _g_memoryManager.Allocate(size);
    RumbleEvent* event3 = memory ? (fnv_zlib_memset(memory, 0, size), (RumbleEvent*)memory) : 0;
    event3->a = timeInMillis;
    event3->b = iWavelength;
    event3->value = aRumblePattern;
    event3->state = abAlternate;
    event3->next = 0;
    event3->prev = 0;
    event3->time = (unsigned int)(rightMotor * 65535.0);
    queue->Add(1, event3);
    event3->time = (unsigned int)(leftMotor * 65535.0);
    queue->Add(0, event3);
    unsigned short motors5[2];
    motors5[0] = (unsigned short)leftMotor > 1 ? 65535 : (unsigned short)(leftMotor * 65535.0);
    motors5[1] = (unsigned short)rightMotor > 1 ? 65535 : (unsigned short)(rightMotor * 65535.0);
    XInputManager_KillRumbles(0, motors5);
}

int __cdecl FUN_00ec68e4(const char* name, unsigned int a1);

class FUN_00a261a0_cls
{
  public:
    int XGamerProfile_GetContentBit(unsigned int cCode);
};

// @fnv 0x00a261a0
// src: XBOX_PDB 0x00a261a0
// pdb: XGamerProfile::GetContentBit | XGamerProfile.obj | retail, string-set bridge, high
// pdb params: cCode
// pdb locals: codes, i
int FUN_00a261a0_cls::XGamerProfile_GetContentBit(unsigned int cCode)
{
    const char* names[4];
    names[0] = "Classic";
    names[1] = "Tribal";
    names[2] = "Caravan";
    names[3] = "Mercenary";

    unsigned int i = 0;
    for (; i < 4; i++)
    {
        const char* name = names[i];
        if (FUN_00ec68e4(name, cCode) == 0)
        {
            break;
        }
        else
        {
        }
    }
    if (i == 4)
    {
        return 0;
    }
    return 1 << i;
}

struct WaveConfig
{
    unsigned int amplitude;
    int mode;
    unsigned int unk08;
    unsigned int period;
    unsigned char inverted;
};
struct WaveState
{
    unsigned int duration;
    int unk04;
    int unk08;
    unsigned int elapsed;
    int unk10;
};
struct WaveController
{
    int unk00;
    WaveConfig* firstConfig;
    WaveConfig* secondConfig;
    WaveState first;
    WaveState second;
    void UpdateWaveChannel(int channel, short* output, unsigned int delta);
};
// @fnv 0x00a26520
void WaveController::UpdateWaveChannel(int channel, short* output, unsigned int delta)
{
    WaveState* state3 = 0;
    WaveConfig* config = 0;
    unsigned short value = 0;
    if (channel == 0)
    {
        state3 = &first;
        config = firstConfig;
    }
    else
    {
        state3 = &second;
        config = secondConfig;
    }
    if (state3->duration)
    {
        state3->elapsed += delta;
        if (state3->elapsed >= state3->duration)
        {
            state3 = &second;
            state3->duration = 0;
            state3->elapsed = 0;
            state3 = &first;
            state3->duration = 0;
            state3->elapsed = 0;
            output[0] = 0;
            output[1] = 0;
        }
        else
        {
            float half = config->period / 2.0;
            float phase = (float)(state3->elapsed % config->period);
            switch (config->mode)
            {
            case 3:
                if (channel == 0 || !config->inverted)
                {
                    if (phase < half)
                        value = (unsigned short)(config->amplitude * (phase / half));
                    else
                        value = (unsigned short)(config->amplitude * ((phase - half) / half));
                }
                else
                {
                    if (phase < half)
                        value = (unsigned short)(config->amplitude * (1 - phase / half));
                    else
                        value = (unsigned short)(config->amplitude * (1 - (phase - half) / half));
                }
                break;
            case 2:
                if (channel == 0 || !config->inverted)
                {
                    if (state3->elapsed < half)
                        value = (unsigned short)(config->amplitude * (phase / half));
                    else
                        value = (unsigned short)(config->amplitude * (1 - (phase - half) / half));
                }
                else
                {
                    if (state3->elapsed < half)
                        value = (unsigned short)(config->amplitude * (1 - phase / half));
                    else
                        value = (unsigned short)(config->amplitude * (phase - half / half));
                }
            case 1:
                if (channel == 0 || !config->inverted)
                {
                    if (phase > half)
                        value = (short)config->amplitude;
                    else
                        value = 0;
                }
                else
                {
                    if (phase > half)
                        value = 0;
                    else
                        value = (short)config->amplitude;
                }
                break;
            default:
                if (channel == 0)
                    value = (short)config->amplitude;
                else
                    value = (short)config->amplitude;
                break;
            }
            if (channel == 0)
                output[0] = value;
            else
                output[1] = value;
        }
    }
}

void SettingT_INIPrefSettingCollection_InitCollection();
namespace a260 {
extern SettingCollectionList<Setting>* DAT_011f35a0;
}
class RedeemedContentA26
{
  public:
    bool XGamerProfile_IsCodeRedeemed(unsigned int cCode);
};
// Looks up the uiRedeemedContent:GamePlay setting and returns whether its value has a bit in the mask from FUN_00a261a0(a1); false if not found.
// @fnv 0x00a26020
// src: XBOX_PDB 0x00a26020
// pdb: XGamerProfile::IsCodeRedeemed | XGamerProfile.obj | retail, upstream name already matches, high
// pdb params: cCode
// pdb locals: pContent
bool RedeemedContentA26::XGamerProfile_IsCodeRedeemed(unsigned int cCode)
{
    int unk20;
    int uiMask2;
    int unk0c;
    int unk1c;
    int unk10;
    int unk24;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingCollectionList<Setting>* pForm;
    pForm = a260::DAT_011f35a0;
    Setting* r;
    r = 0;
    pForm->Get("uiRedeemedContent:GamePlay", r);
    Setting* pSetting3;
    pSetting3 = r;
    {
        unsigned int unk08;
        return pSetting3 ? (unk08 = ((FUN_00a261a0_cls*)this)->XGamerProfile_GetContentBit(cCode), (*reinterpret_cast<unsigned int*>(&pSetting3->uValue) & unk08) != 0)
                         : false;
    }
}

struct S_00a25fd0_Node
{
    void* m_00;
    S_00a25fd0_Node* m_04;
};

struct FUN_00a25fd0_class
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    int unkB8;
    int unkBC;
    int unkC0;
    int unkC4;
    int unkC8;
    int unkCC;
    int unkD0;
    int unkD4;
    int unkD8;
    int unkDC;
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
    int unkF0;
    int unkF4;
    int unkF8;
    int unkFC;
    int unk100;
    int unk104;
    int unk108;
    int unk10C;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    int unk128;
    int unk12C;
    int unk130;
    int unk134;
    int unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    int unk14C;
    int unk150;
    int unk154;
    int unk158;
    int unk15C;
    int unk160;
    int unk164;
    int unk168;
    int unk16C;
    int unk170;
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
    int unk184;
    int unk188;
    int unk18C;
    int unk190;
    int unk194;
    int unk198;
    int unk19C;
    int unk1A0;
    int unk1A4;
    int unk1A8;
    int unk1AC;
    int unk1B0;
    int unk1B4;
    int unk1B8;
    int unk1BC;
    int unk1C0;
    int unk1C4;
    int unk1C8;
    int unk1CC;
    int unk1D0;
    int unk1D4;
    int unk1D8;
    int unk1DC;
    int unk1E0;
    int unk1E4;
    int unk1E8;
    int unk1EC;
    int unk1F0;
    int unk1F4;
    int unk1F8;
    int unk1FC;
    int unk200;
    int unk204;
    int unk208;
    int unk20C;
    int unk210;
    int unk214;
    int unk218;
    int unk21C;
    int unk220;
    int unk224;
    int unk228;
    int unk22C;
    int unk230;
    int unk234;
    int unk238;
    int unk23C;
    int unk240;
    int unk244;
    int unk248;
    int unk24C;
    int unk250;
    int unk254;
    int unk258;
    int unk25C;
    int unk260;
    int unk264;
    int unk268;
    int unk26C;
    int unk270;
    int unk274;
    int unk278;
    int unk27C;
    int unk280;
    int unk284;
    int unk288;
    int unk28C;
    int unk290;
    int unk294;
    int unk298;
    int unk29C;
    int unk2A0;
    int unk2A4;
    int unk2A8;
    int unk2AC;
    int unk2B0;
    int unk2B4;
    int unk2B8;
    int unk2BC;
    int unk2C0;
    int unk2C4;
    int unk2C8;
    int unk2CC;
    int unk2D0;
    int unk2D4;
    int unk2D8;
    int unk2DC;
    int unk2E0;
    int unk2E4;
    int unk2E8;
    int unk2EC;
    int unk2F0;
    int unk2F4;
    int unk2F8;
    int unk2FC;
    int unk300;
    int unk304;
    int unk308;
    int unk30C;
    int unk310;
    int unk314;
    int unk318;
    int unk31C;
    int unk320;
    int unk324;
    int unk328;
    int unk32C;
    int unk330;
    int unk334;
    int unk338;
    int unk33C;
    int unk340;
    int unk344;
    int unk348;
    int unk34C;
    int unk350;
    int unk354;
    int unk358;
    int unk35C;
    int unk360;
    int unk364;
    int unk368;
    int unk36C;
    int unk370;
    int unk374;
    int unk378;
    int unk37C;
    int unk380;
    int unk384;
    int unk388;
    int unk38C;
    int unk390;
    int unk394;
    int unk398;
    int unk39C;
    int unk3A0;
    int unk3A4;
    int unk3A8;
    S_00a25fd0_Node m_3ac;
    bool WalkToListEndAndReturnTrue();
};

// Walks the linked list starting at m_3ac following m_04 until a null node or null m_00 is found, then returns true.
// @fnv 0x00a25fd0
// src: GUESS 0x00a25fd0 (confidence: low)
bool FUN_00a25fd0_class::WalkToListEndAndReturnTrue()
{
    S_00a25fd0_Node* p = &m_3ac;
    while (p != 0 && p->m_00 != 0)
    {
        void* t = p->m_00;
        if (1)
        {
        }
        if (1)
        {
        }
        p = p->m_04;
    }
    return true;
}

extern unsigned int DAT_011f35a0;
extern int DAT_01202800;

void SettingT_INIPrefSettingCollection_InitCollection();

class RedeemSettingOwner
{
  public:
    void Lookup(const char* name, unsigned int* out);
};

class FUN_00a26090_cls
{
  public:
    int XGamerProfile_RedeemCode(int cCode);
    int XGamerProfile_GetContentBit(int cCode);
};

// Looks up the uiRedeemedContent:GamePlay setting, ORs the result of FUN_00a261a0 into its second word, and returns whether that result was non-zero.
// @fnv 0x00a26090
// src: COMMUNITY 0x00a26090
// pdb: XGamerProfile::RedeemCode | XGamerProfile.obj | retail, upstream name already matches, high
// pdb params: cCode
// pdb locals: bit, pContent
int FUN_00a26090_cls::XGamerProfile_RedeemCode(int cCode)
{
    unsigned int unk0;
    unsigned int unk1;
    unsigned int unk2;
    unsigned int unk3;
    unsigned int unk4;
    unsigned int unk5;
    SettingT_INIPrefSettingCollection_InitCollection();
    unsigned int nu = DAT_011f35a0;
    unsigned int tau = 0;
    reinterpret_cast<RedeemSettingOwner*>(nu)->Lookup("uiRedeemedContent:GamePlay", &tau);
    unsigned int* mu = reinterpret_cast<unsigned int*>(tau);
    int changed = this->XGamerProfile_GetContentBit(cCode);
    {
        unsigned int* omi = mu != 0 ? mu + 1 : (DAT_01202800 = 0, (unsigned int*)&DAT_01202800);
        **(unsigned int* volatile*)&omi |= changed;
    }
    return changed != 0;
}

namespace fnv_00a26120 {
void SettingT_INIPrefSettingCollection_InitCollection();

struct ObjA_a26120
{
    void FindByKey(const char* s, unsigned int* out);
};
extern ObjA_a26120* DAT_011f35a0;
extern int DAT_01202800;

struct FUN_00a26120_cls
{
    unsigned int m_00;
    unsigned int XGamerProfile_GetContentBit(unsigned int cCode);
    void XGamerProfile_RevokeCode(unsigned int cCode);
};

// Looks up uiRedeemedContent:GamePlay and clears, in its second word, the bits returned by FUN_00a261a0(mask).
// @fnv 0x00a26120
// src: COMMUNITY 0x00a26120
// pdb: XGamerProfile::RevokeCode | XGamerProfile.obj | retail, upstream name already matches, high
// pdb params: cCode
// pdb locals: pContent
void FUN_00a26120_cls::XGamerProfile_RevokeCode(unsigned int cCode)
{
    unsigned int* p;
    unsigned int u1;
    unsigned int u2;
    unsigned int u3;
    {
        unsigned int out;
        ObjA_a26120* obj;

        SettingT_INIPrefSettingCollection_InitCollection();
        obj = DAT_011f35a0;
        out = 0;
        obj->FindByKey("uiRedeemedContent:GamePlay", &out);
        p = (unsigned int*)out;
        {
            unsigned int w1;
            unsigned int w2;
            unsigned int w3;
        }
    }
    {
        unsigned int* volatile t =
            (p != 0) ? (unsigned int*)((char*)p + 4) : (DAT_01202800 = 0, (unsigned int*)&DAT_01202800);
        *t &= ~this->XGamerProfile_GetContentBit(cCode);
    }
}
}  // namespace fnv_00a26120

#include <string.h>
extern int DAT_01100ee4;
extern int DAT_01100ef4;
extern int DAT_01100f04;
extern int DAT_01100f14;
extern int DAT_01100f24;
extern int DAT_01100f34;
struct ObjectInfo
{
    unsigned int size;
    int guid0, guid1, guid2, guid3;
    unsigned int offset;
    unsigned int type;
};
// Compares obj->guid0 against six known GUIDs to set bits in the first word of flags, then sets a bit from obj->type in the second word.
// @fnv 0x00a24a30
int __stdcall MatchObjectGuids(const ObjectInfo* obj, void* apFlags)
{
    unsigned int* flags = (unsigned int*)apFlags;
    if (memcmp(&obj->guid0, &DAT_01100ee4, 16) == 0)
        *flags |= 1;
    if (memcmp(&obj->guid0, &DAT_01100ef4, 16) == 0)
        *flags |= 2;
    if (memcmp(&obj->guid0, &DAT_01100f04, 16) == 0)
        *flags |= 4;
    if (memcmp(&obj->guid0, &DAT_01100f14, 16) == 0)
        *flags |= 8;
    if (memcmp(&obj->guid0, &DAT_01100f24, 16) == 0)
        *flags |= 16;
    if (memcmp(&obj->guid0, &DAT_01100f34, 16) == 0)
        *flags |= 32;
    flags++;
    if ((unsigned char)(obj->type & 0xff) & 0xc)
        *flags |= 1 << (unsigned short)((obj->type >> 8) & 0xffff);
    return 1;
}

// @fnv 0x00a25bb0
struct X
{
    void nullsub_314();
};
// src: COMMUNITY 0x00a25bb0
void X::nullsub_314()
{}

namespace fnv_00a26010 {
struct FUN_00a26010_Class
{
    char return_1_3();
};
// @fnv 0x00a26010
// src: COMMUNITY 0x00a26010
char FUN_00a26010_Class::return_1_3()
{
    int a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12;
    return 1;
}
}  // namespace fnv_00a26010

namespace fnv_00a22e10 {
#include <windows.h>
#include <stdio.h>
#include <string.h>

extern char DAT_01202fa0[];
extern char* DAT_011a2ff8;
extern const char* DAT_011a7e60[];

struct S_00a22e10_Cls
{
    unsigned int Controls_GetKeybind(unsigned int i);
    void Controls_SaveControls();
};

// Writes 28 control values from FUN_00a24f10 to the ini file at DAT_01202fa0 plus DAT_011a2ff8 under the Controls section.
// @fnv 0x00a22e10
// src: XBOX_PDB 0x00a22e10
// pdb: Controls::SaveControls | XControls.obj | retail, upstream name already matches, high
// pdb locals: data
void S_00a22e10_Cls::Controls_SaveControls()
{
    int i;
    char szPath[0x104];
    char buf[0x40];
    strcpy_s(szPath, 0x104, DAT_01202fa0);
    const char* dir = DAT_011a2ff8;
    strcat_s(szPath, 0x104, dir);
    for (i = 0; i < 0x1c; i++)
    {
        sprintf_s(buf, 0x40, "%08X", this->Controls_GetKeybind(i));
        WritePrivateProfileStringA("Controls", DAT_011a7e60[i], buf, szPath);
    }
}
}  // namespace fnv_00a22e10

extern unsigned char DAT_011f35ae;
extern unsigned char DAT_011f35af;
extern unsigned short DAT_011f35b4;
extern unsigned short DAT_011f35b6;

// @fnv 0x00a25410
// src: XBOX_PDB 0x00a25410
// pdb: Controls::GetIconForButton | XControls.obj | retail, object-file run extension, low
// pdb note: debug build links it to Controls::ClearUserAction
// pdb params: eButton, sIconOut, abGlow
// pdb locals: pctmp
void InputManager::Controls_ClearUserAction(int offset)
{
    for (int i = 0; i < 4; ++i)
    {
        if (reinterpret_cast<unsigned char*>(this)[i * 28 + offset + 0x1b94] == 0xff)
        {
            continue;
        }
        switch (i)
        {
        case 0:
            reinterpret_cast<unsigned char*>(
                this)[0x18f8 + reinterpret_cast<unsigned char*>(this)[i * 28 + offset + 0x1b94]] = 0;
            break;
        case 1:
            reinterpret_cast<unsigned char*>(
                this)[0x1b30 + reinterpret_cast<unsigned char*>(this)[i * 28 + offset + 0x1b94]] = 0;
            break;
        case 2:
            if (reinterpret_cast<unsigned char*>(this)[i * 28 + offset + 0x1b94] < 32)
            {
                reinterpret_cast<unsigned char*>(
                    this)[0x64 + reinterpret_cast<unsigned char*>(this)[i * 28 + offset + 0x1b94]] = 0;
            }
            else
            {
                reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(this) +
                                                0x54)[static_cast<unsigned short>(
                    (static_cast<unsigned int>(reinterpret_cast<unsigned char*>(this)[i * 28 + offset + 0x1b94]) >>
                     16) &
                    0xffff)] = 0;
            }
            break;
        }
    }
    DAT_011f35ae = 0;
    DAT_011f35af = 0;
    DAT_011f35b0 = 0;
    DAT_011f35b2 = 0;
    DAT_011f35b4 = 0;
    DAT_011f35b6 = 0;
    DAT_011f35ac = 0;
}
