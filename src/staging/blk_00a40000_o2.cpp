#include "../../include/NiGlobalStringTable.h"
#include "../../include/NiBlendTransformInterpolator.h"
#include "../../include/BSBlendTreadTransfInterpolator.h"

#include "../../include/NiTArray.h"
#include "../../include/NiPath.h"
#include "../../include/NiPropertyState.h"
#include "../../include/RecursiveSpinLock.h"
// staging/blk_00a40000_o2.cpp: Owner, Controller, Arr and other staging methods.

#include <string.h>
// src/staging/blk_00a40000_o2.cpp - STAGING unit created 2026-10-16 by stage_units.py for functions with no attributed unit
// (128 KB address window, o2 code style). Not a real source path: move functions to their real units once identified.

#include <stddef.h>
#include "../../include/MemoryManager.h"
#include "../../include/NiRTTI.h"
#include "../../include/NiControllerTypes.h"
#include "../../include/NiLookAtController.h"
#include "NiLookAtInterpolator.h"
#include "NiOldAnimationConverter.h"
#include "NiFloatInterpolator.h"
#include "NiPathInterpolator.h"
#include "NiNode.h"
#include "../../include/NiPathController.h"
#include "../../include/NiRollController.h"
#include "../../include/NiSceneTypes.h"
#include "../../include/AnimIdle.h"
#include "../../include/BGSCameraPath.h"
#include "../../include/NP.h"
#include "../../include/NiAVObject.h"
#include "../../include/NiBinaryStream.h"
#include "../../include/NiFixedString.h"
#include "NiTransformController.h"
#include "../../include/NiObject.h"
#include "../../include/NiBoolData.h"
#include "../../include/NiBSplineData.h"
#include "../../include/NiUVData.h"
#include "../../include/NiBSplineFloatInterpolator.h"
#include "../../include/NiObjectNET.h"
#include "../../include/NiPointer.h"
#include "../../include/NiRefObject.h"
#include "../../include/NiSequence.h"
#include "NiSequenceStreamHelper.h"
#include "NiTextKeyExtraData.h"
#include "NiStringExtraData.h"
#include "NiSequenceMap.h"
#include "../../include/NiStream.h"
#include "../../include/NiTMapBase.h"
#include "../../include/NiTPointerMap.h"
#include "../../include/NiCloningProcess.h"
#include "../../include/NiTStringTemplateMap.h"
#include "../../include/NiTexture.h"
#include "../../include/NiTexturingProperty.h"

#include "NiBoneLODMap.h"

// Preserve the container operations that were inline in this unit.
template <class T> inline NiPointer<T>::NiPointer() : m_pObject(0)
{}
template <class T> inline NiPointer<T>::NiPointer(T* pkNew) : m_pObject(pkNew)
{
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}
template <class T> inline NiPointer<T>::NiPointer(const NiPointer<T>& kSrc) : m_pObject(kSrc.m_pObject)
{
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}
template <class T> inline NiPointer<T>::~NiPointer()
{
    if (m_pObject != 0)
        m_pObject->DecRefCount();
}
template <class T> inline NiPointer<T>::operator T*() const
{
    return m_pObject;
}
template <class T> inline T* NiPointer<T>::operator->() const
{
    return m_pObject;
}
template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew)
{
    if (m_pObject != pkNew)
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
        m_pObject = pkNew;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    return *this;
}
template <class T> inline NiPointer<T>& NiPointer<T>::operator=(const NiPointer<T>& kSrc)
{
    if (m_pObject != kSrc.m_pObject)
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
        m_pObject = kSrc.m_pObject;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    return *this;
}

#include "../../include/NiTMapItem.h"
#include "../../include/NiTListItem.h"


extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

inline void NiRefObject::IncRefCount() { InterlockedIncrement((volatile long*)&m_uiRefCount); }
inline void NiRefObject::DecRefCount() { if (InterlockedDecrement((volatile long*)&m_uiRefCount) == 0) DeleteThis(); }
// Other game units also call these two AnimIdle methods.
void AnimIdle::IncRefCount() { InterlockedIncrement((volatile long*)&m_uiRefCount); }
void AnimIdle::DecRefCount() { if (InterlockedDecrement((volatile long*)&m_uiRefCount) == 0) DeleteThis(); }
inline void NiBinaryStream::ReadGroupId(unsigned int* id)
{
    unsigned int length = 4;
    unsigned int& position = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4);
    position += (*reinterpret_cast<NIBINARYSTREAM_READFN*>(reinterpret_cast<char*>(this) + 8))(this, id, 4, &length, 1);
}

