
// src/gamebryo2.2/corelibs/nimain/nistencilproperty_o2_variant.cpp - flag-variant unit created 2026-10-17 by flag_variants.py for src/gamebryo2.2/corelibs/nimain/nistencilproperty.cpp functions whose prologue its flags cannot
// produce (frameless code in an /Od unit). Declarations copied from that unit's skeleton; move the functions to their real unit once identified.

#include "../../../../include/BSFadeNode.h"
#include "../../../../include/NiCullingProperty.h"
#include "../../../../include/NiObject.h"
#include "../../../../include/NiProperty.h"
#include "../../../../include/NiStencilProperty.h"
#include "../../../../include/StrArr.h"


// @fnv 0x00a6f070
// src: GAMEBRYO_LIB 0x00a6f070
// pdb: NiStencilProperty::IsEqual | NiStencilProperty.obj | retail, vtable slot, high
// pdb params: pkObject
// pdb locals: pkStencil
bool NiStencilProperty::IsEqual_00a6f070(NiObject* pkObject)
{
    NiStencilProperty* pkStencil = (NiStencilProperty*)pkObject;
    if (NiProperty::IsEqual(pkObject) &&
        pkStencil->mode == this->mode &&
        pkStencil->flags == this->flags &&
        pkStencil->mask == this->mask)
        return true;
    return false;
}

extern "C" size_t __cdecl strlen(const char*);
char* __cdecl NiSprintf(char* dst, unsigned int size, const char* fmt, ...);
void* __cdecl NiMalloc(unsigned int size);

// @fnv 0x00a6f2d0
// src: XBOX_PDB 0x00a6f2d0
// pdb: NiStencilProperty::GetViewerString | NiStencilProperty.obj | retail, string-set bridge, high
// pdb params: pcPrefix, eFunc
// pdb locals: pcString, uiLen
char* NiStencilProperty_GetViewerString_00a6f2d0(const char* pcPrefix, int eMode)
{
    unsigned int length = strlen(pcPrefix) + 0x16;
    char* result = (char*)NiMalloc(length);
    switch (eMode)
    {
    case 0:
        NiSprintf(result, length, "%s = DRAW_CCW_OR_BOTH", pcPrefix);
        break;
    case 1:
        NiSprintf(result, length, "%s = DRAW_CCW", pcPrefix);
        break;
    case 2:
        NiSprintf(result, length, "%s = DRAW_CW", pcPrefix);
        break;
    case 3:
        NiSprintf(result, length, "%s = DRAW_BOTH", pcPrefix);
        break;
    default:
        NiSprintf(result, length, "%s = UNKNOWN!!!", pcPrefix);
        break;
    }
    return result;
}

extern void* DAT_0101e07c;


// @fnv 0x00a6f410
// src: EXE 0x00a6f410
// pdb: NiStencilProperty::CreateObject | NiStencilProperty.obj | retail, upstream name already matches, high
// pdb locals: pkObject
void* __cdecl NiStencilProperty_CreateObject()
{
    NiStencilProperty* p = (NiStencilProperty*)BSFadeNode::operator new(0x24);
    if (p)
    {
        new (p) NiObjectNET;
        p->mode = 0x4180;
        *(void**)p = &DAT_0101e07c;
        p->flags = 0;
        p->mask = 0xffffffff;
        return p;
    }
    return 0;
}

// @fnv 0x00a6f4d0
// src: XBOX_PDB 0x00a6f4d0
// pdb: NiStencilProperty::_SDMShutdown | NiStencilProperty.obj | retail, upstream name already matches, high
void NiStencilProperty__SDMShutdown()
{
    NiStencilProperty::SetDefault(nullptr);
}

