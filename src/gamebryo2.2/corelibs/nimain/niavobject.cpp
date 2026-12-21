#include "../../../../include/NiGlobalStringTable.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "../../../../include/MemoryManager.h"
#include "../../../../include/NiPropertyState.h"
#include "../../../../include/RecursiveSpinLock.h"
#include "../../../../include/NiProperty.h"
#include "NiNode.h"
#include <new>
#include "../../../../include/NiTListItem.h"
#include "../../../../include/GO.h"
#include "../../../../include/NiAVObject.h"
#include "../../../../include/NiPropertyLookup.inl"
#include "../../../../include/NiDefaultBound.h"
#include "../../../../include/NiBinaryStream.h"
#include "../../../../include/NiColor.h"
#include "../../../../include/NiObjectNET.h"
#include "../../../../include/NiRenderer.h"
#include "../../../../include/NiStream.h"
#include "../../../../include/NiUpdateData.h"

#include "NiWorldBounds.inl"
#include "NiVisibility.inl"

// Access storage not yet named in the shared stream declarations.
template <class T> inline T& StreamField(NiStream& stream, unsigned int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(&stream) + offset);
}

inline unsigned int NiBinaryStream::Read(void* destination, unsigned int bytes)
{
    unsigned int size = bytes;
    unsigned int transferred = (*reinterpret_cast<ReadFunction*>(reinterpret_cast<char*>(this) + 8))
        (this, destination, bytes, &size, 1);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4) += transferred;
    return transferred;
}

inline unsigned int NiBinaryStream::Write(const void* source, unsigned int bytes)
{
    unsigned int size = bytes;
    unsigned int transferred = (*reinterpret_cast<WriteFunction*>(reinterpret_cast<char*>(this) + 12))
        (this, source, bytes, &size, 1);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4) += transferred;
    return transferred;
}

// The original load and link helpers below still use their local stream views.
void __cdecl LoadNiObjectNET();
void __cdecl LinkNiObjectNET();

// src/gamebryo2.2/corelibs/nimain/niavobject.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/gamebryo2.2/corelibs/nimain/niavobject.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

// Base updates and visibility are shared in fnv_native_scene_updates.inl.

extern char const* const g_011f4428_arg1;

// @fnv 0x00a5a420
// src: COMMUNITY 0x00a5a420
char const* const* __cdecl NiAVObject_GetRTTI()
{
    return &g_011f4428_arg1;
}

extern const void* DAT_011f9140;

// @fnv 0x00b4e1d0
// src: XBOX_PDB 0x00b4e1d0
const void* __cdecl BSFadeNode_GetRTTI()
{
    return &DAT_011f9140;
}

extern MemoryManager g_memoryManager;

// @fnv 0x00a59dc0
void __fastcall SetAVObjectBound(NiAVObject* object, void*, NiBound* apBound)
{
    if (object->m_kWorldBound)
    {
        g_memoryManager.Deallocate(object->m_kWorldBound);
    }
    object->m_kWorldBound = reinterpret_cast<FourComponentFloatVector*>(apBound);
    if (apBound)
    {
        object->m_uFlags |= 0x80000;
    }
    else
    {
        object->m_uFlags &= 0xfff7ffff;
    }
}

// 00a59d00: NiAVObject::AssignParent lives with the detach paths in fnv_native_node.inl.

// PC 00a59e50: shared with the scene checks in fnv_native_scene_updates.inl.

// PC 00a59ec0 and 00a59e70: typed clone traversal in fnv_native_scene_stream.cpp.

void __fastcall ReleaseStorage_00a5a390(void*);
void __cdecl _delete(void*, unsigned int);

// Calls FUN_00a5a390 on this, frees this with _delete when bit 0 of a1 is set, and returns this.
// @fnv 0x00a5aa90
void* __fastcall DeleteAVObject(NiAVObject* object, void*, unsigned int auiFlags)
{
    ReleaseStorage_00a5a390(object);
    if (auiFlags & 1)
        _delete(object, 0x9c);
    return object;
}


