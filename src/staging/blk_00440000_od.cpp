
// src/staging/blk_00440000_od.cpp - STAGING unit created 2026-10-16 by stage_units.py for functions with no attributed unit
// (128 KB address window, od code style). Not a real source path: move functions to their real units once identified.

#include <windows.h>
#undef small
#include "../../include/BSSimpleArray.h"
#include "../../include/BSFadeMultipliers.h"
// BSSpinLockUnlock_blk_00440000_od: local type (was include/BSSpinLockUnlock.h, which had no evidence of one real class); its methods are 0x0040fba0 BSSpinLock::Unlock, 0x0040fbf0 BSSpinLock::Lock
class BSSpinLockUnlock_blk_00440000_od
{
public:
    void Lock(const char*);
    void Unlock();
};
#include "../../include/SETTING_VALUE.h"
#include "../../include/TESQueuedCellManager.h"
#include "../../include/TESSaveLoadGame.h"

#include "../../include/TESDataHandler.h"

#include "../../include/MEM_CONTEXT.h"

template <class T> class LayoutNiPointer
{
  public:
    T* m_pObject;
    LayoutNiPointer(T* object = 0)
    {
        m_pObject = object;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    LayoutNiPointer(const LayoutNiPointer<T>& other)
    {
        m_pObject = other.m_pObject;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    ~LayoutNiPointer()
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
    }
    operator T*() const
    {
        return m_pObject;
    }
    T* operator->() const
    {
        return m_pObject;
    }
    LayoutNiPointer<T>& operator=(T* object)
    {
        if (m_pObject != object)
        {
            if (m_pObject != 0)
                m_pObject->DecRefCount();
            m_pObject = object;
            if (m_pObject != 0)
                m_pObject->IncRefCount();
        }
        return *this;
    }
    LayoutNiPointer<T>& operator=(const LayoutNiPointer<T>& other)
    {
        if (m_pObject != other.m_pObject)
        {
            if (m_pObject != 0)
                m_pObject->DecRefCount();
            m_pObject = other.m_pObject;
            if (m_pObject != 0)
                m_pObject->IncRefCount();
        }
        return *this;
    }
    bool operator==(T* object) const
    {
        return m_pObject == object;
    }
    bool operator==(const LayoutNiPointer<T>& other) const
    {
        return m_pObject == other.m_pObject;
    }
    bool operator!=(const LayoutNiPointer<T>& other) const
    {
        return m_pObject != other.m_pObject;
    }
};
#include "../../include/Actor.h"
#include "../../include/BSFaceGenNiNode.h"
#include "../../include/NiGeometryData.h"
#include "../../include/bhkWorld.h"
#include "../../include/HUDMainMenu.h"
// The shared LoadingMenu and Menu disagree on the GetClass return type.
// Retain only the two member declarations used here until they agree.
#include "../../include/NiAVObject.h"
#include "../../include/NiGeometry.h"
#include "../../include/NiNode.h"
#include "../../include/NiCamera.h"
#include "../../include/Setting.h"
#include "../../include/TESRegionList.h"
#include "../../include/AutoMemContext.h"
#include "../../include/AutoMemHelper.h"
#include "../../include/BSSystemUtility.h"
#include "../../include/GridCellArray.h"
#include "../../include/RecursiveSpinLock.h"
#include "../../include/TESModel.h"
#include "../../include/NiPoint3.h"
#include "../../include/GO.h"
#include "../../include/NavMeshPtr.h"
#include "../../include/NiPoint3.h"
#include "../../include/TES.h"
#include "../../include/TESBipedModelForm.h"
#include "../../include/TESObjectLAND.h"
#include "../../include/TESObjectREFR.h"
#include "../../include/NiPoint3.h"
#include "../../include/TESWorldSpace.h"
// Avoid colliding with the compiler-generated constructor closure.
#define __local_vftable_ctor_closure DeclaredVftableCtorClosure
#include "../../include/TESBoundObject.h"
#include "../../include/LoadingMenu.h"
#undef __local_vftable_ctor_closure

// @fnv 0x004410d0
void NiGeometryData::SetByteAtOffset38(unsigned char aucValue)
{
    m_ucKeepFlags = aucValue;
}

struct FUN_00444020_Class
{
    void TESQuest_SetScriptProcessingDelay(float fInitialRadius);
};

// @fnv 0x00444020
// src: COMMUNITY 0x00444020
void FUN_00444020_Class::TESQuest_SetScriptProcessingDelay(float afRadius)
{
    *(float*)((char*)this + 0x40) = afRadius;
}

struct Loader_S
{
    int ModelLoader_GetBackgroundCloningCount();
};
extern Loader_S* g_modelLoader;

// @fnv 0x00446f00
// src: COMMUNITY 0x00446f00
// pdb: ModelLoader::GetExternalCountCallback | ModelLoader.obj | retail, upstream name already matches, high
void ModelLoader_GetExternalCountCallback()
{
    g_modelLoader->ModelLoader_GetBackgroundCloningCount();
}

namespace fnv_00446f10 {
struct ModelLoader;
extern ModelLoader* g_modelLoader;
struct ModelLoader
{
    void ModelLoader_PauseBackgroundCloning();
};
// @fnv 0x00446f10
// src: COMMUNITY 0x00446f10
// pdb: ModelLoader::PauseCallback | ModelLoader.obj | retail, upstream name already matches, high
void ModelLoader_PauseCallback()
{
    g_modelLoader->ModelLoader_PauseBackgroundCloning();
}
}  // namespace fnv_00446f10

struct FUN_00446f40_cls
{
    void BackgroundCloneThread_Pause();
};
struct FUN_00446f20_cls
{
    void* p[11];
    void ModelLoader_PauseBackgroundCloning();
};
// @fnv 0x00446f20
// src: COMMUNITY 0x00446f20
// pdb: ModelLoader::PauseBackgroundCloning | ModelLoader.obj | debug, upstream name already matches, high
void FUN_00446f20_cls::ModelLoader_PauseBackgroundCloning()
{
    ((FUN_00446f40_cls*)p[10])->BackgroundCloneThread_Pause();
}

unsigned int __cdecl gm_GetCurrentThreadId();
// Exe 0x00446f40: local storage view; GetFlags binds the folded DWORD-at-+8 accessor 0x0044ddc0.
struct BlkOffset08View
{
    unsigned int GetFlags();
    void BSTaskThread_Sleep();
    void BackgroundCloneThread_Pause();
};
// @fnv 0x00446f40
// src: COMMUNITY 0x00446f40
// pdb: BackgroundCloneThread::Pause | ModelLoader.obj | debug, upstream name already matches, high
void BlkOffset08View::BackgroundCloneThread_Pause()
{
    if (GetFlags() != gm_GetCurrentThreadId())
        BSTaskThread_Sleep();
}

namespace fnv_00446f90 {
struct ModelLoader
{
    void CallMemberAtOffset28();
};
extern ModelLoader* g_modelLoader;

// @fnv 0x00446f90
// src: COMMUNITY 0x00446f90
// pdb: ModelLoader::ResumeCallback | ModelLoader.obj | retail, upstream name already matches, high
void ModelLoader_ResumeCallback()
{
    g_modelLoader->CallMemberAtOffset28();
}
}  // namespace fnv_00446f90

struct FUN_00446fc0_class
{
    void __thiscall BackgroundCloneThread_Resume();
};

struct FUN_00446fa0_class
{
    void __thiscall CallMemberAtOffset28();
};

// @fnv 0x00446fa0
// pdb: ModelLoader::ResumeBackgroundCloning | ModelLoader.obj | debug, object-file gap fill, medium
void __thiscall FUN_00446fa0_class::CallMemberAtOffset28()
{
    ((FUN_00446fc0_class*)*(void**)((char*)this + 0x28))->BackgroundCloneThread_Resume();
}

namespace fnv_00446fc0 {
unsigned int __cdecl gm_GetCurrentThreadId();

// Exe 0x00446fc0: local storage view; GetFlags binds the folded DWORD-at-+8 accessor 0x0044ddc0.
struct BlkOffset08View
{
    unsigned int GetFlags();
};

struct Elem00c3e7d0
{
    void FUN_00446ff0();
};

struct FUN_00446fc0_Class
{
    void BackgroundCloneThread_Resume();
};

// Compares the object's flags with the current thread id and calls FUN_00446ff0 when they differ.
// @fnv 0x00446fc0
// src: COMMUNITY 0x00446fc0
// pdb: BackgroundCloneThread::Resume | ModelLoader.obj | debug, upstream name already matches, high
void __thiscall FUN_00446fc0_Class::BackgroundCloneThread_Resume()
{
    if (((BlkOffset08View*)this)->GetFlags() != gm_GetCurrentThreadId())
        ((Elem00c3e7d0*)this)->FUN_00446ff0();
}
}  // namespace fnv_00446fc0

struct FUN_0044abf0
{
    void __thiscall FUN_0044abf1();
};

struct FUN_0044a2c0_class
{
    void __thiscall FaceGenData_Return1();
};

// @fnv 0x0044a2c0
// src: COMMUNITY 0x0044a2c0
void __thiscall FUN_0044a2c0_class::FaceGenData_Return1()
{
    ((FUN_0044abf0*)((char*)this + 8))->FUN_0044abf1();
}

extern int DAT_010173dc;
struct Dummy44a3a0
{
    void SetVtableAndProcessState_0044a3d0();
};
struct Dummy44a400 : Dummy44a3a0
{
    void UpdateFields_0044a400();
};
// @fnv 0x0044a400
// src: GUESS 0x0044a400 (confidence: low)
void Dummy44a400::UpdateFields_0044a400()
{
    *(int**)(void*)this = (int*)&DAT_010173dc;
    SetVtableAndProcessState_0044a3d0();
}

struct Unk65
{
    void FUN_0065de30(int*);
    void* EvaluateValue_0044a7b0(int param);
};

// @fnv 0x0044a7b0
// src: GUESS 0x0044a7b0 (confidence: low)
void* Unk65::EvaluateValue_0044a7b0(int param)
{
    FUN_0065de30(&param);
    return this;
}

extern int DAT_010173dc;
struct FUN_0044a9a0_Class
{
    void __thiscall FUN_0044a450(int a);
    int __thiscall std_length_error_length_error(int a);
};
// Calls FUN_0044a450 with a, stores the address of DAT_010173dc at this, and returns this.
// @fnv 0x0044a9a0
// src: EXE 0x0044a9a0
// pdb: std::length_error::length_error | xthrow.obj | retail, upstream name already matches, high
// pdb params: _Message
int __thiscall FUN_0044a9a0_Class::std_length_error_length_error(int aiValue)
{
    FUN_0044a450(aiValue);
    *reinterpret_cast<int*>(this) = reinterpret_cast<int>(&DAT_010173dc);
    return reinterpret_cast<int>(this);
}

void __cdecl std_allocator_SIdvLeafTexture_allocator_SIdvLeafTexture(int, int);
struct FUN_0044abd0_Class
{
    void __thiscall ForwardCall_0044abd0(int);
};
// @fnv 0x0044abd0
// src: GUESS 0x0044abd0 (confidence: low)
void __thiscall FUN_0044abd0_Class::ForwardCall_0044abd0(int aiValue)
{
    std_allocator_SIdvLeafTexture_allocator_SIdvLeafTexture(aiValue, 0);
}

struct FUN_0044ac20_class
{
    int m;
    void FOVATSEffectManager_SetEffectMode(const int* p);
};

// @fnv 0x0044ac20
// src: COMMUNITY 0x0044ac20
// pdb: std::_Iterator012<std::random_access_iterator_tag,float,int,float const *,float const &,std::_Iterator_base12>::_Iterator012<std::random_access_iterator_tag,float,int,float const *,float const &,std::_Iterator_base12> | ModelLoader.obj | debug, object-file run extension, low
void FUN_0044ac20_class::FOVATSEffectManager_SetEffectMode(const int* piValue)
{
    m = *piValue;
}

struct FUN_0044caa0_class
{
    int m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    unsigned int ModuloByField(unsigned int a);
};
// @fnv 0x0044caa0
unsigned int FUN_0044caa0_class::ModuloByField(unsigned int auiValue)
{
    return auiValue % m_8;
}

struct FUN_0044cac0_class
{
    void __thiscall SetIntValue(int a, int* b);
};

// @fnv 0x0044cac0
void __thiscall FUN_0044cac0_class::SetIntValue(int aiValue, int* piOut)
{
    *piOut = aiValue;
}

extern void* __cdecl DAT_010176f8;
struct FUN_0044d6c0_class
{
    void* __thiscall FUN_00ec78f1(void***);
    void* m_field;
    void* __thiscall std_bad_alloc_bad_alloc(void** p);
};
// @fnv 0x0044d6c0
// src: EXE 0x0044d6c0
void* __thiscall FUN_0044d6c0_class::std_bad_alloc_bad_alloc(void** p)
{
    FUN_00ec78f1(&p);
    m_field = &DAT_010176f8;
    return this;
}

#ifdef __clang__   // clang: one name, one language linkage; this declaration takes the earlier one's
extern "C++" void* DAT_010176f8;
#else
extern "C" void* DAT_010176f8;
#endif

struct FUN_0044d6f0_This
{
    void* vtbl;
    void __thiscall FUN_00ec79a1();
    void InitVtblAndCall();
};

// @fnv 0x0044d6f0
void FUN_0044d6f0_This::InitVtblAndCall()
{
    vtbl = &DAT_010176f8;
    FUN_00ec79a1();
}

extern int DAT_01017458;

struct FUN_0044d7f0_class
{
    int* vfn;
    FUN_0044d7f0_class* __thiscall InterfacedClass_InterfacedClass();
};

// @fnv 0x0044d7f0
// src: EXE 0x0044d7f0
FUN_0044d7f0_class* __thiscall FUN_0044d7f0_class::InterfacedClass_InterfacedClass()
{
    vfn = &DAT_01017458;
    return this;
}

namespace fnv_0044dd10 {
extern "C" void FUN_00ec7944(int);
extern int DAT_010176f8;

struct FUN_0044dd10_class
{
    void FUN_00ec7944(int);
    FUN_0044dd10_class* std_bad_alloc_bad_alloc_0044dd10(int arg);
};

// Calls FUN_00ec7944 with arg, stores the address of DAT_010176f8 at this, and returns this.
// @fnv 0x0044dd10
// src: EXE 0x0044dd10
FUN_0044dd10_class* FUN_0044dd10_class::std_bad_alloc_bad_alloc_0044dd10(int arg)
{
    FUN_00ec7944(arg);
    *reinterpret_cast<int**>(this) = &DAT_010176f8;
    return this;
}
}  // namespace fnv_0044dd10

bool __fastcall LockFreeMap_MarkedPointer_GetMark(int*);

struct FUN_0044df20
{
    int m0;
    int m1;
    int m2;
    int m3;
    int m4;
    int m5;
    int m6;
    int m7;
    int m8;
    int m9;
    int m10;
    int m11;
    int m12;
    int m13;
    int m14;
    int m15;
    int m16;
    int m17;
    int m18;
    int m19;
    int m20;
    int m21;
    int m22;
    int m23;
    int m24;
    int m25;
    int m26;
    int m27;
    int m28;
    int m29;
    int m30;
    int m31;
    void __thiscall Call();
};

// @fnv 0x0044df20
void __thiscall FUN_0044df20::Call()
{
    LockFreeMap_MarkedPointer_GetMark(reinterpret_cast<int*>(this) + 2);
}

extern "C" void __cdecl std_char_traits_char_Copy_s(void*, void*, void*, void*);

// @fnv 0x0044e420
// src: COMMUNITY 0x0044e420
void __cdecl std_Traits_helper_copy_s_std_char_traits_char_0044e420(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    std_char_traits_char_Copy_s(apArg1, apArg2, apArg3, apArg4);
}

extern "C" void* __cdecl FUN_00ec7c66(void*, unsigned int, void*, unsigned int);

// Calls FUN_00ec7c66 with the given arguments and returns the first argument.
// @fnv 0x0044e440
// src: COMMUNITY 0x0044e440
void* __cdecl std_char_traits_char_Copy_s(void* a, unsigned int b, void* c, unsigned int d)
{
    FUN_00ec7c66(a, b, c, d);
    return a;
}

void __cdecl std_char_traits_char_Move_s(int, int, int, int);

// @fnv 0x0044e460
// src: COMMUNITY 0x0044e460
void __cdecl std_Traits_helper_move_s_std_char_traits_char(int aiArg1, int aiArg2, int aiArg3, int aiArg4)
{
    std_char_traits_char_Move_s(aiArg1, aiArg2, aiArg3, aiArg4);
}

void* __cdecl FUN_00ec7ce3(void*, unsigned int, unsigned int, void*);

// Calls FUN_00ec7ce3 with the given arguments and returns the first argument.
// @fnv 0x0044e480
// src: COMMUNITY 0x0044e480
void* __cdecl std_char_traits_char_Move_s(void* a, unsigned int b, unsigned int c, void* d)
{
    FUN_00ec7ce3(a, b, c, d);
    return a;
}

struct FUN_0044f400_class
{
    void* m_00;
    void* m_04;
    void* m_08;
    void* m_0c;
    void __thiscall LockFreeQueue_LockFreeQueueInterface_ScanForDeletedNodes();
    void __thiscall ScanUntilNoDeletedNodes_0044f400();
};

// @fnv 0x0044f400
// src: GUESS 0x0044f400 (confidence: low)
void __thiscall FUN_0044f400_class::ScanUntilNoDeletedNodes_0044f400()
{
    while (m_0c)
        LockFreeQueue_LockFreeQueueInterface_ScanForDeletedNodes();
}

extern int DAT_011afe88;

// @fnv 0x00450470
void __cdecl SetGlobalInt(int aiIndex, int aiValue)
{
    ((int*)&DAT_011afe88)[aiIndex] = aiValue;
}

struct FUN_00450b40_Class
{
    void TESDataHandler_SetClearingData(unsigned char b);
};

// @fnv 0x00450b40
// src: XBOX_PDB 0x00450b40
void FUN_00450b40_Class::TESDataHandler_SetClearingData(unsigned char abValue)
{
    ((unsigned char*)this)[0x61d] = abValue;
}

struct List_009e03e0
{
    void RemoveAll();
};

struct FUN_00450b60_Class
{
    void ClearList();
};

// @fnv 0x00450b60
// pdb: TES::ClearBedChairList | TES.obj | debug, call graph, medium
void FUN_00450b60_Class::ClearList()
{
    ((List_009e03e0*)((char*)this + 0x94))->RemoveAll();
}

int __fastcall GetByteAtOffset38(void*);

// @fnv 0x00450fb0
// src: XBOX_PDB 0x00450fb0
// pdb: TESObjectCELL::GetLoaded | TES.obj | debug, upstream name already matches, high
bool __fastcall TESObjectCELL_GetLoaded(void* pThis)
{
    return GetByteAtOffset38(pThis) == 3;
}

struct FUN_00450fd0_class
{
    unsigned int GetByteAtOffset38() const;
};

// @fnv 0x00450fd0
unsigned int FUN_00450fd0_class::GetByteAtOffset38() const
{
    return ((const unsigned char*)this)[0x26];
}

int __fastcall GetByteAtOffset38(void*);

// @fnv 0x00450ff0
// src: XBOX_PDB 0x00450ff0
// pdb: TESObjectCELL::GetAttached | TES.obj | debug, upstream name already matches, high
bool __fastcall TESObjectCELL_GetAttached(void* self)
{
    return GetByteAtOffset38(self) == 6;
}

struct FUN_004524f0_Class
{
    unsigned char GetByteB5();
};

// @fnv 0x004524f0
// pdb: BSTexturePalette::Lock | TES.obj | debug, object-file run extension, low
unsigned char FUN_004524f0_Class::GetByteB5()
{
    return ((unsigned char*)this)[0xb5];
}


extern RecursiveSpinLock g_spinLock;

// @fnv 0x00452510
void LockSpinLock()
{
    g_spinLock.Lock(0);
}

struct FUN_00452e50_class
{
    void TES_SetUpdateGridString();
};

// @fnv 0x00452e50
// src: XBOX_PDB 0x00452e50
void FUN_00452e50_class::TES_SetUpdateGridString()
{
    ((char*)this)[0x7d] = 1;
}

extern float DAT_011f940c[];

// @fnv 0x00452e70
// src: COMMUNITY 0x00452e70
float __cdecl BSShaderManager_GetTimer(unsigned char index)
{
    return DAT_011f940c[index ? 1 : 0];
}

struct FUN_00452e90_Class
{
    unsigned int m_uiInitializationFlags;
    bool IsFlag20Set() const;
};

// @fnv 0x00452e90
bool FUN_00452e90_Class::IsFlag20Set() const
{
    return (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x244) & 0x20) ? true : false;
}

struct FUN_004536e0_Class
{
    float GetFieldCC();
};

// @fnv 0x004536e0
float FUN_004536e0_Class::GetFieldCC()
{
    return *(float*)((char*)this + 0xcc);
}

struct FUN_00454380_Class
{
    void bhkWorld_SetEnabled(bool abTF);
};

// @fnv 0x00454380
// src: XBOX_PDB 0x00454380
void FUN_00454380_Class::bhkWorld_SetEnabled(bool abTF)
{
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0x15) = abTF;
}

struct FNStub
{
    const char* GetFullName();
};
struct FUN_004543a0_Class
{
    const char* TESObjectCELL_GetWaterNoiseTextureName();
};
// @fnv 0x004543a0
// src: XBOX_PDB 0x004543a0
// pdb: TESObjectCELL::GetWaterNoiseTextureName | TES.obj | debug, upstream name already matches, high
const char* FUN_004543a0_Class::TESObjectCELL_GetWaterNoiseTextureName()
{
    return ((FNStub*)((char*)this + 0x58))->GetFullName();
}

struct GlobalObject_0045cf30
{
    unsigned char* Bool();
    unsigned char GetBoolValue();
};

// @fnv 0x00454af0
unsigned char GlobalObject_0045cf30::GetBoolValue()
{
    return *Bool();
}

struct FUN_00454b30_class
{
    unsigned int* ShadowSceneNode_QPortalGraph();
};
// @fnv 0x00454b30
// src: XBOX_PDB 0x00454b30
unsigned int* FUN_00454b30_class::ShadowSceneNode_QPortalGraph()
{
    return *(unsigned int**)((char*)this + 0x1e0);
}

struct FUN_00454b70
{
    void* p0;
    void* p1;
    bool __thiscall GetHasLOD();
};

// @fnv 0x00454b70
bool __thiscall FUN_00454b70::GetHasLOD()
{
    return p1 != 0;
}

struct FUN_00456520_Class
{
    void __thiscall IOManager_LoadAllQueuedPriorities();
};

struct FUN_00c3dfa0_Class
{
    void __thiscall LoadQueuedPriority(int);
};

// @fnv 0x00456520
// src: COMMUNITY 0x00456520
// pdb: IOManager::LoadAllQueuedPriorities | TES.obj | debug, upstream name already matches, high
void __thiscall FUN_00456520_Class::IOManager_LoadAllQueuedPriorities()
{
    ((FUN_00c3dfa0_Class*)this)->LoadQueuedPriority(5);
}


struct NiAVObjectBoolFlagTest
{
    bool NiAVObject_GetBit(unsigned int);
};
// The shared flagSet returns unsigned char; retain the bool call declaration.
// @fnv 0x00456610
// src: XBOX_PDB 0x00456610
// pdb: NiAVObject::GetAppCulled | TES.obj | debug, call graph, medium
bool NiAVObject::GetAppCulled_00456610()
{
    return ((NiAVObjectBoolFlagTest*)this)->NiAVObject_GetBit(1);
}

struct FUN_004567e0_Class
{
    unsigned short __thiscall GetShortAtOffset40();
};

// @fnv 0x004567e0
unsigned short FUN_004567e0_Class::GetShortAtOffset40()
{
    return *(unsigned short*)((char*)this + 0x40);
}