// Shared by existing NP owners outside the scene list code.
extern "C" void __cdecl _ReadWriteBarrier(void);
NP::~NP()
{
    NiRefObject* object = static_cast<NiRefObject*>(p);
    _ReadWriteBarrier();
    if (object)
    {
        if (InterlockedDecrement((volatile long*)&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }
}

// The other staged blend types still use the separate base constructor entry point.

// @fnv 0x00a409b0
NiBlendTransformInterpolator::NiBlendTransformInterpolator() throw()
    : NiBlendInterpolator(false, 0.f, 0)
{}

// @fnv 0x00a409d0
NiObject* __cdecl NiBlendTransformInterpolator::CreateObject()
{
    return new NiBlendTransformInterpolator();
}

namespace fnv_00a411f0 {
int* __fastcall InitTimeController(int*);
extern int DAT_010975fc;

// Allocates a 0x40-byte BSFadeNode, initialises it via InitTimeController, sets its vtable to DAT_010975fc and returns it, or returns 0 on allocation failure.
// @fnv 0x00a411f0
// src: EXE 0x00a411f0
// pdb: NiFloatExtraDataController::CreateObject | NiFloatExtraDataController.obj | retail, upstream name already matches, high
// pdb locals: pkObject
int* __cdecl NiFloatExtraDataController_CreateObject()
{
    int* p = static_cast<int*>(NiObject::operator new(0x40));
    if (p)
    {
        InitTimeController(p);
        *p = reinterpret_cast<int>(&DAT_010975fc);
        return p;
    }
    return 0;
}
}  // namespace fnv_00a411f0

// @fnv 0x00a42050
// src: GAMEBRYO_LIB 0x00a42050
float NiInterpScalar_Linear(float afT, float afFrom, float afTo)
{
    return afFrom * (1.0f - afT) + afTo * afT;
}

// @fnv 0x00a42f60
BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator() throw()
    : NiBlendInterpolator(), fCurrLerp(0.0f)
{}

struct FUN_00a44850_holder : NiObject
{
    void* m_p;
    float m_f;
    void CopyMembersStreamAndFields(FUN_00a44850_holder* dst, CloningProcess* proc);
};
// Register the clone before copying the two BSAnimNote fields.
// @fnv 0x00a44850
// pdb: BSAnimNote::CopyMembers | BSAnimNote.obj | retail, object-file run extension, low
// pdb params: pDest, arCloneData
void FUN_00a44850_holder::CopyMembersStreamAndFields(FUN_00a44850_holder* dst, CloningProcess* proc)
{
    NiObject::CopyMemberData(dst, *proc);
    dst->m_p = m_p;
    dst->m_f = m_f;
}

extern MemoryManager g_memoryManager;

#include "NiSequenceMap.inl"

#include "NiBoneLODMap.inl"

// Scalar-deleting entry points use ECX for the shared object and pop the flags argument.
// @fnv 0x00a4da00
void* __fastcall DeleteSequenceStringMap(SequenceStringMap* map, void*, int aiFlags)
{
    map->SequenceStringMap::~NiTStringTemplateMap();
    if (aiFlags & 1)
        g_memoryManager.Deallocate(map);
    return map;
}

extern "C" char* __cdecl _strcat_s(char* destination, unsigned int destinationSize, const char* source);

// @fnv 0x00a574e0
char* __cdecl SafeStrcat(char* destination, unsigned int destinationSize, const char* source)
{
    _strcat_s(destination, destinationSize, source);
    return destination;
}

extern const char* _EmptyFS;

struct FUN_00a57870_Class
{
    int m_iWordAt00;
    const char* m_cByteAtOffset1;
    void ReleaseString();
};

// @fnv 0x00a57870
// pdb: NiTextKey::~NiTextKey | NiTextKey.obj | debug, object-file run extension, low
void FUN_00a57870_Class::ReleaseString()
{
    if (m_cByteAtOffset1 != _EmptyFS)
        InterlockedDecrement((long*)(m_cByteAtOffset1 - 8));
}

// @fnv 0x00a42f90
NiObject* __cdecl BSBlendTreadTransfInterpolator::CreateObject()
{
    return new BSBlendTreadTransfInterpolator();
}

extern "C" void NiFree(void*);
extern MemoryManager _g_memoryManager;
// @fnv 0x00a4d700
void* __fastcall DeleteSequenceMapBase(SequenceMapBase* map, void*, unsigned char flags)
{
    map->SequenceMapBase::~NiTMapBase();
    if (flags & 1)
        _g_memoryManager.Deallocate(map);
    return map;
}

// @fnv 0x00a50ad0
NiObject* __cdecl NiBSplineFloatInterpolator::CreateObject()
{
    void* storage = NiMemObject::operator new(sizeof(NiBSplineFloatInterpolator));
    return storage ? new (storage) NiBSplineFloatInterpolator : nullptr;
}

// @fnv 0x00a51e10
// src: EXE 0x00a51e10
// pdb: NiBSplineData::CreateObject | NiBSplineData.obj | retail, upstream name already matches, high
// pdb locals: pkObject
NiObject* __cdecl NiBSplineData::CreateObject()
{
    void* storage = NiMemObject::operator new(sizeof(NiBSplineData));
    return storage ? new (storage) NiBSplineData : nullptr;
}

// @fnv 0x00a540d0
// pdb: NiTMapBase<NiTPointerAllocator<unsigned int>,NiNode *,unsigned int>::`scalar deleting destructor' | NiBSBoneLODController.obj | debug, vtable slot, medium
void* __fastcall DeleteNodeMapBase(NodeMapBase* map, void*, unsigned char flags)
{
    map->NodeMapBase::~NiTMapBase();
    if (flags & 1)
        g_memoryManager.Deallocate(map);
    return map;
}

// The bone slot array now owns its deleting destructor (00a54160).

// Hashes the first len&~3 bytes of s four at a time with h*33+c, then hashes remaining chars until NUL, returning h % 513.
// @fnv 0x00a5b270
// src: XBOX_PDB 0x00a5b270
// pdb: NiCriticalSection::Unlock | BGSDecalManager.obj | debug, call graph (shared callers), medium
unsigned int __stdcall NiGlobalStringTable_HashFunction(const char* pcString, unsigned int uiLength)
{
    unsigned int h = 0;
    uiLength &= 0xfffffffc;
    if (uiLength > 0)
    {
        unsigned int count = (uiLength - 1) / 4 + 1;
        do
        {
            h = h * 33 + (unsigned int)(signed char)pcString[0];
            h = h * 33 + (unsigned int)(signed char)pcString[1];
            h = h * 33 + (unsigned int)(signed char)pcString[2];
            h = h * 33 + (unsigned int)(signed char)pcString[3];
            pcString += 4;
            --count;
        } while (count);
    }
    while (pcString[0])
    {
        h = h * 33 + (unsigned int)(signed char)pcString[0];
        pcString++;
    }
    return h % 513;
}


extern int DAT_0109b00c;
struct FUN_004a4650_ListBase
{
    void NiTPointerListBase_NiTPointerAllocator_unsigned_int_NiPointer_BSMultiBoundRoom_RemoveAll();
};
struct FUN_00a5a390_shell
{
    void ReleaseStorage_00a5a390();
    void DestroyFogProperty();
};

// @fnv 0x00a5a390
// src: GUESS 0x00a5a390 (confidence: low)
// pdb: NiAVObject::~NiAVObject | NiAVObject.obj | retail, call graph (shared callers), low
void FUN_00a5a390_shell::ReleaseStorage_00a5a390()
{
    char* p = (char*)this;
    void* old = *(void**)(p + 0x20);
    *(void**)p = &DAT_0109b00c;
    if (old)
        _g_memoryManager.Deallocate(old);
    *(unsigned int*)(p + 0x30) &= 0xfff7ffff;
    *(void**)(p + 0x20) = 0;
    ((FUN_004a4650_ListBase*)(p + 0x24))->NiTPointerListBase_NiTPointerAllocator_unsigned_int_NiPointer_BSMultiBoundRoom_RemoveAll();
    char* obj = (char*)*(void**)(p + 0x1c);
    if (obj)
    {
        if (InterlockedDecrement((long*)(obj + 4)) == 0)
            (*(void(__thiscall*)(void*))(*(void***)obj)[1])(obj);
        *(void**)(p + 0x1c) = 0;
    }
    ((FUN_004a4650_ListBase*)(p + 0x24))->NiTPointerListBase_NiTPointerAllocator_unsigned_int_NiPointer_BSMultiBoundRoom_RemoveAll();
    obj = (char*)*(void**)(p + 0x1c);
    if (obj)
    {
        if (InterlockedDecrement((long*)(obj + 4)) == 0)
            (*(void(__thiscall*)(void*))(*(void***)obj)[1])(obj);
    }
    DestroyFogProperty();
}

extern char DAT_010976ec;

struct FUN_00a414c0_class
{
    void* m_pVTable;
    void* m_p;
    FUN_00a414c0_class* __thiscall FUN_00a414c0(unsigned char flags);
};

// @fnv 0x00a414c0
FUN_00a414c0_class* __thiscall FUN_00a414c0_class::FUN_00a414c0(unsigned char flags)
{
    m_pVTable = &DAT_010976ec;
    NiFree(m_p);
    if (flags & 1)
        _g_memoryManager.Deallocate(this);
    return this;
}

#include "../../include/NiMorphData.h"

// @fnv 0x00a415a0
NiObject* __cdecl NiMorphData::CreateObject()
{
    void* storage = NiMemObject::operator new(sizeof(NiMorphData));
    return storage ? new (storage) NiMorphData : nullptr;
}

// @fnv 0x00a42070
// src: GUESS 0x00a42070 (confidence: low)
float Runtime_UpdateState_00a42070(float param_1, float param_2, float param_3, float param_4, float param_5)
{
    float fTerm1 = (param_5 + param_3) - (param_4 - param_2) * 2.0f;
    float fTerm2 = (param_4 - param_2) * 3.0f - (param_3 * 2.0f + param_5);
    return param_2 + ((param_1 * fTerm1 + fTerm2) * param_1 + param_3) * param_1;
}

// @fnv 0x00a44f90
NiUVData::NiUVData()
    : m_uiNumUOffsetKeys(0), m_pkUOffsetKeys(nullptr), m_eUOffsetType(0),
      m_uiNumVOffsetKeys(0), m_pkVOffsetKeys(nullptr), m_eVOffsetType(0),
      m_uiNumUTilingKeys(0), m_pkUTilingKeys(nullptr), m_eUTilingType(0),
      m_uiNumVTilingKeys(0), m_pkVTilingKeys(nullptr), m_eVTilingType(0),
      m_fLastUOffset(0), m_fLastVOffset(0), m_fLastUTiling(1), m_fLastVTiling(1),
      m_ucUOffsetSize(0), m_ucVOffsetSize(0), m_ucUTilingSize(0), m_ucVTilingSize(0)
{}

void __cdecl _NiFree(void*);

// @fnv 0x00a4d740
void* __fastcall DeleteSequencePointerMap(SequencePointerMap* map, void*, unsigned int flags)
{
    map->SequencePointerMap::~NiTPointerMap();
    if (flags & 1)
        _g_memoryManager.Deallocate(map);
    return map;
}

// @fnv 0x00a50aa0
void NiBSplineFloatInterpolator::CopyMembers(NiBSplineFloatInterpolator* dest, CloningProcess& cloning)
{
    NiBSplineInterpolator::CopyMembers(dest, cloning);
    dest->m_fFloatValue = m_fFloatValue;
    dest->m_kFloatCPHandle = m_kFloatCPHandle;
}

// @fnv 0x00a537f0
NiObject* __cdecl NiBoolData::CreateObject()
{
    return new NiBoolData;
}

struct FUN_00a57890_shell
{
    void* m_iWordAt00;
    const char* m_cByteAtOffset1;
    void __thiscall NiTextKey_SetText(const char** kText);
};

// @fnv 0x00a57890
// src: XBOX_DEBUG_PDB 0x00a57890
// pdb: NiTextKey::SetText | NiTextKey.obj | debug, call graph, high
// pdb params: kText
void __thiscall FUN_00a57890_shell::NiTextKey_SetText(const char** kText)
{
    const char* t = *kText;
    if (m_cByteAtOffset1 != t)
    {
        if (t != _EmptyFS)
            InterlockedIncrement((volatile long*)(t - 8));
        if (m_cByteAtOffset1 != _EmptyFS)
            InterlockedDecrement((volatile long*)(m_cByteAtOffset1 - 8));
        m_cByteAtOffset1 = t;
    }
}

extern int DAT_011f4500;
extern int DAT_011f4504;
extern char DAT_011f4580;

struct CRITICAL_SECTION_STUB
{
    int a;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_STUB*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_STUB*);

// @fnv 0x00a5f7b0
// src: COMMUNITY 0x00a5f7b0
// pdb: NiTexture::AddTextureToList | NiXenonDirect3DTexture.obj | retail, upstream name already matches, high
void __fastcall NiTexture_AddTextureToList(int pNode)
{
    EnterCriticalSection((CRITICAL_SECTION_STUB*)&DAT_011f4580);
    if (DAT_011f4500 == 0)
    {
        DAT_011f4500 = pNode;
    }
    if (DAT_011f4504 != 0)
    {
        *(int*)(DAT_011f4504 + 0x2c) = pNode;
        *(int*)(pNode + 0x28) = DAT_011f4504;
    }
    else
    {
        *(int*)(pNode + 0x28) = 0;
    }
    DAT_011f4504 = pNode;
    *(int*)(pNode + 0x2c) = 0;
    LeaveCriticalSection((CRITICAL_SECTION_STUB*)&DAT_011f4580);
}


struct FUN_00a413d0_pair
{
    unsigned int m_key0;
    unsigned int m_key1;
};

struct FUN_00a413d0_cls
{
    unsigned int m_unk00;
    FUN_00a413d0_pair** m_ppItems;
    unsigned short m_unk08;
    unsigned short m_uiItemCount;
    int FindPairIndex(unsigned int key0, unsigned int key1);
};

// @fnv 0x00a413d0
int FUN_00a413d0_cls::FindPairIndex(unsigned int key0, unsigned int key1)
{
    int result = -1;
    for (unsigned int i = 0; i < m_uiItemCount; ++i)
    {
        FUN_00a413d0_pair* item = m_ppItems[i];
        if (item->m_key0 == key0 && item->m_key1 == key1)
        {
            result = (int)i;
        }
    }
    return result;
}

class HandlerObject
{
  public:
    virtual void unk00();
    virtual void Handle(void* pArg);
};

struct HandlerEntry
{
    unsigned int m_key;
    HandlerObject* m_pEntryObject;
};

struct HandlerArg
{
    int unk00;
    int unk04;
    unsigned int m_key;
};

class FUN_00a41410_cls
{
  public:
    int unk00;
    HandlerEntry** m_ppEntries;
    unsigned short unk08;
    unsigned short m_uiItemCount;

    void DispatchByKey(HandlerArg* a1);
};

// Iterates the entry table and calls Handle on each entry whose m_key matches the argument's m_key.
// @fnv 0x00a41410
// pdb: BSAnimNoteListener::Update | BSAnimNoteListener.obj | debug, call graph, medium
// pdb params: apNote
// pdb locals: ui
void FUN_00a41410_cls::DispatchByKey(HandlerArg* a1)
{
    for (unsigned int i = 0; i < m_uiItemCount; ++i)
    {
        HandlerEntry* e = m_ppEntries[i];
        if (e->m_key == a1->m_key)
        {
            e->m_pEntryObject->Handle(a1);
        }
    }
}

// @fnv 0x00a42290
void NiFloatInterpolator::SetKeys(TimedAnimationKey* keys, unsigned count, NiAnimationKey::KeyType type)
{
    if (count)
    {
        if (!m_spFloatData.m_pObject)
            m_spFloatData = new NiFloatData;
        m_spFloatData->SetKeys(keys, count, type);
        m_uiLastIdx = 0;
    }
    else if (m_spFloatData.m_pObject)
        m_spFloatData->SetKeys(nullptr, 0, NiAnimationKey::NOINTERP);
}

// The original setters release the old child before storing and retaining the new one.
// This array is released explicitly in reverse order by the look-at destructor.
static void ReplaceLookAtChild(NiInterpolator*& current, NiInterpolator* value)
{
    if (current == value)
        return;
    if (current)
        current->NiRefObject::DecRefCount();
    current = value;
    if (current)
        current->NiRefObject::IncRefCount();
}

// @fnv 0x00a42310
void NiLookAtInterpolator::SetTranslateInterpolator(NiInterpolator* value)
{
    ReplaceLookAtChild(m_aspInterpolators[0], value);
}

// @fnv 0x00a42380
void NiLookAtInterpolator::SetRollInterpolator(NiInterpolator* value)
{
    ReplaceLookAtChild(m_aspInterpolators[1], value);
}

// @fnv 0x00a423f0
void NiLookAtInterpolator::SetScaleInterpolator(NiInterpolator* value)
{
    ReplaceLookAtChild(m_aspInterpolators[2], value);
}

void __cdecl NiOldAnimationConverter_ConvertRollController(NiRollController* source);
void __cdecl NiOldAnimationConverter_ConvertPathController(NiPathController* source);

// @fnv 0x00a42b70
void __cdecl NiOldAnimationConverter_RecurseScene(NiStream& stream, NiObject* object)
{
    if (!object || !object->IsKindOfType(&FnvStartup::NiAVObjectRTTI))
        return;
    auto* scene = static_cast<NiAVObject*>(object);
    auto* controller = scene->m_spControllers;
    while (controller)
    {
        // Conversion may unlink the controller being visited.
        auto* next = controller->m_spNext.m_pObject;
        if (controller->IsKindOfType(&NiRollController::ms_RTTI))
            NiOldAnimationConverter_ConvertRollController(static_cast<NiRollController*>(controller));
        else if (controller->IsKindOfType(&NiLookAtController::ms_RTTI))
            NiOldAnimationConverter_ConvertLookAtController(static_cast<NiLookAtController*>(controller));
        else if (controller->IsKindOfType(&NiPathController::ms_RTTI))
            NiOldAnimationConverter_ConvertPathController(static_cast<NiPathController*>(controller));
        controller = next;
    }

    if (auto* node = scene->IsSceneNode())
        for (unsigned i = 0; i < node->m_kChildren.m_usSize; ++i)
            NiOldAnimationConverter_RecurseScene(stream, node->m_kChildren.m_pBase[i].m_pObject);
}

// @fnv 0x00a42c80
void __cdecl NiOldAnimationConverter_Convert(NiStream& stream, NiObject* object)
{
    if (stream.m_uiNifFileVersion < 0x0a010068 && object && object->IsKindOfType(&FnvStartup::NiObjectNETRTTI))
        NiOldAnimationConverter_RecurseScene(stream, object);
}

// @fnv 0x00a42f80
BSBlendTreadTransfInterpolator::~BSBlendTreadTransfInterpolator() = default;

struct FUN_00a44830_base
{
    virtual ~FUN_00a44830_base();
};

struct FUN_00a44830_cls : FUN_00a44830_base
{
    virtual ~FUN_00a44830_cls();
};

// @fnv 0x00a44830
FUN_00a44830_cls::~FUN_00a44830_cls()
{}

// @fnv 0x00a44ff0
NiObject* __cdecl NiUVData::CreateObject()
{
    return new NiUVData;
}

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
extern int DAT_0109893c;
struct RefObject
{
    virtual void GetRTTI();
    virtual void DeleteThis();
    volatile long referenceCount;
    void DecRefCount()
    {
        if (InterlockedDecrement(&referenceCount) == 0)
            DeleteThis();
    }
};
struct RefPointer
{
    RefObject* object;
    void Clear()
    {
        if (object)
        {
            object->DecRefCount();
            object = 0;
        }
    }
    void Release()
    {
        if (object)
            object->DecRefCount();
    }
};
struct ParentData
{
    void* vtable;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    void FUN_00a6d290();
};
void __cdecl _NiFree_00aa10f0(void*);
struct FUN_00a49d60 : public ParentData
{
    RefPointer first;
    RefPointer second;
    void* resource;
    ~FUN_00a49d60();
};
// @fnv 0x00a49d60
// pdb: NiPathController::~NiPathController | NiPathController.obj | debug, call graph, medium
FUN_00a49d60::~FUN_00a49d60()
{
    vtable = &DAT_0109893c;
    first.Clear();
    second.Clear();
    _NiFree_00aa10f0(resource);
    second.Release();
    first.Release();
    ParentData::FUN_00a6d290();
}

struct FUN_00a53c90_Node
{
    FUN_00a53c90_Node* m_pNext;
    unsigned int m_uiKey;
    unsigned char m_ucFlag;
};

class FUN_00a53c90_cls
{
  public:
    virtual void* vSlot0();
    virtual unsigned int vSlot1(unsigned int key);
    unsigned int m_uiCount;
    FUN_00a53c90_Node** m_ppItems;
    void GetNextEntry(FUN_00a53c90_Node** ppCur, unsigned int* pKey, unsigned char* pFlag);
};

// Reads the current node's key and flag, advances the cursor to the next node or the next non-empty bucket, and clears it when exhausted.
// @fnv 0x00a53c90
void FUN_00a53c90_cls::GetNextEntry(FUN_00a53c90_Node** ppCursor, unsigned int* pKeyOut, unsigned char* pFlagOut)
{
    FUN_00a53c90_Node* node = *ppCursor;
    *pKeyOut = node->m_uiKey;
    *pFlagOut = node->m_ucFlag;
    if (node->m_pNext != 0)
    {
        *ppCursor = node->m_pNext;
        return;
    }
    unsigned int i = vSlot1(node->m_uiKey) + 1;
    if (i >= m_uiCount)
    {
        *ppCursor = 0;
        return;
    }
    FUN_00a53c90_Node** p = m_ppItems + i;
    do
    {
        FUN_00a53c90_Node* item = *p;
        if (item != 0)
        {
            *ppCursor = item;
            return;
        }
        ++i;
        ++p;
    } while (i < m_uiCount);
    *ppCursor = 0;
}

extern void* __cdecl _NiMalloc_00aa1070(unsigned int size);

struct FUN_00a54110
{
    int* pBuffer;
    unsigned int reservedSize;
    unsigned int size;

    FUN_00a54110(unsigned int count);
};

// Allocates a buffer of count ints (or null when count is 0), sets reservedSize to count and size to 0.
// @fnv 0x00a54110
// pdb: NiTPrimitiveArray<NiTPrimitiveSet<NiNode *> *>::NiTPrimitiveArray<NiTPrimitiveSet<NiNode *> *> | NiBSBoneLODController.obj | debug, object-file run extension, low
// pdb params: uiMaxSize, uiGrowBy
FUN_00a54110::FUN_00a54110(unsigned int count)
{
    if (count > 0)
    {
        pBuffer = static_cast<int*>(_NiMalloc_00aa1070(count * sizeof(int)));
    }
    else
    {
        pBuffer = 0;
    }
    reservedSize = count;
    size = 0;
}

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile* plAddend);

extern const char* g_pcNullString572;

class NiObjectBase572
{
  public:
    virtual ~NiObjectBase572() throw();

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
};

class FUN_00a572d0 : public NiObjectBase572
{
  public:
    virtual ~FUN_00a572d0() throw();

    NiPointer<NiRefObject> m_spFirst;
    NiFixedString m_kName;
    NiPointer<NiRefObject> m_spSecond;
};

// Destructor for FUN_00a572d0; releases m_spSecond, m_kName and m_spFirst via their member destructors.
// @fnv 0x00a572d0
// pdb: NiExtraDataController::~NiExtraDataController | NiExtraDataController.obj | retail, object-file gap fill, high
FUN_00a572d0::~FUN_00a572d0() throw()
{}

struct FUN_00a57580_cls
{
    int m_iWordAt00;
    int m_uiItemCount;
    int(__cdecl* m_fn)(FUN_00a57580_cls*, int, int, int*, int);
};

// @fnv 0x00a57580
// pdb: NiKFMTool::Sequence::Sequence | NiKFMTool.obj | debug, object-file run extension, low
int __cdecl InvokeAndAccumulate(FUN_00a57580_cls* pObj, int iValue)
{
    int n = 1;
    int r = pObj->m_fn(pObj, iValue, 1, &n, 1);
    pObj->m_uiItemCount += r;
    return r;
}

struct FUN_00a575b0_Object
{
    void* unk00;
    int unk04;
    int(__cdecl* unk08)(void*, int, int, int*, int);
};

// @fnv 0x00a575b0
// src: COMMUNITY 0x00a575b0
void __cdecl NiStreamLoadBinary_00a575b0(FUN_00a575b0_Object* object, int value)
{
    int result = 4;
    object->unk04 += object->unk08(object, value, 4, &result, 1);
}

struct SingletonTarget
{
    void __thiscall NiGlobalStringTable_FreeStrings();
};
extern SingletonTarget* g_011f42c0;

// @fnv 0x00a5b460
// src: COMMUNITY 0x00a5b460
void __cdecl NiGlobalStringTable_FreeUnusedStrings()
{
    g_011f42c0->NiGlobalStringTable_FreeStrings();
}

extern int DAT_0102102c;

struct Ent
{
    void* m_f0;
    char* m_str;
    int m_unk8;
    int m_unkC;
};

inline char* GetStr(Ent* e)
{
    return e->m_str;
}

struct CSImpl
{
    void* m_iFourthElementInteger[6];
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CSImpl* pcs);

struct FUN_00a5b470_cls
{
    int m_pad4;
    int m_pad8;
    int m_padC;
    Ent m_entries[0x200];
    char m_gap[0x74];
    CSImpl m_cs;
    void ResetEntries();
};

// @fnv 0x00a5b470
void FUN_00a5b470_cls::ResetEntries()
{
    DeleteCriticalSection(&m_cs);
    Ent* p = (Ent*)this + 0x201;
    for (int i = 0x200; i >= 0; --i)
    {
        p = p - 1;
        p->m_f0 = &DAT_0102102c;
        _NiFree_00aa10f0(GetStr(p));
    }
}

__declspec(dllimport) void __stdcall InitializeCriticalSection(void* pkSection);

extern int g_iA5B530Default;

struct A5B530Entry
{
    int* m_piSource;
    int m_iValue;
    short m_sA;
    short m_sB;
    short m_sC;
    short m_sCount;

    A5B530Entry()
    {
        m_sA = 0;
        m_sCount = 1;
        m_sB = 0;
        m_sC = 0;
        m_iValue = 0;
        m_piSource = &g_iA5B530Default;
    }
};

struct A5B530CriticalSection
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

class FUN_00a5b530
{
  public:
    A5B530Entry m_akEntries[0x201];
    int unk2010;
    int unk2014;
    int unk2018;
    int unk201C;
    int unk2020;
    int unk2024;
    int unk2028;
    int unk202C;
    int unk2030;
    int unk2034;
    int unk2038;
    int unk203C;
    int unk2040;
    int unk2044;
    int unk2048;
    int unk204C;
    int unk2050;
    int unk2054;
    int unk2058;
    int unk205C;
    int unk2060;
    int unk2064;
    int unk2068;
    int unk206C;
    int unk2070;
    int unk2074;
    int unk2078;
    int unk207C;
    A5B530CriticalSection m_kLock;

    FUN_00a5b530();
};

// Initializes the critical section and sets m_sCount to 10 for all 0x201 entries.
// @fnv 0x00a5b530
// pdb: NiGlobalStringTable::NiGlobalStringTable | NiGlobalStringTable.obj | retail, object-file run extension, low
// pdb locals: ui
FUN_00a5b530::FUN_00a5b530()
{
    InitializeCriticalSection(&m_kLock);
    for (unsigned int i = 0; i < 0x201; i++)
        m_akEntries[i].m_sCount = 10;
}

class A5B660Heap
{
  public:
    void Deallocate(void* apMem);
};

class A5B660StringTable
{
  public:
    ~A5B660StringTable();

    static void operator delete(void* pvMem)
    {
        reinterpret_cast<A5B660Heap&>(g_memoryManager).Deallocate(pvMem);
    }

    static A5B660StringTable* ms_pStringTable;

    static void NiGlobalStringTable__SDMShutdown();
};

// Deletes the static string table instance and clears the pointer to null.
// @fnv 0x00a5b660
// src: XBOX_RETAIL_PDB 0x00a5b660
// pdb: NiGlobalStringTable::_SDMShutdown | NiGlobalStringTable.obj | retail, call graph, high
void A5B660StringTable::NiGlobalStringTable__SDMShutdown()
{
    delete ms_pStringTable;
    ms_pStringTable = 0;
}

struct FUN_00a5b870_cls
{
    int unk00;
    unsigned short* m_pData;
    unsigned short unk08;
    unsigned short m_usSize;
    unsigned short m_usElementCount;
    void __thiscall SetEntry(unsigned int index, unsigned short* value);
};

// Grows the tracked size to cover index, adjusts a non-zero entry counter when the stored value changes, then writes value at index.
// @fnv 0x00a5b870
// pdb: bhkPackedNiTriStripsShape::`scalar deleting destructor' | bhkPackedNiTriStripsShape.obj | retail, object-file run extension, low
void __thiscall FUN_00a5b870_cls::SetEntry(unsigned int index, unsigned short* pusValue)
{
    if (index >= m_usSize)
    {
        m_usSize = (unsigned short)(index + 1);
        if (*pusValue != 0)
        {
            m_usElementCount++;
        }
    }
    else
    {
        if (*pusValue != 0)
        {
            unsigned short* data = m_pData;
            if (data[index] == 0)
            {
                m_usElementCount++;
            }
        }
        else
        {
            unsigned short* data = m_pData;
            if (data[index] != 0)
            {
                m_usElementCount += 0xffff;
            }
        }
    }
    m_pData[index] = *pusValue;
}

// Clone
// @fnv 0x00a5d2c0
// pdb: NiObject::Clone | NiObject.obj | retail, call graph, medium
// pdb locals: tempAutoEvent, pClone, kCloning
NiObject* NiObject::CloneObject(CloningProcess& kCloning)
{
    NiObject* pkClone = MakeClone(kCloning);
    ProcessClone(kCloning);
    return pkClone;
}

// NiRefObject

// @fnv 0x00a5d3d0
// pdb: NiRefObject::~NiRefObject | Animation.obj | debug, upstream name already matches, high
__declspec(noinline) NiRefObject::~NiRefObject()
{
    InterlockedDecrement((volatile long*)&ms_lObjectCount);
}

extern void* __cdecl Object_DispatchCommandFour(unsigned int);
extern int DAT_0109b5ac;
extern int DAT_0101fbd4;
struct NiObjectBase
{
    void __thiscall FUN_00a5aa20();
};
struct ObjectState
{
    void* reference;
    unsigned int count;
    unsigned short first;
    unsigned short second;
    unsigned short third;
    unsigned short enabled;
};
// @fnv 0x00a5f030
// src: EXE 0x00a5f030
// pdb: NiNode::CreateObject | NiNode.obj | retail, upstream name already matches, high
// pdb locals: pkObject
NiObjectBase* __cdecl NiNode_CreateObject()
{
    NiObjectBase* object = static_cast<NiObjectBase*>(Object_DispatchCommandFour(0xac));
    if (object)
    {
        object->FUN_00a5aa20();
        *reinterpret_cast<void**>(object) = &DAT_0109b5ac;
        ObjectState* state = reinterpret_cast<ObjectState*>(reinterpret_cast<char*>(object) + 0x9c);
        state->first = 0;
        state->enabled = 1;
        state->second = 0;
        state->third = 0;
        state->count = 0;
        state->reference = &DAT_0101fbd4;
        return object;
    }
    return 0;
}

struct CountedRef
{
    virtual void Vslot00(int flags);
    virtual void DeleteThis();
    long m_iObjectReferenceCount;
};

extern int DAT_0109b9ec;
extern int DAT_0109b944;

struct FUN_00a5fca0_cls
{
    void* m_vptr;
    int unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20;
    CountedRef* m_24;
    int unk28, unk2C;
    GlobalStringHandle m_30;
    GlobalStringHandle m_34;
    CountedRef* m_38;
    CountedRef* m_3c;

    void NiTexture_RemoveTextureFromList();
    void DestroyFogProperty();
    void UpdateFields_00a5fca0();
};

// @fnv 0x00a5fca0
// src: GUESS 0x00a5fca0 (confidence: low)
void FUN_00a5fca0_cls::UpdateFields_00a5fca0()
{
    *(void* volatile*)&m_vptr = (void*)&DAT_0109b9ec;
    CountedRef* a = *(CountedRef* volatile*)&m_3c;
    if (a != 0)
    {
        if (InterlockedDecrement(&a->m_iObjectReferenceCount) == 0)
        {
            a->DeleteThis();
        }
        m_3c = 0;
    }
    CountedRef* b = m_38;
    if (b != 0)
    {
        if (InterlockedDecrement(&b->m_iObjectReferenceCount) == 0)
        {
            b->DeleteThis();
        }
        m_38 = 0;
    }
    CountedRef* c = m_3c;
    if (c != 0)
    {
        if (InterlockedDecrement(&c->m_iObjectReferenceCount) == 0)
        {
            c->DeleteThis();
        }
    }
    CountedRef* d = m_38;
    if (d != 0)
    {
        if (InterlockedDecrement(&d->m_iObjectReferenceCount) == 0)
        {
            d->DeleteThis();
        }
    }
    if (m_34 != ::NiGlobalStringTable::ms_pcEmptyString)
    {
        InterlockedDecrement((long*)(m_34 - 8));
    }
    if (m_30 != ::NiGlobalStringTable::ms_pcEmptyString)
    {
        InterlockedDecrement((long*)(m_30 - 8));
    }
    CountedRef* e = m_24;
    *(void* volatile*)&m_vptr = (void*)&DAT_0109b944;
    if (e != 0)
    {
        e->Vslot00(1);
    }
    NiTexture_RemoveTextureFromList();
    DestroyFogProperty();
}

// Destructor of an owning pointer array: remove and free every element, then the base frees the storage.

class A1450MemoryManager
{
  public:
    void Deallocate(void* apMem) throw();
};
extern A1450MemoryManager g_kA1450MemoryManager;

void __cdecl A1450NiFree(void* pvMem);

struct A1450Element
{
    int unk00;

    static void operator delete(void* pvMem)
    {
        g_kA1450MemoryManager.Deallocate(pvMem);
    }
};

typedef NiTArray<A1450Element*, NiTMallocInterface<A1450Element*> > A1450Array;
template <> inline NiTArray<A1450Element*, NiTMallocInterface<A1450Element*> >::~NiTArray()
{
        A1450NiFree(m_pBase);
    }
template <> inline A1450Element* NiTArray<A1450Element*, NiTMallocInterface<A1450Element*> >::RemoveEnd()
{
        if (m_usSize == 0)
            return 0;
        m_usSize--;
        A1450Element* pkElement = m_pBase[m_usSize];
        m_pBase[m_usSize] = 0;
        if (pkElement)
            m_usESize--;
        return pkElement;
    }

class A1450OwnedArray : public A1450Array
{
  public:
    void ClearAndDestroy();
};

// Deletes every element by repeatedly calling RemoveEnd, then runs the base A1450Array destructor.
// @fnv 0x00a41450
void A1450OwnedArray::ClearAndDestroy()
{
    unsigned int uiSize = m_usSize;
    for (unsigned int i = 0; i < uiSize; i++)
        delete RemoveEnd();
    A1450Array::~A1450Array();
}

// @fnv 0x00a42900
void __cdecl NiOldAnimationConverter_ConvertPathController(NiPathController* source)
{
    auto* target = static_cast<NiAVObject*>(source->m_pkTarget);
    NiPointer<NiTransformController> controller(
        static_cast<NiTransformController*>(target->GetController(&NiControllerTypes::Transform)));
    auto* path = new NiPathInterpolator(source->m_spPathData.m_pObject, source->m_spPctData.m_pObject);
    auto copyBits = [&](unsigned mask) {
        path->m_uFlags = (path->m_uFlags & ~mask) | (source->m_usFlags & mask);
    };
    copyBits(4 | 8);
    path->m_eBankDir = source->bankDirection;
    copyBits(0x10);
    if (path->m_uFlags & 0x10)
        path->SetConstantVelocityData();
    copyBits(0x20);
    path->m_fMaxBankAngle = source->bankAngle;
    path->m_fSmoothing = source->smoothing;
    path->m_sFollowAxis = source->axis;
    copyBits(0x40 | 2);

    if (controller.m_pObject && !controller->GetInterpolator(0))
    {
        controller->SetInterpolator(path, 0);
        CopyControllerSettings(source, controller.m_pObject);
    }
    else
    {
        controller = new NiTransformController;
        controller->SetInterpolator(path, 0);
        controller->SetTarget(target);
        CopyControllerSettings(source, controller.m_pObject);
        // SetTarget prepends the new controller. Splice it in place of the old one.
        target->SetControllers(controller->m_spNext.m_pObject);
        controller->m_spNext = source->m_spNext;
        source->m_spNext = controller.m_pObject;
    }
    path->Collapse();
    if (target)
        target->RemoveController(source);
}

// @fnv 0x00a47ce0
// src: XBOX_RETAIL_PDB 0x00a47ce0
// pdb: NiSequence::ConvertSequence | NiSequence.obj | retail, object-file gap fill, high
// pdb params: kStream, uiIndex, pcSequenceName
// pdb locals: pkStringData, pkContainer, pkController, i, pkSequence, spTimeController, pkTextKeys, pkExtra, spNextTimeController
NiSequence* NiSequence::ConvertSequence(NiStream& stream, unsigned index, const char* name)
{
    if (stream.m_uiNifFileVersion >= 0x04010003 || index >= stream.m_kTopObjects.m_uiSize)
        return nullptr;
    auto* root = stream.m_kTopObjects.m_pBase[index].m_pObject;
    auto* helper = root ? static_cast<NiSequenceStreamHelper*>(
        root->DynamicCast(&NiSequenceStreamHelper::ms_RTTI)) : nullptr;
    if (!helper)
        return nullptr;

    auto* sequence = new NiSequence(name ? name : helper->m_kName.m_kHandle, 12, 12);
    sequence->m_uiSequenceValue = 0;
    for (unsigned short i = 0; i < helper->m_usExtraDataSize; ++i)
    {
        auto* extra = helper->m_ppkExtra[i];
        auto* keys = extra ? extra->DynamicCast(&NiTextKeyExtraData::ms_RTTI) : nullptr;
        if (keys)
        {
            sequence->SetTextKeyData(static_cast<NiTextKeyExtraData*>(keys));
            helper->RemoveExtraDataAt(i);
            break;
        }
    }

    // Legacy helpers pair each remaining string payload with one controller.
    // The helper keeps the head. Only the links between controllers are cut.
    NiPointer<NiTimeController> controller(helper->m_spControllers);
    for (unsigned short i = 0; i < helper->m_usExtraDataSize; ++i)
    {
        auto* extra = static_cast<NiStringExtraData*>(
            helper->m_ppkExtra[i]->DynamicCast(&NiStringExtraData::ms_RTTI));
        auto* transform = static_cast<NiTransformController*>(
            controller->DynamicCast(&NiControllerTypes::Transform));
        sequence->AddNameControllerPair(extra->GetString().m_kHandle, transform);
        NiPointer<NiTimeController> next(controller->m_spNext);
        controller->m_spNext = nullptr;
        controller = next;
    }
    helper->RemoveAllExtraData();
    return sequence;
}

// @fnv 0x00a47f40
// This overload selects a top-level object from an already loaded KF stream.
void NiSequence::CreateFromKFFile(NiStream& stream, unsigned index, NiPointer<NiSequence>& result, const char* name)
{
    NiPointer<NiSequence> sequence;
    if (stream.m_uiNifFileVersion < 0x04010003)
        sequence = ConvertSequence(stream, index, name);
    else if (index < stream.m_kTopObjects.m_uiSize)
    {
        auto* object = stream.m_kTopObjects.m_pBase[index].m_pObject;
        if (object)
            sequence = static_cast<NiSequence*>(object->DynamicCast(&ms_RTTI));
    }
    if (sequence.m_pObject && name)
        sequence->SetName(name);
    result = sequence;
}

void __cdecl FUN_00a57130(int a1);
// @fnv 0x00a41220
// src: XBOX_PDB 0x00a41220
// pdb: NiColorExtraDataController::SaveBinary | NiColorExtraDataController.obj | debug, upstream name already matches, high
// pdb params: kStream
void __cdecl NiColorExtraDataController_SaveBinary(int kStream)
{
    FUN_00a57130(kStream);
}

// @fnv 0x00a420e0
// src: GAMEBRYO_LIB 0x00a420e0
void __cdecl NiInterpScalar_AdjustBezier(float a0, float a1, float* p2, float a3, float a4, float* p5, float a6, float a7, float* p8,
                          float* p9)
{
    float f = a3 - a0;
    float e = a4 - a1;
    float d = a6 - a1;
    float u = a4 - a6;
    float r = d / e;
    float h = *p2 - f * 2.0 + *p5;
    float fTermM = f * 3.0 - *p2 * 2.0 - *p5;
    float s = ((h * 3.0 * r + 2.0 * fTermM) * r + *p2) / e;
    *p8 = s;
    *p9 = s * u;
    *p8 *= d;
    *p2 *= d / e;
    *p5 *= u / e;
}

struct FUN_00a44840_stub
{
    void* __thiscall NiObject_CreateClone(unsigned int);
};
// @fnv 0x00a44840
// src: COMMUNITY 0x00a44840
void* __thiscall FUN_00a44840_stub::NiObject_CreateClone(unsigned int)
{
    return this;
}

extern "C" void __cdecl FUN_00a39010();

// @fnv 0x00a57c00
// src: XBOX_PDB 0x00a57c00
// pdb: NiBoolInterpController::SaveBinary | NiBoolInterpController.obj | debug, upstream name already matches, high
// pdb params: kStream
void __cdecl NiBoolInterpController_SaveBinary()
{
    FUN_00a39010();
}

struct FUN_00a5d320_Class
{
    void __thiscall FUN_00a5d320(void* arg1, unsigned int arg2);
};

// @fnv 0x00a5d430
// pdb: NiObject::ProcessClone | NiObject.obj | debug, upstream name already matches, high
// pdb params: kCloning
void NiObject::ProcessClone(CloningProcess& kCloning)
{

    void* map_ptr = *(void**)(reinterpret_cast<char*>(&kCloning) + 4);
    ((FUN_00a5d320_Class*)map_ptr)->FUN_00a5d320(this, 1);
}

// @fnv 0x00a5d610
// pdb: NiObject::LoadBinary | NiObject.obj | retail, upstream name already matches, high
// pdb params: stream
// pdb locals: uiID
void NiObject::LoadBinary(NiStream& arStream)
{
    NiStream* stream = &arStream;
    if (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(stream) + 0xd8) >= 0x05000006 && *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(stream) + 0xd8) < 0x0a010072)
    {
        unsigned int groupId;
        (*reinterpret_cast<NiBinaryStream**>(reinterpret_cast<char*>(stream) + 0x24c))->ReadGroupId(&groupId);
        SetGroup(stream->GetObjectGroup(groupId));
    }
}