// @fnv 0x00a59e20
// src: GAMEBRYO_LIB 0x00a59e20
// pdb: NiAVObject::GetObjectByName | NiAVObject.obj | debug, vtable slot, medium
// pdb params: kName
int NiAVObject::GetObjectByName_00a59e20(int param)
{
    GlobalStringHandle handle = *reinterpret_cast<const GlobalStringHandle*>(param);
    if (handle == ::NiGlobalStringTable::ms_pcEmptyString)
        return 0;
    int diff = m_kName.m_kHandle != handle;
    return (diff - 1) & reinterpret_cast<int>(this);
}

// PC 00a59f00 and 00a5a900: fnv_native_avobject_stream.inl owns both
// stream methods. Register head-first, save properties in reverse order.

// PC 00a5aa20: fnv_native_avobject.inl supplies NiAVObject::NiAVObject.
// Its collision smart pointer is initialized empty. There is no code-pointer
// probe; the PC release branch is the usual zero-count NiRefObject cleanup.

// 0x00a71b70 is NiFrustum::Init(bool), defined in nifrustum.cpp.

class B4E150SortAdjustNode
{
  public:
    B4E150SortAdjustNode(unsigned int uiChildren);
    virtual ~B4E150SortAdjustNode();

    int unk004;
    int unk008;
    int unk00C;
    int unk010;
    int unk014;
    int unk018;
    int unk01C;
    int unk020;
    int unk024;
    int unk028;
    int unk02C;
    unsigned int m_uiValue1;
    int unk034;
    int unk038;
    int unk03C;
    int unk040;
    int unk044;
    int unk048;
    int unk04C;
    int unk050;
    int unk054;
    int unk058;
    int unk05C;
    int unk060;
    int unk064;
    int unk068;
    int unk06C;
    int unk070;
    int unk074;
    int unk078;
    int unk07C;
    int unk080;
    int unk084;
    int unk088;
    int unk08C;
    int unk090;
    int unk094;
    int unk098;
    int unk09C;
    int unk0A0;
    int unk0A4;
    int unk0A8;
};

struct B4E150Array
{
    void* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiGrowBy;

    B4E150Array() : m_pBase(0), m_uiMaxSize(0), m_uiSize(0), m_uiGrowBy(0)
    {}
};

class FUN_00b4e150 : public B4E150SortAdjustNode
{
  public:
    float m_fNearPlane;
    float m_fFarPlane;
    float m_fCoefficientA;
    float m_fB;
    float m_fC;
    float m_fD;
    int m_iE;
    int unkC8;
    int m_iF;
    int m_iG;
    B4E150Array m_kUnsortedGeometryList;

    FUN_00b4e150();
    virtual ~FUN_00b4e150();
};

// @fnv 0x00b4e150
// pdb: BSFadeNode::BSFadeNode | BSFadeNode.obj | retail, call graph, medium
FUN_00b4e150::FUN_00b4e150() : B4E150SortAdjustNode(0)
{
    m_fNearPlane = 3.402823466e+38f;
    m_fFarPlane = 3.402823466e+38f;
    m_uiValue1 &= ~0x2c000;
    m_iG = 0;
    m_fCoefficientA = 0.0f;
    m_fB = 0.0f;
    m_fC = 0.0f;
    m_fD = 0.0f;
    m_iE = 0;
    m_iF = 0;
}

__declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
__declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
struct LoadedRef
{
    virtual ~LoadedRef();
    virtual void DeleteThis() throw();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void ReadVersion(unsigned int, int);
    volatile long count;
};
struct LoadedPtr
{
    LoadedRef* pointer;
    LoadedPtr(LoadedRef* value) throw() : pointer(value)
    {
        if (value)
            InterlockedIncrement(&value->count);
    }

    void FUN_0066b0d0(LoadedRef*);
};
struct LoadedArray
{
    void FUN_00a5a310(const LoadedPtr&) throw();
    void NiAVObject_AttachProperty_00439fd0(const LoadedPtr&) throw();
};