namespace fnv_00456c90 {
struct GlobalObject_0045cf30
{
    unsigned char* Bool();
};

extern GlobalObject_0045cf30 g_01267c24;

// @fnv 0x00456c90
// src: XBOX_PDB 0x00456c90
// pdb: bhkRagdollController::SetRagdollAnim | TES.obj | debug, upstream name already matches, high
// pdb params: abEnable
void bhkRagdollController_SetRagdollAnim(unsigned char abEnable)
{
    *g_01267c24.Bool() = abEnable;
}
}  // namespace fnv_00456c90

// Returns the grid cell at coordinates x and y.
// @fnv 0x00457050
// src: XBOX_PDB 0x00457050
// pdb: TES::GetGridCell | TES.obj | debug, call graph, high
// pdb params: aix, aiy
GridCell* TES::GetGridCell_00457050(int aix, int aiy)
{
    return pGridCellA->Get(aix, aiy);
}

float __cdecl sqrt_004019b0(float);

// @fnv 0x004579e0
// src: XBOX_PDB 0x004579e0
float __cdecl NiSqrt_004579e0(float value)
{
    return sqrt_004019b0(value);
}

// @fnv 0x00457b80
// src: COMMUNITY 0x00457b80
int NiGeometryData::GetConsistency_00457b80()
{
    return m_usDirtyFlags & 0x7000;
}

struct FUN_00457ff0_class
{
    void BSFileCache_PauseFileCaching();
};

// @fnv 0x00457ff0
// src: COMMUNITY 0x00457ff0
void FUN_00457ff0_class::BSFileCache_PauseFileCaching()
{
    if (reinterpret_cast<int*>(this)[0x5c / 4] == 1)
        reinterpret_cast<int*>(this)[0x5c / 4] = 2;
}

struct FUN_00458010_class
{
    void __thiscall BSFileCache_ResumeFileCaching();
};

// @fnv 0x00458010
// src: COMMUNITY 0x00458010
void __thiscall FUN_00458010_class::BSFileCache_ResumeFileCaching()
{
    if (*(int*)((char*)this + 0x5c) == 2)
        *(int*)((char*)this + 0x5c) = 1;
}


// Returns the result of LoadingMenu::GetFloat(0xa) when s_iUpdateEnabled is set, otherwise returns 0.
// @fnv 0x004580e0
// src: COMMUNITY 0x004580e0
char LoadingMenu_IsInScriptMode()
{
    char result;
    if (BSSystemUtility::s_iUpdateEnabled)
    {
        result = ((LoadingMenu*)BSSystemUtility::s_iUpdateEnabled)->GetFloat(0xa);
    }
    else
    {
        result = 0;
    }
    return result;
}

namespace fnv_004581e0 {
struct GlobalObject_0045cf30
{
    unsigned char* Bool();
};
extern GlobalObject_0045cf30 g_011c3dbc;
struct FUN_004581e0_Class
{
    unsigned char* __thiscall TES_ShowLoadingAreaMessage(int);
};
// @fnv 0x004581e0
// src: XBOX_PDB 0x004581e0
// pdb: TES::ShowLoadingAreaMessage | TES.obj | debug, upstream name already matches, high
// pdb params: apText
unsigned char* __thiscall FUN_004581e0_Class::TES_ShowLoadingAreaMessage(int)
{
    return g_011c3dbc.Bool();
}
}  // namespace fnv_004581e0

struct FUN_00458400_cls
{
    unsigned int GetFieldD0();
};

// @fnv 0x00458400
unsigned int FUN_00458400_cls::GetFieldD0()
{
    return *(unsigned int*)((char*)this + 0xd0);
}

struct FUN_00458440_cls
{
    void __thiscall ApplyOrNotify(int a, int b);
};

struct FUN_00458420_cls : FUN_00458440_cls
{
    void __thiscall TES_Pick(int arResult);
};

// @fnv 0x00458420
// src: XBOX_PDB 0x00458420
// pdb: TES::Pick | TES.obj | retail, upstream name already matches, high
// pdb params: arResult
void __thiscall FUN_00458420_cls::TES_Pick(int arResult)
{
    ApplyOrNotify(arResult, 1);
}

extern float runtimeInitializationFloat654;

// @fnv 0x004587d0
// src: XBOX_PDB 0x004587d0
float HK2NI(float afValue)
{
    return runtimeInitializationFloat654 * afValue;
}

struct FUN_00458b30_class
{
    void SetByteAtOffset17(unsigned char value);
};

// @fnv 0x00458b30
void FUN_00458b30_class::SetByteAtOffset17(unsigned char value)
{
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0x11) = value;
}

struct FUN_00459470_Class
{
    char pad0[0x3c];
    int* pArray;
    int TES_GetBufferedExteriorCell(int index);
};

// @fnv 0x00459470
// src: COMMUNITY 0x00459470
int FUN_00459470_Class::TES_GetBufferedExteriorCell(int index)
{
    return pArray[index];
}

struct FUN_0045a140_Class
{
    void __thiscall SetShortAtOffsetBC(short value);
};

// @fnv 0x0045a140
// pdb: TESDataHandler::GetAddonNodeCount | TES.obj | debug, object-file run extension, low
void __thiscall FUN_0045a140_Class::SetShortAtOffsetBC(short value)
{
    *(short*)((char*)this + 0xbc) = value;
}

struct FUN_0045a1a0_Class
{
    unsigned short __thiscall GetShortAtOffset58();
};

// @fnv 0x0045a1a0
unsigned short __thiscall FUN_0045a1a0_Class::GetShortAtOffset58()
{
    return *(unsigned short*)((char*)this + 0x58);
}

struct QueuedFile;
struct QIdlePtr
{
    QueuedFile* operator=(QueuedFile*);
};
struct FUN_0045a1c0_cls
{
    QueuedFile* TES_UnloadAddonNodes();
};
// @fnv 0x0045a1c0
// src: XBOX_DEBUG_PDB 0x0045a1c0
// pdb: TES::UnloadAddonNodes | TES.obj | debug, call graph, high
QueuedFile* FUN_0045a1c0_cls::TES_UnloadAddonNodes()
{
    return ((QIdlePtr*)((char*)this + 0xa4))->operator=(0);
}

namespace fnv_0045a350 {
struct QIdlePtr
{
    QIdlePtr& operator=(void*);
};

struct FUN_0045a350_cls
{
    void ClearIdlePointer();
};

// @fnv 0x0045a350
// pdb: TES::UnPreloadForms | TES.obj | debug, object-file run extension, low
void FUN_0045a350_cls::ClearIdlePointer()
{
    *(QIdlePtr*)((char*)this + 0xac) = 0;
}
}  // namespace fnv_0045a350

void __cdecl Object_UpdateFields_00649ec0();
void __cdecl NiFixedString_UpdateState_0065c5f0();
void __cdecl Object_UpdateFields_006627e0();
void __cdecl Object_UpdateFields_004f9360();
void __cdecl BSSplatterExtraData_KillSDM();

// @fnv 0x0045b050
// src: XBOX_RETAIL_PDB 0x0045b050
// pdb: TES::KillSDM | TES.obj | retail, object-file run extension, high
void __cdecl TES_KillSDM()
{
    Object_UpdateFields_00649ec0();
    NiFixedString_UpdateState_0065c5f0();
    Object_UpdateFields_006627e0();
    Object_UpdateFields_004f9360();
    BSSplatterExtraData_KillSDM();
}


struct FUN_0045bc40_Class
{
    char pad[0x2c];
    GO m_2c;
    void BSPortalGraph_SetRoomRoot(void* apRoom);
};

// @fnv 0x0045bc40
// src: COMMUNITY 0x0045bc40
// pdb: BSPortalGraph::SetRoomRoot | TES.obj | debug, upstream name already matches, high
// pdb params: apRoom
void FUN_0045bc40_Class::BSPortalGraph_SetRoomRoot(void* apRoom)
{
    m_2c = apRoom;
}

struct FUN_004a4650_class
{
    void __thiscall NiTPointerListBase_NiTPointerAllocator_unsigned_int_NiPointer_BSMultiBoundRoom_RemoveAll();
};

struct FUN_0045bc60_class
{
    void __thiscall BSPortalGraph_ResetRoomAccumList();
};

// @fnv 0x0045bc60
// src: COMMUNITY 0x0045bc60
// pdb: BSPortalGraph::ResetRoomAccumList | TES.obj | debug, upstream name already matches, high
void __thiscall FUN_0045bc60_class::BSPortalGraph_ResetRoomAccumList()
{
    ((FUN_004a4650_class*)((char*)this + 0x30))->NiTPointerListBase_NiTPointerAllocator_unsigned_int_NiPointer_BSMultiBoundRoom_RemoveAll();
}

struct FUN_0045c4a0_class
{
    void ClearField40();
};

// @fnv 0x0045c4a0
// pdb: BSMultiBoundNode::QMultiBound | TES.obj | debug, object-file run extension, low
void FUN_0045c4a0_class::ClearField40()
{
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x40) = 0;
}

struct Flt
{
    operator unsigned int();
};

struct FUN_0045c4c0_cls
{
    unsigned int BSPortal_QSharedGeometryNode();
};

// @fnv 0x0045c4c0
// src: XBOX_DEBUG_PDB 0x0045c4c0 (was COMMUNITY)
// pdb: BSPortal::QSharedGeometryNode | TES.obj | debug, call graph, high
unsigned int FUN_0045c4c0_cls::BSPortal_QSharedGeometryNode()
{
    return ((Flt*)((char*)this + 0x104))->operator unsigned int();
}

struct FUN_0045ce40_class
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
    int m_6c;
    int m_70;
    int m_74;
    int m_78;
    int m_7c;
    int m_80;
    int m_84;
    int m_88;
    int m_8c;
    int m_90;
    int m_94;
    int m_98;
    int m_9c;
    int m_a0;
    int m_a4;
    int m_a8;
    int m_ac;
    int m_b0;
    int m_b4;
    int m_b8;
    void TES_IncrementPlaceableWaterCount();
};

// @fnv 0x0045ce40
// src: XBOX_PDB 0x0045ce40
void FUN_0045ce40_class::TES_IncrementPlaceableWaterCount()
{
    m_b8 += 1;
}

struct FUN_0045ce60_Class
{
    void __thiscall TES_DecrementPlaceableWaterCount();
};

// Decrements the int at offset 0xb8 of this object by one.
// @fnv 0x0045ce60
// src: COMMUNITY 0x0045ce60
// pdb: TES::DecrementPlaceableWaterCount | TES.obj | debug, upstream name already matches, high
void __thiscall FUN_0045ce60_Class::TES_DecrementPlaceableWaterCount()
{
    *(int*)((char*)this + 0xb8) -= 1;
}

struct FUN_0045cea0_Class
{
    int __thiscall SetValueAndGetSelf(int);
};

// @fnv 0x0045cea0
int __thiscall FUN_0045cea0_Class::SetValueAndGetSelf(int aiValue)
{
    if (this)
        *(int*)((char*)this + 4) = aiValue;
    return (int)this;
}

struct FUN_0045d930_class
{
    void __thiscall SetVtableAndProcessState_0046ffd0();
    void __thiscall ForwardCall_0045d930();
};

// @fnv 0x0045d930
// src: GUESS 0x0045d930 (confidence: low)
void __thiscall FUN_0045d930_class::ForwardCall_0045d930()
{
    SetVtableAndProcessState_0046ffd0();
}

extern "C" void __cdecl SetVtableAndProcessState_00470070();

struct FUN_0045d950_Class
{
    void __thiscall SetVtableAndProcessState_00470070();
    void __thiscall ForwardCall_0045d950();
};

// @fnv 0x0045d950
// src: GUESS 0x0045d950 (confidence: low)
void __thiscall FUN_0045d950_Class::ForwardCall_0045d950()
{
    SetVtableAndProcessState_00470070();
}

void __cdecl TESFile_DeleteFileList(void*);

struct FUN_0045dfa0_shell : public TESDataHandler
{
    void TESDataHandler_ClearFileList();
};

// @fnv 0x0045dfa0
// src: COMMUNITY 0x0045dfa0
// pdb: TESDataHandler::ClearFileList | TESDataHandler.obj | debug, upstream name already matches, high
void FUN_0045dfa0_shell::TESDataHandler_ClearFileList()
{
    TESFile_DeleteFileList(GetFileList());
}



extern HUDMainMenu* _pme;

// Returns the HUD menu mode stored at offset 0x1c4 of _pme, or HMM_NONE when _pme is null.
// @fnv 0x00458030
// src: XBOX_PDB 0x00458030
HUDMainMenu::HUD_MENU_MODE HUDMainMenu_GetMenuMode()
{
    HUDMainMenu::HUD_MENU_MODE mode;
    if (_pme)
        mode = (HUDMainMenu::HUD_MENU_MODE)_pme->eMenuMode;
    else
        mode = HUDMainMenu::HMM_NONE;
    return mode;
}

struct FUN_00449f80_Class
{
    void* __thiscall LockFreeMap_GetInterface_0(void* a, void* b);
};
bool __fastcall LookupBucket(void*);
struct FUN_0044bb90_Class
{
    bool __thiscall LockFreeMap_T_Key_NiPointer_IOTask_GetAt(void* a, void* b);
};
// Calls FUN_00449f80 with a and b, then passes the result to LookupBucket and returns its bool.
// @fnv 0x0044bb90
// src: COMMUNITY 0x0044bb90
// pdb: LockFreeMap<AnimIdle *,NiPointer<QueuedAnimIdle> >::GetAt | ModelLoader.obj | debug, object-file run extension, low
// pdb params: aKey, arData
// pdb locals: bResult
bool __thiscall FUN_0044bb90_Class::LockFreeMap_T_Key_NiPointer_IOTask_GetAt(void* apArg1, void* apArg2)
{
    bool result;
    result = LookupBucket(((FUN_00449f80_Class*)this)->LockFreeMap_GetInterface_0(apArg1, apArg2));
    return result;
}

void __cdecl Deallocate(void*);
struct FUN_0044d710_Class
{
    void* __thiscall FUN_0044d710(unsigned int flags);
};
// Calls InitVtblAndCall on this, frees this via Deallocate when flags has bit 1 set, and returns this.
// @fnv 0x0044d710
// pdb: std::_Destroy_range<std::allocator<float> > | ModelLoader.obj | debug, object-file run extension, low
// pdb params: _First, _Last, _Al
void* __thiscall FUN_0044d710_Class::FUN_0044d710(unsigned int flags)
{
    ((FUN_0044d6f0_This*)this)->InitVtblAndCall();
    if (flags & 1)
        Deallocate(this);
    return this;
}

void __cdecl Deallocate(void*);
struct FUN_0044d770_Class
{
    void __thiscall FUN_0044d770();
};
struct FUN_0044d740_Class
{
    void* __thiscall FUN_0044d740(unsigned int flags);
};
// Calls FUN_0044d770 on this, frees this when flags has bit 1 set, and returns this.
// @fnv 0x0044d740
// pdb: LockFreeQueue<NiPointer<QueuedReference> >::`scalar deleting destructor' | ModelLoader.obj | retail, vtable slot, high
void* __thiscall FUN_0044d740_Class::FUN_0044d740(unsigned int flags)
{
    ((FUN_0044d770_Class*)this)->FUN_0044d770();
    if (flags & 1)
        Deallocate(this);
    return this;
}

void __cdecl FUN_0044d840(void*);
struct FUN_0044d810_class
{
    void __thiscall FUN_0044d840();
    void* __thiscall FUN_0044d810(unsigned int flags);
};
// Calls FUN_0044d840, then deletes this if bit 0 of flags is set, and returns this.
// @fnv 0x0044d810
// pdb: LockFreeQueue<NiPointer<AttachDistant3DTask> >::`scalar deleting destructor' | ModelLoader.obj | retail, vtable slot, high
void* __thiscall FUN_0044d810_class::FUN_0044d810(unsigned int flags)
{
    FUN_0044d840();
    if (flags & 1)
        operator delete(this);
    return this;
}

void __cdecl Deallocate(void*);

struct FUN_0044d8c0_class
{
    void __thiscall FUN_0044d8f0();
    void* __thiscall FUN_0044d8c0(unsigned int flags);
};

// Calls FUN_0044d8f0, frees this with Deallocate when flags has bit 0 set, and returns this.
// @fnv 0x0044d8c0
// pdb: LockFreeMap<Animation *,NiPointer<QueuedReplacementKFList> >::`scalar deleting destructor' | ModelLoader.obj | retail, object-file run extension, low
// pdb note: debug build links it to LockFreeMap<TESObjectREFR *,NiPointer<QueuedReference> >::`scalar deleting destructor'
void* __thiscall FUN_0044d8c0_class::FUN_0044d8c0(unsigned int flags)
{
    FUN_0044d8f0();
    if (flags & 1)
        Deallocate(this);
    return this;
}

struct FUN_0044d9b0_class
{
    void __thiscall FUN_0044d9b0();
};

struct FUN_0044d980_class
{
    void* __thiscall FUN_0044d980(unsigned int flags);
};

// @fnv 0x0044d980
// pdb: LockFreeMap<char const *,Model *>::`scalar deleting destructor' | ModelLoader.obj | retail, object-file run extension, low
// pdb note: debug build links it to ThreadSpecificInterfaceManager<LockFreeMap<TESObjectREFR *,NiPointer<QueuedReference> >::LockFreeMapInterface>::`scalar deleting destructor'
void* __thiscall FUN_0044d980_class::FUN_0044d980(unsigned int flags)
{
    ((FUN_0044d9b0_class*)this)->FUN_0044d9b0();
    if (flags & 1)
        operator delete(this);
    return this;
}

namespace fnv_0044da40 {
extern "C" void __cdecl Deallocate(void*);

struct FUN_0044da40_Class
{
    void __thiscall FUN_0044da70();
    void* __thiscall FUN_0044da40(unsigned int flags);
};

// Calls FUN_0044da70, then deallocates this if flags has bit 0 set, and returns this.
// @fnv 0x0044da40
// pdb: LockFreeMap<BSFileEntry *,NiPointer<QueuedTexture> >::`scalar deleting destructor' | ModelLoader.obj | retail, object-file run extension, low
void* __thiscall FUN_0044da40_Class::FUN_0044da40(unsigned int flags)
{
    FUN_0044da70();
    if (flags & 1)
        Deallocate(this);
    return this;
}
}  // namespace fnv_0044da40

struct FUN_0044db00_class
{
    void __thiscall FUN_0044db30();
    void* __thiscall FUN_0044db00(unsigned int flags);
};

// @fnv 0x0044db00
void* __thiscall FUN_0044db00_class::FUN_0044db00(unsigned int flags)
{
    FUN_0044db30();
    if (flags & 1)
        operator delete(this);
    return this;
}

namespace fnv_0044dbf0 {
extern "C" void __cdecl Deallocate(void*);
struct FUN_0044dbf0_class
{
    void __thiscall FUN_0044c3f0();
    void* __thiscall FUN_0044dbf0(unsigned int flags);
};
// Calls FUN_0044c3f0, then frees this with Deallocate if flags has bit 0 set, and returns this.
// @fnv 0x0044dbf0
void* __thiscall FUN_0044dbf0_class::FUN_0044dbf0(unsigned int flags)
{
    FUN_0044c3f0();
    if (flags & 1)
        Deallocate(this);
    return this;
}
}  // namespace fnv_0044dbf0

struct FUN_0044dc20_class
{
    void __thiscall FUN_0044dc50();
    void* __thiscall FUN_0044dc20(unsigned int flags);
};
// @fnv 0x0044dc20
void* __thiscall FUN_0044dc20_class::FUN_0044dc20(unsigned int flags)
{
    FUN_0044dc50();
    if (flags & 1)
        operator delete(this);
    return this;
}

namespace fnv_0044dce0 {
extern "C" void __cdecl Deallocate(void*);

struct FUN_0044dce0_class
{
    void __thiscall FUN_0044cae0();
    void* FUN_0044dce0(unsigned int flags);
};

// @fnv 0x0044dce0
void* FUN_0044dce0_class::FUN_0044dce0(unsigned int flags)
{
    FUN_0044cae0();
    if (flags & 1)
        Deallocate(this);
    return this;
}
}  // namespace fnv_0044dce0

struct ObjA
{
    void Model_IncManualRefCount();
};
struct FUN_0044e370_class
{
    ObjA* m_p;
    void* __thiscall UpdateState_0044e370(ObjA** pArg);
};
// Stores the ObjA pointer from pArg into m_p and, if non-null, calls its FUN_0092c870, then returns this.
// @fnv 0x0044e370
// src: GUESS 0x0044e370 (confidence: low)
void* __thiscall FUN_0044e370_class::UpdateState_0044e370(ObjA** pArg)
{
    m_p = *pArg;
    if (m_p)
        m_p->Model_IncManualRefCount();
    return this;
}

namespace fnv_0044ed20 {
void* __cdecl Deallocate(void*);
struct FUN_0044ed20_Class
{
    void __thiscall ClearSlots();
    void* __thiscall FUN_0044ed20(unsigned int a);
};
// Calls ClearSlots, then frees this via Deallocate when bit 0 of a is set, and returns this.
// @fnv 0x0044ed20
void* __thiscall FUN_0044ed20_Class::FUN_0044ed20(unsigned int uiFlags)
{
    ClearSlots();
    if (uiFlags & 1)
        Deallocate(this);
    return this;
}
}  // namespace fnv_0044ed20

void __cdecl Deallocate(void*);
struct FUN_0044ed50_Class
{
    void __thiscall FUN_0044dd40();
    void* __thiscall FUN_0044ed50(unsigned int flags);
};
// Calls FUN_0044dd40, then frees this with Deallocate when flags has bit 0 set, and returns this.
// @fnv 0x0044ed50
void* __thiscall FUN_0044ed50_Class::FUN_0044ed50(unsigned int flags)
{
    FUN_0044dd40();
    if (flags & 1)
        Deallocate(this);
    return this;
}

void __cdecl operator delete(void*);
struct FUN_0044f200_Class
{
    void __thiscall DrainFilteredQueue_0044f200();
};
struct FUN_0044ed80_Class
{
    void* __thiscall FUN_0044ed80(unsigned int flags);
};
// Calls FUN_0044f200 on this, then deletes this if flags has bit 0 set, and returns this.
// @fnv 0x0044ed80
void* __thiscall FUN_0044ed80_Class::FUN_0044ed80(unsigned int flags)
{
    ((FUN_0044f200_Class*)this)->DrainFilteredQueue_0044f200();
    if (flags & 1)
        operator delete(this);
    return this;
}

void __cdecl Deallocate(void*);

struct FUN_0044f3b0_Class : FUN_0044f400_class
{
    void* __thiscall FUN_0044f3b0(unsigned int flags);
};

// @fnv 0x0044f3b0
void* __thiscall FUN_0044f3b0_Class::FUN_0044f3b0(unsigned int flags)
{
    ScanUntilNoDeletedNodes_0044f400();
    if (flags & 1)
        Deallocate(this);
    return this;
}

namespace fnv_00450b90 {
extern "C" void __cdecl Deallocate(void*);

struct FUN_00450b90_Class
{
    void __thiscall ModelLoader_dtor();
    void* __thiscall FUN_00450b90(unsigned int flags);
};

// @fnv 0x00450b90
// pdb: ModelLoader::`scalar deleting destructor' | TES.obj | debug, object-file run extension, low
void* __thiscall FUN_00450b90_Class::FUN_00450b90(unsigned int flags)
{
    ModelLoader_dtor();
    if (flags & 1)
        Deallocate(this);
    return this;
}
}  // namespace fnv_00450b90

struct FUN_00450c20_class
{
    void __thiscall FUN_0045d970();
    void* __thiscall FUN_00450c20(unsigned int flags);
};

// @fnv 0x00450c20
// pdb: TESDataHandler::`scalar deleting destructor' | TES.obj | debug, object-file run extension, low
void* __thiscall FUN_00450c20_class::FUN_00450c20(unsigned int flags)
{
    FUN_0045d970();
    if (flags & 1)
        operator delete(this);
    return this;
}

namespace fnv_00450d50 {
extern "C" void __cdecl Deallocate(void* p);

struct FUN_00450d50_Class
{
    void FUN_004e19c0();
    void* FUN_00450d50(unsigned int flags);
};

// @fnv 0x00450d50
void* FUN_00450d50_Class::FUN_00450d50(unsigned int flags)
{
    FUN_004e19c0();
    if (flags & 1)
        Deallocate(this);
    return this;
}
}  // namespace fnv_00450d50

