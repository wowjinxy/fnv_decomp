#include "../../include/NiTListItem.h"
#include "../../include/NiViewerStrings.h"
// bsshader/bsshaderlightingproperty.cpp: BSShaderLightingProperty, NewObj, LList, BSShaderNoLightingProperty and more

#include <windows.h>

// The generated layout support predates the shared scene-object hierarchy.
#include "layout_support.h"
#define FNV_NIREFOBJECT_H
#define FNV_NIOBJECT_H
#define FNV_NIPROPERTY_H
#define FNV_NIOBJECTNET_H
#define FNV_NIFIXEDSTRING_H
#include "NiMemObject.h"
#include "../../include/NiTexturingProperty.h"
#include "../../include/BSFadeNode.h"
#include "../../include/BSShaderPPLightingProperty.h"
#include "../../include/NiColor.h"
#include "../../include/NiGeometry.h"
#include "../../include/NiPoint3.h"
#include "../../include/NiColorA.h"
#include "../../include/ShadowSceneLight.h"
#include "../../include/NiProperty.h"
#include <cstring>
#include <new>
#include "bsshaderlightingproperty_types_BSShaderLightingProperty.h"
#include "bsshaderlightingproperty_globals.h"
#include "lighting30shader_packet.h"
#include "../../include/MemoryManager.h"
#include "../../include/NiRTTI.h"

#if defined(_M_IX86)
static_assert(sizeof(BSShaderNoLightingProperty) == 0x80, "Unlit property allocation at 0x00b6fea6");
static_assert(sizeof(BSShaderLightingProperty) == 0x7c, "Lighting property deletion at 0x00b7178c");
#endif

inline NiColor::NiColor() {}
inline NiColor::NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
inline NiColor NiColor::operator*(float scalar) const
{
    NiColor result = *this;
    result.r *= scalar; result.g *= scalar; result.b *= scalar;
    return result;
}
inline NiColor& NiColor::operator*=(float scalar)
{
    r *= scalar; g *= scalar; b *= scalar;
    return *this;
}
inline NiPoint3::NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
inline NiPoint3 NiPoint3::operator*(float scalar) const { return NiPoint3(x * scalar, y * scalar, z * scalar); }

// @fnv 0x00b70490
ShadowSceneLight* BSShaderLightingProperty::GetFirstAttachedLight(void*& iter)
{
    void* node = *(void**)((char*)this + 0x60);
    iter = node;
    if (!node)
        return 0;
    iter = *(void**)node;
    return *(ShadowSceneLight**)((char*)node + 8);
}

// Allocates a node from the pool at this+8, links it after source in the list, and increments the count.
// @fnv 0x00b713c0
void ShadowSceneLightPointerList::InsertAfter(void* source, void* const& process)
{
    bsshaderlightingproperty_NodePool* allocator = (bsshaderlightingproperty_NodePool*)((char*)this + 8);
    void* node = allocator->NiGeometry_AddProperty();
    *(void**)((char*)node + 8) = *(void**)&process;
    *(void**)node = source;
    *(void**)((char*)node + 4) = *(void**)((char*)source + 4);
    if (*(void**)((char*)source + 4))
    {
        void* next = *(void**)((char*)source + 4);
        *(void**)next = node;
        *(void**)((char*)source + 4) = node;
        ++*(unsigned int*)((char*)this + 8);
        return;
    }
    *(void**)this = node;
    *(void**)((char*)source + 4) = node;
    ++*(unsigned int*)((char*)this + 8);
}

// @fnv 0x00b71300
// pdb: NiTPointerList<NiNode *>::~NiTPointerList<NiNode *> | NiDynamicEffect.obj | debug, call graph, low
void ShadowSceneLightPointerList::RemoveAll()
{
    FNVPointerListBase* list = (FNVPointerListBase*)this;
    FNVPointerListItem* item = list->m_pkHead;
    while (item)
    {
        FNVPointerListItem* current = item;
        item = item->m_pkNext;
        current->m_element = 0;
        NiTAbstractPoolAllocator<unsigned int>::ms_kCriticalSection.Lock(0);
        current->m_pkPrev = 0;
        current->m_pkNext = (FNVPointerListItem*)NiTAbstractPoolAllocator<unsigned int>::ms_pkFreeMem;
        --DAT_011c5f84;
        NiTAbstractPoolAllocator<unsigned int>::ms_pkFreeMem =
            (NiTAbstractPoolAllocator<unsigned int>::AllocNode*)current;
        if (!DAT_011c5f84)
            *(unsigned int*)&NiTAbstractPoolAllocator<unsigned int>::ms_kCriticalSection = 0;
    }
    list->m_kItemCount.m_uiCount = 0;
    list->m_pkHead = 0;
    list->m_pkTail = 0;
}

// Walks the linked list at this+0x60 via iter, returning the first ShadowSceneLight that IsActive, or null.
// @fnv 0x00b70590
// pdb: BSShaderLightingProperty::GetFirstActiveLight | BSShaderLightingProperty.obj | debug, upstream name already matches, high
// pdb params: aitIter
// pdb locals: psslight
ShadowSceneLight* BSShaderLightingProperty::GetFirstActiveLight(void*& aitIter)
{
    void* node = *(void**)((char*)this + 0x60);
    aitIter = node;
    if (node)
    {
        aitIter = *(void**)node;
        ShadowSceneLight* light = *(ShadowSceneLight**)((char*)node + 8);
        while (aitIter && light)
        {
            if (bsshaderlightingproperty_IsActive(light))
                break;
            void* next = aitIter;
            aitIter = *(void**)next;
            light = *(ShadowSceneLight**)((char*)next + 8);
        }
        if (!light || bsshaderlightingproperty_IsActive(light))
            return light;
    }
    return 0;
}

// 0x00b6fe00 and 0x00b6fe80 allocate 0x80 bytes and run 0x00b6fc90: BSShaderNoLightingProperty.
// @fnv 0x00b6fe00
// pdb: BSShaderNoLightingProperty::CreateClone | BSShaderNoLightingProperty.obj | retail, object-file run extension, low
// pdb params: arCloneData
// pdb locals: pprop
NiObject* BSShaderNoLightingProperty::MakeClone(CloningProcess& process)
{
    BSShaderNoLightingProperty* clone = new BSShaderNoLightingProperty;
    CopyMembers(clone, process);
    return clone;
}

extern unsigned int _data_011c16bc;

// @fnv 0x00b6fe80
// pdb: BSShaderNoLightingProperty::CreateObject | BSShaderNoLightingProperty.obj | retail, upstream name already matches, high
// pdb locals: pkObject
NiObject* BSShaderNoLightingProperty::CreateObject()
{
    return new BSShaderNoLightingProperty;
}

void __fastcall FUN_00b6fd30(void* pThis);

// @fnv 0x00b6fef0
// src: XBOX_RETAIL_PDB 0x00b6fef0
// pdb: BSShaderNoLightingProperty::`scalar deleting destructor' | BSShaderNoLightingProperty.obj | retail, object-file gap fill, high
void* __fastcall BSShaderNoLightingProperty_ScalarDtor(void* pThis, int, unsigned int flags)
{
    FUN_00b6fd30(pThis);
    if (flags & 1)
        NiMemObject::operator delete(pThis, sizeof(BSShaderNoLightingProperty));
    return pThis;
}

struct Dummy_00b70290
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
    virtual void v50(int);
};

void __fastcall BSShaderProperty_CopyTo(Dummy_00b70290*, int, int);

// @fnv 0x00b70290
// src: XBOX_PDB 0x00b70290
// pdb: BSShaderLightingProperty::CopyTo | BSShaderLightingProperty.obj | retail, upstream name already matches, high
// pdb params: pDest
void __fastcall BSShaderLightingProperty_CopyTo(Dummy_00b70290* pThis, int edx_val, int arg)
{
    BSShaderProperty_CopyTo(pThis, edx_val, arg);
    pThis->v50(arg);
}

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 252
typedef char _sizecheck_NiRTTI[sizeof(NiRTTI) == 8 ? 1 : -1];
#endif
#line 253
struct FUN_00b702b0_shell : public NiRTTI
{
    void BSShaderLightingProperty_CopyMembers(char*, void*);
};

struct _Helper_00ba8b10
{
    void BSShaderProperty_CopyMembers(char* p1, void* p2);
};
static void (__thiscall _Helper_00ba8b10::*const _ref_00ba8b10)(char*, void*) = &_Helper_00ba8b10::BSShaderProperty_CopyMembers;

// Calls FUN_00ba8b10 with p1 and p2, then invokes the virtual function at offset 0xc8 with this and p1.
// @fnv 0x00b702b0
// src: XBOX_PDB 0x00b702b0
// pdb: BSShaderLightingProperty::CopyMembers | BSShaderLightingProperty.obj | retail, upstream name already matches, high
// pdb params: pDest, arCloneData
void FUN_00b702b0_shell::BSShaderLightingProperty_CopyMembers(char* pDest, void* arCloneData)
{
    ((_Helper_00ba8b10*)this)->BSShaderProperty_CopyMembers(pDest, arCloneData);
    typedef void(__thiscall * VFn)(void*, char*);
    (*(VFn*)((*(int*)this) + 0xc8))(this, pDest);
}

struct Node_00b702e0
{
    Node_00b702e0* next;
    Node_00b702e0* prev;
};

struct List_00b702e0
{
    Node_00b702e0* head;
    Node_00b702e0* tail;
};