char* __cdecl NiSprintf(char* dst, unsigned int size, const char* fmt, ...);
void* __cdecl NiMalloc(unsigned int size);
// @fnv 0x00a6f1e0
// src: XBOX_PDB 0x00a6f1e0
// pdb: NiStencilProperty::GetViewerString | NiStencilProperty.obj | retail, string-set bridge, high
// pdb params: pcPrefix, eFunc
// pdb locals: pcString, uiLen
char* NiStencilProperty_GetViewerString_00a6f1e0(const char* pcPrefix, int eAct)
{
    unsigned int size = strlen(pcPrefix) + 22;
    char* result = (char*)NiMalloc(size);
    switch (eAct)
    {
    case 0:
        NiSprintf(result, size, "%s = ACTION_KEEP", pcPrefix);
        break;
    case 1:
        NiSprintf(result, size, "%s = ACTION_ZERO", pcPrefix);
        break;
    case 2:
        NiSprintf(result, size, "%s = ACTION_REPLACE", pcPrefix);
        break;
    case 3:
        NiSprintf(result, size, "%s = ACTION_INCREMENT", pcPrefix);
        break;
    case 4:
        NiSprintf(result, size, "%s = ACTION_DECREMENT", pcPrefix);
        break;
    case 5:
        NiSprintf(result, size, "%s = ACTION_INVERT", pcPrefix);
        break;
    default:
        NiSprintf(result, size, "%s = UNKNOWN!!!", pcPrefix);
        break;
    }
    return result;
}

// @fnv 0x00a6f390
// pdb: NiStencilProperty::CreateClone | NiStencilProperty.obj | retail, vtable slot, high
// pdb params: kCloning
// pdb locals: pkObject
NiObject* NiStencilProperty::MakeClone(CloningProcess& kCloning)
{
    if (m_spControllers)
    {
        NiStencilProperty* pkObject = (NiStencilProperty*)BSFadeNode::operator new(0x24);
        if (pkObject)
        {
            new (pkObject) NiObjectNET;
            *(void**)((char*)pkObject + 0x00) = &DAT_0101e07c;
            pkObject->flags = 0;
            pkObject->mask = 0xffffffff;
            pkObject->mode = 0x4180;
        }
        else
        {
            pkObject = 0;
        }
        NiObjectNET::CopyMemberData(pkObject, kCloning);
        pkObject->mode = this->mode;
        pkObject->flags = this->flags;
        pkObject->mask = this->mask;
        return pkObject;
    }
    else
    {
        // With no controller, the clone map points back to this property.
        NiObject::CopyMemberData(this, kCloning);
        return this;
    }
}

// @fnv 0x00a6f0b0
// src: XBOX_PDB 0x00a6f0b0
// pdb: NiStencilProperty::GetViewerString | NiStencilProperty.obj | retail, object-file gap fill, high
// pdb params: pcPrefix, eFunc
// pdb locals: pcString, uiLen
char* NiStencilProperty_GetViewerString(const char* pcPrefix, int eFunc)
{
    unsigned int size = strlen(pcPrefix) + 22;
    char* result = (char*)NiMalloc(size);
    switch (eFunc)
    {
    case 0:
        NiSprintf(result, size, "%s = TEST_NEVER", pcPrefix);
        break;
    case 1:
        NiSprintf(result, size, "%s = TEST_LESS", pcPrefix);
        break;
    case 2:
        NiSprintf(result, size, "%s = TEST_EQUAL", pcPrefix);
        break;
    case 3:
        NiSprintf(result, size, "%s = TEST_LESSEQUAL", pcPrefix);
        break;
    case 4:
        NiSprintf(result, size, "%s = TEST_GREATER", pcPrefix);
        break;
    case 5:
        NiSprintf(result, size, "%s = TEST_NOTEQUAL", pcPrefix);
        break;
    case 6:
        NiSprintf(result, size, "%s = TEST_GREATEREQUAL", pcPrefix);
        break;
    case 7:
        NiSprintf(result, size, "%s = TEST_ALWAYS", pcPrefix);
        break;
    default:
        NiSprintf(result, size, "%s = UNKNOWN!!!", pcPrefix);
        break;
    }
    return result;
}