extern int g_011f36dc_arg1;

struct A5D6E0This : NiRefObject
{
    void AppendCameraPathEntries(NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*> >*);
};
extern void* __cdecl NiViewerStrings_NiGetViewerString_Title(int);
extern void* __cdecl NiGetViewerString_00a7d5a0(const char*, void*);
extern void* __cdecl NiGetViewerString_00a7d510(const char*, unsigned int);
// Appends three values obtained from FUN_00a7d330, FUN_00a7d5a0 and FUN_00a7d510 to the array, growing it via SetSize when full.
// @fnv 0x00a5d6e0
// pdb: NiObject::GetViewerStrings | NiObject.obj | retail, string-set bridge, high
// pdb params: pStrings
void A5D6E0This::AppendCameraPathEntries(NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*> >* pStrings)
{
    NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*> >* entries;
    unsigned int size;
    unsigned int maxSize;
    {
        BGSCameraPath* firstValue = (BGSCameraPath*)NiViewerStrings_NiGetViewerString_Title(g_011f36dc_arg1);
        entries = pStrings;
        size = entries->m_usSize;
        maxSize = entries->m_usMaxSize;
        if (size >= maxSize)
            reinterpret_cast<NiTPrimitiveArray<char*>*>(entries)->SetSize(
                size + entries->m_usGrowBy);
        entries->SetAt(size, firstValue);
    }
    {
        BGSCameraPath* currentValue = (BGSCameraPath*)NiGetViewerString_00a7d5a0("this", this);
        size = entries->m_usSize;
        maxSize = entries->m_usMaxSize;
        if (size >= maxSize)
            reinterpret_cast<NiTPrimitiveArray<char*>*>(entries)->SetSize(
                size + entries->m_usGrowBy);
        entries->SetAt(size, currentValue);
    }
    {
        unsigned int referenceCount = m_uiRefCount;
        BGSCameraPath* currentValue = (BGSCameraPath*)NiGetViewerString_00a7d510("m_uiRefCount", referenceCount);
        size = entries->m_usSize;
        maxSize = entries->m_usMaxSize;
        if (size >= maxSize)
            reinterpret_cast<NiTPrimitiveArray<char*>*>(entries)->SetSize(
                size + entries->m_usGrowBy);
        entries->SetAt(size, currentValue);
    }
}