// Unlinks node from the doubly linked list and reinserts it immediately before target, updating head and tail pointers.
// @fnv 0x00b702e0
// pdb: NiTPointerListBase<NiTPointerAllocator<unsigned int>,NiPointer<NiProperty> >::AddHead | MultiBoundMarkerData.obj | retail, call graph (shared callers), medium
// pdb params: element
// pdb locals: pkNode
void __fastcall MoveNodeBefore(List_00b702e0* list, int, Node_00b702e0* node, Node_00b702e0* target)
{
    if (node != target)
    {
        if (list->head == node)
            list->head = node->next;
        if (list->head == target)
            list->head = node;
        if (list->tail == node)
            list->tail = node->prev;

        if (node->next)
            node->next->prev = node->prev;
        if (node->prev)
            node->prev->next = node->next;

        Node_00b702e0* prev = target->prev;
        node->prev = prev;
        node->next = target;
        if (prev)
            prev->next = node;
        target->prev = node;
    }
}

struct ItemWrap_00b70340
{
    int val;
    const int& Get() const
    {
        return val;
    }
};

struct Node_00b70340
{
    Node_00b70340* next;
    int pad;
    ItemWrap_00b70340 item;
    const ItemWrap_00b70340& GetItem() const
    {
        return item;
    }
    Node_00b70340* GetNext() const
    {
        return next;
    }
};

struct Obj_00b70340
{
    char pad[0x60];
    Node_00b70340* head;
    int pad2;
    unsigned int count;
};

// Searches the linked list for a node whose item value equals target, storing the node in outNode and returning whether it was found.
// @fnv 0x00b70340
bool __fastcall FindNodeByItemValue(Obj_00b70340* pThis, int, int aiTargetValue, int unused, Node_00b70340** outNode)
{
    *outNode = 0;
    if (pThis->count < 1)
        return false;

    Node_00b70340* pCurrent = pThis->head;
    int item = pCurrent->GetItem().Get();
    Node_00b70340* next = pCurrent->GetNext();

    while (item)
    {
        if (item == aiTargetValue)
        {
            *outNode = pCurrent;
            return true;
        }
        if (!next)
            break;
        const int& r = next->GetItem().Get();
        pCurrent = next;
        next = next->GetNext();
        item = r;
    }
    return false;
}

struct Helper_00b707d0_Obj
{
    char pad[0x30];
    unsigned char flags;
};



struct Helper_00b707d0_Node
{
    Helper_00b707d0_Node* next;
    Helper_00b707d0_Node* prev;
    ShadowSceneLight* element;

    __forceinline ShadowSceneLight* const& GetNext(Helper_00b707d0_Node*& pos)
    {
        ShadowSceneLight* const& elem = pos->element;
        pos = pos->next;
        return elem;
    }
};

// Walks the linked list at thisPtr+0x60 and counts lights whose word110 is not 0xFF, whose objF8 flags bit 0 is clear, and whose byteEC is false.
// @fnv 0x00b707d0
// src: XBOX_PDB 0x00b707d0
// pdb: BSShaderLightingProperty::GetNumberofActiveNonShadowLights | BSShaderLightingProperty.obj | debug, upstream name already matches, high
// pdb locals: uslength, kiterator, psslight
int __fastcall BSShaderLightingProperty_GetNumberofActiveNonShadowLights(void* thisPtr)
{
    int count = 0;
    Helper_00b707d0_Node* pos = *(Helper_00b707d0_Node**)((char*)thisPtr + 0x60);
    while (pos)
    {
        ShadowSceneLight* light = pos->GetNext(pos);
        if (light && light->usFrustumCull != 0xFF && !(reinterpret_cast<Helper_00b707d0_Obj*>(light->spLight.m_pObject)->flags & 1) && !light->bCastShadow)
            ++count;
    }
    return count;
}

extern int DAT_010ae7b0;
void __fastcall FUN_00baa0e0(void*);

// Sets the vtable, calls the lighting property's cleanup twice on the sub-object at offset 0x60, then calls FUN_00baa0e0 on pThis.
// @fnv 0x00b71410
// src: GUESS 0x00b71410 (confidence: medium)
// pdb: BSShaderLightingProperty::~BSShaderLightingProperty | BSShaderLightingProperty.obj | debug, call graph (shared callers), medium
void __fastcall BSShaderLightingProperty_ClearLightsAndBaseState(void* pThis, int)
{
    BSShaderLightingProperty* pSub = (BSShaderLightingProperty*)((char*)pThis + 0x60);
    *(int**)pThis = &DAT_010ae7b0;
    pSub->ClearLights();
    pSub->ClearLights();
    FUN_00baa0e0(pThis);
}

extern int DAT_010ae7b0;
void __fastcall InitializeFields_00ba8e50(void*);

// @fnv 0x00b71720
// src: GUESS 0x00b71720 (confidence: low)
void* __fastcall Object_InitializeFields_00b71720(char* pThis)
{
    InitializeFields_00ba8e50(pThis);
    char* list = pThis + 0x60;
    *(int**)pThis = &DAT_010ae7b0;
    *(int*)(list + 8) = 0;
    *(int*)(list + 0) = 0;
    *(int*)(list + 4) = 0;
    ((BSShaderLightingProperty*)list)->ClearLights();
    *(float*)(pThis + 0x6c) = 1.0f;
    *(int*)(pThis + 0x70) = 0;
    *(char*)(pThis + 0x74) = 0;
    *(int*)(pThis + 0x78) = 0;
    *(int*)(pThis + 0x1c) = 1;
    return pThis;
}




// WaterTintRecord_bsshaderlightingproperty: local type (was include/WaterTintRecord.h, which had no evidence of one real class); no method of it is bound to a named game function
struct WaterTintRecord_bsshaderlightingproperty
{
    float r;
    float g;
    float b;
    float a;

    WaterTintRecord_bsshaderlightingproperty(float fR, float fG, float fB, float fA)
        : r(fR), g(fG), b(fB), a(fA)
    {}
};
void SetWaterTintRecord(int, WaterTintRecord_bsshaderlightingproperty);
float BSMIN(float, float);


struct WaterDataStub
{
    char pad00[0x8c];
    NiPoint3 kTint;  // +0x8c
    char pad98[0x2c];
    float fC4;             // +0xc4
    NiColor kColor;        // +0xc8
    NiColor m_kDeepColor;  // +0xd4
    NiPoint3 kE0;          // +0xe0
    char padEC[4];
    NiPoint3 kWorldPosition;  // +0xf0
};
struct WaterStub
{
    float GetD0() const
    {
        return fD0;
    }
    char pad00[0xd0];
    float fD0;  // +0xd0
    float fD4;  // +0xd4
    char padD8[0x1c];
    bool bF4;  // +0xf4
    bool bF5;  // +0xf5
    char padF6[2];
    WaterDataStub* pData;  // +0xf8
};
extern NiColorA DAT_011a9bd0;
extern NiColorA DAT_011fa0c0;
extern NiColorA DAT_011fa0d0[8];
extern NiColorA DAT_011fa1f0[8];
extern unsigned int DAT_011fa070[8];
extern NiGeometry** DAT_011f91e0;
extern bool DAT_011f91de;
extern bool DAT_011f941e;
extern bool DAT_011f9427;
extern bool DAT_011f91a6;
extern float DAT_011f947c;
extern float DAT_011f9190;
extern unsigned int DAT_011f91e4;
extern NiColor DAT_011f4998;
extern const double DAT_010784d0;
extern const double DAT_01026998;

// @fnv 0x00b70820
// pdb: BSShaderLightingProperty::SetLight1x2x | BSShaderLightingProperty.obj | debug, call graph, medium
// pdb params: auiLightIndex, apLight, afForcedDarkness
// pdb locals: lightcolor, bambientLight, pnilight, fshadowfade, ipass, fdimmer, bpointlight, pprop, dirlight, dir, plightDir, ptlight, pos, plightPos, ambcol, pambientColor, minamb, ambluminance, lumscale, lightradius
void UpdateWaterTint(unsigned int uiIndex, WaterStub* apWater, float fScale)
{
    if (uiIndex >= 8)
        return;
    if (!apWater)
    {
        DAT_011fa0d0[uiIndex] = DAT_011a9bd0;
        return;
    }
    bool bF5 = apWater->bF5;
    WaterDataStub* pData = apWater->pData;
    bool bF4 = apWater->bF4;
    BSShaderPPLightingProperty* pProp = reinterpret_cast<BSShaderPPLightingProperty*>((*DAT_011f91e0)->m_PropertyState.m_aspProps[3]);
    BSShaderPPLightingProperty* pShader = (pProp && pProp->iShaderPropertyType >= 8 && pProp->iShaderPropertyType <= 12) ? pProp : 0;

    if (!bF4)
    {
        if (pData)
        {
            NiPoint3 kWorldPosition;
    memcpy(&kWorldPosition, &pData->kWorldPosition, sizeof(kWorldPosition));
            kWorldPosition.ComputeMagnitude();
            float f = pShader ? pShader->GetSpecularLODFade() : 1.0f;
            SetWaterTintRecord(uiIndex + 0x13,
                               WaterTintRecord_bsshaderlightingproperty(kWorldPosition.x, kWorldPosition.y, kWorldPosition.z, f));
        }
    }
    else if (pData)
    {
        NiPoint3 kTint;
    memcpy(&kTint, &pData->kTint, sizeof(kTint));
        SetWaterTintRecord(uiIndex + 0xb, WaterTintRecord_bsshaderlightingproperty(kTint.x, kTint.y, kTint.z, 1.0f));
    }
    if (!bF4 && (!DAT_011f91de || bF5))
    {
        float fA = pData->fC4;
        if (!DAT_011f941e)
            fA = BSMIN(1.0f, fA);
        NiColor kColor = pData->kColor * fA;
        float fLimit = DAT_011f947c;
        if (fLimit > 0.0f)
        {
            float fLum = kColor.r * DAT_01026998 + kColor.g * DAT_010784d0 + kColor.b + DAT_01026998;
            if (fLum <= 0.0f)
            {
                kColor = NiColor(fLimit, fLimit, fLimit);
            }
            else
            {
                float fScaleFactor = (fLum > fLimit) ? 1.0f : fLimit / fLum;
                kColor = NiColor((kColor.r + 0.10000000149011612) * fScaleFactor,
                                 (kColor.g + 0.10000000149011612) * fScaleFactor,
                                 (kColor.b + 0.10000000149011612) * fScaleFactor);
            }
        }
        kColor *= fScale;
        DAT_011fa0c0 = NiColorA(kColor.r, kColor.g, kColor.b, 1.0f);
    }

    float fV = pData->fC4;
    if (!DAT_011f941e && 1.0 < fV)
        fV = 1.0f;
    NiColor kColor = pData->m_kDeepColor * fV * fScale * apWater->GetD0();
    if (bF4)
    {
        if (fScale < 1.0f)
            kColor = DAT_011f4998;
    }
    else if (DAT_011f941e && !DAT_011f9427)
    {
        kColor *= DAT_011f9190;
    }
    float fAlpha = apWater->fD4;
    unsigned short usId = (unsigned short)DAT_011f91e4;
    if (usId >= 0x154 && usId <= 0x177 && pShader)
        kColor *= pShader->GetSpecularLODFade();
    DAT_011fa0d0[uiIndex] = NiColorA(kColor.r, kColor.g, kColor.b, fAlpha);
    if (bF4)
    {
        NiPoint3 kE0;
    memcpy(&kE0, &pData->kE0, sizeof(kE0));
        DAT_011fa1f0[uiIndex] = NiColorA(kE0.x, 0.0f, 0.0f, 1.0f);
    }
    DAT_011f91a6 = bF4;
    DAT_011fa070[uiIndex] = bF4 ? 2 : 1;
}