struct Writer;
struct Stream
{
    Writer* writer() const
    {
        return *reinterpret_cast<Writer* const*>(reinterpret_cast<const char*>(this) + 0x250);
    }
};
// pdb: structure Writer, size 0x74 (here 0x10), 8 members
struct Writer
{
    void* handler0;
    unsigned int bytesWritten;
    void* handler8;
    unsigned int(__cdecl* write)(Writer*, const void*, unsigned int, unsigned int*, unsigned int);
};
struct Base
{
    void NiSequenceStreamHelper_SaveBinary(Stream*);
};
// @fnv 0x00a6f740
// src: XBOX_PDB 0x00a6f740
// pdb: NiStencilProperty::SaveBinary | NiStencilProperty.obj | retail, vtable slot, high
// pdb params: kStream
void NiStencilProperty::SaveBinary_00a6f740(NiStream* kStream)
{
    Stream* stream = reinterpret_cast<Stream*>(kStream);
    ((Base*)this)->NiSequenceStreamHelper_SaveBinary(stream);
    unsigned int size = 2;
    Writer* __restrict w = stream->writer();
    w->bytesWritten += w->write(w, &mode, 2, &size, 1);
    size = 4;
    w = stream->writer();
    w->bytesWritten += w->write(w, &flags, 4, &size, 1);
    size = 4;
    w = stream->writer();
    w->bytesWritten += w->write(w, &mask, 4, &size, 1);
}

inline void StrArr::Append(char* text)
{
    unsigned int index = m_usSize;
    if (index >= m_usMaxSize)
        SetSize(index + m_usGrowBy);
    SetAt(index, text);
}
struct FUN_00a62a40_this
{
    void AppendString(StrArr*);
};
extern char* DAT_011f4a0c;
char* __cdecl NiViewerStrings_NiGetViewerString_Title(const char*);
char* __cdecl NiGetViewerString(const char*, bool);
char* __cdecl NiGetViewerString_00a7d510(const char*, unsigned int);
char* __cdecl NiStencilProperty_GetViewerString(const char*, int);
char* __cdecl NiStencilProperty_GetViewerString_00a6f1e0(const char*, int);
char* __cdecl NiStencilProperty_GetViewerString_00a6f2d0(const char*, int);
// @fnv 0x00a6f7d0
// src: XBOX_PDB 0x00a6f7d0
// pdb: NiStencilProperty::GetViewerStrings | NiStencilProperty.obj | retail, string-set bridge, high
// pdb params: pcStrings
void NiStencilProperty::GetViewerStrings_00a6f7d0(StrArr* pcStrings)
{
    ((FUN_00a62a40_this*)this)->AppendString(pcStrings);
    pcStrings->Append(NiViewerStrings_NiGetViewerString_Title(DAT_011f4a0c));
    bool enabled = (mode & 1) != 0;
    pcStrings->Append(NiGetViewerString("Enabled", enabled));
    unsigned int ref = reference;
    pcStrings->Append(NiGetViewerString_00a7d510("m_uiRef", ref));
    unsigned int m = mask;
    pcStrings->Append(NiGetViewerString_00a7d510("m_uiMask", m));
    int testFunc = mode >> 12;
    pcStrings->Append(NiStencilProperty_GetViewerString("Test Funtion", testFunc));
    int failAction = (mode >> 1) & 7;
    pcStrings->Append(NiStencilProperty_GetViewerString_00a6f1e0("Test Fail Action", failAction));
    int depthFailAction = (mode >> 4) & 7;
    pcStrings->Append(NiStencilProperty_GetViewerString_00a6f1e0("Depth Fail Action", depthFailAction));
    int passAction = (mode >> 7) & 7;
    pcStrings->Append(NiStencilProperty_GetViewerString_00a6f1e0("Test Pass Action", passAction));
    int drawMode = (mode >> 10) & 3;
    pcStrings->Append(NiStencilProperty_GetViewerString_00a6f2d0("Draw Mode", drawMode));
}