void __cdecl Deallocate(void*);
struct FUN_0045c5f0_class
{
    void FUN_00c47770();
    void* FUN_0045c5f0(unsigned int flags);
};
// Calls FUN_00c47770, then deallocates this if flags has bit 0 set, and returns this.
// @fnv 0x0045c5f0
// pdb: BSCompoundFrustum::`scalar deleting destructor' | TES.obj | debug, object-file run extension, low
void* FUN_0045c5f0_class::FUN_0045c5f0(unsigned int flags)
{
    FUN_00c47770();
    if (flags & 1)
        Deallocate(this);
    return this;
}

struct FUN_00510110_class
{
    void* FUN_0045df10(unsigned int flags);
    void ForwardCall_00510110();
};
// @fnv 0x0045df10
// pdb: TESObjectList::`scalar deleting destructor' | TESDataHandler.obj | debug, object-file run extension, low
void* FUN_00510110_class::FUN_0045df10(unsigned int flags)
{
    ForwardCall_00510110();
    if (flags & 1)
        operator delete(this);
    return this;
}

extern "C" void __cdecl _Deallocate(void*);
struct FUN_0045df40_class
{
    void __thiscall FUN_005ffb60();
    void* __thiscall FUN_0045df40(unsigned int flags);
};
// @fnv 0x0045df40
// pdb: TESIdleManager::`scalar deleting destructor' | TESDataHandler.obj | debug, object-file run extension, low
void* __thiscall FUN_0045df40_class::FUN_0045df40(unsigned int flags)
{
    FUN_005ffb60();
    if (flags & 1)
        _Deallocate(this);
    return this;
}

void __cdecl FUN_0058b7d0();
struct FUN_0045df70_class
{
    void __thiscall FUN_0058b7d0();
    void* __thiscall FUN_0045df70(unsigned int flags);
};
// @fnv 0x0045df70
// pdb: BGSCameraPathManager::`scalar deleting destructor' | TESDataHandler.obj | debug, object-file run extension, low
void* __thiscall FUN_0045df70_class::FUN_0045df70(unsigned int flags)
{
    FUN_0058b7d0();
    if (flags & 1)
        operator delete(this);
    return this;
}

struct V446c90
{
    virtual void f00()
    {}
    virtual void f01()
    {}
    virtual void f02()
    {}
    virtual void f03()
    {}
    virtual void f04()
    {}
    virtual void f05()
    {}
    virtual void f06()
    {}
    virtual void f07()
    {}
    virtual void f08()
    {}
    virtual void f09()
    {}
    virtual void f10()
    {}
    virtual void f11()
    {}
    virtual void f12()
    {}
    virtual void f13()
    {}
    virtual void f14()
    {}
    virtual void f15()
    {}
    virtual void f16()
    {}
    virtual void f17()
    {}
};
struct S446c90
{
    int m0;
    int m4;
    V446c90* m8;
    void CallVirtual17();
};
// Calls virtual method f17 on the object stored in m8.
// @fnv 0x00446c90
void S446c90::CallVirtual17()
{
    m8->f17();
}

struct FUN_00446da0_Inner
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};
struct FUN_00446da0_Class
{
    char _pad[0x64];
    FUN_00446da0_Inner* p;
    void CallInnerF3();
};
// Calls f3() on the inner object pointed to by p.
// @fnv 0x00446da0
void FUN_00446da0_Class::CallInnerF3()
{
    p->f3();
}

struct Inner00446de0
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int f4();
};
struct FUN_00446de0_Class
{
    char _pad[0x34];
    volatile int m34;
    Inner00446de0* m38;
    int __thiscall BackgroundCloneThread_GetQueuedCount();
};
// Returns the value from m38's f4() plus the volatile m34 field.
// @fnv 0x00446de0
// src: COMMUNITY 0x00446de0
// pdb: BackgroundCloneThread::GetQueuedCount | ModelLoader.obj | debug, upstream name already matches, high
int __thiscall FUN_00446de0_Class::BackgroundCloneThread_GetQueuedCount()
{
    return m38->f4() + m34;
}

extern TESSaveLoadGame* g_TESSaveLoadGame;
// pdb: class FalloutAudioMedia, size 0x1, 0 members
struct FalloutAudioMedia
{
    static void __cdecl Update();
};
struct S78080
{
    void __thiscall MemoryLevelManager_CheckMemoryLevel();
};
S78080* __stdcall MemoryLevelManager_GetSingleton(int);
// Calls FUN_00878080 on the object from FUN_00446ef0(0), updates FalloutAudioMedia, and if loading is active twice, calls FUN_00861ea0 on g_TESSaveLoadGame.
// @fnv 0x00446ea0
// src: COMMUNITY 0x00446ea0
// pdb: ModelLoader::LoadQueuedPriorityCallback | ModelLoader.obj | retail, upstream name already matches, high
// pdb params: afPercent
void __cdecl ModelLoader_LoadQueuedPriorityCallback()
{
    MemoryLevelManager_GetSingleton(0)->MemoryLevelManager_CheckMemoryLevel();
    FalloutAudioMedia::Update();
    if (g_TESSaveLoadGame->GetLoading() && g_TESSaveLoadGame->GetLoading())
        g_TESSaveLoadGame->TESSaveLoadGame_StartLoadingSequence();
}

struct IFace_447010
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual unsigned char Foo(int a, int* b, int c);
};
struct S_447010
{
    IFace_447010* m_iWordAt00;
    unsigned char __thiscall CallFoo(int a, int b);
};
// Calls Foo on the interface pointer with a, the address of b and 0, returning its result.
// @fnv 0x00447010
// pdb: ModelLoader::AddModel | ModelLoader.obj | debug, object-file gap fill, medium
// pdb params: apModelFileName, apModel
// pdb locals: bresult
unsigned char __thiscall S_447010::CallFoo(int a, int b)
{
    unsigned char v = m_iWordAt00->Foo(a, &b, 0);
    return v;
}

struct Inner_00447040
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual bool __thiscall Virt(int a, int* b, int c);
};
struct S_00447040
{
    int f0;
    Inner_00447040* p;
    bool __thiscall CallVirtWithLocal(int a, int b);
};
// Calls Virt on the inner object with a, the address of b, and 0, returning its result.
// @fnv 0x00447040
// pdb: ModelLoader::AddKF | ModelLoader.obj | debug, object-file gap fill, medium
// pdb params: apKFFileName, apKFModel
// pdb locals: bresult
bool __thiscall S_00447040::CallVirtWithLocal(int aiArg, int aiValue)
{
    bool v = p->Virt(aiArg, &aiValue, 0);
    return v;
}

namespace std {
template <class _E> struct char_traits;
template <class _T> class allocator;
template <class _E, class _Tr, class _Al> class basic_string;
template <> struct char_traits<char>
{
};
template <> class allocator<char>
{
};
template <> class basic_string<char, char_traits<char>, allocator<char> >
{
};
struct logic_error
{
    int _x;
    logic_error(basic_string<char, char_traits<char>, allocator<char> > const&);
};
}
struct FUN_0044a2e0 : public std::logic_error
{
    FUN_0044a2e0(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const& a);
};
// Constructs the object from a string via the std::logic_error base constructor and sets its vtable pointer to DAT_010173dc.
// @fnv 0x0044a2e0
FUN_0044a2e0::FUN_0044a2e0(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const& strMessage)
    : std::logic_error(strMessage)
{
    *(int*)this = (int)&DAT_010173dc;
}

struct NarrowString
{
    ~NarrowString();
};
extern int DAT_010173e8;
// @fnv 0x0044a3d0
// src: GUESS 0x0044a3d0 (confidence: low)
void Dummy44a3a0::SetVtableAndProcessState_0044a3d0()
{
    *(void**)this = (void*)&DAT_010173e8;
    ((NarrowString*)((char*)this + 12))->NarrowString::~NarrowString();
    ((FUN_0044d6f0_This*)this)->FUN_0044d6f0_This::FUN_00ec79a1();
}

struct FUN_0044a420_Class
{
    void* __thiscall FUN_0044a420(unsigned int);
};
// Calls FUN_0044a400 on this, then deallocates this when bit 0 of flags is set, and returns this.
// @fnv 0x0044a420
void* __thiscall FUN_0044a420_Class::FUN_0044a420(unsigned int flags)
{
    ((Dummy44a400*)this)->UpdateFields_0044a400();
    if (flags & 1)
        _Deallocate(this);
    return this;
}

namespace fnv_0044a640 {
unsigned int __cdecl _BSStringLength(const char*);
namespace std {
template <class _E> struct char_traits;
template <class _T> class allocator;
template <class _E, class _Tr, class _Ax> class basic_string
{
  public:
    basic_string<char, char_traits<char>, allocator<char> >& __thiscall assign(const char*, unsigned int);
};
}
struct FUN_0044a640_Wrap
{
    void __thiscall AssignCString(const char* s);
};
// Assigns the C string s to the string object at this, using its length from _BSStringLength.
// @fnv 0x0044a640
void __thiscall FUN_0044a640_Wrap::AssignCString(const char* apString)
{
    reinterpret_cast<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*>(this)->assign(
        apString, _BSStringLength(apString));
}
}  // namespace fnv_0044a640

// @fnv 0x0044a8c0
// src: COMMUNITY 0x0044a8c0
void __cdecl std_char_traits_char_assign(unsigned char* dst, const unsigned char* src)
{
    *dst = *src;
}

struct FUN_0044a970_Cls
{
    int _pd0;  // +0x00
    union
    {
        char* _Ptr;     // +0x04
        char _Buf[16];  // +0x04
    } _Bx;
    int _Mysize;          // +0x14
    unsigned int _Myres;  // +0x18
    char* __thiscall std_string__Myptr();
};
// Returns the string's data pointer: the heap buffer when capacity is at least 16, otherwise the inline buffer.
// @fnv 0x0044a970
// src: COMMUNITY 0x0044a970
// pdb: std::_Xout_of_range | xthrow.obj | retail, call graph (shared callers), medium
// pdb params: _Message
char* __thiscall FUN_0044a970_Cls::std_string__Myptr()
{
    return (_Myres >= 16 ? _Bx._Ptr : _Bx._Buf);
}

struct FUN_0044a9d0_Class
{
    unsigned int __thiscall std_allocator_char_max_size();
    unsigned int __thiscall GetAllocatorLimitMinusTerminator();
};
// Calls FUN_0065f7f0 and returns 1 when the result is at most 1, otherwise the result minus 1.
// @fnv 0x0044a9d0
// src: GUESS 0x0044a9d0 (confidence: medium)
unsigned int __thiscall FUN_0044a9d0_Class::GetAllocatorLimitMinusTerminator()
{
    unsigned int a = std_allocator_char_max_size();
    return (a <= 1) ? 1 : a - 1;
}

namespace fnv_0044ab90 {
namespace std {
template <class _Elem> struct char_traits
{
};
template <class _Ty> class allocator
{
};
template <class _Elem, class _Traits, class _Ax> class basic_string
{
    char _Fill[20];
    int _Mysize;

  public:
    char* _Myptr();
    bool __thiscall ContainsPointer(char* _Ptr);
};
}
// Returns true if _Ptr lies within the string's character buffer, i.e. _Myptr() <= _Ptr < _Myptr() + _Mysize.
// @fnv 0x0044ab90
bool __thiscall std::basic_string<char, std::char_traits<char>, std::allocator<char> >::ContainsPointer(char* _Ptr)
{
    if (_Ptr == 0 || _Ptr < _Myptr() || _Myptr() + _Mysize <= _Ptr)
        return false;
    else
        return true;
}
}  // namespace fnv_0044ab90

struct Alloc44abf0
{
    unsigned int __thiscall GetFourByteElementMaxCount() const;
};
// Computes (unsigned)-1 / 4 and returns it, or 1 if that result is zero.
// @fnv 0x0044abf0
// src: GUESS 0x0044abf0 (confidence: high)
unsigned int __thiscall Alloc44abf0::GetFourByteElementMaxCount() const
{
    unsigned int _Count = (unsigned int)-1 / 4;
    return (_Count > 0 ? _Count : 1);
}

struct FUN_0043bb80_shell
{
    void LoadedFile_dtor();
};
void __cdecl operator delete(void* p, unsigned int sz);
struct FUN_0044b1f0_class
{
    void* FUN_0044b1f0(unsigned int flags);
};
// Calls DestroyLoadedFile on this, deletes this with size 0x10 when flags has bit 0 set, and returns this.
// @fnv 0x0044b1f0
// pdb: LoadedFile::`scalar deleting destructor' | ModelLoader.obj | debug, object-file gap fill, medium
void* FUN_0044b1f0_class::FUN_0044b1f0(unsigned int flags)
{
    reinterpret_cast<FUN_0043bb80_shell*>(this)->LoadedFile_dtor();
    if (flags & 1)
        operator delete(this, 0x10);
    return this;
}

extern int DAT_01017294;
struct FUN_0044cb70_Holder
{
    void* m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    unsigned char m_C;
    FUN_0044cb70_Holder* __thiscall LockFreeMap_char_const_Model_LockFreeMapIterator_LockFreeMapIterator();
};
// @fnv 0x0044cb70
// src: XBOX_PDB 0x0044cb70
FUN_0044cb70_Holder* __thiscall FUN_0044cb70_Holder::LockFreeMap_char_const_Model_LockFreeMapIterator_LockFreeMapIterator()
{
    m_iWordAt00 = (void*)&DAT_01017294;
    m_iWordAt04 = 0;
    m_8 = 0;
    m_C = 0;
    return this;
}

extern int DAT_010172ac;
struct FUN_0044cbb0_class
{
    void* m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    unsigned char m_iThirdValue;
    FUN_0044cbb0_class();
};
// @fnv 0x0044cbb0
FUN_0044cbb0_class::FUN_0044cbb0_class()
{
    m_iWordAt00 = &DAT_010172ac;
    m_iWordAt04 = 0;
    m_8 = 0;
    m_iThirdValue = 0;
}

extern int DAT_010172c4;
struct FUN_0044cc50_class
{
    int* vfn;
    int m_iWordAt04;
    int m_8;
    unsigned char m_iThirdValue;
    FUN_0044cc50_class* __thiscall LockFreeMap_AnimIdle_NiPointer_QueuedAnimIdle_LockFreeMapIterator_LockFreeMapIterator();
};
// @fnv 0x0044cc50
// src: COMMUNITY 0x0044cc50
FUN_0044cc50_class* __thiscall FUN_0044cc50_class::LockFreeMap_AnimIdle_NiPointer_QueuedAnimIdle_LockFreeMapIterator_LockFreeMapIterator()
{
    vfn = &DAT_010172c4;
    m_iWordAt04 = 0;
    m_8 = 0;
    m_iThirdValue = 0;
    return this;
}

extern int DAT_010172d0;

struct FUN_0044cc90_Class
{
    void* vtbl;
    int m_iWordAt04;
    int m_8;
    unsigned char m_iThirdValue;
    FUN_0044cc90_Class();
};

// @fnv 0x0044cc90
FUN_0044cc90_Class::FUN_0044cc90_Class()
{
    vtbl = &DAT_010172d0;
    m_iWordAt04 = 0;
    m_8 = 0;
    m_iThirdValue = 0;
}

struct FUN_0044cd00_Class
{
    void* m_00;
    void* m_04;
    void* m_08;
    void* m_0c;
    void* m_10;
    FUN_0044cd00_Class* __thiscall Init(void* a, void* b, void* c);
};

// Stores the three arguments into m_00, m_04 and m_08, clears m_0c and m_10, and returns this.
// @fnv 0x0044cd00
FUN_0044cd00_Class* __thiscall FUN_0044cd00_Class::Init(void* pFirst, void* pSecond, void* pThird)
{
    m_00 = pFirst;
    m_04 = pSecond;
    m_08 = pThird;
    m_0c = 0;
    m_10 = 0;
    return this;
}

struct CF_0081c630
{
    CF_0081c630();
    int pad;
};
struct FUN_0044d000
{
    int a;
    int b;
    int c;
    int d;
    int e;
    CF_0081c630 f;
    CF_0081c630 g;
    int h;
    int i;
    int j;
    FUN_0044d000(int p1, int p2, int p3, int p4);
};
// Initializes the four given values into a-d and zeroes e, h and i.
// @fnv 0x0044d000
FUN_0044d000::FUN_0044d000(int aiA, int aiB, int aiC, int aiD)
{
    a = aiA;
    b = aiB;
    c = aiC;
    d = aiD;
    e = 0;
    h = 0;
    i = 0;
}


// @fnv 0x0044d5b0
// src: COMMUNITY 0x0044d5b0
void __cdecl TlsGetValue_(unsigned int a)
{
    TlsGetValue(a);
}

int __cdecl TlsGetValue_(int);
struct FUN_0044d5c0_Cls
{
    int m_iWordAt00;
    int m_iWordAt04;
    int __thiscall ThreadSpecificInterfaceManager_AddInterface(int);
    int __thiscall ThreadSpecificInterfaceManager_GetInterface(int);
};
// @fnv 0x0044d5c0
// src: COMMUNITY 0x0044d5c0
int __thiscall FUN_0044d5c0_Cls::ThreadSpecificInterfaceManager_GetInterface(int a)
{
    int r;
    r = TlsGetValue_(m_iWordAt04);
    if (r != 0)
        return r;
    return ThreadSpecificInterfaceManager_AddInterface(a);
}

struct S_0044dbc0
{
    void __thiscall FUN_0044c1e0();
    void* __thiscall FUN_0044dbc0(unsigned int);
};
// Calls FUN_0044c1e0, then deallocates this when flags has bit 0 set, and returns this.
// @fnv 0x0044dbc0
void* __thiscall S_0044dbc0::FUN_0044dbc0(unsigned int flags)
{
    FUN_0044c1e0();
    if (flags & 1)
        _Deallocate(this);
    return this;
}

struct QueueObj
{
    QueueObj(int a);
};
struct FUN_0044dfc0
{
    int m0;
    QueueObj m4;
    FUN_0044dfc0();
};
// Initializes m0 to 0 and constructs m4 with 0.
// @fnv 0x0044dfc0
// pdb: LockFreeQueue<NiPointer<QueuedReference> >::LockFreeQueueNode::LockFreeQueueNode | ModelLoader.obj | debug, call graph, medium
FUN_0044dfc0::FUN_0044dfc0() : m0(0), m4(0)
{}

struct FUN_0044e010_class
{
    unsigned int m_flags;
    void __thiscall LockFreeMap_MarkedPointer_SetMark(bool set);
};
// Sets or clears bit 0 of m_flags according to set.
// @fnv 0x0044e010
// src: COMMUNITY 0x0044e010
void __thiscall FUN_0044e010_class::LockFreeMap_MarkedPointer_SetMark(bool set)
{
    if (set)
        m_flags |= 1;
    else
        m_flags &= ~1;
}

struct FUN_0044e120_Cls
{
    void __thiscall CallAndAccumulate(int a, int b, int* c, int d);
};
// Calls CallAndAccumulate on the object with b, a scaled local value (4*c), a pointer to that local, and 1.
// @fnv 0x0044e0f0
void __cdecl CallWithScaledArg(FUN_0044e120_Cls* pObject, int b, int iScale)
{
    int iValue = 4;
    pObject->CallAndAccumulate(b, iValue * iScale, &iValue, 1);
}

extern int DAT_011f4300;
// @fnv 0x00450430
// src: COMMUNITY 0x00450430
void __cdecl NiObjectNET_SetCopyType(int param_1)
{
    DAT_011f4300 = param_1;
}

extern unsigned char DAT_01202d62;
// @fnv 0x00450440
// src: XBOX_PDB 0x00450440
void MessageHandler_SetWarningQueueing(unsigned char value)
{
    DAT_01202d62 = value;
}

extern int DAT_012677b8;
// @fnv 0x00450450
// src: COMMUNITY 0x00450450
void bhkWorld_SetUpdateType(int a)
{
    DAT_012677b8 = a;
}

extern float DAT_011afe70;

// @fnv 0x00450460
// src: XBOX_PDB 0x00450460
void bhkWorld_SetChaseDeltaMult(float value)
{
    DAT_011afe70 = value;
}

extern unsigned char DAT_011afe59;

// @fnv 0x00450490
// src: XBOX_PDB 0x00450490
void bhkWorld_SetAddBipedWhenKeyframed(unsigned char value)
{
    DAT_011afe59 = value;
}

extern float DAT_012677c0;

// @fnv 0x004504a0
// src: XBOX_PDB 0x004504a0
void bhkWorld_SetDebrisMaxVelocity(float value)
{
    DAT_012677c0 = value;
}

extern float DAT_012677bc;

// @fnv 0x004504b0
// src: XBOX_PDB 0x004504b0
void bhkWorld_SetDebrisMinExtent(float value)
{
    DAT_012677bc = value;
}

float DAT_011afe74;

// @fnv 0x004504c0
// src: XBOX_PDB 0x004504c0
void bhkWorld_SetMaxPickTimeNormal(float value)
{
    DAT_011afe74 = value;
}

float DAT_011afe78;

// @fnv 0x004504d0
// src: XBOX_PDB 0x004504d0
void bhkWorld_SetMaxPickTimeVATS(float v)
{
    DAT_011afe78 = v;
}

extern int DAT_011afe7c;
// @fnv 0x004504e0
// src: XBOX_PDB 0x004504e0
void bhkWorld_SetEntityBatchRemoveRate(int a)
{
    DAT_011afe7c = a;
}

// @fnv 0x00450510
// src: XBOX_PDB 0x00450510
void BSFadeNode_SetFadeInTime(float a)
{
    DAT_011ad7e4 = a;
}

// @fnv 0x00450520
// src: XBOX_PDB 0x00450520
void BSFadeNode_SetFadeOutTime(float value)
{
    DAT_011ad7e8 = value;
}

// @fnv 0x00450530
// src: XBOX_PDB 0x00450530
void BSFadeNode_SetFadeInThreshold(float value)
{
    DAT_011ad7ec = value;
}

// @fnv 0x00450540
// src: XBOX_PDB 0x00450540
void BSFadeNode_SetFadeOutThreshold(float value)
{
    DAT_011ad7f0 = value;
}

// @fnv 0x00450550
// src: XBOX_PDB 0x00450550
void BSFadeNode_SetDistanceMultiplier(float value)
{
    DAT_011ad7f4 = value;
}

extern unsigned char DAT_011f4460;

// @fnv 0x00450560
// src: COMMUNITY 0x00450560
void General_bCheckPurgedTextureList_Set(unsigned char value)
{
    DAT_011f4460 = value;
}

// pdb: class Model, size 0x10 (here 0x1), 4 members
struct Model
{
    NiNode* GetObject3D();
};
struct FUN_00450570_Class
{
    int _pad[8];
    Model* m20;
    NiNode* __thiscall Sky_GetFog();
};
// Returns the object 3D from m20's model, or null when m20 is null.
// @fnv 0x00450570
// src: COMMUNITY 0x00450570
// pdb: Sky::GetFog | TES.obj | debug, upstream name already matches, high
NiNode* __thiscall FUN_00450570_Class::Sky_GetFog()
{
    return m20 ? m20->GetObject3D() : 0;
}

extern int DAT_01267b68;
// @fnv 0x004505d0
// src: COMMUNITY 0x004505d0
void bhkNiCollisionObject_SetTransChangeCallback(int param_1)
{
    DAT_01267b68 = param_1;
}

extern int DAT_01267b64;
// @fnv 0x004505e0
// src: COMMUNITY 0x004505e0
void __cdecl bhkNiCollisionObject_SetDebugDisplayCallback(int value)
{
    DAT_01267b64 = value;
}

namespace fnv_004505f0 {

extern int DAT_010178bc;
// The constructor assigns its original vtable explicitly.
struct __declspec(novtable) FUN_004505f0 : NiNode
{
    FUN_004505f0();
};
// @fnv 0x004505f0
FUN_004505f0::FUN_004505f0() : NiNode(0)
{
    *(int*)this = (int)&DAT_010178bc;
}
}  // namespace fnv_004505f0

// PC initial state before TES applies the character settings. The hurtful
// mass lives in the zero-filled part of .data; the other two have defaults.
float DAT_011b0128 = 95.0f;