// PC 00a5d7a0 and 00a5d7b0 are direct jumps to NiObjectNET::CopyMemberData
// and NiObjectNET::SaveBinary, respectively. Derived classes inherit both.

extern int DAT_0101dce4;
extern char DAT_011f4400;
void __cdecl _delete(void*, unsigned int);
__declspec(dllimport) long __stdcall InterlockedDecrement(long volatile* Addend);

// Sets the vtable to DAT_0101dce4, decrements DAT_011f4400, and frees this if flags has bit 0 set.
// @fnv 0x00a5d4e0
// pdb: NiObject::CopyMembers | NiObject.obj | debug, object-file run extension, low
// pdb params: pDest, kCloning
void* __fastcall DeleteNiRefObject(NiRefObject* object, void*, unsigned char flags)
{
    *reinterpret_cast<void**>(object) = &DAT_0101dce4;
    InterlockedDecrement((long volatile*)&DAT_011f4400);
    if (flags & 1)
        _delete(object, 8);
    return object;
}

// Constructs a CloningProcess (0x101), calls this object's MakeClone and ProcessClone with it, deletes its two maps, and returns the clone.
// @fnv 0x00a5d680
// pdb: NiObject::Clone | NiObject.obj | retail, call graph, high
// pdb locals: tempAutoEvent, pClone, kCloning
NiObject* NiObject::Clone()
{
    CloningProcess kCloning(0x101);
    NiObject* pkClone = MakeClone(kCloning);
    ProcessClone(kCloning);
    delete kCloning.m_pCloneMap;
    delete kCloning.m_pProcessMap;
    return pkClone;
}