namespace fnv_00b6f540 {
struct CloningProcess
{
    void __dflt_ctor_closure();
    void* __vecDelDtor(unsigned int);
    void* m_pCloneMap;
    void* m_pProcessMap;
    int m_eCloneCopyMode;
    char m_bExactType;
    char _pad_d[3];
};
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 622
typedef char _sizecheck_NiCloningProcess[sizeof(CloningProcess) == 16 ? 1 : -1];
#endif
#line 623
struct FUN_00b6f540_shell : public BSShaderLightingProperty
{
    void CopyShaderLightingProperty(BSShaderLightingProperty*, CloningProcess*);
};

struct _Helper_00ba8b10
{
    void BSShaderProperty_CopyMembers(char*, void*);
};

struct _RCObj
{
    virtual void _v0();
    virtual void _dtor();
};

struct _Vec4
{
    int x;
    int y;
    int z;
    int w;
};

// @fnv 0x00b6f540
void FUN_00b6f540_shell::CopyShaderLightingProperty(BSShaderLightingProperty* pDest, CloningProcess* arCloneData)
{
    reinterpret_cast<_Helper_00ba8b10*>(this)->BSShaderProperty_CopyMembers(reinterpret_cast<char*>(pDest),
                                                            static_cast<void*>(arCloneData));

    _RCObj* oldVal = *reinterpret_cast<_RCObj**>(reinterpret_cast<char*>(pDest) + 0x60);
    if (oldVal != *reinterpret_cast<_RCObj**>(reinterpret_cast<char*>(this) + 0x60))
    {
        if (oldVal)
        {
            if (InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<char*>(oldVal) + 4)) == 0)
                oldVal->_dtor();
        }
        _RCObj* newVal = *reinterpret_cast<_RCObj**>(reinterpret_cast<char*>(this) + 0x60);
        *reinterpret_cast<_RCObj**>(reinterpret_cast<char*>(pDest) + 0x60) = newVal;
        if (newVal)
            InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<char*>(newVal) + 4));
    }

    int val = *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x6c);
    *reinterpret_cast<int*>(reinterpret_cast<char*>(pDest) + 0x6c) = val;

    *reinterpret_cast<_Vec4*>(reinterpret_cast<char*>(pDest) + 0x70) =
        *reinterpret_cast<_Vec4*>(reinterpret_cast<char*>(this) + 0x70);
}
}  // namespace fnv_00b6f540

struct RefObject
{
    virtual void Unk0();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount()
    {
        if (InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};

struct SmartPtr
{
    RefObject* m_pObject;
    void Release()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
            m_pObject = 0;
        }
    }
    ~SmartPtr()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
};

extern MemoryManager g_memoryManager;

struct MyArray
{
    void* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usGrowBy;
    ~MyArray()
    {
        if (m_pBase)
        {
            g_memoryManager.Deallocate(m_pBase);
        }
        m_pBase = 0;
        m_usGrowBy = 0;
        m_usMaxSize = 0;
    }
};

extern void __fastcall FUN_00baa0e0(void*);

struct __declspec(novtable) Base_00b6fd30
{
    virtual void VTableAnchor();
    char pad[0x5c];
    ~Base_00b6fd30()
    {
        FUN_00baa0e0(this);
    }
};

struct FUN_00b6fd30 : Base_00b6fd30
{
    SmartPtr m_pReferencedObject;
    MyArray m_kArray;
    virtual ~FUN_00b6fd30();
};

// Destructor that releases the smart pointer member, decrementing its reference count and clearing the pointer.
// @fnv 0x00b6fd30
// pdb: BSShaderNoLightingProperty::~BSShaderNoLightingProperty | BSShaderNoLightingProperty.obj | retail, object-file run extension, low
FUN_00b6fd30::~FUN_00b6fd30()
{
    m_pReferencedObject.Release();
}

bool __stdcall BSShaderTextureSet_IsEqual(void* p);
// @fnv 0x00b70270
// src: XBOX_PDB 0x00b70270
// pdb: BSShaderLightingProperty::IsEqual | BSShaderLightingProperty.obj | retail, upstream name already matches, high
// pdb params: pkObject
bool __stdcall BSShaderLightingProperty_IsEqual(void* pkObject)
{
    if (BSShaderTextureSet_IsEqual(pkObject))
        return true;
    return false;
}

struct FUN_00b70600_flags
{
    char pad[0x30];
    unsigned char flags;
};

struct FUN_00b70600_node
{
    FUN_00b70600_node* next;
    int pad;
    ShadowSceneLight* data;
};
struct FUN_00b70600_list
{
    char pad[0x60];
    FUN_00b70600_node* head;
};

// @fnv 0x00b70600
// src: COMMUNITY 0x00b70600
// pdb: BSShaderLightingProperty::GetFirstActiveNonShadowLight | BSShaderLightingProperty.obj | debug, upstream name already matches, high
// pdb params: aitIter
// pdb locals: psslight
ShadowSceneLight* __fastcall BSShaderLightingProperty_GetFirstActiveNonShadowLight(FUN_00b70600_list* self, int unused, FUN_00b70600_node** it)
{
    FUN_00b70600_node* n = self->head;
    *it = n;
    if (!n)
        return 0;
    *it = n->next;
    ShadowSceneLight* o = n->data;
    while (*it && o)
    {
        if (o->usFrustumCull != 0xff && !(reinterpret_cast<FUN_00b70600_flags*>(o->spLight.m_pObject)->flags & 1) && o->bCastShadow != 1)
            break;
        FUN_00b70600_node* c = *it;
        *it = c->next;
        o = c->data;
    }
    if (o && (o->usFrustumCull == 0xff || (reinterpret_cast<FUN_00b70600_flags*>(o->spLight.m_pObject)->flags & 1) || o->bCastShadow == 1))
        o = 0;
    return o;
}

struct FUN_00b70790_flags
{
    char pad[0x30];
    unsigned char flags;
};

struct FUN_00b70790_node
{
    FUN_00b70790_node* next;
    int pad;
    ShadowSceneLight* item;
};
// @fnv 0x00b70790
unsigned short BSShaderLightingProperty::GetNumberOfActiveLights()
{
    unsigned short n = 0;
    FUN_00b70790_node* it;
    std::memcpy(&it, lLightList, sizeof(it));
    while (it)
    {
        FUN_00b70790_node* cur = it;
        ShadowSceneLight*& r = cur->item;
        it = it->next;
        ShadowSceneLight* l = r;
        if (l && l->usFrustumCull != 0xff && !(reinterpret_cast<FUN_00b70790_flags*>(l->spLight.m_pObject)->flags & 1))
            ++n;
    }
    return n;
}


extern NiGeometry** DAT_011f91e0;
struct FUN_00b71360_water
{
    char pad[0xf4];
    bool flag;
};
struct FUN_00b71360_inner
{
    char pad[0x68];
    int type;
};

void __cdecl UpdateWaterTint(unsigned int, FUN_00b71360_water*, float);
void __cdecl ApplyWaterLighting(unsigned int, FUN_00b71360_water*, float);
void __cdecl SetLightColor(unsigned int, FUN_00b71360_water*, float);
// @fnv 0x00b71360
// src: COMMUNITY 0x00b71360
// pdb: BSShaderLightingProperty::SetLight | BSShaderLightingProperty.obj | debug, upstream name already matches, high
// pdb params: auiLightIndex, apLight, afForcedDarkness
void __cdecl BSShaderLightingProperty_SetLight(unsigned int auiLightIndex, FUN_00b71360_water* apLight, float afForcedDarkness)
{
    NiGeometry* g = *DAT_011f91e0;
    if (reinterpret_cast<FUN_00b71360_inner*>(g->m_spShader)->type == 0x11)
    {
        if (apLight->flag)
            SetLightColor(auiLightIndex, apLight, afForcedDarkness);
        else
            ApplyWaterLighting(auiLightIndex, apLight, afForcedDarkness);
    }
    else
    {
        UpdateWaterTint(auiLightIndex, apLight, afForcedDarkness);
    }
}

const NiRTTI BSShaderLightingProperty::ms_RTTI("BSShaderLightingProperty", &BSShaderProperty::ms_RTTI);

// @fnv 0x00b71440
const NiRTTI* BSShaderLightingProperty::GetRTTI() const
{
    return &ms_RTTI;
}