// Reads a child count from the stream and loads each child into children, then loads the controller for newer versions.
// @fnv 0x00a5a7f0
// pdb: NiAVObject::LinkObject | NiAVObject.obj | retail, call graph, medium
// pdb params: kStream
// pdb locals: uiListSize
void __fastcall LinkAVObject(NiAVObject* object, void*, NiStream* stream)
{
    reinterpret_cast<void(__thiscall*)(NiObjectNET*, NiStream*)>(LinkNiObjectNET)(object, stream);
    unsigned int count = stream->GetLinkID();
    if (StreamField<unsigned int>(*stream, 0xd8) < 0x04010008)
    {
        while (count)
        {
            count--;
            LoadedRef* raw = reinterpret_cast<LoadedRef*>(stream->GetLoadedObject());
            LoadedPtr child = raw;
            reinterpret_cast<LoadedArray*>(&object->m_kPropertyList)->FUN_00a5a310(child);
            if (raw && !InterlockedDecrement(&raw->count))
                raw->DeleteThis();
        }
    }
    else
    {
        while (count)
        {
            count--;
            LoadedRef* raw = reinterpret_cast<LoadedRef*>(stream->GetLoadedObject());
            LoadedPtr child = raw;
            reinterpret_cast<LoadedArray*>(&object->m_kPropertyList)->NiAVObject_AttachProperty_00439fd0(child);
            if (raw && !InterlockedDecrement(&raw->count))
                raw->DeleteThis();
        }
        if (StreamField<unsigned int>(*stream, 0xd8) >= 0x05000013)
        {
            reinterpret_cast<LoadedPtr*>(&object->m_spCollisionObject)->FUN_0066b0d0(reinterpret_cast<LoadedRef*>(stream->GetLoadedObject()));
            LoadedRef* pController = reinterpret_cast<LoadedPtr*>(&object->m_spCollisionObject)->pointer;
            if (pController)
                pController->ReadVersion(StreamField<unsigned int>(*stream, 0xd8), 0);
        }
    }
}

// 0x00c6c760  ret 0xc
// @fnv 0x00c6c760
// src: COMMUNITY 0x00c6c760
void __stdcall nullsub_34(int, int, int)
{}

// PC 00a5a0e0 and 00a5a450: controller queries live in fnv_native_scene_updates.inl.

// 00a5a260: NiAVObject::IsEqual lives in fnv_native_scene_stream.cpp
// with the shared property and collision-object declarations.

#include <string.h>

extern const float DAT_011f426c;
struct LoadVector
{
    float x, y, z;
    void FUN_00a59be0(NiStream&);
    bool _Call_439090(const void*);
};
struct Matrix3x3
{
    float xx, xy, xz, yx, yy, yz, zx, zy, zz;
    void LoadFromStream(NiStream&);
};
struct LegacyData;
struct LoadContext
{
    NiAVObject* object;
    NiStream* stream;
    bool enabled;
    unsigned short mode;
};
struct LegacyData
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void LoadLegacy(LoadContext*);
    virtual void Convert(unsigned int, int);
};
LegacyData* __cdecl InvokeNamedFunction(const char*);