// @fnv 0x00450670
// src: XBOX_PDB 0x00450670
void bhkCharacterListener_SetMoveLimitMass(float value)
{
    DAT_011b0128 = value;
}

float DAT_011b0150 = 10.0f;

// @fnv 0x00450680
// src: XBOX_PDB 0x00450680
void bhkCharacterController_SetMultipleStepSpeed(float value)
{
    DAT_011b0150 = value;
}

float bhkCharacterController_fMinHurtfulMass = 0.0f; // PC 0x01267bc0

// @fnv 0x00450690
// src: COMMUNITY 0x00450690
void bhkCharacterController_SetMinHurtfulMass(float value)
{
    bhkCharacterController_fMinHurtfulMass = value;
}

extern int DAT_01202e08;

// @fnv 0x004506a0
// src: XBOX_PDB 0x004506a0
void __cdecl BSRangeNode_SetVisibilityChangedCB(int a)
{
    DAT_01202e08 = a;
}

// Actors and items have separate sliders. The other populated slots start
// from the object setting; TES handles the two special overrides separately.
// @fnv 0x004506b0
// src: COMMUNITY 0x004506b0
// pdb: TES::InitFadeOutMultipliers | TES.obj | debug, upstream name already matches, high
// pdb locals: fmult
void TES_InitFadeOutMultipliers()
{
    float v;
    v = *g_011c3d0c.Float();
    SetFloatAt(_LODMultType::ITEMS, v);
    v = *g_011c3ec0.Float();
    SetFloatAt(_LODMultType::ACTORS, v);
    v = *g_011c3d78.Float();
    SetFloatAt(_LODMultType::NONE, v);
    SetFloatAt(_LODMultType::OBJECTS, v);
    SetFloatAt(_LODMultType::TREES, v);
    SetFloatAt(_LODMultType::LANDSCAPE, v);
    SetFloatAt(_LODMultType::RENDERED_MENU, v);
    SetFloatAt(_LODMultType::IMPOSTER, v);
}

struct Unk_00450bc0
{
    void __thiscall BSParallelTaskManager_dtor();
    void* __thiscall FUN_00450bc0(unsigned int);
};
// @fnv 0x00450bc0
// pdb: BSParallelTaskManager::`scalar deleting destructor' | TES.obj | debug, object-file run extension, low
void* __thiscall Unk_00450bc0::FUN_00450bc0(unsigned int flags)
{
    BSParallelTaskManager_dtor();
    if (flags & 1)
        _Deallocate(this);
    return this;
}


struct S_00450d50
{
    int __thiscall FUN_00450d50(int);
};
struct This_00450d00
{
    char _pad[0x64];
    S_00450d50* _p64;
    void __thiscall TES_FreeWater();
};
// Calls FUN_00450d50(1) on the object at _p64 if non-null, then sets _p64 to null.
// @fnv 0x00450d00
// src: XBOX_PDB 0x00450d00
// pdb: TES::FreeWater | TES.obj | debug, upstream name already matches, high
void __thiscall This_00450d00::TES_FreeWater()
{
    S_00450d50* b;
    {
        S_00450d50* a = _p64;
        b = a;
        b ? b->FUN_00450d50(1) : 0;
    }
    _p64 = 0;
}

extern Flt g_011ca0d8;
// @fnv 0x00451010
// src: XBOX_PDB 0x00451010
// pdb: TESObjectCELL::ExteriorWorld | TES.obj | debug, upstream name already matches, high
unsigned int __cdecl TESObjectCELL_ExteriorWorld()
{
    return g_011ca0d8;
}

// @fnv 0x00452530
// src: COMMUNITY 0x00452530
// pdb: BSTexturePalette::Unlock | TES.obj | debug, upstream name already matches, high
void __cdecl BSTexturePalette_Unlock()
{
    ((BSSpinLockUnlock_blk_00440000_od*)&g_spinLock)->Unlock();
}

extern unsigned char DAT_011af70c;

// @fnv 0x00452e40
// src: XBOX_PDB 0x00452e40
void BSTaskThread_SetUpdateSleepEnabled(unsigned char value)
{
    DAT_011af70c = value;
}

struct CP_008c48d0
{
    void* __thiscall GetPrevPath();
};
struct FUN_00552840_Class
{
    void __thiscall TESObjectCELL_UpdateManagedNodeTransforms();
};
struct FUN_004baab0_Class
{
    void __thiscall UpdateManagedNodeTransforms();
};
struct FUN_00453900_Class
{
    void __thiscall TES_UpdateDeferredCellAnimationTransforms();
};
// @fnv 0x00453900
// src: COMMUNITY 0x00453900
// pdb: TES::UpdateDeferredCellAnimationTransforms | TES.obj | debug, upstream name already matches, high
// pdb locals: pcell
void __thiscall FUN_00453900_Class::TES_UpdateDeferredCellAnimationTransforms()
{
    void* prev = ((CP_008c48d0*)this)->GetPrevPath();
    if (prev)
        ((FUN_00552840_Class*)prev)->TESObjectCELL_UpdateManagedNodeTransforms();
    else
        ((FUN_004baab0_Class*)((int*)this)[2])->UpdateManagedNodeTransforms();
}

// Converts the float at offset 0xB8 to an unsigned int and calls GetShortAtOffset40 on the resulting object, returning its unsigned short result.
// @fnv 0x004567b0
// src: XBOX_DEBUG_PDB 0x004567b0
// pdb: NiTriBasedGeom::GetTriangleCount | TES.obj | debug, call graph, high
// pdb locals: pkData
unsigned short __thiscall NiGeometry::NiTriBasedGeom_GetTriangleCount()
{
    unsigned int v = ((Flt*)((char*)this + 0xB8))->operator unsigned int();
    return ((FUN_004567e0_Class*)v)->GetShortAtOffset40();
}

namespace fnv_00456a60 {
struct CP_008c48d0
{
    int GetPrevPath();
};
struct S554910
{
    void TESObjectCELL_ToggleCollisionGeometry();
};
struct Sbad40
{
    void ToggleCollisionGeometry_004bad40();
};
struct S_456a60
{
    int m0;
    int m4;
    Sbad40* m8;
    void TES_ToggleCollisionGeometry();
};
// Gets the previous path object; if it exists it calls FUN_00554910 on it, otherwise calls FUN_004bad40 on m8.
// @fnv 0x00456a60
// src: COMMUNITY 0x00456a60
// pdb: TES::ToggleCollisionGeometry | TES.obj | debug, upstream name already matches, high
// pdb locals: pcell
void S_456a60::TES_ToggleCollisionGeometry()
{
    S554910* p = (S554910*)((CP_008c48d0*)this)->GetPrevPath();
    if (p)
    {
        p->TESObjectCELL_ToggleCollisionGeometry();
    }
    else
    {
        m8->ToggleCollisionGeometry_004bad40();
    }
}
}  // namespace fnv_00456a60

extern unsigned char DAT_011c3c0d;
// @fnv 0x00456c80
// src: XBOX_PDB 0x00456c80
void TES_SetCollisionDisableFlag(unsigned char a)
{
    DAT_011c3c0d = a;
}

struct FUN_00541570_shell
{
    unsigned int __thiscall GetField1C();
};
struct FUN_00457880_Class
{
    FUN_00541570_shell* __thiscall TES_GetLandTexture(int);
    unsigned int __thiscall TES_GetLandMaterialType(int);
};
// @fnv 0x00457880
// src: XBOX_PDB 0x00457880
// pdb: TES::GetLandMaterialType | TES.obj | retail, upstream name already matches, high
// pdb params: aCoord
// pdb locals: ptex, emat
unsigned int __thiscall FUN_00457880_Class::TES_GetLandMaterialType(int aCoord)
{
    unsigned int pRes;
    FUN_00541570_shell* pObj;
    pRes = 2;
    pObj = TES_GetLandTexture(aCoord);
    if (pObj)
        pRes = pObj->GetField1C();
    return pRes;
}

// Subtracts pt's x, y and z from this point's components and returns *this.
// @fnv 0x004578c0
// pdb: TES::GetLandFrictionValue | TES.obj | debug, object-file run extension, low
// pdb params: aCoord
// pdb locals: ptex, fretval
NiPoint3& __thiscall NiPoint3::Subtract(const NiPoint3& aPoint)
{
    x -= aPoint.x;
    y -= aPoint.y;
    z -= aPoint.z;
    return *this;
}

struct CloningProcess;

void __cdecl MakeNewGeomData(NiAVObject*);
struct FUN_00457ba0_class
{
    NiAVObject* __thiscall TES_CreateDeepCopySameTextures(NiAVObject* apObject, CloningProcess* arCloneData);
};
// Clones apObject using arCloneData, passes the clone to FUN_00457a00, and returns it (or null if apObject is null).
// @fnv 0x00457ba0
// src: XBOX_PDB 0x00457ba0
// pdb: TES::CreateDeepCopySameTextures | TES.obj | retail, upstream name already matches, high
// pdb params: apObject, arCloneData
// pdb locals: pnewObject
NiAVObject* __thiscall FUN_00457ba0_class::TES_CreateDeepCopySameTextures(NiAVObject* apObject, CloningProcess* arCloneData)
{
    NiAVObject* pClonedObject = 0;
    if (apObject)
    {
        pClonedObject = apObject->CloneObject(*arCloneData);
        MakeNewGeomData(pClonedObject);
    }
    return pClonedObject;
}

// @fnv 0x00458060
// src: COMMUNITY 0x00458060
void LoadingMenu_SetScriptMode(bool param_1)
{
    if (BSSystemUtility::s_iUpdateEnabled)
        ((LoadingMenu*)BSSystemUtility::s_iUpdateEnabled)->SetFloatFlag(10, param_1);
}

// Returns 1 if the update-enabled loading menu exists and its float value at index 3 is nonzero, otherwise 0.
// @fnv 0x00458140
// src: COMMUNITY 0x00458140
char LoadingMenu_GetResetFlagged()
{
    int result;
    if (BSSystemUtility::s_iUpdateEnabled && ((LoadingMenu*)BSSystemUtility::s_iUpdateEnabled)->GetFloat(3))
        result = 1;
    else
        result = 0;
    return result;
}

extern unsigned char DAT_011ad80c;
// @fnv 0x004583f0
// src: COMMUNITY 0x004583f0
void BSShaderManager_SetUseNoiseMap(unsigned char abVal)
{
    DAT_011ad80c = abVal;
}

struct HelperD0_458840
{
    bool __thiscall IsSubCallZero();
};
struct Helper80_458840
{
    void __thiscall hkVector4_setAdd4(void* a, void* b);
};
struct FUN_00458840_Class
{
    void __thiscall bhkPickData_CalcTo();
};
// If IsSubCallZero returns true, calls FUN_00458880 on the sub-object at offset 0x10 with this and the pointer at offset 0x90.
// @fnv 0x00458840
// src: COMMUNITY 0x00458840
// pdb: bhkPickData::CalcTo | TES.obj | debug, upstream name already matches, high
void __thiscall FUN_00458840_Class::bhkPickData_CalcTo()
{
    if (((HelperD0_458840*)this)->IsSubCallZero())
    {
        ((Helper80_458840*)((char*)this + 0x10))->hkVector4_setAdd4(this, (void*)((char*)this + 0x90));
    }
}

void* __stdcall hkVector4_getZero(float);
struct FUN_004588d0_Sub
{
    int __thiscall hkVector4_equals3(void*);
};
struct FUN_004588d0_Class
{
    char pad[0x90];
    FUN_004588d0_Sub sub;
    bool __thiscall IsSubCallZero();
};
// Calls sub.FUN_00458900 with the result of FUN_00458b20(0.001f) and returns whether that call returns 0.
// @fnv 0x004588d0
bool __thiscall FUN_004588d0_Class::IsSubCallZero()
{
    return sub.hkVector4_equals3(hkVector4_getZero(0.001f)) == 0;
}

struct FUN_0045a160_Cls
{
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void Virt(int, int) = 0;
    void __thiscall BSParticleSystemManager_AddMasterParticleSystem(int);
};
// Calls the virtual function Virt with the given argument and 1.
// @fnv 0x0045a160
// src: COMMUNITY 0x0045a160
// pdb: BSParticleSystemManager::AddMasterParticleSystem | TES.obj | debug, upstream name already matches, high
// pdb params: apMasterParticleSystem
void __thiscall FUN_0045a160_Cls::BSParticleSystemManager_AddMasterParticleSystem(int apMasterParticleSystem)
{
    Virt(apMasterParticleSystem, 1);
}

extern Flt g_011ded58;
// @fnv 0x0045a190
// src: XBOX_PDB 0x0045a190
// pdb: Main::GetMasterParticleSystemManager | TES.obj | debug, upstream name already matches, high
unsigned int __cdecl Main_GetMasterParticleSystemManager()
{
    return g_011ded58;
}

struct FUN_0045baf0_This
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
    bool __thiscall IsEqual(int);
};
// Returns whether f2() equals the given value.
// @fnv 0x0045baf0
bool __thiscall FUN_0045baf0_This::IsEqual(int aiValue)
{
    return f2() == aiValue;
}

struct Arr
{
    unsigned int GetSize();
    unsigned int* GetAt(int);
};
struct S_FUN_0045bc00
{
    char _pad[156];
    Arr arr;
    unsigned int __thiscall NiNode_GetAtChecked(unsigned int i);
};
// Returns the element at index i converted to unsigned int, or 0 when i is out of range.
// @fnv 0x0045bc00
// src: XBOX_PDB 0x0045bc00
// pdb: NiNode::GetAtChecked | TES.obj | debug, upstream name already matches, high
// pdb params: i
unsigned int __thiscall S_FUN_0045bc00::NiNode_GetAtChecked(unsigned int i)
{
    if (arr.GetSize() <= i)
    {
        return 0;
    }
    else
    {
        return ((Flt*)arr.GetAt(i))->operator unsigned int();
    }
}

struct FUN_0045c4e0_This
{
    unsigned char pad[0xCC];
    int fieldCC;
    void __thiscall BSMultiBoundRoom_RemoveFrustum();
    void __thiscall SetFieldCC(int);
};
// If fieldCC is set and differs from a, calls FUN_0045c520, then stores a into fieldCC.
// @fnv 0x0045c4e0
// pdb: BSMultiBoundRoom::SetCompoundFrustum | TES.obj | debug, object-file gap fill, medium
// pdb params: apFrustum
void __thiscall FUN_0045c4e0_This::SetFieldCC(int aiValue)
{
    if (fieldCC != 0 && fieldCC != aiValue)
        BSMultiBoundRoom_RemoveFrustum();
    fieldCC = aiValue;
}

namespace fnv_0045d0e0 {
struct GlobalObject_0045d060
{
    ~GlobalObject_0045d060();
    void* __thiscall FUN_0045d0e0(unsigned int);
};
// Runs the destructor, then frees this with operator delete when flags has bit 0 set, and returns this.
// @fnv 0x0045d0e0
void* __thiscall GlobalObject_0045d060::FUN_0045d0e0(unsigned int flags)
{
    this->GlobalObject_0045d060::~GlobalObject_0045d060();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
}  // namespace fnv_0045d0e0

extern int DAT_011f35a4;
void __cdecl SettingT_RendererSettingCollection_InitCollection();
// @fnv 0x0045d180
// src: COMMUNITY 0x0045d180
// pdb: SettingT<INIPrefSettingCollection>::QCollection | Renderer.obj | debug, call graph (shared callers), medium
int __cdecl SettingT_RendererSettingCollection_GetCollection()
{
    SettingT_RendererSettingCollection_InitCollection();
    return DAT_011f35a4;
}

int __fastcall ClearLowBit(int*);
struct FUN_0044df20_b
{
    bool Call();
};
struct FUN_0044df00Class
{
    void* m_pHead;
    int* ClearLowBit_Thunk();
};
struct DebugInterface
{
    static void PrintDebugMessage();
};
struct VObj_44eb80
{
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
    virtual void v30(int a, int* b);
};
struct FUN_006ec9b0_Class
{
    VObj_44eb80* m_pEntryObject;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    FUN_0044df00Class m_list14;
    FUN_0044df00Class m_list18;
    bool ProcessNodeChain(int, int);
    void LockFreeMap_LockFreeMapInterface_ClearReferencedNodes();
    bool LockFreeMapInterface_GetNext(int a, int* pKey, int* pOut);
};
// @fnv 0x0044eb80
// src: COMMUNITY 0x0044eb80
bool FUN_006ec9b0_Class::LockFreeMapInterface_GetNext(int a, int* pKey, int* pOut)
{
    bool bResult = false;
    while (1)
    {
        bResult = ProcessNodeChain(a, *pKey);
        if (bResult)
        {
            if (ClearLowBit((int*)&m_list18))
            {
                if (((FUN_0044df20_b*)m_list18.ClearLowBit_Thunk())->Call())
                    continue;
                m_pEntryObject->v30(*m_list18.ClearLowBit_Thunk(), pKey);
                *pOut = m_list18.ClearLowBit_Thunk()[1];
                bResult = true;
                DebugInterface::PrintDebugMessage();
                if (((FUN_0044df20_b*)m_list18.ClearLowBit_Thunk())->Call())
                {
                    *pOut = 0;
                    continue;
                }
                break;
            }
            else
            {
                bResult = false;
                break;
            }
        }
        else
        {
            if (ClearLowBit((int*)&m_list14))
            {
                if (((FUN_0044df20_b*)m_list14.ClearLowBit_Thunk())->Call())
                    continue;
                m_pEntryObject->v30(*m_list14.ClearLowBit_Thunk(), pKey);
                *pOut = m_list14.ClearLowBit_Thunk()[1];
                bResult = true;
                DebugInterface::PrintDebugMessage();
                if (((FUN_0044df20_b*)m_list14.ClearLowBit_Thunk())->Call())
                {
                    *pOut = 0;
                    continue;
                }
                break;
            }
            else
            {
                bResult = false;
                break;
            }
        }
    }
    LockFreeMap_LockFreeMapInterface_ClearReferencedNodes();
    return bResult;
}

struct FUN_00452df0_class
{
    bool HasEqualFloatPair(float* a);
};
// Returns true when the two floats at this and the two floats at a are pairwise equal.
// @fnv 0x00452df0
// src: GUESS 0x00452df0 (confidence: high)
bool FUN_00452df0_class::HasEqualFloatPair(float* afValues)
{
    return *(float*)this == *afValues && *(float*)((char*)this + 4) == afValues[1];
}

extern int DAT_011ca08c;
// Sets or clears bit a in DAT_011ca08c depending on b.
// @fnv 0x00457000
// src: XBOX_PDB 0x00457000
void __cdecl TESObjectCELL_SetNodeCulled(int aiBitIndex, bool abSet)
{
    abSet ? (DAT_011ca08c |= (1 << aiBitIndex)) : (DAT_011ca08c &= ~(1 << aiBitIndex));
}

struct TL
{
    void* GetNext(void*&);
};
// Sets the given flags on this node's object 3D and on each node in the linked list at offset 0xd0.
// @fnv 0x0045c570
// src: COMMUNITY 0x0045c570
// pdb: BSMultiBoundRoom::SetCullResult | TES.obj | debug, upstream name already matches, high
// pdb params: kcullres
// pdb locals: kiter, pbound
void BSFaceGenNiNode::BSMultiBoundRoom_SetCullResult(unsigned int kcullres)
{
    ((TESObjectREFR*)((Model*)BSFaceGenNiNode::GetAnimationData())->GetObject3D())->SetFlags(kcullres);
    unsigned int p = *(Flt*)((char*)this + 0xd0);
    while (p)
    {
        unsigned int n = *(Flt*)((TL*)((char*)this + 0xd0))->GetNext(*(void**)&p);
        if (n)
            ((TESObjectREFR*)((Model*)(void*)n)->GetObject3D())->SetFlags(kcullres);
    }
}

struct FUN_0045d220
{
    FUN_0045d220();
    ~FUN_0045d220();
    char m[0x114];
};

// Allocates a FUN_0045d220 object and stores it in DAT_011f35a4 if that pointer is currently null.
// @fnv 0x0045d190
// src: COMMUNITY 0x0045d190
void SettingT_RendererSettingCollection_InitCollection()
{
    if (!DAT_011f35a4)
        DAT_011f35a4 = (int)new FUN_0045d220;
}

struct FUN_00446dc0_Class
{
    int ModelLoader_GetBackgroundCloningCount();
};
// @fnv 0x00446dc0
// src: COMMUNITY 0x00446dc0
// pdb: ModelLoader::GetBackgroundCloningCount | ModelLoader.obj | debug, upstream name already matches, high
int FUN_00446dc0_Class::ModelLoader_GetBackgroundCloningCount()
{
    return ((FUN_00446de0_Class*)*(void**)((char*)this + 0x28))->BackgroundCloneThread_GetQueuedCount();
}

struct FUN_0044e0d0_Class
{
    unsigned long long GetValue64();
};
// @fnv 0x0044e0d0
unsigned long long FUN_0044e0d0_Class::GetValue64()
{
    return *(unsigned long long*)((char*)this + 0x10);
}


// @fnv 0x0044e360
// src: COMMUNITY 0x0044e360
void _TlsFree(unsigned long param_1)
{
    TlsFree(param_1);
}

struct FUN_0044e3a0_Arg
{
    virtual void FUN_0044e3a0_arg0() = 0;
    virtual int FUN_0044e3a0_arg1(unsigned int index) = 0;
};

struct FUN_0044e3a0_Entry
{
    unsigned int threadId;
    int result;
};

struct FUN_0044e3a0_Class
{
    unsigned int count;
    void* context;
    FUN_0044e3a0_Entry* entries;
    unsigned char runLock;

    int __thiscall ThreadSpecificInterfaceManager_AddInterface(FUN_0044e3a0_Arg* arg);
};

int __cdecl InitScriptRunLock(void*);
void __cdecl _TlsSetValue(void*, int);

// Acquires the run lock, calls arg's indexed method for the current slot, stores its result and thread id, then passes the result to FUN_0044e340.
// @fnv 0x0044e3a0
// src: COMMUNITY 0x0044e3a0
int __thiscall FUN_0044e3a0_Class::ThreadSpecificInterfaceManager_AddInterface(FUN_0044e3a0_Arg* arg)
{
    int result = 0;

    {
        unsigned int index = InitScriptRunLock(&runLock) - 1;

        if (index < count)
        {
            result = arg->FUN_0044e3a0_arg1(index);
            entries[index].result = result;
            entries[index].threadId = gm_GetCurrentThreadId();
            _TlsSetValue(context, result);
        }
    }

    return result;
}

struct FUN_0044f420_class
{
    void __thiscall FUN_0044f070();
    void __thiscall ProcessEntries_0044f420();
};
// @fnv 0x0044f420
// src: GUESS 0x0044f420 (confidence: low)
void FUN_0044f420_class::ProcessEntries_0044f420()
{
    while (*(int*)((char*)this + 0x20))
        FUN_0044f070();
}

// Setting.h has no float-value getter; preserve its ECX argument without a stand-in class.
// @fnv 0x00450410
// pdb: Setting::operator float | TES.obj | debug, call graph, medium
float __fastcall GetSettingFloatValue(Setting* setting)
{
    return *setting->Float();
}


struct FUN_004e1650
{
    unsigned char data[0xa0];
    FUN_004e1650();
};

struct FUN_00450c50_Class
{
    void TES_InitializeWater();
};

// Constructs a new FUN_004e1650 object and stores its pointer at offset 0x64 of this object.
// @fnv 0x00450c50
// src: COMMUNITY 0x00450c50
// pdb: TES::InitializeWater | TES.obj | retail, upstream name already matches, high
// pdb locals: tempMemContext
void FUN_00450c50_Class::TES_InitializeWater()
{
    AutoMemHelper autoMemHelper(0x1d, true, "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TES.cpp", 0x286);
    *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(this) + 0x64) = new FUN_004e1650;
}

extern ExteriorCellLoader* DAT_011c9618;

struct FUN_00452eb0_Class
{
    void TES_ClearCellLoaderTasks();
};

// @fnv 0x00452eb0
// src: COMMUNITY 0x00452eb0
void FUN_00452eb0_Class::TES_ClearCellLoaderTasks()
{
    DAT_011c9618->ExteriorCellLoader_CancelAllCellLoads();
}