// @fnv 0x00a427e0
void __cdecl NiOldAnimationConverter_ConvertRollController(NiRollController* source)
{
    auto* target = source->m_pkTarget;
    for (auto* current = target->m_spControllers; current; current = current->m_spNext.m_pObject)
    {
        if (!current->IsKindOfType(&NiControllerTypes::Transform))
            continue;
        auto* controller = static_cast<NiTransformController*>(current);
        auto* track = controller->GetInterpolator(0);
        if (!track || !track->IsKindOfType(&NiLookAtInterpolator::ms_RTTI))
            continue;

        auto* look = static_cast<NiLookAtInterpolator*>(track);
        look->SetRollInterpolator(new NiFloatInterpolator(source->m_spFloatData));
        CopyControllerSettings(source, controller);
        float start, end;
        look->GetInterpolatorTimeRange(start, end);
        look->SetActiveTimeRange(start, end);
        controller->AdvanceControllerTime();
        look->Collapse();
        break;
    }
    target->RemoveController(source);
}

void __cdecl _NiFree_00aa10f0(void*);

struct ArrayBuffer
{
    void* m_pBuffer;
    void _NiFree_00aa10f0_Thunk();
};

// @fnv 0x00a541e0
// src: GUESS 0x00a541e0 (confidence: medium)
void ArrayBuffer::_NiFree_00aa10f0_Thunk()
{
    _NiFree_00aa10f0(m_pBuffer);
}