extern int DAT_010ae7b0;
void __fastcall FUN_00baa0e0(void*);
// @fnv 0x00b71760
// pdb: BSShaderLightingProperty::`scalar deleting destructor' | BSShaderLightingProperty.obj | retail, object-file run extension, low
BSShaderLightingProperty* __fastcall DestroyShaderLightingProperty(BSShaderLightingProperty* self, int edx,
                                                                   unsigned int flags)
{
    BSShaderLightingProperty* list = (BSShaderLightingProperty*)((char*)self + 0x60);
    *(int**)self = &DAT_010ae7b0;
    list->ClearLights();
    list->ClearLights();
    FUN_00baa0e0(self);
    if (flags & 1)
        NiMemObject::operator delete(self, sizeof(*self));
    return self;
}

namespace fnv_00b71800 {
struct _Helper_00ba8b10
{
    void BSShaderProperty_CopyMembers(char*, void*);
};

struct FUN_00ba8e50
{
    static void* operator new(unsigned int size) { return BSFadeNode::operator new(size); }
    FUN_00ba8e50();
    virtual void vf();
    char p0[0x18];
    int f1c;
    char p1[0x40];
    int l0, l4, l8;
    float f6c;
    int f70;
    char f74;
    char p2[3];
    int f78;
};
struct NewObj : FUN_00ba8e50
{
    NewObj();
    virtual void vf();
};
NewObj::NewObj()
{
    int* q = &l0;
    q[2] = 0;
    q[0] = 0;
    q[1] = 0;
    reinterpret_cast<BSShaderLightingProperty*>(q)->ClearLights();
    f6c = 1.0f;
    f70 = 0;
    f74 = 0;
    f1c = 1;
    f78 = 0;
}
struct Owner;
typedef void(__thiscall* OwnerFn)(Owner*, void*);

// @fnv 0x00b71800
// src: XBOX_PDB 0x00b71800
// pdb: BSShaderLightingProperty::CreateClone | BSShaderLightingProperty.obj | retail, upstream name already matches, high
// pdb params: arCloneData
// pdb locals: pprop
NewObj* __fastcall BSShaderLightingProperty_CreateClone(_Helper_00ba8b10* self, int unused, void* arg)
{
    NewObj* o = new NewObj;
    self->BSShaderProperty_CopyMembers(reinterpret_cast<char*>(o), arg);
    (*reinterpret_cast<OwnerFn**>(self))[0xc8 / 4](reinterpret_cast<Owner*>(self), o);
    return o;
}
}  // namespace fnv_00b71800


struct FUN_00b71720
{
    static void* operator new(unsigned int size) { return BSFadeNode::operator new(size); }
    FUN_00b71720();
    virtual void vf();
    char p0[0x18];
    int f1c;
    char p1[0x38];
    int f58;
    char p2[0x20];
    int f7c;
    char p3[0x54];
};
struct NewObj : FUN_00b71720
{
    NewObj();
    virtual void vf();
};
NewObj::NewObj()
{
    f7c = 0;
    f58 = 0x10;
    f1c = 3;
}
struct SelfStub
{
    void BSShaderLightingProperty_CopyMembers(NewObj*, int);
};

// Allocates a NewObj, passes it with arg to FUN_00b702b0, and returns the new object.
// @fnv 0x00bb4140
// src: XBOX_PDB 0x00bb4140
// pdb: GeometryDecalShaderProperty::CreateClone | GeometryDecalShaderProperty.obj | retail, upstream name already matches, high
// pdb params: arCloneData
// pdb locals: pprop
NewObj* __fastcall GeometryDecalShaderProperty_CreateClone(SelfStub* self, int unused, int aiValue)
{
    NewObj* o = new NewObj;
    self->BSShaderLightingProperty_CopyMembers(o, aiValue);
    return o;
}

// The register before these pairs is reserved for the light counts and material data.
// @fnv 0x00bb95b0
// src: COMMUNITY 0x00bb95b0
void __cdecl Lighting30Shader_SetLightColor(unsigned int index, NiColorA color)
{
    Lighting30::LightColor(index) = {color.r, color.g, color.b, color.a};
}

// @fnv 0x00bb95e0
// src: COMMUNITY 0x00bb95e0
// pdb: Lighting30Shader::SetLight | Lighting30Shader.obj | retail, upstream name already matches, high
// pdb params: aiOffset, akData, akColor
void __cdecl Lighting30Shader_SetLight(unsigned int index, NiColorA data, NiColorA color)
{
    Lighting30::LightPosition(index) = {data.r, data.g, data.b, data.a};
    Lighting30Shader_SetLightColor(index, color);
}




static inline ShadowSceneLight* GetNext_b70700(NiTListItem<ShadowSceneLight*>*& kPos)
{
    if (kPos == 0)
        return 0;
    ShadowSceneLight*& element = kPos->m_element;
    kPos = kPos->m_pkNext;
    return element;
}

static inline bool Skip_b70700(ShadowSceneLight* p)
{
    char* l = reinterpret_cast<char*>(p);
    return *reinterpret_cast<unsigned short*>(l + 0x110) == 0xff ||
           (*reinterpret_cast<unsigned int*>(*reinterpret_cast<char**>(l + 0xf8) + 0x30) & 1) ||
           *reinterpret_cast<bool*>(l + 0xec) == true;
}

// @fnv 0x00b70700
// src: COMMUNITY 0x00b70700
// pdb: BSShaderLightingProperty::GetNextActiveNonShadowLight | BSShaderLightingProperty.obj | debug, upstream name already matches, high
// pdb params: aitIter
// pdb locals: psslight
ShadowSceneLight* __stdcall BSShaderLightingProperty_GetNextActiveNonShadowLight(NiTListItem<ShadowSceneLight*>*& aitIter)
{
    ShadowSceneLight* p = 0;
    if (aitIter)
    {
        p = GetNext_b70700(aitIter);
        while (p && aitIter && Skip_b70700(p))
            p = GetNext_b70700(aitIter);
        if (p && Skip_b70700(p))
            return 0;
    }
    return p;
}

namespace fnv_00b71130 {
struct LColor
{
    float r, g, b;
};
struct LMat
{
    char pad0[0x8c];
    LColor kAmbient;
    char pad98[0xc4 - 0x98];
    float fScale;
    char padc8[0xd4 - 0xc8];
    LColor kColor;
    LColor kOther;
};
struct LProp
{
    char pad0[0xd0];
    float fMult;
    float fAlpha;
    char padd8[0xf8 - 0xd8];
    LMat* pMatrix;
};
float BSMIN(float, float);
extern bool _DAT_011F941E;

// @fnv 0x00b71130
// pdb: BSShaderLightingProperty::SetPointLight3x | BSShaderLightingProperty.obj | debug, call graph, medium
// pdb params: auiLightIndex, apLight, afForcedDarkness
// pdb locals: pos, ptlight, kdata, lightradius, kcolor, klcolor, fdimmer
void SetLightColor(unsigned int uiLightIndex, LProp* pLightProp, float fIntensity)
{
    if (uiLightIndex >= 20)
        return;
    if (!pLightProp)
    {
        Lighting30Shader_SetLightColor(uiLightIndex, DAT_011a9bd0);
        return;
    }
    LMat* pMatrix = pLightProp->pMatrix;
    LColor kAmb = pMatrix->kAmbient;
    LColor kOther = pMatrix->kOther;
    NiColorA kA(kAmb.r, kAmb.g, kAmb.b, kOther.r);
    NiColorA kB;
    if (fIntensity < 1.0f)
    {
        kB = DAT_011a9bd0;
    }
    else
    {
        float fScale = pMatrix->fScale;
        if (!_DAT_011F941E)
            fScale = BSMIN(1.0f, fScale);
        fScale = fScale * fIntensity;
        fScale = fScale * pLightProp->fMult;
        LColor kC = pMatrix->kColor;
        kB.r = kC.r * fScale;
        kB.g = kC.g * fScale;
        kB.b = kC.b * fScale;
    }
    kB.a = pLightProp->fAlpha;
    Lighting30Shader_SetLight(uiLightIndex, kA, kB);
}
}  // namespace fnv_00b71130

typedef NiTPointerListBase<NiTPointerAllocator<unsigned int>, char*> CharPtrList;
typedef NiTAbstractPoolAllocator<unsigned int>::AllocNode PoolNode;
extern RecursiveSpinLock g_011c5f80;

struct LightingElem
{
    unsigned char pad[0xec];
    bool bFlag;
    void ShadowSceneLight_RemoveTriGeom(void* apTriGeom, int akIterator);
};
struct LItem
{
    LItem* m_pkNext;
    LItem* m_pkPrev;
    LightingElem* m_element;
};
struct LList
{
    LItem* m_pkHead;
    LItem* m_pkTail;
    unsigned int m_uiCount;
    void RemoveItem(LItem* cur);
};
static inline void FreeNode(LItem* item)
{
    g_011c5f80.Lock(0);
    item->m_pkPrev = 0;
    item->m_pkNext = (LItem*)NiTAbstractPoolAllocator<unsigned int>::ms_pkFreeMem;
    NiTAbstractPoolAllocator<unsigned int>::ms_pkFreeMem = (PoolNode*)item;
    if (--DAT_011c5f84 == 0)
        g_011c5f80.m_uiOwningThreadID = 0;
}
__forceinline void LList::RemoveItem(LItem* cur)
{
    if (cur == m_pkHead)
    {
        LItem* head = m_pkHead;
        m_pkHead = head->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;
        head->m_element = 0;
        FreeNode(head);
        m_uiCount--;
    }
    else if (cur == m_pkTail)
    {
        ((CharPtrList*)this)->RemoveTail();
    }
    else
    {
        LItem* prev = cur->m_pkPrev;
        LItem* next = cur->m_pkNext;
        if (prev)
            prev->m_pkNext = next;
        if (next)
            next->m_pkPrev = prev;
        cur->m_element = 0;
        FreeNode(cur);
        m_uiCount--;
    }
}