struct FUN_004538e0_Class
{
    void __thiscall BSCriticalSection_Lock(int);
};
// @fnv 0x004538e0
// src: XBOX_PDB 0x004538e0
// pdb: BSCriticalSection::Lock | TES.obj | debug, upstream name already matches, high
// pdb params: apName
void __thiscall FUN_004538e0_Class::BSCriticalSection_Lock(int)
{
    EnterCriticalSection((LPCRITICAL_SECTION)this);
}

struct FUN_00454420_Class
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
    int* m_ppCellBufferA;
    int __thiscall GetEntry(unsigned int aiIndex);
};

// @fnv 0x00454420
// pdb: TESWaterSystem::SetWaterNoiseTexture | TES.obj | debug, object-file run extension, low
// pdb params: apTexture
int __thiscall FUN_00454420_Class::GetEntry(unsigned int aiIndex)
{
    return m_ppCellBufferA[aiIndex];
}

struct FUN_00877a10_Class
{
    void ForwardCall_00877a10();
};
struct FUN_0045d240_Class : FUN_00877a10_Class
{
    void ForwardCall_0045d240();
};
// @fnv 0x0045d240
// src: GUESS 0x0045d240 (confidence: low)
void FUN_0045d240_Class::ForwardCall_0045d240()
{
    FUN_00877a10_Class::ForwardCall_00877a10();
}

struct Vector2
{
    float x;
    float y;
};



struct FakeCell
{
    TESObjectLAND* GetLandscape(const Vector2*);
};

struct FUN_00451900_shell
{
    FakeCell* FUN_00451900(int, int);
    NiPoint3* __thiscall TES_GetLandTexture(const Vector2*);
};

int __cdecl _TruncateFloatToInt(float);

extern int DAT_01186088;
extern int DAT_0118608c;
extern NiPoint3* DAT_011c3ef8;

// @fnv 0x00457720
// src: XBOX_PDB 0x00457720
// pdb: TES::GetLandTexture | TES.obj | retail, upstream name already matches, high
// pdb params: aCoord
// pdb locals: ishiftedx, iy, prettex, ishiftedy, ix, icellX, icellY, ptestcell
NiPoint3* __thiscall FUN_00451900_shell::TES_GetLandTexture(const Vector2* aCoord)
{
    NiPoint3* yBlock = 0;
    int y8 = _TruncateFloatToInt(aCoord->x);
    int xBlock = _TruncateFloatToInt(aCoord->y);
    int result;
    int x;

    if (y8 % 4096 == 0 && y8 > aCoord->x)
        --y8;

    if (xBlock % 4096 == 0 && xBlock > aCoord->y)
        --xBlock;

    result = y8 - y8 % 128;
    x = xBlock - xBlock % 128;

    if (result == DAT_0118608c && result == DAT_0118608c)
    {
        yBlock = DAT_011c3ef8;
    }
    else
    {
        int cellXVal = y8 >> 12;
        int cellY = xBlock >> 12;
        FakeCell* cell7 = FUN_00451900(cellXVal, cellY);

        if (cell7)
        {
            yBlock = cell7->GetLandscape(aCoord)->TESObjectLAND_GetMainTexture();

            if (yBlock)
            {
                DAT_011c3ef8 = yBlock;
                DAT_0118608c = result;
                DAT_01186088 = x;
            }
        }
    }

    return yBlock;
}

struct C4442C0Object;

class C4442C0Ptr
{
  public:
    C4442C0Ptr(C4442C0Object* pkObject);
    ~C4442C0Ptr();

    C4442C0Object* m_pPointer;
};

class C4442C0Queue
{
  public:
    void QueueFull(int iA, int iB, C4442C0Ptr& spResult, int iC, int iD, int iE, bool bF, bool bG, bool bH);
    void ModelLoader_QueueModel(int apModelFileName, int apTextureList, int aePriority, int apParent, int aeLODFadeMult, bool abPrepareAfterLoad, bool abAddRefCount, bool abFaceGenModel);
};

// Creates a null C4442C0Ptr and forwards all arguments to QueueFull.
// @fnv 0x004442c0
// src: XBOX_DEBUG_PDB 0x004442c0
// pdb: ModelLoader::QueueModel | ModelLoader.obj | debug, call graph, high
// pdb params: apModelFileName, apTextureList, aePriority, apParent, aeLODFadeMult, abPrepareAfterLoad, abAddRefCount, abFaceGenModel
// pdb locals: spqueuedModel
void C4442C0Queue::ModelLoader_QueueModel(int apModelFileName, int apTextureList, int aePriority, int apParent, int aeLODFadeMult, bool abPrepareAfterLoad,
                                           bool abAddRefCount, bool abFaceGenModel)
{
    C4442C0Ptr spResult(0);
    QueueFull(apModelFileName, apTextureList, spResult, aePriority, apParent, aeLODFadeMult, abPrepareAfterLoad, abAddRefCount, abFaceGenModel);
}

struct FUN_00ec7944
{
    virtual ~FUN_00ec7944();
    unsigned int unknown04;
    unsigned int unknown08;
    FUN_00ec7944(const FUN_00ec7944& other);
};
struct FUN_0044a500
{
    FUN_0044a500(const FUN_0044a500& other);
    ~FUN_0044a500();
};
struct FUN_0044a450 : FUN_00ec7944
{
    FUN_0044a500 value;
    virtual ~FUN_0044a450();
    FUN_0044a450(const FUN_0044a450& other);
};
// Copy constructor: copies the base FUN_00ec7944 subobject and the value member from other.
// @fnv 0x0044a450
FUN_0044a450::FUN_0044a450(const FUN_0044a450& other) : FUN_00ec7944(other), value(other.value)
{}

void __cdecl AssertHelper();
void __cdecl CopyHelper(void* dst, unsigned int count, const void* src, unsigned int n);

struct FUN_0044a690_cls
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int m_uiItemCount;
    int m_other;
    char* PtrAt();
    void SetCount(unsigned int count);
    FUN_0044a690_cls* EraseRange(unsigned int a1, unsigned int a2);
};

// Removes a2 elements starting at index a1 by shifting the tail left and reducing the count, asserting that a1 is within the count.
// @fnv 0x0044a690
// pdb: std::basic_string<char,std::char_traits<char>,std::allocator<char> >::erase | TESObject.obj | retail, call graph (shared callers), medium
// pdb params: _Off, _Count
// pdb locals: _Newsize
FUN_0044a690_cls* FUN_0044a690_cls::EraseRange(unsigned int uiStart, unsigned int a2)
{
    if ((unsigned int)m_uiItemCount < uiStart)
    {
        AssertHelper();
    }
    if ((unsigned int)m_uiItemCount - uiStart < a2)
    {
        a2 = (unsigned int)m_uiItemCount - uiStart;
    }
    if (a2 > 0)
    {
        CopyHelper(PtrAt() + uiStart, (unsigned int)m_other - uiStart, PtrAt() + uiStart + a2,
                   (unsigned int)m_uiItemCount - uiStart - a2);
        unsigned int newCount = (unsigned int)m_uiItemCount - a2;
        SetCount(newCount);
    }
    return this;
}

extern const char kThreadSafeStructuresSourceFile[];


struct QHeadPtr
{
    int m_iWordAt00;
};

struct QHeadPtrDest
{
    int m_iWordAt00;
    QHeadPtrDest& Assign(const QHeadPtr& src);
};

struct HandlerRegistration
{
    HandlerRegistration* pNext;
    QHeadPtrDest kValue;
    HandlerRegistration();
};

bool CompareAndSwapEx(void* apDestination, int aiExchange, int aiCompare);

struct QueueRoot
{
    virtual void Unk00();
    virtual void Unk04();
    virtual void Signal();
    HandlerRegistration* pHead;
    HandlerRegistration* pTail;
};

// Exe 0x0044cd40: two-pointer enqueue receiver; not the 0x40-byte owning queue.
struct StagingEnqueueInterfaceView
{
    QueueRoot* pRoot;
    HandlerRegistration** ppHazard;
    void Enqueue(const QHeadPtr& rkValue);
};

// Allocates a node holding rkValue and appends it to the lock-free queue, retrying until the tail link is swapped and signalling the root.
// @fnv 0x0044cd40
void StagingEnqueueInterfaceView::Enqueue(const QHeadPtr& rkValue)
{
    AutoMemContext kMemContext2(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0x76);
    HandlerRegistration* volatile pTail = 0;
    HandlerRegistration* pNode2 = new HandlerRegistration;
    pNode2->kValue.Assign(rkValue);
    while (1)
    {
        pTail = pRoot->pTail;
        *ppHazard = pTail;
        if (pTail != pRoot->pTail)
            continue;
        HandlerRegistration* pNext2 = pTail->pNext;
        if (pTail != pRoot->pTail)
            continue;
        if (pNext2)
        {
            CompareAndSwapEx(&pRoot->pTail, (int)pNext2, (int)pTail);
            continue;
        }
        if (CompareAndSwapEx(pTail, (int)pNode2, 0))
        {
            pRoot->Signal();
            break;
        }
    }
    CompareAndSwapEx(&pRoot->pTail, (int)pNode2, (int)pTail);
    *ppHazard = 0;
}

struct MemoryScope
{
    unsigned char category, previous, active;
    MemoryScope(int, bool, const char*, int);
    ~MemoryScope();
};
struct Node
{
    int key;
    int value;
    Node* next;
    Node(int, int, int*);
    static void* __cdecl operator new(unsigned int);
    static void __cdecl operator delete(void*);
};
struct TaggedPointer
{
    Node* node;
    TaggedPointer(int, Node*);
    Node** Modelloader_GetReferencedThis();
};
struct List
{
    Node* head;
    Node* ClearLowBit();
};
bool __cdecl CompareAndSwapEx(int, Node**, Node**);
struct NodeFactory
{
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
    virtual int get();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void notify();
};
struct Object
{
    NodeFactory* object;
    int unk04, unk08, unk0c;
    int lock;
    List list;
    bool ProcessNodeChain(int, int);
    void LockFreeMap_LockFreeMapInterface_ClearReferencedNodes();
    bool InsertOrReplaceNode(int, int, int*, bool);
};
// @fnv 0x0044d240
bool Object::InsertOrReplaceNode(int a, int b, int* value, bool replace)
{
    MemoryScope scope(6, true, "d:\\_fallout3\\platforms\\common\\code\\bsmain\\ThreadSafeStructures.inl", 391);
    bool result2 = true;
    Node* node7 = 0;
    while (true)
    {
        if (ProcessNodeChain(a, b))
        {
            delete node7;
            if (replace)
                list.ClearLowBit()->value = *value;
            else
                result2 = false;
            break;
        }
        if (!node7)
            node7 = new Node(object->get(), b, value);
        TaggedPointer previous2(0, list.ClearLowBit());
        TaggedPointer current2(0, node7);
        node7->next = previous2.node;
        if (CompareAndSwapEx(lock, current2.Modelloader_GetReferencedThis(), previous2.Modelloader_GetReferencedThis()))
        {
            object->notify();
            break;
        }
    }
    LockFreeMap_LockFreeMapInterface_ClearReferencedNodes();
    return result2;
}

struct Flag
{
    bool value;
};
struct Value
{
    int value;
};
int __cdecl CallWithFlag(Value*);
bool __cdecl std_Move_cat_unsigned_char(Value*, int*);
char* __cdecl return_value(char*, Value*, int*);
void __cdecl std_Move_float_float_0044e4a0(int, int, int, char, bool, bool);
// Calls FUN_0044e4a0 with the results of CallWithFlag on p1 and p2, p3, a char from FUN_0065fd70, and the bool from FUN_0065e750.
// @fnv 0x0044d600
// src: COMMUNITY 0x0044d600
void __cdecl std_Move_float_float(Value aValue1, Value aValue2, int aiArg)
{
    Flag zero = {};
    bool result = std_Move_cat_unsigned_char(&aValue1, &aiArg);
    char temporary4;
    std_Move_float_float_0044e4a0(CallWithFlag(&aValue1), CallWithFlag(&aValue2), aiArg, *return_value(&temporary4, &aValue1, &aiArg),
                 result, zero.value);
}

void __cdecl FormHeapFreeAndLog_00401030(void* p);

class FUN_0044d770_base
{
  public:
    virtual ~FUN_0044d770_base();
};

class FUN_0044d770_cls : public FUN_0044d770_base
{
  public:
    void Cleanup(int flag);
    int unk04;
    int unk08;
    void* m_0c;
    void* m_10;
    virtual ~FUN_0044d770_cls();
};

// Calls Cleanup(1), then passes m_10 to FUN_00401030.
// @fnv 0x0044d770
// pdb: LockFreeQueue<NiPointer<QueuedReference> >::~LockFreeQueue<NiPointer<QueuedReference> > | ModelLoader.obj | debug, object-file run extension, low
FUN_0044d770_cls::~FUN_0044d770_cls()
{
    Cleanup(1);
    void* a = m_10;
    FormHeapFreeAndLog_00401030(a);
}

void __cdecl Deallocate(void*);

struct FUN_0044b4b0
{
    virtual ~FUN_0044b4b0();
};
FUN_0044b4b0::~FUN_0044b4b0()
{}

struct FUN_0044d9b0 : FUN_0044b4b0
{
    void LockFreeMap_RemoveAll(int);
    void* m04;
    void* m08;
    void* m0c;
    virtual ~FUN_0044d9b0();
};

// Calls FUN_00528e40(1), then deallocates m0c and m04.
// @fnv 0x0044d9b0
// pdb: LockFreeMap<char const *,KFModel *>::`scalar deleting destructor' | ModelLoader.obj | retail, object-file run extension, low
FUN_0044d9b0::~FUN_0044d9b0()
{
    LockFreeMap_RemoveAll(1);
    void* p = m0c;
    Deallocate(p);
    void* q = m04;
    Deallocate(q);
}

void __cdecl FormHeapFreeAndLog_00401030(void* apMemory);

class FUN_0044da70_base
{
  public:
    virtual ~FUN_0044da70_base();
};

class FUN_0044da70_cls : public FUN_0044da70_base
{
  public:
    int m_04;
    int unk08;
    void* m_0c;

    virtual ~FUN_0044da70_cls();
    void LockFreeMap_RemoveAll(int aiFlag);
};

// @fnv 0x0044da70
// pdb: LockFreeMap<char const *,LoadedFile *>::`scalar deleting destructor' | ModelLoader.obj | retail, object-file run extension, low
FUN_0044da70_cls::~FUN_0044da70_cls()
{
    LockFreeMap_RemoveAll(1);
    void* pFirst_2 = m_0c;
    FormHeapFreeAndLog_00401030(pFirst_2);
    void* pSecond = (void*)m_04;
    FormHeapFreeAndLog_00401030(pSecond);
}

void __cdecl FormHeapFreeAndLog_00401030(void* p);

class FUN_0044db30_base
{
  public:
    virtual ~FUN_0044db30_base();
};

class FUN_0044db30_cls : public FUN_0044db30_base
{
  public:
    void Cleanup(int flag);
    void* m_04;
    int unk08;
    void* m_0c;
    virtual ~FUN_0044db30_cls();
};

// @fnv 0x0044db30
FUN_0044db30_cls::~FUN_0044db30_cls()
{
    Cleanup(1);
    void* a = m_0c;
    FormHeapFreeAndLog_00401030(a);
    void* b = m_04;
    FormHeapFreeAndLog_00401030(b);
}

struct B44DD40HeadPtr
{
    void* m_pHead;

    ~B44DD40HeadPtr();
};

class FUN_0044dd40
{
  public:
    int m_iArrayLength;
    B44DD40HeadPtr m_kHead;

    ~FUN_0044dd40();
};

// @fnv 0x0044dd40
FUN_0044dd40::~FUN_0044dd40()
{}

// Thin cdecl wrapper that forwards directly to the kernel32 TLS allocator.

// @fnv 0x0044e330
// src: COMMUNITY 0x0044e330
// pdb: BSTlsAlloc | ModelLoader.obj | debug, call graph, medium
unsigned int __cdecl _TlsAlloc()
{
    return TlsAlloc();
}

int C44E4A0MemMoveS(void* pvDest, unsigned int uiDestSize, const void* pvSrc, unsigned int ItemUpdateArray);

struct C44E4A0ScalarTag
{
};

struct C44E4A0RangeTag
{
};

// std::_Copy_opt for pointer-sized scalars
// Moves _Off elements from [_First,_Last) to _Dest via C44E4A0MemMoveS and returns _Dest + _Off.
// @fnv 0x0044e4a0
// src: COMMUNITY 0x0044e4a0
void** std_Move_float_float_0044e4a0(void** _First, void** _Last, void** _Dest, C44E4A0ScalarTag, C44E4A0RangeTag)
{
    int iCount = (int)(_Last - _First);
    void** _Result = _Dest + iCount;
    if (iCount > 0)
        C44E4A0MemMoveS(_Dest, iCount * sizeof(void*), _First, iCount * sizeof(void*));
    return _Result;
}

struct X6f74f0
{
    void AssignTaskReference(int);
};
struct X6ecd40
{
    void FUN_006ecd40(int);
};
struct X84e3a0
{
    int GetHavokWorldObjectCountInSceneGraph_0084e3a0();
};
struct X44eed0
{
    void LockFreeQueue_LockFreeQueueInterface_ScanForDeletedNodes();
};

struct S
{
    void LockFreeQueue_Interface_NiPointer_IOTask_DeleteNode(void* arg0);
};

// @fnv 0x0044e4f0
// src: COMMUNITY 0x0044e4f0
void S::LockFreeQueue_Interface_NiPointer_IOTask_DeleteNode(void* arg0)
{
    ((X6f74f0*)((char*)arg0 + 4))->AssignTaskReference(0);
    ((X6ecd40*)arg0)->FUN_006ecd40(*(int*)((char*)this + 0x10));
    *(void**)((char*)this + 0x10) = arg0;
    *(int*)((char*)this + 0xc) = *(int*)((char*)this + 0xc) + 1;
    if (*(int*)((char*)this + 0xc) == ((X84e3a0*)*(void**)this)->GetHavokWorldObjectCountInSceneGraph_0084e3a0())
    {
        ((X44eed0*)this)->LockFreeQueue_LockFreeQueueInterface_ScanForDeletedNodes();
    }
}

void __cdecl ProgramFlow();
int __fastcall ClearLowBit(int*);

struct ListNode_44ea60
{
    int item;
    int value;
    bool Call();
};

struct ListIter_44ea60
{
    void* m_pHead;
    ListNode_44ea60* ClearLowBit_Thunk();
    void* Assign(bool abFlag, void* apNode);
    operator void*() const;
};

struct Owner_44ea60
{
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
    virtual void v30(int a, int* b);
    ListIter_44ea60* Find(int a);
};

struct Walker_44ea60
{
    Owner_44ea60* m_pEntryObject;
    int unk04;
    int* unk08;
    int unk0C;
    ListIter_44ea60* unk10;
    ListIter_44ea60 m_list14;
    void Finish();
    bool FindAndProcessNode(int a, int* b, int* c);
};

// @fnv 0x0044ea60
bool Walker_44ea60::FindAndProcessNode(int a, int* b, int* apiValueOut)
{
    bool bResult = false;
    while (1)
    {
        ListIter_44ea60* pFound = m_pEntryObject->Find(a);
        unk10 = pFound;
        m_list14 = *unk10;
        *unk08 = ClearLowBit((int*)&m_list14);
        ProgramFlow();
        ListIter_44ea60 kNode;
        kNode.Assign(false, (void*)ClearLowBit((int*)&m_list14));
        if ((void*)*unk10 != (void*)kNode)
        {
            continue;
        }
        if (ClearLowBit((int*)&m_list14) == 0)
        {
            bResult = false;
            break;
        }
        m_pEntryObject->v30(m_list14.ClearLowBit_Thunk()->item, b);
        *apiValueOut = m_list14.ClearLowBit_Thunk()->value;
        bResult = true;
        ProgramFlow();
        if (m_list14.ClearLowBit_Thunk()->Call())
        {
            continue;
        }
        break;
    }
    Finish();
    return bResult;
}

struct FUN_0044edd0_Disposable
{
    unsigned int value;
    ~FUN_0044edd0_Disposable();
};
struct FUN_0044edd0_owner
{
    virtual void OnMessage0();
    virtual void OnMessage1();
    virtual void OnMessage2();
    virtual void OnMessage3();
    virtual void OnMessage4();
    virtual void OnMessage5();
    virtual void OnMessage6();
    virtual void OnMessage7();
    virtual void OnMessage8();
    virtual void OnMessage9();
    virtual void OnMessage10(unsigned int value);
    void DispatchAndDelete(FUN_0044edd0_Disposable* object);
};
// Passes object->value to OnMessage10, then deletes object.
// @fnv 0x0044edd0
void FUN_0044edd0_owner::DispatchAndDelete(FUN_0044edd0_Disposable* pDisposable)
{
    OnMessage10(pDisposable->value);
    delete pDisposable;
}

struct Inner
{
    void Modelloader_GetReferencedThis();
};
struct Target
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    Inner* member14;
    void LockFreeMap_GetMaxThreads();
};
// @fnv 0x0044f3e0
// src: COMMUNITY 0x0044f3e0
void Target::LockFreeMap_GetMaxThreads()
{
    member14->Modelloader_GetReferencedThis();
}

struct S_00453720_Obj
{
    S_00453720_Obj();
    int unk00;
    int unk04;
    int unk08;
    static void* operator new(unsigned int size);
    static void operator delete(void*);
};
extern S_00453720_Obj* DAT_011cc224;

// Returns the global S_00453720_Obj instance, allocating a new one if it is null.
// @fnv 0x00453720
// src: COMMUNITY 0x00453720
// pdb: FOCollisionListener::Instance | TES.obj | debug, call graph, medium
S_00453720_Obj* FOCollisionListener_GetSingleton()
{
    return DAT_011cc224 ? DAT_011cc224 : new S_00453720_Obj();
}

extern float DAT_011dea30;

// @fnv 0x00453850
// src: XBOX_PDB 0x00453850
float __cdecl Main_QFrameAnimTime()
{
    return DAT_011dea30;
}

extern int DAT_011f4500;

// @fnv 0x00456510
// src: COMMUNITY 0x00456510
int __cdecl NiTexture_GetListHead()
{
    return DAT_011f4500;
}



struct GeomCounter
{
    int TES_GetFaceCount(NiNode* apRoot, bool abCountculled);
};

// Recursively counts geometry in a node's children, summing FUN_004567b0 for geometry objects unless abAll is false and FUN_00456610 is true.
// @fnv 0x00456670
// src: XBOX_DEBUG_PDB 0x00456670
// pdb: TES::GetFaceCount | TES.obj | debug, call graph, high
// pdb params: apRoot, abCountculled
// pdb locals: icount, n, child, triGeom
int GeomCounter::TES_GetFaceCount(NiNode* apRoot, bool abCountculled)
{
    int iCount = 0;
    if (!apRoot)
        return iCount;
    for (unsigned int i = 0; i < apRoot->GetNumChildren(); i++)
    {
        LayoutNiPointer<NiAVObject> spChild(apRoot->GetChildAt(i));
        if (spChild)
        {
            if (spChild->IsSceneNode())
            {
                iCount += TES_GetFaceCount((NiNode*)(NiAVObject*)spChild, abCountculled);
            }
            else if (spChild->IsTriBasedGeometry())
            {
                NiGeometry* pGeom = (NiGeometry*)(NiAVObject*)spChild;
                if (abCountculled || !pGeom->GetAppCulled_00456610())
                {
                    iCount += pGeom->NiTriBasedGeom_GetTriangleCount();
                }
            }
        }
    }
    return iCount;
}

class B456AA0Setting
{
  public:
    unsigned char* Bool();
};

extern B456AA0Setting g_kB456AA0Setting;

class B456AA0Cell
{
  public:
    void TESObjectCELL_TogglePrimitives(bool bValue);
};

class B456AA0Sky
{
  public:
    void ShowPrimitives(bool abShow);
};

class B456AA0TES
{
  public:
    B456AA0Cell* IsCellInterior();
    void TES_TogglePrimitive();