// Reads flags, translation, rotation, and scale, then handles legacy collision data and version-dependent flag updates.
// @fnv 0x00a5a510
// pdb: NiAVObject::LoadBinary | NiAVObject.obj | retail, string-set bridge, high
// pdb params: kStream
// pdb locals: usf, usFlags, kVel, pkBV, usPropagationBits, bABV, pkObj, kInitData
void __fastcall LoadAVObject(NiAVObject* object, void*, NiStream& stream)
{
    reinterpret_cast<void(__thiscall*)(NiObjectNET*, NiStream&)>(LoadNiObjectNET)(object, stream);
    if (StreamField<unsigned int>(stream, 4) < 28)
    {
        unsigned short oldFlags;
        StreamField<NiBinaryStream*>(stream, 0x24c)->Read(&oldFlags, 2);
        object->m_uFlags = oldFlags;
    }
    else
    {
        StreamField<NiBinaryStream*>(stream, 0x24c)->Read(&object->m_uFlags, 4);
    }
    if (StreamField<unsigned int>(stream, 0xd8) < 0x0401000b)
    {
        unsigned short low = (unsigned short)object->m_uFlags;
        object->m_uFlags = (object->m_uFlags & ~7u) << 1;
        object->m_uFlags |= low & 7;
    }
    if (StreamField<unsigned int>(stream, 0xd8) < 0x0401000c)
    {
        unsigned short low = (unsigned short)object->m_uFlags;
        object->m_uFlags <<= 4;
        *reinterpret_cast<unsigned char*>(&object->m_uFlags) = 0;
        object->m_uFlags &= ~0x80u;
        object->m_uFlags |= low & 15;
        object->m_uFlags |= 0x70;
    }
    if (StreamField<unsigned int>(stream, 0xd8) < 0x05000001)
    {
        unsigned short low = (unsigned short)object->m_uFlags;
        object->m_uFlags = (object->m_uFlags & ~255u) << 1;
        object->m_uFlags |= (unsigned char)low;
    }
    reinterpret_cast<LoadVector*>(&object->m_kLocal.m_Translate)->FUN_00a59be0(stream);
    reinterpret_cast<Matrix3x3*>(&object->m_kLocal.m_Rotate)->LoadFromStream(stream);
    StreamField<NiBinaryStream*>(stream, 0x24c)->Read(&object->m_kLocal.m_fScale, 4);
    if (StreamField<unsigned int>(stream, 0xd8) < 0x05000013)
    {
        unsigned int mode = (object->m_uFlags >> 1) & 7;
        unsigned short low = (unsigned short)object->m_uFlags;
        object->m_uFlags = (object->m_uFlags >> 3) & 0xfffe;
        object->m_uFlags |= low & 1;
        LoadVector oldTranslation = {0.0f, 0.0f, 0.0f};
        oldTranslation.FUN_00a59be0(stream);
        stream.ReadMultipleLinkIDs();
        unsigned char enabled;
        unsigned int oldEnabled;
        if (StreamField<unsigned int>(stream, 0xd8) < 0x04010000)
        {
            StreamField<NiBinaryStream*>(stream, 0x24c)->Read(&oldEnabled, 4);
            enabled = oldEnabled != 0;
        }
        else
        {
            StreamField<NiBinaryStream*>(stream, 0x24c)->Read(&enabled, 1);
        }
        if (strcmp(reinterpret_cast<char*>(&stream) + 0x3bc, "NiCollisionSwitch") == 0 && !((unsigned char)(object->m_uFlags >> 3) & 1))
            mode = 4;
        if (enabled || oldTranslation._Call_439090(&DAT_011f426c) || (unsigned short)mode != 2)
        {
            LegacyData* data = InvokeNamedFunction("NiCollisionData");
            if (data)
            {
                reinterpret_cast<GO*>(&object->m_spCollisionObject)->operator=(data);
                LoadContext context;
                context.mode = (unsigned short)mode;
                context.enabled = enabled != 0;
                context.object = object;
                context.stream = &stream;
                ((LegacyData*)object->m_spCollisionObject.m_pObject)->LoadLegacy(&context);
            }
        }
    }
    else
    {
        stream.ReadMultipleLinkIDs();
        stream.ReadLinkID();
    }
    if (StreamField<unsigned int>(stream, 0xd8) < 0x0a000102)
    {
        StreamField<unsigned short>(stream, 0x284) = (unsigned short)object->m_uFlags;
        object->m_uFlags &= 0x3f;
    }
    if (StreamField<unsigned int>(stream, 0xd8) < 0x0a000106 && object->m_spCollisionObject.m_pObject)
        ((LegacyData*)object->m_spCollisionObject.m_pObject)->Convert(StreamField<unsigned int>(stream, 0xd8), 0);
    if (StreamField<unsigned int>(stream, 0xd8) < 0x14000004)
        object->m_uFlags &= ~0x40u;
    object->m_uFlags = (object->m_uFlags & ~0x10u) | 0x8000e;
}