struct FUN_00b71600_S
{
    unsigned char pad0[0x38];
    int iField38;
    unsigned char pad3c[0x24];
    LList kList;
    unsigned char pad6c[8];
    bool bField74;
    unsigned char pad75[3];
    LItem* pkPos;
    void RemoveItemsAfterPos(void* arg);
};

// Removes every list item after pkPos, calls FUN_00ba01a0 on each element, resets iField38 when bFlag is set, then removes pkPos itself.
// @fnv 0x00b71600
// pdb: BSShaderLightingProperty::RemoveFencedLights | BSShaderLightingProperty.obj | retail, call graph, low
// pdb params: apGeometry
// pdb locals: kiter, kpreviter, plight
void FUN_00b71600_S::RemoveItemsAfterPos(void* arg)
{
    if (pkPos != kList.m_pkTail)
    {
        bField74 = true;
        LItem* it = pkPos->m_pkNext;
        while (it)
        {
            LItem* cur = it;
            LightingElem* elem = it->m_element;
            it = it->m_pkNext;
            kList.RemoveItem(cur);
            elem->ShadowSceneLight_RemoveTriGeom(arg, 0);
            if (elem->bFlag)
                iField38 = 0;
        }
    }
    ((CharPtrList*)&kList)->RemovePos(*(void**)&pkPos);
    pkPos = 0;
}

class B6FC20BinaryStream
{
  public:
    void* m_ppVirtualMethodTable;
    unsigned int m_uiStreamFlags;
    unsigned int(__cdecl* m_pfnRead)(B6FC20BinaryStream*, void*, unsigned int, unsigned int*, unsigned int);
    unsigned int(__cdecl* m_pfnWrite)(B6FC20BinaryStream*, const void*, unsigned int, unsigned int*, unsigned int);

    unsigned int BinaryWrite(const void* p, unsigned int n, unsigned int* sizes, unsigned int count)
    {
        unsigned int written = m_pfnWrite(this, p, n, sizes, count);
        m_uiStreamFlags += written;
        return written;
    }
    unsigned int Write(const void* p, unsigned int n)
    {
        unsigned int size = n;
        return BinaryWrite(p, n, &size, 1);
    }
};

class B6FC20Stream
{
  public:
    int unk000;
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
    int unk030;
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
    int unk0AC;
    int unk0B0;
    int unk0B4;
    int unk0B8;
    int unk0BC;
    int unk0C0;
    int unk0C4;
    int unk0C8;
    int unk0CC;
    int unk0D0;
    int unk0D4;
    int unk0D8;
    int unk0DC;
    int unk0E0;
    int unk0E4;
    int unk0E8;
    int unk0EC;
    int unk0F0;
    int unk0F4;
    int unk0F8;
    int unk0FC;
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
    B6FC20BinaryStream* m_pBackingStream;

    void SaveCString(const char* pcString);
};

template <class T> inline void B6FC20SaveBinary(B6FC20Stream& kStream, const T& value)
{
    kStream.m_pBackingStream->Write(&value, sizeof(T));
}



class B6FC20Base
{
  public:
    int unk000;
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
    int unk030;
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

    void BSShaderProperty_SaveBinary(B6FC20Stream& kStream);
};

class B6FC20Object : public B6FC20Base
{
  public:
    const char* m_pcName;
    int unk68;
    unsigned int m_uiType;
    NiColorA m_kFogTint;

    void BSShaderNoLightingProperty_SaveBinary(B6FC20Stream& kStream);
};

// SaveBinary
// Serializes the base data, type, name string and color to the given stream.
// @fnv 0x00b6fc20
// src: XBOX_RETAIL_PDB 0x00b6fc20
// pdb: BSShaderNoLightingProperty::SaveBinary | BSShaderNoLightingProperty.obj | retail, object-file gap fill, high
// pdb params: kStream
void B6FC20Object::BSShaderNoLightingProperty_SaveBinary(B6FC20Stream& kStream)
{
    BSShaderProperty_SaveBinary(kStream);
    B6FC20SaveBinary(kStream, m_uiType);
    kStream.SaveCString(m_pcName);
    B6FC20SaveBinary(kStream, m_kFogTint);
}

const char* __cdecl BSUtilities_GetTextureName(void* texture);

const NiRTTI BSShaderNoLightingProperty::ms_RTTI("BSShaderNoLightingProperty", &BSShaderProperty::ms_RTTI);

// @fnv 0x00b6fd00
const NiRTTI* BSShaderNoLightingProperty::GetRTTI() const
{
    return &ms_RTTI;
}

// @fnv 0x00b6ff20
void BSShaderNoLightingProperty::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSShaderProperty::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    NiTexture* texture = spBaseMap.m_pObject;
    const char* name = BSUtilities_GetTextureName(texture);
    AppendViewerString(*strings, name ? NiGetViewerString_00a7d5e0("base texture", name)
                                      : NiGetViewerString_00a7d5a0("base texture", texture));
    if (ulFlags[0] & 0x40) {
        AppendViewerString(*strings, NiGetViewerString_00a7d550("falloff start angle", FalloffData));
        AppendViewerString(*strings, NiGetViewerString_00a7d550("falloff stop angle", fFalloffStopAngle));
        AppendViewerString(*strings, NiGetViewerString_00a7d550("falloff start opacity", fFalloffStartOpacity));
        AppendViewerString(*strings, NiGetViewerString_00a7d550("falloff stop opacity", fFalloffStopOpacity));
    }
}

struct C4
{
    unsigned int r, g, b, a;
};
extern const float DAT_01017d00;
// Clears DAT_011fa070 from idx to 7 and copies the default color into slots i+18 and DAT_011a9bd0's color into slots i.
// @fnv 0x00b704c0
// pdb: BSShaderLightingProperty::ResetLights | BSShaderLightingProperty.obj | debug, call graph, medium
// pdb params: aiStartIndex
// pdb locals: i
__declspec(dllexport) inline void __cdecl ResetColorSlots(int aiStartIndex)
{
    static NiColorA kDef(DAT_01017d00, 0.0f, 0.0f, 0.0f);
    for (int iIndex = aiStartIndex; iIndex < 8; iIndex++)
    {
        DAT_011fa070[iIndex] = 0;
        ((C4&)DAT_011fa0d0[iIndex + 18]).r = ((C4&)kDef).r;
        ((C4&)DAT_011fa0d0[iIndex]).r = ((C4&)DAT_011a9bd0).r;
        ((C4&)DAT_011fa0d0[iIndex]).g = ((C4&)DAT_011a9bd0).g;
        ((C4&)DAT_011fa0d0[iIndex + 18]).g = ((C4&)kDef).g;
        ((C4&)DAT_011fa0d0[iIndex + 18]).b = ((C4&)kDef).b;
        ((C4&)DAT_011fa0d0[iIndex]).b = ((C4&)DAT_011a9bd0).b;
        ((C4&)DAT_011fa0d0[iIndex + 18]).a = ((C4&)kDef).a;
        ((C4&)DAT_011fa0d0[iIndex]).a = ((C4&)DAT_011a9bd0).a;
    }
}

// @fnv 0x00b71450
void BSShaderLightingProperty::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSShaderProperty::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    // The Win32 list stores head, tail, then its 32-bit count at +0x68.
    unsigned count;
    std::memcpy(&count, lLightList + 8, sizeof(count));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("number of lights", static_cast<unsigned short>(count)));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("active lights", GetNumberOfActiveLights()));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("Reference ID", uiReferenceID));
}

struct GeometryState;
struct AlphaPropertyData
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    float alpha;
};
struct GeometryProperties
{
    GeometryState* state;
    unsigned int unk04;
    AlphaPropertyData* alphaProperty;
};
struct GeometryData
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned char skinMode;
};
struct GeometryState
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned char flags;
};