struct FUN_00a5b790_cls
{
    unsigned int m_00;
    unsigned short* m_04;
    unsigned short m_08;
    unsigned short m_0a;
    unsigned short m_0c;

    void NiTArray_unsigned_short_NiTMallocInterface_unsigned_short_SetSize(unsigned int newSize);
};

void* __cdecl _NiMalloc_00aa1070(unsigned int size);
void __cdecl _NiFree_00aa10f0(void* p);

template <class T> struct Alloc
{
    static T* AllocMem(unsigned int n)
    {
        return (T*)_NiMalloc_00aa1070(n * sizeof(T));
    }
};

// Resizes the m_04 buffer to newSize, zeroing new slots, adjusting m_0c for cleared slots, and freeing the old buffer.
// @fnv 0x00a5b790
// src: COMMUNITY 0x00a5b790
// pdb: NiTArray<unsigned short,NiTMallocInterface<unsigned short> >::SetSize | bhkPackedNiTriStripsShape.obj | retail, call graph (shared callers), low
// pdb params: uiMaxSize
// pdb locals: pSaveBase, i
void FUN_00a5b790_cls::NiTArray_unsigned_short_NiTMallocInterface_unsigned_short_SetSize(unsigned int newSize)
{
    if (newSize == m_08)
        return;
    if (newSize < m_0a)
    {
        for (unsigned short i = (unsigned short)newSize; i < m_0a; i++)
        {
            if (m_04[i] != 0)
            {
                m_04[i] = 0;
                m_0c += 0xffff;
            }
        }
        m_0a = (unsigned short)newSize;
    }

    unsigned short* old = m_04;
    m_08 = (unsigned short)newSize;
    if (newSize > 0)
    {
        m_04 = Alloc<unsigned short>::AllocMem(m_08);
        unsigned short i;
        for (i = 0; i < m_0a; i++)
        {
            m_04[i] = old[i];
        }
        for (i = m_0a; i < m_08; i++)
        {
            m_04[i] = 0;
        }
    }
    else
    {
        m_04 = 0;
    }
    _NiFree_00aa10f0(old);
}