    int unk00;
    int unk04;
    B456AA0Sky* m_pkSky;
};

// @fnv 0x00456aa0
// src: COMMUNITY 0x00456aa0
// pdb: TES::TogglePrimitives | TES.obj | debug, object-file gap fill, medium
// pdb locals: pcell, bshow
void B456AA0TES::TES_TogglePrimitive()
{
    B456AA0Cell* pkCell = IsCellInterior();
    bool bToggled = (*g_kB456AA0Setting.Bool() = !*g_kB456AA0Setting.Bool());
    if (pkCell)
        pkCell->TESObjectCELL_TogglePrimitives(bToggled);
    else
        m_pkSky->ShowPrimitives(bToggled);
}

extern TES* g_TES;
int __cdecl FUN_00406d30(char* dst, unsigned int size, const char* src);
int __cdecl FUN_00406d50(char* dst, unsigned int size, const char* src);
bhkWorld* __fastcall TESObjectCELL_GetbhkWorld(TESObjectCELL* cell);
struct Stand_456b10
{
    void TES_SaveWorld(const char* apFileName);
};
// @fnv 0x00456b10
// src: COMMUNITY 0x00456b10
// pdb: TES::SaveWorld | TES.obj | retail, string-set bridge, high
// pdb params: apFileName
// pdb locals: pw, pcell, pfileName
void Stand_456b10::TES_SaveWorld(const char* apFileName)
{
    if (apFileName)
    {
        char hkxPath[260];
        bhkWorld* hkWorld = 0;
        TESObjectCELL* interiorCell = ((TESWorldSpace*)g_TES)->GetInteriorCell();
        if (interiorCell != 0)
        {
            hkWorld = TESObjectCELL_GetbhkWorld(interiorCell);
        }
        else
        {
            hkWorld = (bhkWorld*)TESObjectCELL_ExteriorWorld();
        }
        if (hkWorld)
        {
            FUN_00406d30(hkxPath, 260, apFileName);
            FUN_00406d50(hkxPath, 260, ".hkx");
            hkWorld->bhkWorld_SaveSnapshot(hkxPath);
        }
    }
}




// @fnv 0x00457a00
// src: XBOX_PDB 0x00457a00
// pdb: MakeNewGeomData | TES.obj | retail, upstream name already matches, high
// pdb params: apObject
// pdb locals: spTempObject, pgeom, spdata, pnode, I
void __cdecl MakeNewGeomData(NiAVObject* apObject)
{
    LayoutNiPointer<NiGeometryData> spCopy2(0);
    NiGeometry* pGeom = 0;
    if (apObject)
    {
        pGeom = apObject->IsGeometry();
        if (pGeom)
        {
            LayoutNiPointer<NiGeometryData> spScreenData(pGeom->GetModelData());
            if (spScreenData)
            {
                if (!spScreenData->GetConsistency_00457b80() && spScreenData->GetSharedObject())
                {
                    spScreenData->CreateCopy(&spCopy2);
                    spScreenData = (NiGeometryData*)spCopy2;
                    pGeom->ReplaceModelData(spScreenData);
                }
                else
                {
                    pGeom->ReplaceModelData(spScreenData);
                }
            }
        }
        else
        {
            NiNode* pNode = apObject->IsSceneNode();
            if (pNode)
            {
                unsigned int i2 = pNode->GetNumChildren();
                while (i2--)
                    MakeNewGeomData(pNode->GetAt(i2));
            }
        }
    }
}

extern int DAT_01267e30;
// @fnv 0x00458b20
// src: XBOX_PDB 0x00458b20
void* __cdecl hkVector4_getZero()
{
    return &DAT_01267e30;
}

struct TESForm;

struct SaveBuffer
{
    unsigned int GetOffset();
    void SaveFormRef(void* form, int flags);
    void SaveData(void* data, unsigned int size, int flags);
    void PatchCount(int aiVariableValue, unsigned int aiPosition);
    void SaveRefID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);
};

struct ListEntry
{
    TESForm* form;
    short value;
};

struct EntryListNode
{
    ListEntry* item;
    EntryListNode* next;
    ListEntry** Data();
    EntryListNode* Next();
};

struct CellRef
{
    unsigned int GetRefID();
};

struct CellSlot
{
    CellRef* ref;
};

struct CellGrid
{
    CellSlot* Get(unsigned int aiX, unsigned int aiY);
};

struct DataHandlerStub
{
    bool IsValidRefID(unsigned int refID);
};
extern DataHandlerStub* g_dataHandler;

struct GameSettingStub
{
    unsigned int* Int();
};
extern GameSettingStub g_gridSetting;

struct TESGridOwner
{
    int unk00;
    int unk04;
    CellGrid* grid;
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
    EntryListNode entries;
    void TES_SaveGame(SaveBuffer* apSaveGameBuffer);
};

// Writes each entry's form ref and value to the buffer, patches the entry count, then saves the grid size and the ref ID of every cell in the grid.
// @fnv 0x00459490
// src: XBOX_RETAIL_PDB 0x00459490
// pdb: TES::SaveGame | TES.obj | retail, call graph, high
// pdb locals: plist, icount, itempStartPosition, iblockSize, pblockSize, iblockHeader, pdeadCount, iactorBaseID, icurrentBufferPosition, pheader, pform, istartBufferPosition
void TESGridOwner::TES_SaveGame(SaveBuffer* apSaveGameBuffer)
{
    int count = 0;
    unsigned int offset = apSaveGameBuffer->GetOffset();
    EntryListNode* node6 = &entries;
    while (node6)
    {
        ListEntry* entry4 = *node6->Data();
        if (entry4)
        {
            apSaveGameBuffer->SaveFormRef(entry4->form, 0);
            apSaveGameBuffer->SaveData(&entry4->value, 2, 0);
            count++;
        }
        node6 = node6->Next();
    }
    apSaveGameBuffer->PatchCount(count, offset);
    unsigned int gridSizeB = *g_gridSetting.Int();
    apSaveGameBuffer->SaveData(&gridSizeB, 4, 0);
    for (unsigned int xTmp = 0; xTmp < gridSizeB; xTmp++)
    {
        for (unsigned int y_ = 0; y_ < gridSizeB; y_++)
        {
            CellRef* cell = grid->Get(xTmp, y_)->ref;
            unsigned int refID8 = (cell && g_dataHandler->IsValidRefID(cell->GetRefID())) ? cell->GetRefID() : 0;
            apSaveGameBuffer->SaveRefID(refID8, 0);
        }
    }
}

extern int DAT_01018508;

struct S_0044f600
{
    void* m_vtbl;
    void __thiscall InitializeVtbl();
};

struct S_0045d220 : public S_0044f600
{
    void* __thiscall SetVirtualTableAndProcessState_0045d220();
};

// @fnv 0x0045d220
// src: GUESS 0x0045d220 (confidence: low)
void* S_0045d220::SetVirtualTableAndProcessState_0045d220()
{
    this->InitializeVtbl();
    this->m_vtbl = &DAT_01018508;
    return this;
}

struct TSMapNode
{
    int iKey;
    QHeadPtrDest kValue;
    TSMapNode* pNext;

    TSMapNode(int aiValue);
    ~TSMapNode();
};

struct TSMapTaggedPtr
{
    TSMapNode* pNode;

    TSMapTaggedPtr(bool abTag, TSMapNode* apNode);
    TSMapNode** GetPointer();
};

struct TSMapList
{
    TSMapNode* pHead;

    TSMapNode* GetHead();
};

struct TSMapFactory
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual int CreateValue(int aiKey, const QHeadPtr& arValue);
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void Notify();
};

bool __cdecl CompareAndSwapEx(int apDestination, TSMapNode** aiExchange, TSMapNode** aiCompare);

struct TSMap
{
    TSMapFactory* pFactory;
    int unk04;
    int unk08;
    int unk0C;
    int aiNumVertices;
    TSMapList kList;

    bool Find(int aiKey, int aiHash);
    void Unlock();
    bool InsertOrReplace(int aiKey, int aiHash, const QHeadPtr& arValue, bool abReplace);
};

// Inserts a new node for aiHash unless Find succeeds, replacing the head value when abReplace, then unlocks and returns whether it succeeded.
// @fnv 0x0044d070
bool TSMap::InsertOrReplace(int aiKey, int aiHash, const QHeadPtr& arValue, bool abReplace)
{
    AutoMemContext kMemContext((MEM_CONTEXT)6, true,
                               "d:\\_fallout3\\platforms\\common\\code\\bsmain\\ThreadSafeStructures.inl", 0x187);
    bool bResult = true;
    TSMapNode* pNewNode2 = 0;

    while (true)
    {
        if (Find(aiKey, aiHash))
        {
            delete pNewNode2;
            if (abReplace)
                kList.GetHead()->kValue.Assign(arValue);
            else
                bResult = false;
            break;
        }

        if (!pNewNode2)
            pNewNode2 = new TSMapNode(pFactory->CreateValue(aiHash, arValue));

        TSMapTaggedPtr kOldTop(false, kList.GetHead());
        TSMapTaggedPtr kNewTop(false, pNewNode2);
        pNewNode2->pNext = kOldTop.pNode;
        if (CompareAndSwapEx(aiNumVertices, kNewTop.GetPointer(), kOldTop.GetPointer()))
        {
            pFactory->Notify();
            break;
        }
    }
    Unlock();
    return bResult;
}

struct Bucket44D
{
    int m_iKey;
    int m_iValue;
};

class MapBase44D
{
  public:
    virtual ~MapBase44D();

    int unk04;
    int unk08;
    int unk0C;
};

class FUN_0044d840 : public MapBase44D
{
  public:
    virtual ~FUN_0044d840();

    void Clear(bool bFree);

    Bucket44D* m_pkBuckets;
};

// @fnv 0x0044d840
// pdb: LockFreeMap<AnimIdle *,NiPointer<QueuedAnimIdle> >::`scalar deleting destructor' | ModelLoader.obj | retail, object-file run extension, low
// pdb note: debug build links it to LockFreeQueue<NiPointer<AttachDistant3DTask> >::~LockFreeQueue<NiPointer<AttachDistant3DTask> >
FUN_0044d840::~FUN_0044d840()
{
    Clear(true);
    delete m_pkBuckets;
}

namespace fnv_0044d8f0 {
struct Bucket44D
{
    int m_iKey;
    int m_iValue;
};

class MapBase44D
{
  public:
    virtual ~MapBase44D();
};

class FUN_0044d8f0 : public MapBase44D
{
  public:
    virtual ~FUN_0044d8f0();
    void Clear(bool bFree);

    Bucket44D* m_pkEntryArray;
    int unk08;
    Bucket44D* m_pkBuckets;
};

// @fnv 0x0044d8f0
// pdb: LockFreeMap<TESObjectREFR *,NiPointer<QueuedHelmet> >::`scalar deleting destructor' | ModelLoader.obj | retail, object-file run extension, low
// pdb note: debug build links it to LockFreeMap<TESObjectREFR *,NiPointer<QueuedReference> >::~LockFreeMap<TESObjectREFR *,NiPointer<QueuedReference> >
FUN_0044d8f0::~FUN_0044d8f0()
{
    Clear(true);
    delete m_pkBuckets;
    delete m_pkEntryArray;
}
}  // namespace fnv_0044d8f0

void __cdecl ProgramFlow();

struct Ptr_44e550
{
    void* m_p;
    void* SetTaggedPointer(bool a, void* b);
    void SetQuantity(unsigned int n);
    void LockFreeMap_MarkedPointer_SetMark(bool set);
    operator void*() const;
};

struct QHeadPtr_44e550
{
    int unk00;
};
struct QHeadPtrDest_44e550
{
    QHeadPtrDest_44e550& Assign(const QHeadPtr_44e550& src);
};

struct Entry_44e550
{
    int key;
    QHeadPtr_44e550 head;
    bool Call();
};

struct List_44e550
{
    void* m_pHead;
    Entry_44e550* ClearLowBit_Thunk();
};
int __fastcall ClearLowBit(List_44e550*);

struct Obj_44e550
{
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
    virtual void v30(int key, int b);
    Ptr_44e550* GetElementAddress(int a);
};

struct Owner_44e550
{
    Obj_44e550* m_pEntryObject;
    int unk04;
    int* unk08;
    int unk0C;
    Ptr_44e550* unk10;
    List_44e550 m_list14;
    void Unlock();
    bool j_GetFirst_LockFreeMapInterface_LockFreeMap_PAVTESObjectREFR_V_NiPointer_VQueuedReference_QAE_NIAAPAVTESObjectREFR_AAV_NiPointer_VQueuedReference_Z(int a1, int a2, QHeadPtrDest_44e550* a3);
};

// @fnv 0x0044e550
// src: COMMUNITY 0x0044e550
bool Owner_44e550::j_GetFirst_LockFreeMapInterface_LockFreeMap_PAVTESObjectREFR_V_NiPointer_VQueuedReference_QAE_NIAAPAVTESObjectREFR_AAV_NiPointer_VQueuedReference_Z(int a1, int a2, QHeadPtrDest_44e550* apDest)
{
    bool result = false;
    ProgramFlow();
    Ptr_44e550 cur;
    cur.SetTaggedPointer(false, 0);
    while (1)
    {
        unk10 = m_pEntryObject->GetElementAddress(a1);
        m_list14 = *(List_44e550*)unk10;
        *unk08 = ClearLowBit(&m_list14);
        cur.SetQuantity(ClearLowBit(&m_list14));
        cur.LockFreeMap_MarkedPointer_SetMark(false);
        if ((void*)*unk10 != (void*)cur)
            continue;
        if (ClearLowBit(&m_list14) == 0)
        {
            result = false;
            break;
        }
        m_pEntryObject->v30(m_list14.ClearLowBit_Thunk()->key, a2);
        apDest->Assign(m_list14.ClearLowBit_Thunk()->head);
        result = true;
        if (m_list14.ClearLowBit_Thunk()->Call())
            continue;
        break;
    }
    Unlock();
    return result;
}

void __cdecl ProgramFlow();
int __fastcall ClearLowBit(int*);
struct Node_44e680
{
    int item;
    int value;
    bool Call();
};
struct List_44e680
{
    void* m_pHead;
    int* ClearLowBit_Thunk();
};
struct Obj_44e680
{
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
    virtual void v30(int a, int* b);
};
struct Ptr_44e680
{
    Ptr_44e680& FUN_0092c820(const int* src);
    void AssignTaskReference(int);
};
struct Queue_44e680
{
    Obj_44e680* m_pEntryObject;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    List_44e680 m_list14;
    List_44e680 m_list18;
    bool ProcessNode(int, int);
    void LockFreeMap_LockFreeMapInterface_ClearReferencedNodes();
    bool FindEntry(int a, int* pKey, Ptr_44e680* pOut);
};

// @fnv 0x0044e680
bool Queue_44e680::FindEntry(int a, int* pKey, Ptr_44e680* pOut)
{
    bool bResult = false;
    ProgramFlow();
    while (1)
    {
        bResult = ProcessNode(a, *pKey);
        if (bResult)
        {
            if (ClearLowBit((int*)&m_list18))
            {
                if (((Node_44e680*)m_list18.ClearLowBit_Thunk())->Call())
                    continue;
                m_pEntryObject->v30(*m_list18.ClearLowBit_Thunk(), pKey);
                pOut->FUN_0092c820(m_list18.ClearLowBit_Thunk() + 1);
                bResult = true;
                if (((Node_44e680*)m_list18.ClearLowBit_Thunk())->Call())
                {
                    pOut->AssignTaskReference(0);
                    continue;
                }
                break;
            }
            else
            {
                bResult = false;
                break;
            }
        }
        else
        {
            if (ClearLowBit((int*)&m_list14))
            {
                if (((Node_44e680*)m_list14.ClearLowBit_Thunk())->Call())
                    continue;
                m_pEntryObject->v30(*m_list14.ClearLowBit_Thunk(), pKey);
                pOut->FUN_0092c820(m_list14.ClearLowBit_Thunk() + 1);
                bResult = true;
                if (((Node_44e680*)m_list14.ClearLowBit_Thunk())->Call())
                {
                    pOut->AssignTaskReference(0);
                    continue;
                }
                break;
            }
            else
            {
                bResult = false;
                break;
            }
        }
    }
    LockFreeMap_LockFreeMapInterface_ClearReferencedNodes();
    return bResult;
}

struct ShutdownList
{
    void* head;
    ShutdownList* next;
    ~ShutdownList();
};
struct ShutdownPointer
{
    void* object;
    ~ShutdownPointer();
    ShutdownPointer& FUN_0066b0d0(void*);
};
struct ShutdownQueuePointer
{
    void* object;
    ~ShutdownQueuePointer();
};
struct GlobalObject_004ee810
{
    int field00, field04, field08, field0c, field10, field14, field18, field1c;
    ~GlobalObject_004ee810();
    void BSSimpleList_NiPointer_bhkAction_RemoveAll();
};
struct ShutdownModelLoader
{
    ~ShutdownModelLoader();
};
struct ShutdownIOManager
{
    virtual ~ShutdownIOManager();
};
struct ShutdownTaskQueue
{
    ~ShutdownTaskQueue();
};
struct ShutdownGrid
{
    virtual ~ShutdownGrid();
};
struct ShutdownDataHandler
{
    ~ShutdownDataHandler();
    void TESDataHandler_SetClearingData(unsigned char);
    void TESDataHandler_ClearData();
};
extern ShutdownIOManager* DAT_01202d98;
extern ShutdownTaskQueue* DAT_01202df4;
struct ShutdownCalendar
{
    void ZeroSixInts();
};
extern ShutdownCalendar g_011de7b8;
struct ShutdownProcess
{
    void ProcessLists_UnloadAllActorPermanentMagic();
};
extern ShutdownProcess g_011e0e80;
struct ShutdownVATS
{
    void FUN_009c6ba0();
};
extern ShutdownVATS g_011f2250;
struct ShutdownPlayer
{
    virtual void slot000();
    virtual void slot001();
    virtual void slot002();
    virtual void slot003();
    virtual void slot004();
    virtual void slot005();
    virtual void slot006();
    virtual void slot007();
    virtual void slot008();
    virtual void slot009();
    virtual void slot010();
    virtual void slot011();
    virtual void slot012();
    virtual void slot013();
    virtual void slot014();
    virtual void slot015();
    virtual void slot016();
    virtual void slot017();
    virtual void slot018();
    virtual void slot019();
    virtual void slot020();
    virtual void slot021();
    virtual void slot022();
    virtual void slot023();
    virtual void slot024();
    virtual void slot025();
    virtual void slot026();
    virtual void slot027();
    virtual void slot028();
    virtual void slot029();
    virtual void slot030();
    virtual void slot031();
    virtual void slot032();
    virtual void slot033();
    virtual void slot034();
    virtual void slot035();
    virtual void slot036();
    virtual void slot037();
    virtual void slot038();
    virtual void slot039();
    virtual void slot040();
    virtual void slot041();
    virtual void slot042();
    virtual void slot043();
    virtual void slot044();
    virtual void slot045();
    virtual void slot046();
    virtual void slot047();
    virtual void slot048();
    virtual void slot049();
    virtual void slot050();
    virtual void slot051();
    virtual void slot052();
    virtual void slot053();
    virtual void slot054();
    virtual void slot055();
    virtual void slot056();
    virtual void slot057();
    virtual void slot058();
    virtual void slot059();
    virtual void slot060();
    virtual void slot061();
    virtual void slot062();
    virtual void slot063();
    virtual void slot064();
    virtual void slot065();
    virtual void slot066();
    virtual void slot067();
    virtual void slot068();
    virtual void slot069();
    virtual void slot070();
    virtual void slot071();
    virtual void slot072();
    virtual void slot073();
    virtual void slot074();
    virtual void slot075();
    virtual void slot076();
    virtual void slot077();
    virtual void slot078();
    virtual void slot079();
    virtual void slot080();
    virtual void slot081();
    virtual void slot082();
    virtual void slot083();
    virtual void slot084();
    virtual void slot085();
    virtual void slot086();
    virtual void slot087();
    virtual void slot088();
    virtual void slot089();
    virtual void slot090();
    virtual void slot091();
    virtual void slot092();
    virtual void slot093();
    virtual void slot094();
    virtual void slot095();
    virtual void slot096();
    virtual void slot097();
    virtual void slot098();
    virtual void slot099();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void Reset(int, int);
};
extern ShutdownPlayer* _g_thePlayer;
struct ShutdownScene
{
    void RemoveAllLights();
};
ShutdownScene* __cdecl FUN_00450b80(int);
void __cdecl ShadowSceneNode_ProcessAllQueuedLights();
void __cdecl ExteriorCellLoader_Release();
void __cdecl BSFaceGenManager_ClearModelCache();
void __cdecl BSTreeManager_ClearModelCache(int);
void __cdecl UnloadDecalData();
void __cdecl ClearGlobalArray();
void __cdecl NiObjectGarbage_ClearAll(int);
void __cdecl FUN_00847500();
void __cdecl SaveGameManager_Shutdown();
void __cdecl TESWaterSystem_ClearWaterRoot();
void __cdecl HavokSystem_Kill();
struct ShutdownWorld
{
    void FUN_00470470();
};
struct FUN_00450770
{
    virtual ~FUN_00450770();
    int field04;
    ShutdownGrid* grid;
    int field0c, field10, field14, field18;
    void* field1c;
    void* field20;
    int field24, field28, field2c, field30, field34;
    void* field38;
    void* field3c;
    int field40, field44, field48, field4c, field50, field54, field58, field5c, field60, field64;
    void* field68;
    GlobalObject_004ee810 collection;
    ShutdownList list8c, list94, list9c;
    ShutdownQueuePointer queueA4;
    ShutdownPointer pointerA8;
    ShutdownQueuePointer queueAC;
    int fieldb0, fieldb4, fieldb8, fieldbc;
    ShutdownPointer pointerC0;
    void TES_ClearAllCells(int, int);
    void ClearList();
    void TES_ClearDeadCountList();
    void TES_CleanupTemporaryParticleCache();
    void LoadStartMenuModels();
    void TES_UnloadAddonNodes();
    void ClearIdlePointer();
    void TES_FreeWater();
    ShutdownWorld* NiAVObject_GetWorldTranslate();
};
// @fnv 0x00450770
// pdb: TES::~TES | TES.obj | debug, object-file run extension, low
// pdb locals: i
FUN_00450770::~FUN_00450770()
{
    BSRangeNode_SetVisibilityChangedCB(0);
    ((ShutdownDataHandler*)g_dataHandler)->TESDataHandler_SetClearingData(1);
    g_011de7b8.ZeroSixInts();
    ExteriorCellLoader_Release();
    _g_thePlayer->Reset(0, 0);
    g_TESSaveLoadGame->SetLoading(false);
    field20 = 0;
    field1c = 0;
    field68 = 0;
    g_011e0e80.ProcessLists_UnloadAllActorPermanentMagic();
    TES_ClearAllCells(0, 0);
    ClearList();
    TES_ClearDeadCountList();
    BSFaceGenManager_ClearModelCache();
    BSTreeManager_ClearModelCache(0);
    TES_CleanupTemporaryParticleCache();
    LoadStartMenuModels();
    TES_UnloadAddonNodes();
    ClearIdlePointer();
    UnloadDecalData();
    ClearGlobalArray();
    g_011f2250.FUN_009c6ba0();
    ((ShutdownDataHandler*)g_dataHandler)->TESDataHandler_ClearData();
    TES_FreeWater();
    ((ShutdownDataHandler*)g_dataHandler)->TESDataHandler_SetClearingData(1);
    NiObjectGarbage_ClearAll(0);
    delete (ShutdownModelLoader*)g_modelLoader;
    g_modelLoader = 0;
    delete DAT_01202d98;
    DAT_01202d98 = 0;
    delete DAT_01202df4;
    DAT_01202df4 = 0;
    delete grid;
    delete g_TESSaveLoadGame;
    g_TESSaveLoadGame = 0;
    FUN_00847500();
    SaveGameManager_Shutdown();
    pointerC0.FUN_0066b0d0(0);
    delete (ShutdownDataHandler*)g_dataHandler;
    g_dataHandler = 0;
    delete field38;
    delete field3c;
    NiAVObject_GetWorldTranslate()->FUN_00470470();
    TESWaterSystem_ClearWaterRoot();
    for (int i = 0; i < 4; ++i)
    {
        if (FUN_00450b80(i))
        {
            FUN_00450b80(i)->RemoveAllLights();
            FUN_00450b80(i);
            ShadowSceneNode_ProcessAllQueuedLights();
        }
    }
    HavokSystem_Kill();
    collection.BSSimpleList_NiPointer_bhkAction_RemoveAll();
}