struct RenderPassEntry_b6f5c0
{
    unsigned int unk00;
    unsigned short unk04;
    unsigned char mode;
};
class BSShaderProperty__RenderPassArray
{
  public:
    unsigned int unk00;
    RenderPassEntry_b6f5c0** passes;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int count;
    void Add(NiGeometry*, unsigned short, bool, unsigned char, ShadowSceneLight*, ShadowSceneLight*, ShadowSceneLight*,
             ShadowSceneLight*);
};
struct FUN_00ba8ab0_shell
{
    void BSShaderProperty_SetAlpha(float);
};
struct Fake_FUN_004a2020
{
    bool GetFlag(unsigned int) const;
};
extern const char g_01202560;
struct PassRenderer
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int mode;
};
class RenderProperty : public BSShaderProperty
{
  public:
    void* texture;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6C;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7C;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8C;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9C;
    unsigned int unkA0;
    unsigned int unkA4;
    unsigned int unkA8;
    unsigned int unkAC;
    unsigned int unkB0;
    unsigned int unkB4;
    unsigned int unkB8;
    unsigned int unkBC;
    unsigned int unkC0;
    unsigned int unkC4;
    unsigned int unkC8;
    unsigned int unkCC;
    unsigned int unkD0;
    unsigned int unkD4;
    unsigned int unkD8;
    unsigned int unkDC;
    unsigned int unkE0;
    unsigned int unkE4;
    unsigned int unkE8;
    unsigned int unkEC;
    unsigned int unkF0;
    unsigned int unkF4;
    unsigned int unkF8;
    unsigned int unkFC;
    unsigned int unk100;
    unsigned int unk104;
    unsigned int unk108;
    unsigned int unk10C;
    unsigned int unk110;
    unsigned int variant;
    void FUN_00ba95e0(bool);
    bool GetFlag(unsigned int index) const
    {
        return ((const Fake_FUN_004a2020*)this)->GetFlag(index);
    }
    BSShaderProperty__RenderPassArray* BuildRenderPassList(NiGeometry* geometry, int state, unsigned int unused,
                                                           int type, PassRenderer* renderer, unsigned int unused2);
};
// Selects a shader index from geometry type, texture and flags, adds a render pass, sets its mode, and caches the state in iLastRenderPassState.
// @fnv 0x00b6f5c0
// pdb: BSShaderNoLightingProperty::GetRenderPasses | BSShaderNoLightingProperty.obj | debug, object-file run extension, low
// pdb params: apGeom, aiEnabledPasses, asCount, auiRenderMode, apAccumulator, abUpdateList
// pdb locals: balpha, ppropertyState, idebugPasses, pmatprop, fnewAlpha, ambPass, ppass, pparticles, bvertexcolors, bfalloff
BSShaderProperty__RenderPassArray* RenderProperty::BuildRenderPassList(NiGeometry* geometry, int state,
                                                                       unsigned int unused, int type,
                                                                       PassRenderer* renderer, unsigned int unused2)
{
    GeometryProperties* properties = reinterpret_cast<GeometryProperties*>(&geometry->m_PropertyState);
    int fullState = (type << 8) | state;
    state = fullState;
    bool special = false;
    if (type == 7)
        return 0;
    if (properties)
    {
        float alpha;
        if (properties->alphaProperty)
            alpha = properties->alphaProperty->alpha * fFadeAlpha;
        else
            alpha = fFadeAlpha;
        ((FUN_00ba8ab0_shell*)this)->BSShaderProperty_SetAlpha(alpha);
    }
    if (iLastRenderPassState == fullState)
        return (BSShaderProperty__RenderPassArray*)pRenderPassList;

    FUN_00ba95e0(true);
    ((BSShaderProperty__RenderPassArray*)pRenderPassList)->count = 0;
    unsigned int shader;
    bool isSkin = false;
    if (geometry)
        isSkin = (static_cast<const NiObject*>(geometry)->GetRTTI() == reinterpret_cast<const NiRTTI*>(&g_01202560));
    if (isSkin)
    {
        shader = reinterpret_cast<GeometryData*>(geometry->m_spModelData.m_pObject)->skinMode > 0 ? 87 : 86;
    }
    else if (geometry->IsParticlesGeom())
    {
        if (reinterpret_cast<GeometryData*>(geometry->m_spModelData.m_pObject)->skinMode > 0)
            shader = GetFlag(51) ? 85 : 83;
        else
            shader = GetFlag(51) ? 84 : 82;
    }
    else
    {
        bool flag = (ulFlags[1] & 0x20) > 0;
        if ((ulFlags[0] & 0x40) > 0)
        {
            if (texture != 0)
            {
                if (!GetFlag(3) && !flag)
                    shader = GetFlag(1) ? 78 : 74;
                else
                    shader = GetFlag(1) ? 80 : 76;
            }
            else
            {
                if (flag)
                    shader = GetFlag(1) ? 79 : 75;
                else
                    shader = GetFlag(1) ? 81 : 77;
            }
            special = true;
        }
        else
        {
            if (texture != 0)
            {
                if (!GetFlag(3) && !flag)
                    shader = GetFlag(1) ? 70 : 66;
                else
                    shader = GetFlag(1) ? 72 : 68;
            }
            else
            {
                if (flag)
                    shader = GetFlag(1) ? 71 : 67;
                else
                    shader = GetFlag(1) ? 73 : 69;
            }
        }
    }
    ((BSShaderProperty__RenderPassArray*)pRenderPassList)->Add(geometry, (unsigned short)shader, true, 0, 0, 0, 0, 0);
    RenderPassEntry_b6f5c0* pass = ((BSShaderProperty__RenderPassArray*)pRenderPassList)->passes[((BSShaderProperty__RenderPassArray*)pRenderPassList)->count - 1];
    bool alphaBlend = (reinterpret_cast<GeometryProperties*>(&geometry->m_PropertyState)->state->flags & 1) != 0;
    if (!alphaBlend && (renderer->mode == 2 || (ulFlags[1] & 4) > 0 || GetFlag(33)))
        pass->mode = 10;
    else if ((ulFlags[0] & 0x04000000) > 0)
        pass->mode = 4;
    else if ((ulFlags[0] & 0x08000000) > 0)
        pass->mode = 5;
    else if (iShaderPropertyType == 17 && variant == 8)
        pass->mode = 3;
    else if (fAlpha < 1.0f || alphaBlend || geometry->IsParticlesGeom() || special)
        pass->mode = 1;
    iLastRenderPassState = state;
    return (BSShaderProperty__RenderPassArray*)pRenderPassList;
}

void BSShaderProperty_LoadBinary();
// @fnv 0x00b70260
// src: XBOX_PDB 0x00b70260
// pdb: BSShaderLightingProperty::LoadBinary | BSShaderLightingProperty.obj | debug, upstream name already matches, high
// pdb params: kStream
void BSShaderLightingProperty_LoadBinary()
{
    BSShaderProperty_LoadBinary();
}

struct FUN_00b704b0_t
{
    unsigned short get68();
};
// @fnv 0x00b704b0
unsigned short FUN_00b704b0_t::get68()
{
    return *(unsigned short*)((char*)this + 0x68);
}


struct GeometryQueries : NiGeometry
{
    bool IsExactKindOf(const NiRTTI* type) const { return GetRTTI() == type; }
};

extern NiRTTI DAT_01202560;

class S00b700d0_Alpha : public NiProperty
{
  public:
    static void* operator new(unsigned int);
    static void operator delete(void*, unsigned int);
    S00b700d0_Alpha();
    void NiAlphaProperty_SetAlphaBlending(bool);
    void FUN_004393c0(bool);
    void NiAlphaProperty_SetDestBlendMode(int);
    void NiAlphaProperty_SetTestMode(unsigned int);

    unsigned short m_usFlags;
    unsigned char m_ucAlphaThreshold;
    unsigned char m_ucPad1B;
};

struct S00b700d0_Data
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    unsigned short usFlags;
    unsigned char ucThreshold;
    unsigned char ucPad1B;
};

struct S00b700d0_B8;
struct S00b700d0_B8Ptr
{
    S00b700d0_B8* m_p;
    S00b700d0_B8* operator->() const
    {
        return m_p;
    }
};
struct S00b700d0_B8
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
    void* ptr28;
};



class S00b700d0_Shader : public BSShaderProperty
{
  public:
    static __forceinline void SetBit(unsigned long& bits, int& cache, unsigned int flag)
    {
        if (!(bits & flag))
            cache = 0;
        bits |= flag;
    }
    bool ApplyAlphaProperty(NiGeometry* pGeom);
};

// Sets shader flags, checks geometry kind and data flags, then creates and applies an S00b700d0_Alpha property from pData fields.
// @fnv 0x00b700d0
// pdb: BSShaderNoLightingProperty::SetupGeometry | BSShaderNoLightingProperty.obj | retail, object-file run extension, low
// pdb params: apGeometry
// pdb locals: pniagd, pbsagd, palpha, plocalalpha
bool S00b700d0_Shader::ApplyAlphaProperty(NiGeometry* apGeom)
{
    void* ptr28 = reinterpret_cast<S00b700d0_B8Ptr&>(apGeom->m_spModelData)->ptr28;
    if (ptr28 && !((ulFlags[1] & 0x20) > 0))
    {
        SetBit(ulFlags[1], iLastRenderPassState, 0x20);
    }
    if (apGeom->m_spSkinInstance.m_pObject)
    {
        SetBit(ulFlags[0], iLastRenderPassState, 2);
    }
    if (!apGeom->IsParticlesGeom())
    {
        return true;
    }
    bool bExactKind = ((GeometryQueries*)apGeom)->IsExactKindOf(&DAT_01202560);
    if (bExactKind)
    {
        return true;
    }
    S00b700d0_Data* pData = reinterpret_cast<S00b700d0_Data*>(apGeom->m_PropertyState.m_aspProps[0]);
    if (!pData)
    {
        return true;
    }
    if ((pData->usFlags & 0x1E) != 0xC || (pData->usFlags & 0x1E0))
    {
        return true;
    }
    NiProperty* pProp = static_cast<NiAVObject*>(apGeom)->GetProperty(0u);
    if (pProp)
    {
        apGeom->RemoveProperty(0);
    }
    S00b700d0_Alpha* pAlpha = new S00b700d0_Alpha;
    pAlpha->NiAlphaProperty_SetAlphaBlending(pData->usFlags & 1);
    pAlpha->FUN_004393c0((pData->usFlags >> 9) & 1);
    pAlpha->NiAlphaProperty_SetDestBlendMode((pData->usFlags >> 5) & 0xF);
    pAlpha->m_usFlags &= 0xFFE1;
    pAlpha->NiAlphaProperty_SetTestMode((pData->usFlags >> 10) & 7);
    pAlpha->m_ucAlphaThreshold = pData->ucThreshold;
    apGeom->AttachProperty(reinterpret_cast<NiAlphaProperty*>(pAlpha));
    apGeom->UpdateProperties();
    SetBit(ulFlags[1], iLastRenderPassState, 0x80000);
    return true;
}





typedef void* NiTListIterator;

class ShadowSceneLightList
{
  public:
    NiTListItem<ShadowSceneLight*>* m_pkHead;
    NiTListItem<ShadowSceneLight*>* m_pkTail;

    NiTListIterator GetHeadPos() const
    {
        return m_pkHead;
    }
    ShadowSceneLight* GetNext(NiTListIterator& kPos) const
    {
        ShadowSceneLight* const& element = ((NiTListItem<ShadowSceneLight*>*)kPos)->m_element;
        kPos = ((NiTListItem<ShadowSceneLight*>*)kPos)->m_pkNext;
        return element;
    }
};

class LightSortOwner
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
    int unk30;
    int unk34;
    int iLastRenderPassState;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    ShadowSceneLightList m_kShadowSceneLights;
    void SortShadowSceneLights(int aiMemoryContext);
};