// Invokes the virtual vf09 on pStream, passing this object as the owner argument.
// @fnv 0x00a5d2f0
// pdb: NiObject::RegisterStreamables | NiObject.obj | debug, upstream name already matches, high
// pdb params: stream
bool NiObject::RegisterStreamables(NiStream& stream)
{
    return stream.RegisterSaveObject(this);
}

namespace sa5f8b0 {

class Task
{
  public:
    virtual ~Task();
};

class Owner;

class Manager
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void va0();
    virtual void va4();
    virtual void va8();
    virtual void vac();
    virtual void vb0();
    virtual void vb4();
    virtual void vb8();
    virtual void vbc();
    virtual void vc0();
    virtual void vc4();
    virtual void vc8();
    virtual void vcc();
    virtual void vd0();
    virtual void vd4();
    virtual void vd8();
    virtual void vdc();
    virtual void ve0();
    virtual void ve4();
    virtual void ve8();
    virtual void vec();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfc();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10c();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11c();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12c();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual bool CanAttach(Owner* pkOwner);
};

extern Manager* DAT_011f4748;
extern bool DAT_011f4448;

class Owner
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void va0();
    virtual void va4();
    virtual void OnAttach();

    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int m_iTarget;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    bool m_bVisible;
    unsigned char unk041;
    unsigned char unk042;
    unsigned char unk043;
    Task* m_pkTask;

    bool NiSourceTexture_CreateRendererData();
};

// Returns false if there is no manager, true if m_iTarget is set (deleting m_pkTask in both), else false if CanAttach fails or true after clearing m_pkTask.
// @fnv 0x00a5f8b0
// src: XBOX_PDB 0x00a5f8b0
// pdb: NiSourceTexture::CreateRendererData | NiSourceTexture.obj | retail, upstream name already matches, high
// pdb locals: pkRenderer
bool Owner::NiSourceTexture_CreateRendererData()
{
    Manager* pkManager = DAT_011f4748;
    if (!pkManager)
    {
        if (m_pkTask)
        {
            delete m_pkTask;
            m_pkTask = 0;
        }
        return false;
    }
    if (m_iTarget)
    {
        if (m_pkTask)
        {
            delete m_pkTask;
            m_pkTask = 0;
        }
        return true;
    }
    if (!pkManager->CanAttach(this))
        return false;
    if (DAT_011f4448 && m_iTarget && m_bVisible)
        OnAttach();
    m_pkTask = 0;
    return true;
}

}

namespace sa5f940 {

struct Source
{
    int unk000;
    int unk004;
    int unk008;
    int m_iValue;
};

struct Ref64
{
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int* m_piValue;
};

struct Ref54
{
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int* m_piValue;
};

struct Owner
{
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    Source* m_pkSource;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    Ref64* m_pkRef64;
    Ref54* m_pkRef54;

    int GetValue();
};

// Returns the value from m_pkSource, m_pkRef64, or m_pkRef54 in that priority order, or 0 if none are set.
// @fnv 0x00a5f940
int Owner::GetValue()
{
    if (m_pkSource)
        return m_pkSource->m_iValue;
    if (m_pkRef64)
        return *m_pkRef64->m_piValue;
    if (m_pkRef54)
        return *m_pkRef54->m_piValue;
    return 0;
}

}

namespace sa5f970 {

struct Source
{
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int m_iValue;
};

struct Ref68
{
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int* m_piValue;
};

struct Ref58
{
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int* m_piValue;
};

struct Owner
{
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    Source* m_pkSource;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    Ref68* m_pkRef68;
    Ref58* m_pkRef58;

    int NiSourceTexture_GetHeight();
};

// @fnv 0x00a5f970
// src: XBOX_PDB 0x00a5f970
// pdb: NiSourceTexture::GetHeight | NiSourceTexture.obj | debug, upstream name already matches, high
int Owner::NiSourceTexture_GetHeight()
{
    if (m_pkSource)
        return m_pkSource->m_iValue;
    if (m_pkRef68)
        return *m_pkRef68->m_piValue;
    if (m_pkRef58)
        return *m_pkRef58->m_piValue;
    return 0;
}

}

// PC 00a5f9a0: NiSourceTexture::LinkObject lives in fnv_native_nisourcetexture.inl.

// PC 00a5fa50: NiSourceTexture::PostLinkObject shares the stream cleanup lock.

// PC 00a5fa90: NiSourceTexture::RegisterStreamables uses the shared texture and stream types.

namespace sa5fae0 {

class Object
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual bool IsEqual(Object* pkObject);
};


class Controller
{
  public:
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int m_i18;
    int m_i1c;
    int m_i20;
    int unk024;
    int unk028;
    int unk02c;
    int m_i30;
    int unk034;
    NiPointer<Object> m_spB;
    NiPointer<Object> m_spA;
    bool m_b40;
    bool m_b41;
    bool m_b42;

    bool NiSourceTexture_IsEqual(Controller* pkObject);
};

// Returns true if FUN_00a62140 passes and m_i18, m_i1c, m_i20, m_i30, the three bool flags, and objects m_spA and m_spB all match pkOther.
// @fnv 0x00a5fae0
// src: XBOX_PDB 0x00a5fae0
// pdb: NiSourceTexture::IsEqual | NiSourceTexture.obj | retail, upstream name already matches, high
// pdb params: pkObject
// pdb locals: pkTexture
bool Controller::NiSourceTexture_IsEqual(Controller* pkObject)
{
    // This texture shares the PC base-comparison thunk, not the property layout.
    if (!reinterpret_cast<NiObjectNET*>(this)->NiObjectNET::IsEqual(reinterpret_cast<NiObject*>(pkObject)))
        return false;
    if (m_i30 != pkObject->m_i30)
        return false;
    if ((m_spA && !pkObject->m_spA) || (!m_spA && pkObject->m_spA))
        return false;
    if (m_spA && !m_spA->IsEqual(pkObject->m_spA))
        return false;
    if ((m_spB && !pkObject->m_spB) || (!m_spB && pkObject->m_spB))
        return false;
    if (m_spB && !m_spB->IsEqual(pkObject->m_spB))
        return false;
    if (m_i18 != pkObject->m_i18 || m_i20 != pkObject->m_i20 || m_i1c != pkObject->m_i1c)
        return false;
    if (m_b40 != pkObject->m_b40 || m_b41 != pkObject->m_b41 || m_b42 != pkObject->m_b42)
        return false;
    return true;
}

}

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile*);

class PixelDataFFE0
{
  public:
    virtual void vf00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class ImageConverterFFE0
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual PixelDataFFE0* LoadPixelDataFromFile(const char* filename, PixelDataFFE0* existing, unsigned int flags);
};

ImageConverterFFE0* FUN_00a76640() throw();

class PixelDataHolderFFE0
{
  public:
    PixelDataFFE0* m_pObject;

    __declspec(noinline) void FUN_00c663d0(PixelDataFFE0** value) throw();
};

void PixelDataHolderFFE0::FUN_00c663d0(PixelDataFFE0** value) throw()
{
    m_pObject = *value;
}

class SourceTextureFFE0
{
  public:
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
    GlobalStringHandle m_name;
    const char* m_pcFilename;
    void* m_pkPersistentData;
    PixelDataHolderFFE0 m_spPixelData;

    void LoadPixelData();
};

// Load only a named source with neither pixel data nor persistent data.
// @fnv 0x00a5ffe0
void SourceTextureFFE0::LoadPixelData()
{
    if (m_name != ::NiGlobalStringTable::ms_pcEmptyString && m_spPixelData.m_pObject == 0 && m_pkPersistentData == 0)
    {
        PixelDataHolderFFE0* pixelData = &m_spPixelData;
        ImageConverterFFE0* converter = FUN_00a76640();
        PixelDataFFE0* existing = pixelData->m_pObject;
        const char* filename = m_pcFilename;

        PixelDataFFE0* result = converter->LoadPixelDataFromFile(filename, existing, 0);

        if (result)
            InterlockedIncrement(&result->m_uiRefCount);

        if (pixelData->m_pObject != 0)
        {
            if (result != pixelData->m_pObject)
                pixelData->FUN_00c663d0(&result);
        }
        else
        {
            pixelData->FUN_00c663d0(&result);
        }

        if (result && InterlockedDecrement(&result->m_uiRefCount) == 0)
            result->DeleteThis();
    }
}

extern "C" unsigned long __readfsdword(unsigned long);
extern "C" volatile unsigned long _tls_index;
extern unsigned int DAT_011f42c8;
extern unsigned int DAT_011f42c4;

struct ThreadedTableEntry
{
    void __thiscall NiTPrimitiveArray_DWORD_AddFirstEmpty(const char** key);
};

struct ThreadedTable
{
    unsigned int __thiscall NiGlobalStringTable_HashFunction(const char* key, unsigned int flags);
    void __thiscall NiGlobalStringTable_InsertString(const char** kHandle, unsigned int stLen);
};