struct Target_00458440;

// pdb: structure GridCell, size 0x4, 1 members
struct GridCell
{
    Target_00458440* pCell; // src: XBOX_RETAIL_PDB +0x0 (old: unk00)
};

struct GlobalObject2_0045cfe0
{
    int* Int();
};
extern GlobalObject2_0045cfe0 g_011c63cc;

struct Target_00458440
{
    int Apply(int arResult);
};

struct Obj_00458440
{
    int unk00;
    int unk04;
    GridCellArray* m_08;
    Target_00458440* Find();
    void Notify(int arResult);
    int ApplyOrNotify(int a, bool b);
};

// If b is set, finds a Target_00458440 (falling back to a grid cell) and applies a to it, returning the result or 0; otherwise calls Notify(a).
// @fnv 0x00458440
// pdb: TES::Pick | TES.obj | debug, object-file gap fill, medium
// pdb params: arResult, abHavok
// pdb locals: pcell
int Obj_00458440::ApplyOrNotify(int a, bool abApply)
{
    if (abApply)
    {
        Target_00458440* p = Find();
        if (p == 0)
        {
            p = this->m_08->Get((unsigned int)*g_011c63cc.Int() >> 1, (unsigned int)*g_011c63cc.Int() >> 1)->pCell;
        }
        return p ? p->Apply(a) : 0;
    }
    else
    {
        Notify(a);
    }
}

struct Vec08
{
    float x, y, z;
    Vec08();
    Vec08 operator-(const Vec08&) const;
};
struct Proxy08
{
    Vec08& bhkPickData_NiGetFrom(Vec08&);
    Vec08& bhkPickData_NiGetTo(Vec08&);
};
struct Results08
{
    NavMeshPtr* ProcessArray_GetItem(unsigned int);
};
struct GlobalObject_00e98f20
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    GlobalObject_00e98f20(int, int);
    ~GlobalObject_00e98f20();
    void SetTarget_00705fc0(void*);
    void SetByteAtOffset17(unsigned char);
    bool FUN_00e98e20(const Vec08&, const Vec08&, int);
    Results08* FUN_00500940();
};
struct Source08
{
    void* GetHavokWorldObjectCountInSceneGraph_0084e3a0();
    void* TES_PickNI(Proxy08*);
};
// @fnv 0x004584d0
// src: XBOX_PDB 0x004584d0
// pdb: TES::PickNI | TES.obj | retail, upstream name already matches, high
// pdb params: arResult
// pdb locals: src, ppicked3D, direction, dst, pick, pickresults, ppickrecord
void* Source08::TES_PickNI(Proxy08* arResult)
{
    Vec08 start;
    Vec08 delta;
    Vec08 pick;
    arResult->bhkPickData_NiGetFrom(delta);
    arResult->bhkPickData_NiGetTo(pick);
    start = pick - delta;
    GlobalObject_00e98f20 finish(0, 8);
    finish.SetTarget_00705fc0(GetHavokWorldObjectCountInSceneGraph_0084e3a0());
    finish.SetByteAtOffset17(1);
    void* result = 0;
    if (finish.FUN_00e98e20(delta, start, 0))
    {
        Results08* entry = finish.FUN_00500940();
        NavMeshPtr* results = entry->ProcessArray_GetItem(0);
        result = results->AnimatingText_GetFullText();
    }
    return result;
}

namespace SceneUpdate {
struct World;
struct Array;
struct Entity;
struct Region;
struct Cell;
struct Query;

struct View
{
    const NiPoint3& NiAVObject_GetWorldTranslate();
    NiPoint3 FUN_0045bba0();
    ::NiFrustum* FUN_0045bbe0();
};
struct Marker
{
    void FUN_00483710();
};
extern Marker DAT_011c3c0f;

extern Setting DAT_011c63cc;
struct Query
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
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
    int unk84;
    int unk88;
    int unk8c;
    Query(int);
    ~Query();
    void FUN_0041fd00(View*);
    void NiCullingProcess_SetFrustum(::NiFrustum*);
    unsigned int FUN_005d8a70(bool);
    unsigned int GetHavokWorldObjectCountInSceneGraph_0084e3a0();
};
struct Entity
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Array* Children();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual int IsExcluded();
    virtual bool Contains(const NiPoint3&);
    virtual void v67();
};
struct Array
{
    unsigned int FUN_0043b480();
    Entity* FUN_0043b4a0(unsigned int);
};
struct Cell
{
    Array* FUN_00456fc0(int);
};
struct Grid
{
    Cell** FUN_004ba490(unsigned int, unsigned int);
};
struct List
{
    void* Modelloader_GetReferencedThis();
    void* DereferenceIfNotNull(void*);
    void** AddEight(void*);
};
struct Region
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    List actors;
};

struct Area
{
    List* ComputeValue_005a8080();
    Region* FUN_006733e0();
};
struct ViewUpdater
{
    void PushRef(View*);
};
struct AreaOwner
{
    ViewUpdater* FUN_00586170();
};
struct Handle
{
    Entity* pointer;
    Handle(Entity*);
    ~Handle();
    Entity* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(Entity*);
};
struct EntityList
{
    bool NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty();
    void* Modelloader_GetReferencedThis();
    Handle* NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetNext(void**);
};
struct State
{
    void BSPortalGraph_ResetRoomAccumList();
    Entity* GetModel_0056c7f0();
    EntityList* FUN_00891170();
    void BSPortalGraph_SetRoomRoot(Entity*);
};
struct Renderer
{
    void ProcessTargetIfEligible(Entity*, NiPoint3, Query*);
    Entity* NiNode_GetAtChecked(int);
    State* ShadowSceneNode_QPortalGraph();
    void UpdateVisibility(Entity*, unsigned int, unsigned int);
};
Renderer* FUN_00450b80(int);
extern int DAT_01202e74;
bool NiObject_IsExactKindOf(const void*, Entity*);
struct World
{
    int unk00, unk04;
    Grid* grid;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    Cell* cell;
    AreaOwner* FUN_004fd3e0();
    Area* DetailedActorPathHandler_GetCurrentNodeIndex();
    void TES_UpdateMultiBoundVisibility(View*);
};
// Builds a view query, renders entities from the current cell or grid cells, region actors and children, then updates the selected entity under the view point.
// @fnv 0x0045b070
// src: COMMUNITY 0x0045b070
// pdb: TES::UpdateMultiBoundVisibility | TES.obj | retail, upstream name already matches, high
// pdb params: apCamera
// pdb locals: kcullproc, kviewPoint, pssn, pavobj, pnode, i, pmbnode, pterrain, x, y, pobjcell, pgridcell, pgroup, next, iter, waternext, wateriter, pwater, pref, sproom, kcamerapos, bfirstroom, pcamera, klist ...
void World::TES_UpdateMultiBoundVisibility(View* apCamera)
{
    DAT_011c3c0f.FUN_00483710();
    Query query(0);
    query.FUN_0041fd00(apCamera);
    query.NiCullingProcess_SetFrustum(apCamera->FUN_0045bbe0());
    NiPoint3 origin4 = apCamera->NiAVObject_GetWorldTranslate();
    Renderer* renderer = FUN_00450b80(0);
    if (cell)
    {
        Array* nodes = cell->FUN_00456fc0(7);
        if (nodes)
        {
            for (unsigned int i = 0; i < nodes->FUN_0043b480(); i++)
            {
                Entity* entry = nodes->FUN_0043b4a0(i);
                if (entry)
                {
                    Entity* object = entry;
                    if (!object->IsExcluded())
                        renderer->ProcessTargetIfEligible(object, origin4, &query);
                }
            }
        }
    }
    else
    {
        ViewUpdater* updater = FUN_004fd3e0() ? FUN_004fd3e0()->FUN_00586170() : 0;
        if (updater)
            updater->PushRef(apCamera);
        for (unsigned int x = 0; x < *DAT_011c63cc.Setting_Int(); x++)
        {
            for (unsigned int y = 0; y < *DAT_011c63cc.Setting_Int(); y++)
            {
                Cell** slot = grid->FUN_004ba490(x, y);
                Cell* current3 = *slot;
                if (current3)
                {
                    Array* nodes2 = current3->FUN_00456fc0(7);
                    if (nodes2)
                    {
                        for (unsigned int j = 0; j < nodes2->FUN_0043b480(); j++)
                        {
                            Entity* entry2 = nodes2->FUN_0043b4a0(j);
                            if (entry2)
                            {
                                Entity* object2 = entry2;
                                renderer->ProcessTargetIfEligible(object2, origin4, &query);
                            }
                        }
                    }
                    nodes2 = current3->FUN_00456fc0(2);
                    for (unsigned int k = 0; k < nodes2->FUN_0043b480(); k++)
                    {
                        Entity* entry3 = nodes2->FUN_0043b4a0(k);
                        if (entry3)
                        {
                            Entity* object3 = entry3;
                            renderer->ProcessTargetIfEligible(object3, origin4, &query);
                        }
                    }
                }
            }
        }
    }
    Entity* rootX = renderer->NiNode_GetAtChecked(6);
    Array* extra = rootX ? rootX->Children() : 0;
    if (extra)
    {
        for (unsigned int n = 0; n < extra->FUN_0043b480(); n++)
        {
            Entity* entry4 = extra->FUN_0043b4a0(n);
            if (entry4)
            {
                Entity* object4 = entry4;
                renderer->ProcessTargetIfEligible(object4, origin4, &query);
            }
        }
    }
    if (DetailedActorPathHandler_GetCurrentNodeIndex())
    {
        Region* region = 0;
        void* position = DetailedActorPathHandler_GetCurrentNodeIndex()->ComputeValue_005a8080()->Modelloader_GetReferencedThis();
        void* next9 = 0;
        while (position)
        {
            next9 = DetailedActorPathHandler_GetCurrentNodeIndex()->ComputeValue_005a8080()->DereferenceIfNotNull(position);
            if (position)
            {
                region = (Region*)*DetailedActorPathHandler_GetCurrentNodeIndex()->ComputeValue_005a8080()->AddEight(position);
                void* actorPos3 = region->actors.Modelloader_GetReferencedThis();
                void* actorNext = 0;
                while (actorPos3)
                {
                    actorNext = region->actors.DereferenceIfNotNull(actorPos3);
                    if (actorPos3)
                    {
                        Actor* actor = (Actor*)*region->actors.AddEight(actorPos3);
                        void* unused = actor->BGSSaveFormBuffer_GetForm();
                        Array* actorNodes = (Array*)actor->GetNiNode();
                        if (NiObject_IsExactKindOf(&DAT_01202e74, actorNodes->FUN_0043b4a0(0)))
                        {
                            Entity* object5 = actorNodes->FUN_0043b4a0(0);
                            renderer->ProcessTargetIfEligible(object5, origin4, &query);
                        }
                    }
                    actorPos3 = actorNext;
                }
            }
            position = next9;
        }
        region = DetailedActorPathHandler_GetCurrentNodeIndex()->FUN_006733e0();
        if (region)
        {
            void* pos2 = region->actors.Modelloader_GetReferencedThis();
            void* next2 = 0;
            while (pos2)
            {
                next2 = region->actors.DereferenceIfNotNull(pos2);
                if (pos2)
                {
                    Actor* actor2 = (Actor*)*region->actors.AddEight(pos2);
                    void* unused2 = actor2->BGSSaveFormBuffer_GetForm();
                    Array* actorNodes3 = (Array*)actor2->GetNiNode();
                    if (NiObject_IsExactKindOf(&DAT_01202e74, actorNodes3->FUN_0043b4a0(0)))
                    {
                        Entity* object6 = actorNodes3->FUN_0043b4a0(0);
                        renderer->ProcessTargetIfEligible(object6, origin4, &query);
                    }
                }
                pos2 = next2;
            }
        }
    }
    if (FUN_00450b80(0)->ShadowSceneNode_QPortalGraph())
    {
        FUN_00450b80(0)->ShadowSceneNode_QPortalGraph()->BSPortalGraph_ResetRoomAccumList();
        Handle chosen(FUN_00450b80(0)->ShadowSceneNode_QPortalGraph()->GetModel_0056c7f0());
        View* active8 = 0;
        if (!active8)
            active8 = apCamera;
        NiPoint3 point3 = apCamera->NiAVObject_GetWorldTranslate().FUN_00439e90(apCamera->FUN_0045bba0().ApplyScaled(apCamera->FUN_0045bbe0()->m_fNearPlane));
        if (chosen.Modelloader_GetReferencedThis())
        {
            if (!chosen.Modelloader_GetReferencedThis()->Contains(point3))
                chosen.FUN_0066b0d0(0);
            else
                renderer->UpdateVisibility(chosen.Modelloader_GetReferencedThis(), query.GetHavokWorldObjectCountInSceneGraph_0084e3a0(), query.FUN_005d8a70(true));
        }
        bool firstB = true;
        if (!chosen.Modelloader_GetReferencedThis())
        {
            EntityList* list = renderer->ShadowSceneNode_QPortalGraph()->FUN_00891170();
            if (!list->NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty())
            {
                void* p = list->Modelloader_GetReferencedThis();
                while (p)
                {
                    Entity* entity = list->NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetNext(&p)->Modelloader_GetReferencedThis();
                    if (entity && entity->Contains(point3))
                    {
                        renderer->UpdateVisibility(entity, query.GetHavokWorldObjectCountInSceneGraph_0084e3a0(), query.FUN_005d8a70(firstB));
                        if (!chosen.Modelloader_GetReferencedThis())
                        {
                            chosen.FUN_0066b0d0(entity);
                            firstB = false;
                        }
                    }
                }
            }
        }
        if (!chosen.Modelloader_GetReferencedThis())
            renderer->UpdateVisibility(0, query.GetHavokWorldObjectCountInSceneGraph_0084e3a0(), query.FUN_005d8a70(firstB));
        renderer->ShadowSceneNode_QPortalGraph()->BSPortalGraph_SetRoomRoot(chosen.Modelloader_GetReferencedThis());
    }
    DAT_011c3c0f.FUN_00483710();
}
}

struct S_0045c520
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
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
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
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
    FUN_0045c5f0_class* unkCC;

    void BSMultiBoundRoom_RemoveFrustum();
};

// Calls FUN_0045c5f0(1) on unkCC if it is non-null, then sets unkCC to 0.
// @fnv 0x0045c520
// src: COMMUNITY 0x0045c520
// pdb: BSMultiBoundRoom::FreeCompoundFrustum | TES.obj | debug, object-file gap fill, medium
void S_0045c520::BSMultiBoundRoom_RemoveFrustum()
{
    FUN_0045c5f0_class* a = unkCC;
    FUN_0045c5f0_class* p = a;
    p ? p->FUN_0045c5f0(1) : 0;
    unkCC = 0;
}

struct GlobalObject_0096a2d0
{
    int unk00;
    int unk04;
    GlobalObject_0096a2d0();
    ~GlobalObject_0096a2d0();
};
struct FUN_00470040_class
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    FUN_00470040_class(int, int);
    ~FUN_00470040_class();
    void NiTArray_SetGrowBy(int);
};
struct FUN_004700a0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    FUN_004700a0(int, int);
    ~FUN_004700a0();
};
struct GlobalObject_0048f200
{
    int unk00;
    int unk04;
    int unk08;
    GlobalObject_0048f200();
    ~GlobalObject_0048f200();
};
struct FUN_005100d0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    FUN_005100d0(int);
};

struct FUN_004f3660
{
    int unk00;
    int unk04;
    FUN_004f3660();
};
struct FUN_005ffaf0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    FUN_005ffaf0();
};
struct FUN_0058b770
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    FUN_0058b770();
};
void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);
extern FUN_005ffaf0* DAT_011cb6a0;
extern FUN_0058b770* DAT_011ca700;
void __cdecl ourMemset(void*, int, unsigned int);
struct GlobalObject_0048f200_d0054da00 : GlobalObject_0048f200
{
    ~GlobalObject_0048f200_d0054da00();
};
struct FUN_0045d270
{
    unsigned char unk00;
    FUN_005100d0* unk04;
    GlobalObject_0096a2d0 unk008;
    GlobalObject_0096a2d0 unk010;
    GlobalObject_0096a2d0 unk018;
    GlobalObject_0096a2d0 unk020;
    GlobalObject_0096a2d0 unk028;
    GlobalObject_0096a2d0 unk030;
    GlobalObject_0096a2d0 unk038;
    GlobalObject_0096a2d0 unk040;
    GlobalObject_0096a2d0 unk048;
    GlobalObject_0096a2d0 unk050;
    GlobalObject_0096a2d0 unk058;
    GlobalObject_0096a2d0 unk060;
    GlobalObject_0096a2d0 unk068;
    GlobalObject_0096a2d0 unk070;
    GlobalObject_0096a2d0 unk078;
    GlobalObject_0096a2d0 unk080;
    GlobalObject_0096a2d0 unk088;
    GlobalObject_0096a2d0 unk090;
    GlobalObject_0096a2d0 unk098;
    GlobalObject_0096a2d0 unk0a0;
    GlobalObject_0096a2d0 unk0a8;
    GlobalObject_0096a2d0 unk0b0;
    GlobalObject_0096a2d0 unk0b8;
    GlobalObject_0096a2d0 unk0c0;
    GlobalObject_0096a2d0 unk0c8;
    GlobalObject_0096a2d0 unk0d0;
    GlobalObject_0096a2d0 unk0d8;
    GlobalObject_0096a2d0 unk0e0;
    GlobalObject_0096a2d0 unk0e8;
    GlobalObject_0096a2d0 unk0f0;
    GlobalObject_0096a2d0 unk0f8;
    GlobalObject_0096a2d0 unk100;
    GlobalObject_0096a2d0 unk108;
    GlobalObject_0096a2d0 unk110;
    GlobalObject_0096a2d0 unk118;
    GlobalObject_0096a2d0 unk120;
    GlobalObject_0096a2d0 unk128;
    GlobalObject_0096a2d0 unk130;
    GlobalObject_0096a2d0 unk138;
    GlobalObject_0096a2d0 unk140;
    GlobalObject_0096a2d0 unk148;
    GlobalObject_0096a2d0 unk150;
    GlobalObject_0096a2d0 unk158;
    GlobalObject_0096a2d0 unk160;
    GlobalObject_0096a2d0 unk168;
    GlobalObject_0096a2d0 unk170;
    GlobalObject_0096a2d0 unk178;
    GlobalObject_0096a2d0 unk180;
    GlobalObject_0096a2d0 unk188;
    GlobalObject_0096a2d0 unk190;
    GlobalObject_0096a2d0 unk198;
    GlobalObject_0096a2d0 unk1a0;
    GlobalObject_0096a2d0 unk1a8;
    GlobalObject_0096a2d0 unk1b0;
    GlobalObject_0096a2d0 unk1b8;
    GlobalObject_0096a2d0 unk1c0;
    GlobalObject_0096a2d0 unk1c8;
    GlobalObject_0096a2d0 unk1d0;
    TESRegionList* unk1d8;
    FUN_00470040_class unk1dc;
    FUN_004700a0 unk1ec;
    GlobalObject_0048f200_d0054da00 unk1fc;
    int unk208;
    int unk20c;
    GlobalObject_0096a2d0 unk210;
    int unk218;
    int unk21c;
    int unk220;
    int unk224;
    int unk228;
    int unk22c;
    int unk230;
    int unk234;
    int unk238;
    int unk23c;
    int unk240;
    int unk244;
    int unk248;
    int unk24c;
    int unk250;
    int unk254;
    int unk258;
    int unk25c;
    int unk260;
    int unk264;
    int unk268;
    int unk26c;
    int unk270;
    int unk274;
    int unk278;
    int unk27c;
    int unk280;
    int unk284;
    int unk288;
    int unk28c;
    int unk290;
    int unk294;
    int unk298;
    int unk29c;
    int unk2a0;
    int unk2a4;
    int unk2a8;
    int unk2ac;
    int unk2b0;
    int unk2b4;
    int unk2b8;
    int unk2bc;
    int unk2c0;
    int unk2c4;
    int unk2c8;
    int unk2cc;
    int unk2d0;
    int unk2d4;
    int unk2d8;
    int unk2dc;
    int unk2e0;
    int unk2e4;
    int unk2e8;
    int unk2ec;
    int unk2f0;
    int unk2f4;
    int unk2f8;
    int unk2fc;
    int unk300;
    int unk304;
    int unk308;
    int unk30c;
    int unk310;
    int unk314;
    int unk318;
    int unk31c;
    int unk320;
    int unk324;
    int unk328;
    int unk32c;
    int unk330;
    int unk334;
    int unk338;
    int unk33c;
    int unk340;
    int unk344;
    int unk348;
    int unk34c;
    int unk350;
    int unk354;
    int unk358;
    int unk35c;
    int unk360;
    int unk364;
    int unk368;
    int unk36c;
    int unk370;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
    int unk384;
    int unk388;
    int unk38c;
    int unk390;
    int unk394;
    int unk398;
    int unk39c;
    int unk3a0;
    int unk3a4;
    int unk3a8;
    int unk3ac;
    int unk3b0;
    int unk3b4;
    int unk3b8;
    int unk3bc;
    int unk3c0;
    int unk3c4;
    int unk3c8;
    int unk3cc;
    int unk3d0;
    int unk3d4;
    int unk3d8;
    int unk3dc;
    int unk3e0;
    int unk3e4;
    int unk3e8;
    int unk3ec;
    int unk3f0;
    int unk3f4;
    int unk3f8;
    int unk3fc;
    int unk400;
    int unk404;
    int unk408;
    int unk40c;
    int unk410;
    int unk414;
    int unk418;
    int unk41c;
    int unk420;
    int unk424;
    int unk428;
    int unk42c;
    int unk430;
    int unk434;
    int unk438;
    int unk43c;
    int unk440;
    int unk444;
    int unk448;
    int unk44c;
    int unk450;
    int unk454;
    int unk458;
    int unk45c;
    int unk460;
    int unk464;
    int unk468;
    int unk46c;
    int unk470;
    int unk474;
    int unk478;
    int unk47c;
    int unk480;
    int unk484;
    int unk488;
    int unk48c;
    int unk490;
    int unk494;
    int unk498;
    int unk49c;
    int unk4a0;
    int unk4a4;
    int unk4a8;
    int unk4ac;
    int unk4b0;
    int unk4b4;
    int unk4b8;
    int unk4bc;
    int unk4c0;
    int unk4c4;
    int unk4c8;
    int unk4cc;
    int unk4d0;
    int unk4d4;
    int unk4d8;
    int unk4dc;
    int unk4e0;
    int unk4e4;
    int unk4e8;
    int unk4ec;
    int unk4f0;
    int unk4f4;
    int unk4f8;
    int unk4fc;
    int unk500;
    int unk504;
    int unk508;
    int unk50c;
    int unk510;
    int unk514;
    int unk518;
    int unk51c;
    int unk520;
    int unk524;
    int unk528;
    int unk52c;
    int unk530;
    int unk534;
    int unk538;
    int unk53c;
    int unk540;
    int unk544;
    int unk548;
    int unk54c;
    int unk550;
    int unk554;
    int unk558;
    int unk55c;
    int unk560;
    int unk564;
    int unk568;
    int unk56c;
    int unk570;
    int unk574;
    int unk578;
    int unk57c;
    int unk580;
    int unk584;
    int unk588;
    int unk58c;
    int unk590;
    int unk594;
    int unk598;
    int unk59c;
    int unk5a0;
    int unk5a4;
    int unk5a8;
    int unk5ac;
    int unk5b0;
    int unk5b4;
    int unk5b8;
    int unk5bc;
    int unk5c0;
    int unk5c4;
    int unk5c8;
    int unk5cc;
    int unk5d0;
    int unk5d4;
    int unk5d8;
    int unk5dc;
    int unk5e0;
    int unk5e4;
    int unk5e8;
    int unk5ec;
    int unk5f0;
    int unk5f4;
    int unk5f8;
    int unk5fc;
    int unk600;
    int unk604;
    int unk608;
    int unk60c;
    int unk610;
    int unk614;
    unsigned char unk618;
    unsigned char unk619;
    unsigned char unk61a;
    unsigned char unk61b;
    unsigned char unk61c;
    unsigned char unk61d;
    unsigned char unk61e;
    unsigned char unk61f;
    unsigned char unk620;
    unsigned char unk621;
    unsigned char unk622;
    unsigned char unk623;
    FUN_004f3660* unk624;
    int unk628;
    int unk62c;
    int unk630;
    int unk634;
    int unk638;
    FUN_0045d270();
};
// @fnv 0x0045d270
// pdb: TESDataHandler::TESDataHandler | TESDataHandler.obj | debug, call graph, medium
FUN_0045d270::FUN_0045d270() : unk1dc(0, 1), unk1ec(0, 1)
{
    unk208 = 0x800;
    unk218 = 0;
    unk20c = 0;
    unk618 = 0;
    unk619 = 0;
    unk61a = 0;
    unk61b = 0;
    unk61c = 0;
    unk61d = 0;
    unk61e = 1;
    unk621 = 0;
    unk00 = 0;
    unk622 = 0;
    ourMemset(&unk21c, 0, 0x3fc);
    unk04 = new FUN_005100d0(1);
    unk1d8 = new TESRegionList(1);
    unk628 = 0;
    unk62c = 0;
    unk1dc.NiTArray_SetGrowBy(100);
    unk624 = new FUN_004f3660;
    DAT_011cb6a0 = new FUN_005ffaf0;
    DAT_011ca700 = new FUN_0058b770;
    unk61f = 0;
    unk638 = 0;
    unk630 = 0;
    unk634 = 0;
}