// Reorders m_kShadowSceneLights by ComputeFade's result and resets iLastRenderPassState to 0 if any node moves.
// @fnv 0x00b70390
void LightSortOwner::SortShadowSceneLights(int aiMemoryContext)
{
    NiTListIterator kIter = m_kShadowSceneLights.GetHeadPos();
    bool bChanged = false;
    while (kIter)
    {
        NiTListItem<ShadowSceneLight*>* pkNode = (NiTListItem<ShadowSceneLight*>*)kIter;
        ShadowSceneLight* pkLight = m_kShadowSceneLights.GetNext(kIter);
        NiTListIterator kTestIter = m_kShadowSceneLights.GetHeadPos();
        float fKey = pkLight->GetLuminanceToBound(aiMemoryContext);
        while (kTestIter != pkNode && kTestIter)
        {
            NiTListItem<ShadowSceneLight*>* pkTest = (NiTListItem<ShadowSceneLight*>*)kTestIter;
            if (fKey < m_kShadowSceneLights.GetNext(kTestIter)->GetLuminanceToBound(aiMemoryContext))
            {
                if (pkNode != pkTest)
                {
                    if (m_kShadowSceneLights.m_pkHead == pkNode)
                        m_kShadowSceneLights.m_pkHead = pkNode->m_pkNext;
                    if (m_kShadowSceneLights.m_pkHead == pkTest)
                        m_kShadowSceneLights.m_pkHead = pkNode;
                    if (m_kShadowSceneLights.m_pkTail == pkNode)
                        m_kShadowSceneLights.m_pkTail = pkNode->m_pkPrev;
                    if (pkNode->m_pkNext)
                        pkNode->m_pkNext->m_pkPrev = pkNode->m_pkPrev;
                    if (pkNode->m_pkPrev)
                        pkNode->m_pkPrev->m_pkNext = pkNode->m_pkNext;
                    pkNode->m_pkPrev = pkTest->m_pkPrev;
                    pkNode->m_pkNext = pkTest;
                    if (pkNode->m_pkPrev)
                        pkNode->m_pkPrev->m_pkNext = pkNode;
                    pkTest->m_pkPrev = pkNode;
                }
                kTestIter = 0;
                bChanged = true;
            }
        }
    }
    if (bChanged)
        iLastRenderPassState = 0;
}

namespace fnv_00b70de0 {




struct WaterDataStub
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
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    float fC4;
    NiColor kColor;
    NiColor m_kDeepColor;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    NiPoint3 kWorldPosition;
};

struct WaterStub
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
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    float fD0;
    float fD4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    WaterDataStub* pData;
};

extern NiGeometry** DAT_011f91e0;
extern float DAT_011f947c;
extern unsigned char DAT_011f941e;
extern unsigned char DAT_011f9427;
extern float DAT_011f9190;
extern double DAT_010784d0;
extern double DAT_01026998;

// Computes water surface and deep colors from WaterStub data and shader, then emits a lighting packet via ApplyLighting30Packet and FUN_00bb95e0.
// @fnv 0x00b70de0
// pdb: BSShaderLightingProperty::SetDirectionalLight3x | BSShaderLightingProperty.obj | debug, call graph, medium
// pdb params: auiLightIndex, apLight, afForcedDarkness
// pdb locals: dirlight, klcolor, ambcol, dir, pambientColor, minamb, kdata, fdimmer, kcolor, pprop, bmodambient, ambluminance, lumscale
void __cdecl ApplyWaterLighting(unsigned int id, WaterStub* water, float scale)
{
    WaterStub* w = water;
    if (!w)
    {
        Lighting30Shader_SetLightColor(id, DAT_011a9bd0);
        return;
    }
    BSShaderPPLightingProperty* p = reinterpret_cast<BSShaderPPLightingProperty*>(DAT_011f91e0[0]->m_PropertyState.m_aspProps[3]);
    WaterDataStub* data = w->pData;
    BSShaderPPLightingProperty* shader = (p && p->iShaderPropertyType >= 8 && p->iShaderPropertyType <= 12) ? p : 0;
    NiPoint3 direction;
    memcpy(&direction, &data->kWorldPosition, sizeof(direction));
    NiColorA first;
    first.r = direction.x;
    first.g = direction.y;
    first.b = direction.z;
    first.a = shader ? shader->GetSpecularLODFade() : 1.0f;
    float brightness = DAT_011f947c;
    bool flag = false;
    float multiplier = data->fC4;
    if (!DAT_011f941e && 1.0 < multiplier)
        multiplier = 1.0f;
    NiColor color = data->kColor;
    color.r *= multiplier;
    color.g *= multiplier;
    color.b *= multiplier;
    if (brightness > 0.0f)
    {
        float grey = (double)0.34f * color.g + (double)0.33f * color.r + color.b + (double)0.33f;
        if (grey <= 0.0f)
            color.b = color.g = color.r = brightness;
        else
        {
            float f = brightness < grey ? 1.0f : brightness / grey;
            color.r = (color.r + double(0.1f)) * f;
            color.g = (color.g + double(0.1f)) * f;
            color.b = (color.b + double(0.1f)) * f;
        }
    }
    color.r *= scale;
    color.g *= scale;
    color.b *= scale;
    if (scale < 1.0f)
        flag = true;
    const Lighting30Packet4 ambient = {color.r, color.g, color.b, 1.0f};
    ApplyLighting30Packet(&ambient, flag);
    multiplier = multiplier * scale;
    multiplier *= w->fD0;
    if (DAT_011f941e && !DAT_011f9427)
        multiplier *= DAT_011f9190;
    color = data->m_kDeepColor;
    Lighting30Shader_SetLight(id, first, NiColorA(color.r * multiplier, color.g * multiplier, color.b * multiplier, w->fD4));
}
}  // namespace fnv_00b70de0

namespace fnv_00bdf3e0 {


extern float DAT_011f4998;
extern float DAT_011f499c;
extern float DAT_011f49a0;
extern char DAT_011f94ab;
bool IsDefaultLightVector(const NiPoint3& point);

struct Bdf3e0_info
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
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    NiPoint3 vec;
};



struct Bdf3e0_ent
{
    int unk00;
    int unk04;
    char unk08;
    char unk09;
    char unk0a;
    char unk0b;
};

struct Bdf3e0_list
{
    int unk00;
    Bdf3e0_ent** arr;
    int unk08;
    int unk0c;
    int count;
    void FUN_00ba9ee0(int apGeometry, int ausPassEnum, int abFirstPass, int ausNumLights, int apSceneLight, int apSceneLight1, int apSceneLight2, int apSceneLight3);
};

struct Bdf3e0_cls;

struct Bdf3e0_vt
{
    void* v00;
    void* v04;
    void* v08;
    void* v0c;
    void* v10;
    void* v14;
    void* v18;
    void* v1c;
    void* v20;
    void* v24;
    void* v28;
    void* v2c;
    void* v30;
    void* v34;
    void* v38;
    void* v3c;
    void* v40;
    void* v44;
    void* v48;
    void* v4c;
    void* v50;
    void* v54;
    void* v58;
    void* v5c;
    void* v60;
    void* v64;
    void* v68;
    void* v6c;
    void* v70;
    void* v74;
    void* v78;
    void* v7c;
    void* v80;
    void* v84;
    void* v88;
    void* v8c;
    void* v90;
    void* v94;
    void* v98;
    void* v9c;
    void* va0;
    void* va4;
    void* va8;
    void* vac;
    void* vb0;
    void* vb4;
    void* vb8;
    void* vbc;
    void* vc0;
    void* vc4;
    void* vc8;
    void* vcc;
    void* vd0;
    void* vd4;
    void* vd8;
    void* vdc;
    void* ve0;
    void* ve4;
    void* ve8;
    unsigned short(__thiscall* vEC)(Bdf3e0_cls*);
};

struct Bdf3e0_cls
{
    Bdf3e0_vt* vt;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    unsigned int flags;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    Bdf3e0_list* list;
    ShadowSceneLight* BSShaderLightingProperty_GetFirstActiveNonShadowLight(int* it);
    ShadowSceneLight* BSShaderLightingProperty_GetNextActiveNonShadowLight(int* aitIter);
    void BSShaderPPLightingProperty_AddLandscapePasses_2x(int apGeom, int apSunlight, unsigned short* asCount, char abUpdateList, char* abFirst, int abSpecular, char abProjShadow);
};

// Walks three node iterators past defined vectors, computes an id from vt->vEC and flags, and appends a list entry via FUN_00ba9ee0 or increments *a2.
// @fnv 0x00bdf3e0
// src: COMMUNITY 0x00bdf3e0
// pdb: BSShaderPPLightingProperty::AddLandscapePasses_2x | BSShaderPPLightingProperty_Passes_2x.obj | retail, upstream name already matches, high
// pdb params: apGeom, apSunlight, asCount, abUpdateList, abFirst, abSpecular, abProjShadow
// pdb locals: plight1, kiter, bsimple, plight2, plight, itexcount, ipassoffset, ipass
void Bdf3e0_cls::BSShaderPPLightingProperty_AddLandscapePasses_2x(int apGeom, int apSunlight, unsigned short* asCount, char abUpdateList, char* abFirst, int abSpecular, char abProjShadow)
{
    int it = 0;
    ShadowSceneLight* p = BSShaderLightingProperty_GetFirstActiveNonShadowLight(&it);
    while (p && IsDefaultLightVector(reinterpret_cast<Bdf3e0_info*>(p->spLight.m_pObject)->vec))
        p = BSShaderLightingProperty_GetNextActiveNonShadowLight(&it);
    ShadowSceneLight* q = BSShaderLightingProperty_GetNextActiveNonShadowLight(&it);
    while (q && IsDefaultLightVector(reinterpret_cast<Bdf3e0_info*>(q->spLight.m_pObject)->vec))
        q = BSShaderLightingProperty_GetNextActiveNonShadowLight(&it);
    ShadowSceneLight* r = BSShaderLightingProperty_GetNextActiveNonShadowLight(&it);
    while (r && IsDefaultLightVector(reinterpret_cast<Bdf3e0_info*>(r->spLight.m_pObject)->vec))
        r = BSShaderLightingProperty_GetNextActiveNonShadowLight(&it);
    unsigned short s = vt->vEC(this);
    int n = s < 7 ? s : 7;
    bool f = (flags & 0x100000) > 0;
    if (p == 0)
    {
        int id = n * 8 + 0x1f7;
        if (abProjShadow)
            id++;
        if (f)
            id += 2;
        if (abUpdateList == 1)
            list->FUN_00ba9ee0(apGeom, id, 1, 1, apSunlight, 0, 0, 0);
        else
            ++*asCount;
    }
    else
    {
        int id = n * 8 + 0x1fb;
        if (abProjShadow)
            id++;
        if (f)
            id += 2;
        if (abUpdateList == 1)
            list->FUN_00ba9ee0(apGeom, id, 1, 4, apSunlight, (int)p, (int)q, (int)r);
        else
            ++*asCount;
    }
    *abFirst = 0;
    if (abUpdateList == 1 && DAT_011f94ab != 0 && !((flags & 0x4000) > 0))
    {
        list->FUN_00ba9ee0(apGeom, 0x230, 0, 1, apSunlight, 0, 0, 0);
        list->arr[list->count - 1]->unk0b = 9;
    }
    else
    {
        ++*asCount;
    }
}