// Temporarily sets per-thread field 0x2b4 to 8; under the lock calls FUN_00a5b4b0 on the entry indexed by FUN_00a5b270 and updates two counters.
// @fnv 0x00a5b5a0
// src: XBOX_PDB 0x00a5b5a0
// pdb: NiGlobalStringTable::InsertString | NiGlobalStringTable.obj | retail, upstream name already matches, high
// pdb params: kHandle, stLen
// pdb locals: tempMemContext, pcString, uiHash
void __thiscall ThreadedTable::NiGlobalStringTable_InsertString(const char** kHandle, unsigned int stLen)
{
    unsigned int tlsIndex = _tls_index;
    unsigned char* threadData = reinterpret_cast<unsigned char**>(__readfsdword(0x2c))[tlsIndex];
    const unsigned int previousMode = *reinterpret_cast<unsigned int*>(threadData + 0x2b4);
    *reinterpret_cast<unsigned int*>(threadData + 0x2b4) = 8;

    unsigned int index = NiGlobalStringTable_HashFunction(*kHandle, stLen);
    CRITICAL_SECTION_STUB* criticalSection =
        reinterpret_cast<CRITICAL_SECTION_STUB*>(reinterpret_cast<char*>(this) + 0x2080);
    EnterCriticalSection(criticalSection);

    const unsigned int entryOffset = index << 4;
    if (*reinterpret_cast<short*>(reinterpret_cast<char*>(this) + entryOffset + 0x0c) != 0)
        ++DAT_011f42c8;

    reinterpret_cast<ThreadedTableEntry*>(reinterpret_cast<char*>(this) + entryOffset)->NiTPrimitiveArray_DWORD_AddFirstEmpty(kHandle);
    ++DAT_011f42c4;
    LeaveCriticalSection(criticalSection);
    *reinterpret_cast<unsigned int*>(threadData + 0x2b4) = previousMode;
}

// @fnv 0x00a5d310
// pdb: NiObject::GetStreamableRTTI | NiObject.obj | debug, vtable slot, medium
const NiRTTI* NiObject::QueryRTTI()
{
    return GetRTTI();
}

// Returns false if object is null, otherwise whether the strings returned through vf08 of object and this compare equal with strcmp.
// @fnv 0x00a5d470
// pdb: NiObject::IsEqual | NiObject.obj | retail, vtable slot, high
// pdb params: pObject
bool NiObject::IsSameAs(NiObject* pObject)
{
    if (!pObject)
        return false;

    const char* target = pObject->GetRTTI()->m_pcName;
    const char* self = this->GetRTTI()->m_pcName;

    return strcmp(self, target) ? false : true;
}

struct StringBucket169
{
    unsigned int unk00;
    char** entries;
    unsigned short capacity;
    unsigned short count;
    unsigned short used;
    unsigned short grow;
};
struct StringRecord169
{
    unsigned int refs;
    unsigned int length;
};
struct StringTable169
{
    StringBucket169 buckets[513];
    unsigned int unk2010;
    unsigned int unk2014;
    unsigned int unk2018;
    unsigned int unk201c;
    unsigned int unk2020;
    unsigned int unk2024;
    unsigned int unk2028;
    unsigned int unk202c;
    unsigned int unk2030;
    unsigned int unk2034;
    unsigned int unk2038;
    unsigned int unk203c;
    unsigned int unk2040;
    unsigned int unk2044;
    unsigned int unk2048;
    unsigned int unk204c;
    unsigned int unk2050;
    unsigned int unk2054;
    unsigned int unk2058;
    unsigned int unk205c;
    unsigned int unk2060;
    unsigned int unk2064;
    unsigned int unk2068;
    unsigned int unk206c;
    unsigned int unk2070;
    unsigned int unk2074;
    unsigned int unk2078;
    unsigned int unk207c;
    CRITICAL_SECTION_STUB lock;
    unsigned int NiGlobalStringTable_HashFunction(const char*, unsigned int);
    char* NiGlobalStringTable_FindString(const char* pcString, unsigned int stLen);
};
// Hashes key, locks the table, scans the bucket's entries for an exact match, and returns the stored string or null.
// @fnv 0x00a5b300
// src: XBOX_PDB 0x00a5b300
// pdb: NiGlobalStringTable::FindString | NiGlobalStringTable.obj | retail, upstream name already matches, high
// pdb params: pcString, stLen
// pdb locals: uiBucketSize, uiHash, ui, kPossibleMatchString
char* StringTable169::NiGlobalStringTable_FindString(const char* pcString, unsigned int stLen)
{
    unsigned int uiHash = NiGlobalStringTable_HashFunction(pcString, stLen);
    CRITICAL_SECTION_STUB* bucket = &lock;
    EnterCriticalSection(bucket);
    unsigned int idx = buckets[uiHash].count;
    for (unsigned int i = 0; i < idx; ++i)
    {
        char* tmp = buckets[uiHash].entries[i];
        if (tmp == pcString ||
            (tmp && (reinterpret_cast<const StringRecord169*>(tmp) - 1)->length == stLen && strcmp(tmp, pcString) == 0))
        {
            LeaveCriticalSection(bucket);
            return tmp;
        }
    }
    LeaveCriticalSection(bucket);
    return 0;
}

// PC 00a5ba40: NiObjectNET::InsertExtraData is shared by both AddExtraData overloads.

struct a53540_Counted
{
    virtual void v00();
    virtual void Release();
    int refCount;
};

void __cdecl FUN_00aa1460(void* apMemory, unsigned int auiSize);

struct FUN_00a53540_cls
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    a53540_Counted* m_pCounted;
    int unk14;
    int unk18;
    int unk1c;

    void BaseCleanup();
    FUN_00a53540_cls* NiFloatInterpolator_Destroy_deleting_destructor_(unsigned char acFlags);
};

// Releases the m_pCounted reference, calls BaseCleanup, and frees this memory if acFlags has bit 0 set.
// @fnv 0x00a53540
// src: COMMUNITY 0x00a53540
// pdb: NiBoolInterpolator::`scalar deleting destructor' | NiBoolInterpolator.obj | retail, object-file gap fill, high
// pdb params: this
FUN_00a53540_cls* FUN_00a53540_cls::NiFloatInterpolator_Destroy_deleting_destructor_(unsigned char acFlags)
{
    a53540_Counted* pCounted = *(a53540_Counted* volatile*)&m_pCounted;
    if (pCounted != 0)
    {
        if (InterlockedDecrement((long volatile*)&pCounted->refCount) == 0)
        {
            pCounted->Release();
        }
    }
    BaseCleanup();
    if (acFlags & 1)
    {
        FUN_00aa1460(this, 0x18);
    }
    return this;
}

// Locks the table and, for each of its 513 buckets, frees string records whose refs is zero and clears their entry slots.
// @fnv 0x00a5b3c0
// src: COMMUNITY 0x00a5b3c0
void SingletonTarget::NiGlobalStringTable_FreeStrings()
{
    struct
    {
        CRITICAL_SECTION_STUB* m_pkLock;
        unsigned int m_uiLockCount;
    } kLock;
    // View of each StringBucket169 starting at its entries field (the bucket's vtable slot is never read here).
    struct BucketView
    {
        char** entries;
        unsigned short capacity;
        unsigned short count;
        unsigned short used;
        unsigned short grow;
        unsigned int nextVtable;
    };
    StringTable169* pkTable = (StringTable169*)this;
    kLock.m_pkLock = &pkTable->lock;
    EnterCriticalSection(kLock.m_pkLock);
    BucketView* pkBucket = (BucketView*)&pkTable->buckets[0].entries;
    unsigned int uiHash = 0x201;
    do
    {
        unsigned int uiSize = pkBucket->count;
        for (unsigned int ui = 0; ui < uiSize; ++ui)
        {
            char* pcString = pkBucket->entries[ui];
            if (pcString)
            {
                StringRecord169* pkRecord = (StringRecord169*)(pcString - 8);
                if (pkRecord->refs == 0)
                {
                    _NiFree_00aa10f0(pkRecord);
                    if (ui >= pkBucket->count)
                    {
                        pkBucket->count = ui + 1;
                    }
                    else if (pkBucket->entries[ui] != 0)
                    {
                        pkBucket->used--;
                    }
                    pkBucket->entries[ui] = 0;
                }
            }
        }
        pkBucket++;
    } while (--uiHash);
    LeaveCriticalSection(kLock.m_pkLock);
}

// Unlinks the given NiTexture node from the doubly linked list guarded by DAT_011f4580, updating head, tail and neighbour pointers.
// @fnv 0x00a5f800
// src: XBOX_PDB 0x00a5f800
// pdb: NiTexture::RemoveTextureFromList | NiXenonDirect3DTexture.obj | retail, upstream name already matches, high
void __fastcall NiTexture_RemoveTextureFromList(NiTexture* texture)
{
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION_STUB*>(&DAT_011f4580));
    if (DAT_011f4500 == reinterpret_cast<int>(texture))
    {
        DAT_011f4500 = reinterpret_cast<int>(texture->m_pkNext);
    }
    if (DAT_011f4504 == reinterpret_cast<int>(texture))
    {
        DAT_011f4504 = reinterpret_cast<int>(texture->m_pkPrev);
    }
    if (texture->m_pkPrev)
    {
        texture->m_pkPrev->m_pkNext = texture->m_pkNext;
    }
    if (texture->m_pkNext)
    {
        texture->m_pkNext->m_pkPrev = texture->m_pkPrev;
    }
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION_STUB*>(&DAT_011f4580));
}