namespace fnv_0045d970 {
struct IntList
{
    int value;
    IntList* next;
    ~IntList();
};
struct FUN_0045d930
{
    int m0, m4, m8, mc;
    ~FUN_0045d930();
};
struct FUN_0045d950
{
    int m0, m4, m8, mc;
    ~FUN_0045d950();
};
struct FUN_0054da00
{
    int m0, m4, m8, mc, m10;
    ~FUN_0054da00();
};
struct FUN_00431920
{
    ~FUN_00431920();
};
struct FUN_0045df10
{
    ~FUN_0045df10();
};
struct VirtualOwned
{
    virtual ~VirtualOwned();
};
struct FUN_0045df40
{
    ~FUN_0045df40();
};
struct FUN_0045df70
{
    ~FUN_0045df70();
};
struct CleanupMap
{
    void FUN_00438af0();
};
extern FUN_0045df40* DAT_011cb6a0;
extern FUN_0045df70* DAT_011ca700;
extern CleanupMap* DAT_011c54c0;
struct FUN_0045d970
{
    int m00;
    FUN_0045df10* m04;
    IntList list8;
    IntList list10;
    IntList list18;
    IntList list20;
    IntList list28;
    IntList list30;
    IntList list38;
    IntList list40;
    IntList list48;
    IntList list50;
    IntList list58;
    IntList list60;
    IntList list68;
    IntList list70;
    IntList list78;
    IntList list80;
    IntList list88;
    IntList list90;
    IntList list98;
    IntList lista0;
    IntList lista8;
    IntList listb0;
    IntList listb8;
    IntList listc0;
    IntList listc8;
    IntList listd0;
    IntList listd8;
    IntList liste0;
    IntList liste8;
    IntList listf0;
    IntList listf8;
    IntList list100;
    IntList list108;
    IntList list110;
    IntList list118;
    IntList list120;
    IntList list128;
    IntList list130;
    IntList list138;
    IntList list140;
    IntList list148;
    IntList list150;
    IntList list158;
    IntList list160;
    IntList list168;
    IntList list170;
    IntList list178;
    IntList list180;
    IntList list188;
    IntList list190;
    IntList list198;
    IntList list1a0;
    IntList list1a8;
    IntList list1b0;
    IntList list1b8;
    IntList list1c0;
    IntList list1c8;
    IntList list1d0;
    VirtualOwned* m1d8;
    FUN_0045d930 m1dc;
    FUN_0045d950 m1ec;
    FUN_0054da00 m1fc;
    IntList list210;
    int m218;
    int m21c;
    int m220;
    int m224;
    int m228;
    int m22c;
    int m230;
    int m234;
    int m238;
    int m23c;
    int m240;
    int m244;
    int m248;
    int m24c;
    int m250;
    int m254;
    int m258;
    int m25c;
    int m260;
    int m264;
    int m268;
    int m26c;
    int m270;
    int m274;
    int m278;
    int m27c;
    int m280;
    int m284;
    int m288;
    int m28c;
    int m290;
    int m294;
    int m298;
    int m29c;
    int m2a0;
    int m2a4;
    int m2a8;
    int m2ac;
    int m2b0;
    int m2b4;
    int m2b8;
    int m2bc;
    int m2c0;
    int m2c4;
    int m2c8;
    int m2cc;
    int m2d0;
    int m2d4;
    int m2d8;
    int m2dc;
    int m2e0;
    int m2e4;
    int m2e8;
    int m2ec;
    int m2f0;
    int m2f4;
    int m2f8;
    int m2fc;
    int m300;
    int m304;
    int m308;
    int m30c;
    int m310;
    int m314;
    int m318;
    int m31c;
    int m320;
    int m324;
    int m328;
    int m32c;
    int m330;
    int m334;
    int m338;
    int m33c;
    int m340;
    int m344;
    int m348;
    int m34c;
    int m350;
    int m354;
    int m358;
    int m35c;
    int m360;
    int m364;
    int m368;
    int m36c;
    int m370;
    int m374;
    int m378;
    int m37c;
    int m380;
    int m384;
    int m388;
    int m38c;
    int m390;
    int m394;
    int m398;
    int m39c;
    int m3a0;
    int m3a4;
    int m3a8;
    int m3ac;
    int m3b0;
    int m3b4;
    int m3b8;
    int m3bc;
    int m3c0;
    int m3c4;
    int m3c8;
    int m3cc;
    int m3d0;
    int m3d4;
    int m3d8;
    int m3dc;
    int m3e0;
    int m3e4;
    int m3e8;
    int m3ec;
    int m3f0;
    int m3f4;
    int m3f8;
    int m3fc;
    int m400;
    int m404;
    int m408;
    int m40c;
    int m410;
    int m414;
    int m418;
    int m41c;
    int m420;
    int m424;
    int m428;
    int m42c;
    int m430;
    int m434;
    int m438;
    int m43c;
    int m440;
    int m444;
    int m448;
    int m44c;
    int m450;
    int m454;
    int m458;
    int m45c;
    int m460;
    int m464;
    int m468;
    int m46c;
    int m470;
    int m474;
    int m478;
    int m47c;
    int m480;
    int m484;
    int m488;
    int m48c;
    int m490;
    int m494;
    int m498;
    int m49c;
    int m4a0;
    int m4a4;
    int m4a8;
    int m4ac;
    int m4b0;
    int m4b4;
    int m4b8;
    int m4bc;
    int m4c0;
    int m4c4;
    int m4c8;
    int m4cc;
    int m4d0;
    int m4d4;
    int m4d8;
    int m4dc;
    int m4e0;
    int m4e4;
    int m4e8;
    int m4ec;
    int m4f0;
    int m4f4;
    int m4f8;
    int m4fc;
    int m500;
    int m504;
    int m508;
    int m50c;
    int m510;
    int m514;
    int m518;
    int m51c;
    int m520;
    int m524;
    int m528;
    int m52c;
    int m530;
    int m534;
    int m538;
    int m53c;
    int m540;
    int m544;
    int m548;
    int m54c;
    int m550;
    int m554;
    int m558;
    int m55c;
    int m560;
    int m564;
    int m568;
    int m56c;
    int m570;
    int m574;
    int m578;
    int m57c;
    int m580;
    int m584;
    int m588;
    int m58c;
    int m590;
    int m594;
    int m598;
    int m59c;
    int m5a0;
    int m5a4;
    int m5a8;
    int m5ac;
    int m5b0;
    int m5b4;
    int m5b8;
    int m5bc;
    int m5c0;
    int m5c4;
    int m5c8;
    int m5cc;
    int m5d0;
    int m5d4;
    int m5d8;
    int m5dc;
    int m5e0;
    int m5e4;
    int m5e8;
    int m5ec;
    int m5f0;
    int m5f4;
    int m5f8;
    int m5fc;
    int m600;
    int m604;
    int m608;
    int m60c;
    int m610;
    int m614;
    int m618;
    int m61c;
    int m620;
    void* m624;
    FUN_00431920* m628;
    void TESDataHandler_ClearFileList();
    ~FUN_0045d970();
};
// Destructor that deletes m628, m04, m1d8 and m624, clears DAT_011cb6a0 and DAT_011ca700, and calls FUN_00438af0 on DAT_011c54c0 if set.
// @fnv 0x0045d970
FUN_0045d970::~FUN_0045d970()
{
    delete m628;
    TESDataHandler_ClearFileList();
    delete m04;
    delete m1d8;
    delete m624;
    delete DAT_011cb6a0;
    DAT_011cb6a0 = 0;
    delete DAT_011ca700;
    DAT_011ca700 = 0;
    if (DAT_011c54c0)
        DAT_011c54c0->FUN_00438af0();
}
}  // namespace fnv_0045d970

struct Allocator125
{
    Allocator125();
    Allocator125(const Allocator125&);
};
struct StringBase125
{
    Allocator125 alloc;
    StringBase125(Allocator125);
};
struct FUN_0044a4c0 : StringBase125
{
    union Buffer
    {
        char small[16];
        char* pointer;
    } buffer;
    unsigned int length, capacity;
    FUN_0044a4c0(const char* text);
    void fopen_0044a730(bool built, unsigned int newSize);
    FUN_0044a4c0& AssignCString(const char* text);
};
// Initializes the string buffer to empty, then assigns the given text to it.
// @fnv 0x0044a4c0
FUN_0044a4c0::FUN_0044a4c0(const char* text) : StringBase125(Allocator125())
{
    fopen_0044a730(false, 0);
    AssignCString(text);
}

class GlobalObject_00528cb0
{
  public:
    ~GlobalObject_00528cb0();
    void* m_pObject;
};

class FUN_0044e370 : public GlobalObject_00528cb0
{
  public:
    FUN_0044e370(const FUN_0044e370& sp);
};


class List44b
{
  public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual bool Visit(unsigned int uiIndex, FUN_0044e370 pSceneObject);

    bool LockFreeMap_T_Key_NiPointer_IOTask_RemoveAlt(FUN_0044e370 pSceneObject);

    int m_04;
    unsigned int m_uiCount;
    char pad0c[0x14];
    BSSpinLockUnlock_blk_00440000_od m_kLock;
};

// @fnv 0x0044bdb0
// src: COMMUNITY 0x0044bdb0
// pdb: LockFreeMap<Animation *,NiPointer<QueuedReplacementKFList> >::Remove | ModelLoader.obj | debug, object-file run extension, low
// pdb params: aData
// pdb locals: bResult, i
bool List44b::LockFreeMap_T_Key_NiPointer_IOTask_RemoveAlt(FUN_0044e370 pSceneObject)
{
    bool bResult = false;
    m_kLock.Lock(0);
    for (unsigned int i = 0; i < m_uiCount && !bResult; i++)
        bResult = Visit(i, pSceneObject);
    m_kLock.Unlock();
    return bResult;
}

void __cdecl FormHeapFreeAndLog_00401030(void* apMemory);
struct FUN_0044dc50 : FUN_0044b4b0
{
    void* m_04;
    void* m_08;
    void* m_0c;
    void LockFreeMap_RemoveAll(int aiFlag);
    virtual ~FUN_0044dc50();
};
// @fnv 0x0044dc50
FUN_0044dc50::~FUN_0044dc50()
{
    void* pkTail;
    void* pkHead;
    LockFreeMap_RemoveAll(1);
    pkHead = m_0c;
    FormHeapFreeAndLog_00401030(pkHead);
    pkTail = m_04;
    FormHeapFreeAndLog_00401030(pkTail);
}

struct AutoMemQ
{
    int m0;
    AutoMemQ(int memContext, bool overridable, const char* f, int aiLine);
    ~AutoMemQ();
};
struct CurQ
{
    unsigned int Modelloader_GetReferencedThis();
    ~CurQ();
};
struct SPQ
{
    void* p;
    SPQ& operator=(void* q);
};
struct NodeQ
{
    NodeQ* next;
    SPQ sp;
    NodeQ();
    ~NodeQ();
};
struct NewCurQ
{
    int m0, m4, m8, mc;
    NewCurQ(unsigned int a1);
};
struct FUN_0044e170_Class
{
    int unk00;
    NodeQ* head;
    NodeQ* tail;
    int unk0c;
    int unk10;
    CurQ* current;
    void* owner;
    int unk1c;
    BSSpinLockUnlock_blk_00440000_od lock;
    void __thiscall LockFreeQueue_NiPointer_IOTask_RemoveAll(bool recreate);
};
// Deletes all nodes and the current object, and when recreate is false allocates a fresh head node and current object; unlocks lock at the end.
// @fnv 0x0044e170
// src: COMMUNITY 0x0044e170
void __thiscall FUN_0044e170_Class::LockFreeQueue_NiPointer_IOTask_RemoveAll(bool recreate)
{
    lock.Lock(0);
    AutoMemQ memory(6, true, "d:\\_fallout3\\platforms\\common\\code\\bsmain\\ThreadSafeStructures.inl", 0x115);
    unsigned int oldCurrent = current->Modelloader_GetReferencedThis();
    delete current;
    current = 0;
    owner = 0;
    while (head)
    {
        NodeQ* next = head->next;
        head->sp = 0;
        delete head;
        head = next;
    }
    if (!recreate)
    {
        head = new NodeQ;
        tail = head;
        current = (CurQ*)new NewCurQ(oldCurrent);
    }
    lock.Unlock();
}

extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long dwTlsIndex, void* lpTlsValue);

// @fnv 0x0044e340
// src: COMMUNITY 0x0044e340
int _TlsSetValue(unsigned long index, void* value)
{
    return TlsSetValue(index, value);
}

struct AutoMemX
{
    int m;
    AutoMemX(int memContext, int overridable, const char* f, int aiLine);
    ~AutoMemX();
};
struct FUN_0044ed50
{
    ~FUN_0044ed50();
    FUN_0044ed50* FUN_00726070();
    void FUN_006ecd40(FUN_0044ed50* p);
};
struct ListX
{
    unsigned LockFreeMap_GetMaxThreads();
    int m0, m4, m8, mc;
    FUN_0044ed50* m10;
};
extern "C" void* __cdecl memcpy(void*, const void*, size_t);
struct OwnerX
{
    ListX* m0;
    int m4, m8;
    unsigned mc;
    FUN_0044ed50* m10;
    void LockFreeQueue_LockFreeQueueInterface_ScanForDeletedNodes();
};
// Keeps only m10 list nodes that appear in an array copied from m0's list, deletes the others, then stores the new head in m10 and the count in mc.
// @fnv 0x0044eed0
// src: COMMUNITY 0x0044eed0
void OwnerX::LockFreeQueue_LockFreeQueueInterface_ScanForDeletedNodes()
{
    AutoMemX ctx(6, 1, "d:\\_fallout3\\platforms\\common\\code\\bsmain\\ThreadSafeStructures.inl", 0xd0);
    unsigned n9 = m0->LockFreeMap_GetMaxThreads() * 2;
    FUN_0044ed50** arr5 = new FUN_0044ed50*[n9];
    memcpy(arr5, m0->m10, n9 * 4);
    FUN_0044ed50* prev = 0;
    unsigned cnt2 = 0;
    while (m10)
    {
        FUN_0044ed50* curVal = m10;
        m10 = m10->FUN_00726070();
        bool found4 = false;
        for (unsigned i2 = 0; i2 < n9; i2++)
        {
            if (curVal == arr5[i2])
            {
                found4 = true;
                break;
            }
        }
        if (found4)
        {
            curVal->FUN_006ecd40(prev);
            prev = curVal;
            cnt2++;
        }
        else
        {
            curVal->FUN_006ecd40(0);
            delete curVal;
        }
    }
    delete[] arr5;
    m10 = prev;
    mc = cnt2;
}

struct FUN_0044e120_Class
{
    int m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    int(__cdecl* m_iThirdValue)(void*, int, int, int, int);
    int __thiscall CallAndAccumulate(int, int, int, int);
};
// @fnv 0x0044e120
int __thiscall FUN_0044e120_Class::CallAndAccumulate(int a, int b, int c, int d)
{
    int v;
    v = m_iThirdValue(this, a, b, c, d);
    m_iWordAt04 += v;
    return v;
}

struct GlobalObject_0044f440
{
    virtual ~GlobalObject_0044f440();
};
struct FUN_0044f4c0 : GlobalObject_0044f440
{
    virtual ~FUN_0044f4c0();
};
// @fnv 0x0044f4c0
// pdb: SettingT<INISettingCollection>::`scalar deleting destructor' | ModelLoader.obj | retail, vtable slot, high
FUN_0044f4c0::~FUN_0044f4c0()
{}


struct FUN_00456630_Class
{
    int __thiscall NiAVObject_GetBit(int aFlag);
};
// @fnv 0x00456630
// src: XBOX_PDB 0x00456630
int __thiscall FUN_00456630_Class::NiAVObject_GetBit(int aFlag)
{
    return (int)((unsigned int)*((int*)((char*)this + 0x30)) & aFlag) != 0;
}

namespace fnv_00448420 {
struct ItemObj
{
    int m_iWordAt00;
    ItemObj(int);
    ~ItemObj();
    void* Modelloader_GetReferencedThis(int);
};

struct IterA
{
    void* m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    unsigned char m_iThirdValue;
    IterA();
    bool LockFreeMap_char_const_Model_LockFreeMapIterator_GetFinished();
    ~IterA();
};

struct IterB
{
    void* m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    unsigned char m_iThirdValue;
    IterB();
    bool LockFreeMap_char_const_Model_LockFreeMapIterator_GetFinished();
    ~IterB();
};

struct IterC
{
    void* m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    unsigned char m_iThirdValue;
    IterC();
    bool LockFreeMap_char_const_Model_LockFreeMapIterator_GetFinished();
    ~IterC();
};

struct EntryListA
{
    bool AdvanceRequest(IterA*, int*, ItemObj*, int);
};
struct EntryListB
{
    bool AdvanceRequest(IterB*, int*, ItemObj*, int);
};
struct EntryListC
{
    bool AdvanceRequest(IterC*, int*, ItemObj*, int);
};
struct Controller
{
    void LockFreeMap_RemoveAll(int);
};

struct GlobalManager
{
    void IOManager_Pause();
    void IOManager_Resume();
    void BSTaskManager_CancelTask(void*);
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
};

extern GlobalManager* DAT_01202d98;

struct ModelLoader
{
    unsigned int m_00;
    unsigned int m_04;
    EntryListA* m_08;
    Controller* m_0c;
    EntryListB* m_10;
    unsigned int m_14;
    EntryListC* m_18;
    void CancelAllFiles_00448420();
};

// Drains three entry lists through iterators, passing each accepted item's result to the global manager, bracketed by other global manager calls.
// @fnv 0x00448420
// src: COMMUNITY 0x00448420
// pdb: ModelLoader::CancelAllFiles | ModelLoader.obj | debug, call graph (shared callers), high
// pdb locals: iterator2, iterator1, iterator3, pref, spqueuedReference, spqueuedAnimIdle, panimIdle, spqueuedHelmet
void ModelLoader::CancelAllFiles_00448420()
{
    DAT_01202d98->IOManager_Pause();
    IterA first;
    while (!first.LockFreeMap_char_const_Model_LockFreeMapIterator_GetFinished())
    {
        int firstValue = 0;
        ItemObj firstItem3(0);
        if (m_08->AdvanceRequest(&first, &firstValue, &firstItem3, 1))
            DAT_01202d98->BSTaskManager_CancelTask(firstItem3.Modelloader_GetReferencedThis(0));
    }
    m_0c->LockFreeMap_RemoveAll(0);
    IterB second;
    while (!second.LockFreeMap_char_const_Model_LockFreeMapIterator_GetFinished())
    {
        int secondValue = 0;
        ItemObj secondItem(0);
        if (m_10->AdvanceRequest(&second, &secondValue, &secondItem, 1))
            DAT_01202d98->BSTaskManager_CancelTask(secondItem.Modelloader_GetReferencedThis(0));
    }
    IterC third8;
    while (!third8.LockFreeMap_char_const_Model_LockFreeMapIterator_GetFinished())
    {
        int thirdValue = 0;
        ItemObj thirdItem6(0);
        if (m_18->AdvanceRequest(&third8, &thirdValue, &thirdItem6, 1))
            DAT_01202d98->BSTaskManager_CancelTask(thirdItem6.Modelloader_GetReferencedThis(0));
    }
    DAT_01202d98->v21();
    DAT_01202d98->IOManager_Resume();
}
}  // namespace fnv_00448420




struct BoundObjectModelLookup
{
    TESModel* __thiscall ModelLoader_GetModelForBoundObject(TESForm* apBoundObject, TESObjectREFR* apQueuedForRef);
};

struct TESForm_GetFormType_Helper
{
    unsigned int __thiscall GetFormType();
};

struct TESObject_GetNext_Helper
{
    unsigned int __thiscall GetNext();
};

struct TESObjectWEAP_GetWorldTESModel_Helper
{
    TESModel* __thiscall GetWeaponModel();
};

struct TESNPC_GetSex_Helper
{
    int __thiscall GetSex();
};

// Returns a TESModel for form: the reference's model if GetNext equals form, else a weapon, direct or biped model (sex from the reference's owner NPC).
// @fnv 0x00446a60
// src: XBOX_PDB 0x00446a60
// pdb: ModelLoader::GetModelForBoundObject | ModelLoader.obj | retail, upstream name already matches, high
// pdb params: apBoundObject, apQueuedForRef
// pdb locals: pmodel, pweap, pbipedModel, esex, powner
TESModel* BoundObjectModelLookup::ModelLoader_GetModelForBoundObject(TESForm* apBoundObject, TESObjectREFR* apQueuedForRef)
{
    TESModel* m_kModelObjectsItem;
    {
        TESObjectWEAP_GetWorldTESModel_Helper* pWeapon;
        {
            TESBipedModelForm* pBiped;
            {
                int m_eSex;
                {
                    TESForm* pOwner;

                    if (apQueuedForRef &&
                        ((TESObject_GetNext_Helper*)apQueuedForRef)->GetNext() == reinterpret_cast<unsigned int>(apBoundObject))
                    {
                        return apQueuedForRef->GetTESModel();
                    }

                    m_kModelObjectsItem = 0;

                    if (apBoundObject && ((TESForm_GetFormType_Helper*)apBoundObject)->GetFormType() == 0x28)
                    {
                        pWeapon = (TESObjectWEAP_GetWorldTESModel_Helper*)apBoundObject;
                        m_kModelObjectsItem = pWeapon->GetWeaponModel();
                    }
                    else
                    {
                        m_kModelObjectsItem = dynamic_cast<TESModel*>((TESBoundObject*)apBoundObject);

                        if (!m_kModelObjectsItem)
                        {
                            pBiped = dynamic_cast<TESBipedModelForm*>(
                                (TESBoundObject*)apBoundObject);

                            if (pBiped)
                            {
                                m_eSex = 0;

                                if (apQueuedForRef)
                                {
                                    pOwner = apQueuedForRef->GetOwner();

                                    if (pOwner && ((TESForm_GetFormType_Helper*)pOwner)->GetFormType() == 0x2a)
                                    {
                                        m_eSex = ((TESNPC_GetSex_Helper*)pOwner)->GetSex();
                                    }
                                }

                                m_kModelObjectsItem = pBiped->GetWeaponModel((SEX)m_eSex);
                            }
                        }
                    }

                    return m_kModelObjectsItem;
                }
            }
        }
    }
}