// pdb: structure Reader, size 0x3c (here 0xc), 6 members
struct Reader
{
    void* handler;
    unsigned int bytesRead;
    unsigned int(__cdecl* read)(Reader*, void*, unsigned int, unsigned int*, unsigned int);
    unsigned int BinaryRead(void* p, unsigned int n, unsigned int* sizes, unsigned int count)
    {
        unsigned int r = read(this, p, n, sizes, count);
        bytesRead += r;
        return r;
    }
    template <class T> unsigned int Read(T* p, unsigned int n)
    {
        unsigned int size = sizeof(T);
        return BinaryRead(p, n * sizeof(T), &size, n);
    }
};
struct Input
{
    unsigned int unk000;
    unsigned int unk004;
    unsigned int unk008;
    unsigned int unk00c;
    unsigned int unk010;
    unsigned int unk014;
    unsigned int unk018;
    unsigned int unk01c;
    unsigned int unk020;
    unsigned int unk024;
    unsigned int unk028;
    unsigned int unk02c;
    unsigned int unk030;
    unsigned int unk034;
    unsigned int unk038;
    unsigned int unk03c;
    unsigned int unk040;
    unsigned int unk044;
    unsigned int unk048;
    unsigned int unk04c;
    unsigned int unk050;
    unsigned int unk054;
    unsigned int unk058;
    unsigned int unk05c;
    unsigned int unk060;
    unsigned int unk064;
    unsigned int unk068;
    unsigned int unk06c;
    unsigned int unk070;
    unsigned int unk074;
    unsigned int unk078;
    unsigned int unk07c;
    unsigned int unk080;
    unsigned int unk084;
    unsigned int unk088;
    unsigned int unk08c;
    unsigned int unk090;
    unsigned int unk094;
    unsigned int unk098;
    unsigned int unk09c;
    unsigned int unk0a0;
    unsigned int unk0a4;
    unsigned int unk0a8;
    unsigned int unk0ac;
    unsigned int unk0b0;
    unsigned int unk0b4;
    unsigned int unk0b8;
    unsigned int unk0bc;
    unsigned int unk0c0;
    unsigned int unk0c4;
    unsigned int unk0c8;
    unsigned int unk0cc;
    unsigned int unk0d0;
    unsigned int unk0d4;
    unsigned int version;
    unsigned int unk0dc;
    unsigned int unk0e0;
    unsigned int unk0e4;
    unsigned int unk0e8;
    unsigned int unk0ec;
    unsigned int unk0f0;
    unsigned int unk0f4;
    unsigned int unk0f8;
    unsigned int unk0fc;
    unsigned int unk100;
    unsigned int unk104;
    unsigned int unk108;
    unsigned int unk10c;
    unsigned int unk110;
    unsigned int unk114;
    unsigned int unk118;
    unsigned int unk11c;
    unsigned int unk120;
    unsigned int unk124;
    unsigned int unk128;
    unsigned int unk12c;
    unsigned int unk130;
    unsigned int unk134;
    unsigned int unk138;
    unsigned int unk13c;
    unsigned int unk140;
    unsigned int unk144;
    unsigned int unk148;
    unsigned int unk14c;
    unsigned int unk150;
    unsigned int unk154;
    unsigned int unk158;
    unsigned int unk15c;
    unsigned int unk160;
    unsigned int unk164;
    unsigned int unk168;
    unsigned int unk16c;
    unsigned int unk170;
    unsigned int unk174;
    unsigned int unk178;
    unsigned int unk17c;
    unsigned int unk180;
    unsigned int unk184;
    unsigned int unk188;
    unsigned int unk18c;
    unsigned int unk190;
    unsigned int unk194;
    unsigned int unk198;
    unsigned int unk19c;
    unsigned int unk1a0;
    unsigned int unk1a4;
    unsigned int unk1a8;
    unsigned int unk1ac;
    unsigned int unk1b0;
    unsigned int unk1b4;
    unsigned int unk1b8;
    unsigned int unk1bc;
    unsigned int unk1c0;
    unsigned int unk1c4;
    unsigned int unk1c8;
    unsigned int unk1cc;
    unsigned int unk1d0;
    unsigned int unk1d4;
    unsigned int unk1d8;
    unsigned int unk1dc;
    unsigned int unk1e0;
    unsigned int unk1e4;
    unsigned int unk1e8;
    unsigned int unk1ec;
    unsigned int unk1f0;
    unsigned int unk1f4;
    unsigned int unk1f8;
    unsigned int unk1fc;
    unsigned int unk200;
    unsigned int unk204;
    unsigned int unk208;
    unsigned int unk20c;
    unsigned int unk210;
    unsigned int unk214;
    unsigned int unk218;
    unsigned int unk21c;
    unsigned int unk220;
    unsigned int unk224;
    unsigned int unk228;
    unsigned int unk22c;
    unsigned int unk230;
    unsigned int unk234;
    unsigned int unk238;
    unsigned int unk23c;
    unsigned int unk240;
    unsigned int unk244;
    unsigned int unk248;
    Reader* reader;
    template <class T> void Read(T& value)
    {
        reader->Read(&value, 1);
    }
};
enum Compare
{
    C0
};
enum Action
{
    A0
};
enum Draw
{
    D0
};
struct StencilLoadBase
{
    void FUN_00a5d7f0(Input&);
};
// @fnv 0x00a6f500
// src: XBOX_PDB 0x00a6f500
// pdb: NiStencilProperty::LoadBinary | NiStencilProperty.obj | retail, vtable slot, high
// pdb params: kStream
// pdb locals: bEnable, eAct, eTest, eDrawMode
void NiStencilProperty::LoadBinary_00a6f500(NiStream& kStream)
{
    Input& stream = reinterpret_cast<Input&>(kStream);
    ((StencilLoadBase*)this)->FUN_00a5d7f0(stream);
    if (stream.version < 0x14010002)
    {
        bool enabled;
        stream.Read(enabled);
        if (enabled)
            mode |= 1;
        else
            mode &= 0xfffe;
        {
            Compare compare;
            stream.Read(compare);
            mode = (mode & 0xfff) | (compare << 12);
        }
        stream.Read(flags);
        stream.Read(mask);
        {
            Action fail;
            stream.Read(fail);
            mode = (mode & 0xfff1) | (fail << 1);
        }
        {
            Action zfail;
            stream.Read(zfail);
            mode = (mode & 0xff8f) | (zfail << 4);
        }
        {
            Action pass;
            stream.Read(pass);
            mode = (mode & 0xfc7f) | (pass << 7);
        }
        {
            Draw draw;
            stream.Read(draw);
            mode = (mode & 0xf3ff) | (draw << 10);
        }
    }
    else
    {
        stream.Read(mode);
        stream.Read(flags);
        stream.Read(mask);
    }
}

#include <windows.h>
// @fnv 0x00a6f450
// src: XBOX_PDB 0x00a6f450
// pdb: NiStencilProperty::_SDMInit | NiStencilProperty.obj | retail, upstream name already matches, high
void NiStencilProperty__SDMInit()
{
    NiStencilProperty* obj = (NiStencilProperty*)BSFadeNode::operator new(0x24);
    if (obj != 0)
    {
        new (obj) NiObjectNET;
        *(void**)obj = &DAT_0101e07c;
        obj->m_1c = 0;
        obj->m_20 = -1;
        obj->mode = 0x4180;
    }
    else
    {
        obj = 0;
    }

    NiStencilProperty::SetDefault(obj);
}