bool IsDefaultLightVector(const NiPoint3& point)
{
    return point.x == DAT_011f4998 && point.y == DAT_011f499c && point.z == DAT_011f49a0;
}
}  // namespace fnv_00bdf3e0

struct S00b70680_Helper
{
    static bool Active(ShadowSceneLight* l)
    {
        return *(unsigned short*)((char*)l + 0x110) != 0xff &&
               (*(unsigned char*)(*(char**)((char*)l + 0xf8) + 0x30) & 1) == 0;
    }
};
// Advances the iterator past inactive ShadowSceneLight entries and returns the next active light or null.
// @fnv 0x00b70680
// src: XBOX_PDB 0x00b70680
// pdb: BSShaderLightingProperty::GetNextActiveLight | BSShaderLightingProperty.obj | debug, upstream name already matches, high
// pdb params: aitIter
// pdb locals: psslight
ShadowSceneLight* __stdcall BSShaderLightingProperty_GetNextActiveLight(NiTListItem<ShadowSceneLight*>*& aitIter)
{
    NiTListItem<ShadowSceneLight*>* node = aitIter;
    ShadowSceneLight* light = 0;
    if (node)
    {
        NiTListItem<ShadowSceneLight*>* next = node->m_pkNext;
        aitIter = next;
        light = node->m_element;
        while (light && next && !S00b70680_Helper::Active(light))
        {
            ShadowSceneLight** pe = &next->m_element;
            next = next->m_pkNext;
            aitIter = next;
            light = *pe;
        }
        if (light && !S00b70680_Helper::Active(light))
            return 0;
    }
    return light;
}

extern "C" __declspec(dllimport) void __stdcall DebugBreak();

namespace sb717a0 {

struct Watcher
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
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;
    int unk0c8;
    int unk0cc;
    int unk0d0;
    int unk0d4;
    int unk0d8;
    int unk0dc;
    int unk0e0;
    int unk0e4;
    int unk0e8;
    bool m_bHasAccumulation;
};

template <class T> struct PointerList
{
    struct Node
    {
        Node* m_pkNext;
        Node* m_pkPrev;
        T m_element;
    };

    Node* m_pkHead;

    void* GetHeadPos() const
    {
        return m_pkHead;
    }
    T& GetNext(void*& pos)
    {
        T& element = ((Node*)pos)->m_element;
        pos = ((Node*)pos)->m_pkNext;
        return element;
    }
    void NiTPointerListBase_Remove(const T& element);
};

struct WatchSet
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
    int m_iTimer;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    PointerList<Watcher*> m_kWatchers;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    bool m_bValueAt0C;
    unsigned char unk075;
    unsigned char unk076;
    unsigned char unk077;
    int m_iLocked;

    __forceinline void CheckDuplicate(Watcher* pkWatcher)
    {
        if (!m_iLocked)
        {
            void* pos = m_kWatchers.GetHeadPos();
            while (pos)
            {
                if (m_kWatchers.GetNext(pos) == pkWatcher)
                    DebugBreak();
            }
        }
    }

    void BSShaderLightingProperty_RemoveLight(Watcher* apSSLight);
};

// Adds pkWatcher to m_kWatchers, sets m_bValueAt0C, resets m_iTimer if the watcher has accumulation, then checks for duplicates.
// @fnv 0x00b717a0
// src: XBOX_RETAIL_PDB 0x00b717a0
// pdb: BSShaderLightingProperty::RemoveLight | BSShaderLightingProperty.obj | retail, call graph, high
// pdb params: apSSLight
// pdb locals: kiter, plight
void WatchSet::BSShaderLightingProperty_RemoveLight(Watcher* apSSLight)
{
    Watcher* light = apSSLight;
    if (!m_iLocked)
    {
        m_kWatchers.NiTPointerListBase_Remove(apSSLight);
        m_bValueAt0C = true;
        if (light->m_bHasAccumulation)
            m_iTimer = 0;
    }
    CheckDuplicate(light);
}

}

namespace fnv_00b718b0 {
extern char DAT_011fa310;
struct LItem
{
    LItem* next;
    LItem* prev;
    void* elem;
};
struct LPool
{
    unsigned int count;
    LItem* NiGeometry_AddProperty();
};
struct LList
{
    LItem* head;
    LItem* tail;
    LPool alloc;
    void NiTPointerListBase_Remove(void* const& key);
    LItem* NewItem()
    {
        return alloc.NiGeometry_AddProperty();
    }
    void AddNodeHead(LItem* n)
    {
        n->prev = 0;
        n->next = head;
        if (head)
            head->prev = n;
        else
            tail = n;
        alloc.count++;
        head = n;
    }
    LItem* GetHeadPos() const
    {
        return head;
    }
    void AddHead(void* const& e)
    {
        LItem* n = NewItem();
        n->elem = e;
        AddNodeHead(n);
    }
};
struct S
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
    LList list60;
    int unk6c;
    int unk70;
    int unk74;
    LItem* unk78;
    void BSShaderLightingProperty_FenceAllLights();
};
// Calls FUN_00e7db70 and AddHead with DAT_011fa310, then stores the resulting list head in unk78.
// @fnv 0x00b718b0
// src: COMMUNITY 0x00b718b0
// pdb: BSShaderLightingProperty::FenceAllLights | BSShaderLightingProperty.obj | retail, upstream name already matches, high
void S::BSShaderLightingProperty_FenceAllLights()
{
    void* key = &DAT_011fa310;
    list60.NiTPointerListBase_Remove(key);
    list60.AddHead(&DAT_011fa310);
    unk78 = list60.GetHeadPos();
}
}  // namespace fnv_00b718b0



struct Node_b71560
{
    Node_b71560* next;
    Node_b71560* prev;
    ShadowSceneLight* item;
};
struct Pool_b71560
{
    unsigned int count;
    Node_b71560* NiGeometry_AddProperty();
};
struct List_b71560
{
    Node_b71560* head;
    Node_b71560* tail;
    Pool_b71560 pool;
    void MoveNodeBefore(Node_b71560* pos, Node_b71560* node);
    Node_b71560* FUN_00b713c0(Node_b71560* node, ShadowSceneLight* const& item);
    Node_b71560* NiTPointerListBase_AddTail(ShadowSceneLight* const& item);
};

struct Obj_b71560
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
    int m_38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    List_b71560 m_list60;
    int unk6c;
    int unk70;
    bool m_b74;
    Node_b71560* m_p78;
    bool FindNodeByItemValue(ShadowSceneLight* item, void* a2, void** outNode);
    void InsertOrMoveNode(ShadowSceneLight* item, void* a2);
};

// Moves or inserts list nodes; on the no-p78 path, sets m_b74 and clears m_38 if item->bCastShadow is set.
// @fnv 0x00b71560
// pdb: BSShaderLightingProperty::AttachLight | BSShaderLightingProperty.obj | retail, call graph, medium
// pdb params: apSSLight, apObjBound
// pdb locals: kiterator
void Obj_b71560::InsertOrMoveNode(ShadowSceneLight* item, void* a2)
{
    Node_b71560* p78 = m_p78;
    if (p78)
    {
        if (FindNodeByItemValue(item, a2, &a2))
        {
            if (a2)
                m_list60.MoveNodeBefore(static_cast<Node_b71560*>(a2), p78);
            else
                m_list60.MoveNodeBefore(m_list60.tail, p78);
            return;
        }
        m_list60.FUN_00b713c0(p78, item);
        m_b74 = true;
        return;
    }
    void* key = a2;
    ShadowSceneLight* light = item;
    if (!FindNodeByItemValue(light, key, &a2))
    {
        m_list60.NiTPointerListBase_AddTail(item);
    }
    m_b74 = true;
    if (light->bCastShadow)
    {
        m_38 = 0;
    }
}

// src: COMMUNITY 0x00b58570
Node_b71560* List_b71560::NiTPointerListBase_AddTail(ShadowSceneLight* const& item)
{
    Node_b71560* node = pool.NiGeometry_AddProperty();
    node->item = item;
    node->next = 0;
    node->prev = tail;
    if (tail)
        tail->next = node;
    else
        head = node;
    ++pool.count;
    tail = node;
    return node;
}

Node_b71560* List_b71560::FUN_00b713c0(Node_b71560* pos, ShadowSceneLight* const& item)
{
    Node_b71560* node = pool.NiGeometry_AddProperty();
    node->item = item;
    node->next = pos;
    node->prev = pos->prev;
    if (pos->prev)
        pos->prev->next = node;
    else
        head = node;
    pos->prev = node;
    ++pool.count;
    return node;
}

