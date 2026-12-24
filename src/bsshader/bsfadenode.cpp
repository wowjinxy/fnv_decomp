#include "../../include/SettingT.h"
// bsshader/bsfadenode.cpp: BSFadeNode, NiFixedString, BSShaderManager and more (22 functions)

#include "../../include/BSFadeNode.h"
#include "../../include/NiCullingProcess.h"
#include "../../include/NiFixedString.h"
#include "../../include/NiNode.h"
#include "../../include/BSTreeNode.h"
#include "../../include/NiAlphaProperty.h"
#include "../../include/Bound.h"
#include "../../include/NiDefaultBound.h"
#include "../../include/BSShaderAccumulator.h"
#include "../../include/NiRenderer.h"
#include <cstring>

// Retail defaults before TES applies settings. INVISIBLE retains its tiny
// nonzero multiplier even after the other slots are initialized.
unsigned char DAT_011ad7b4 = 1;
float DAT_011ad7b8[_LODMultType::COUNT] = {
    0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0e-6f, 1.0f
};
float DAT_011ad7e4 = 2.0f, DAT_011ad7e8 = 2.0f;
float DAT_011ad7ec = 0.7f, DAT_011ad7f0 = 0.3f;
float DAT_011ad7f4 = 1.0f, DAT_011ad7f8 = 0.1f;
float DAT_011ad7fc = 1.0f, DAT_011ad800 = 1.0f, DAT_011ad804 = 1.0f;

// LocalPt3: unit-local copy of the former shared stand-in Pt3. Same layout as NiPoint3; with NiPoint3 (its __forceinline constructor and in-class Dot), FadeNodeObj::FUN_00b4e490 (0x00b4e490) does not match.
class LocalPt3
{
public:
    float x;
    float y;
    float z;

    LocalPt3();
    LocalPt3(float fX, float fY, float fZ);

    LocalPt3 operator+(const LocalPt3& other) const;
    LocalPt3 operator-(const LocalPt3& other) const;
    LocalPt3 operator-() const;
    LocalPt3 operator*(float scale) const;
    LocalPt3& operator*=(float scale);
    bool operator!=(const LocalPt3& other) const;

    float Dot(const LocalPt3& other) const;
    float DotAccumulated(const LocalPt3& other) const;
    float DotPlane(const LocalPt3& other) const;
    float DotProduct(const LocalPt3& other) const;
    LocalPt3 Cross(const LocalPt3& other) const;
    float SqrLength() const;
    float Length2() const;
    float Length() const;
    float Len() const;
    float GetSquaredXYLength();
    float GetSquaredXYLength() const;

    void Unitize_004a0c10();
    LocalPt3* SubtractIntoVector(LocalPt3* out, LocalPt3* other);
    LocalPt3 SubtractIntoVector(const LocalPt3& rhs);
    bool FUN_00439090(LocalPt3* other);
    float FUN_00457990() const;

    static const LocalPt3 ms_kFirstPoint;
    static const LocalPt3 ms_kSecondPoint;
    static const LocalPt3 ms_kThirdPoint;
};
#include "../../include/NiPoint3.h"
#include <math.h>
#include "../../include/BSShaderManager.h"
#include "../../include/ImageSpaceManager.h"
#include "../../include/Setting.h"
#include "../../include/NiStream.h"
#include "../../include/MemoryManager.h"

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

extern MemoryManager g_memoryManager;

using ::SettingT;

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 65
typedef char BSFadeNodeSizeCheck[sizeof(BSFadeNode) == 0xE4 ? 1 : -1];
typedef char NiAlphaPropertySizeCheck[sizeof(NiAlphaProperty) == 0x1C ? 1 : -1];
#endif
#line 67
// PC depth texture forwarding declarations. The singleton has no known
// canonical data name, so its address-based name is kept here.
extern ImageSpaceManager* DAT_011f91ac;

// Keep the original inline bodies with the shared class declarations.
inline NiAlphaProperty::NiAlphaProperty() : m_uFlags(0xEC), m_ucAlphaTestRef(0)
{}

inline void NiObjectNET::DecRefCount()
{
    if (!InterlockedDecrement((volatile long*)&m_uiRefCount))
        DeleteThis();
}

template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew)
{
    if (m_pObject != pkNew)
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
        m_pObject = pkNew;
        if (pkNew)
            InterlockedIncrement((volatile long*)&pkNew->m_uiRefCount);
    }
    return *this;
}

template <class T> inline T* NiPointer<T>::operator->() const
{
    return m_pObject;
}

inline void* NiFixedString::operator new(size_t n)
{
    return g_memoryManager.Allocate(n);
}


inline LocalPt3::LocalPt3()
{}

inline LocalPt3::LocalPt3(float fx, float fy, float fz) : x(fx), y(fy), z(fz)
{}

inline float LocalPt3::Dot(const LocalPt3& pt) const
{
    return x * pt.x + y * pt.y + z * pt.z;
}

inline LocalPt3 LocalPt3::operator-(const LocalPt3& other) const
{
    return LocalPt3(x - other.x, y - other.y, z - other.z);
}

inline float LocalPt3::Length() const
{
    return sqrtf(x * x + y * y + z * z);
}


// @fnv 0x00b4e270
// pdb: BSFadeNode::InitSDM | BSFadeNode.obj | retail, string-set bridge, high
void BSFadeNode::InitializeMultiBounds()
{
    ms_pAlphaProperty = new NiAlphaProperty;
    ms_pAlphaProperty->m_uFlags |= 1;
    ms_pFadeNodeAnimationName = new NiFixedString("FadeNode Anim");
}

// Allocates and returns a new BSFadeNode instance.
// @fnv 0x00b4eaa0
// pdb: BSFadeNode::CreateObject | BSFadeNode.obj | retail, upstream name already matches, high
NiObject* BSFadeNode::CreateObject()
{
    return new BSFadeNode;
}

// Clamps nearDistance to the INI setting's integer value and raises farDistance to twice that minimum, then stores both into fNearDistSqr and fFarDistSqr.
// @fnv 0x00b4dfd0
// pdb: BSFadeNode::SetRange | BSFadeNode.obj | debug, upstream name already matches, high
// pdb params: afNearDist, afFarDist
// pdb locals: iminNear
void BSFadeNode::SetRange(float afNearDist, float afFarDist)
{
    float minDistance =
        (float)reinterpret_cast<const volatile int&>(
            static_cast<const volatile SettingT<INISettingCollection>&>(ms_kMinimumFadeDistanceSetting).uValue);
    if (afNearDist < minDistance)
    {
        afNearDist = minDistance;
        if (afFarDist < minDistance * 2.0f)
            afFarDist = minDistance * 2.0f;
    }
    fNearDistSqr = afNearDist;
    fFarDistSqr = afFarDist;
}

// @fnv 0x00b4f530
// pdb: BSShaderManager::GetSceneDepthRenderedTexture | BSShaderManager.obj | debug, upstream name already matches, high
BSRenderedTexture* BSShaderManager::GetSceneDepthRenderedTexture()
{
    return DAT_011f91ac->GetDepthRenderedTexture();
}

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 171
typedef char _sizecheck_BSTreeNode[sizeof(BSTreeNode) == 304 ? 1 : -1];
#endif
#line 172
struct FUN_00b4def0_shell : public BSFadeNode
{
    bool BSFadeNode_RegisterStreamables(NiStream*);
};

struct FUN_00a5e5b0_helper
{
    unsigned char RegisterChildStreamables(NiStream*);
};

// @fnv 0x00b4def0
// src: XBOX_PDB 0x00b4def0
// pdb: BSFadeNode::RegisterStreamables | BSFadeNode.obj | debug, upstream name already matches, high
// pdb params: arStream
bool FUN_00b4def0_shell::BSFadeNode_RegisterStreamables(NiStream* arStream)
{
    if (!((FUN_00a5e5b0_helper*)this)->RegisterChildStreamables(arStream))
        return false;
    return true;
}

struct Dummy
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual char* v4();
};

// @fnv 0x00b4dfb0
// pdb: BSSimpleList<BSMultiBoundRoom *>::~BSSimpleList<BSMultiBoundRoom *> | BSFadeNode.obj | debug, object-file run extension, low
void __cdecl SetFlagOnVirtualResult(Dummy* apDummy)
{
    if (apDummy)
    {
        char* r = apDummy->v4();
        if (r)
        {
            *(unsigned int*)(r + 0x30) |= 0x20000;
        }
    }
}

// Recursively frees the linked list hanging off self[1], deallocating each node, then clears self[0].
// @fnv 0x00b4df30
// src: GUESS 0x00b4df30 (confidence: medium)
void __fastcall BSFadeNode_FreeLinkedNodesRecursively(void* p)
{
    void** self = (void**)p;
    if (self[1])
    {
        void* next;
        do
        {
            void* node = self[1];
            next = *(void**)((char*)node + 4);
            *(void**)((char*)node + 4) = 0;
            void* pCurrent = self[1];
            if (pCurrent)
            {
                BSFadeNode_FreeLinkedNodesRecursively(pCurrent);
                g_memoryManager._DeallocateAlias(pCurrent);
            }
            self[1] = next;
        } while (next);
    }
    self[0] = 0;
}

double(__cdecl* DAT_011f9134)(void*);

// Returns the result of calling the DAT_011f9134 function pointer on param_1, or 1.0f if the pointer is null.
// @fnv 0x00b4df80
// src: COMMUNITY 0x00b4df80
// pdb: BSFadeNode::GetMaxAlpha | BSFadeNode.obj | debug, upstream name already matches, high
float __fastcall BSFadeNode_GetMaxAlpha(void* param_1)
{
    float f;
    if (DAT_011f9134)
        f = DAT_011f9134(param_1);
    else
        f = 1.0f;
    return f;
}

struct FUN_00b4dec0_shell : public BSFadeNode
{
    void BSFadeNode_SetLODMultType(int);
};

// @fnv 0x00b4dec0
// src: XBOX_PDB 0x00b4dec0
void FUN_00b4dec0_shell::BSFadeNode_SetLODMultType(int aeMultType)
{
    *(int*)((char*)this + 0xc4) = aeMultType;
}

// @fnv 0x00b4e3f0
// src: XBOX_PDB 0x00b4e3f0
// pdb: BSFadeNode::CreateClone | BSFadeNode.obj | retail, upstream name already matches, high
// pdb params: arCloneData
// pdb locals: pNode
void* __fastcall BSFadeNode_CreateClone(void* apSource, int dummy, void* kCloning)
{
    BSFadeNode* pFadeNode = new BSFadeNode();
    ((NiNode*)apSource)->CopyMemberData((NiNode*)pFadeNode, *(CloningProcess*)kCloning);
    *(unsigned int*)((char*)pFadeNode + 0x30) &= 0xfffd3fff;
    *(float*)((char*)pFadeNode + 0xac) = *(float*)((char*)apSource + 0xac);
    *(float*)((char*)pFadeNode + 0xb0) = *(float*)((char*)apSource + 0xb0);
    *(void**)((char*)pFadeNode + 0xc4) = *(void**)((char*)apSource + 0xc4);
    return pFadeNode;
}

struct FUN_00b4ed40_t
{
    void FUN_00b4e1e0();
    FUN_00b4ed40_t* BSFadeNode_ScalarDtor(unsigned char flags);
};
void __cdecl __Dummy_00b6fef0(void* p, unsigned int size);
// Calls FUN_00b4e1e0, then if bit 0 of flags is set calls __Dummy_00b6fef0 on this with size 0xe4, and returns this.
// @fnv 0x00b4ed40
// src: XBOX_RETAIL_PDB 0x00b4ed40
// pdb: BSFadeNode::`scalar deleting destructor' | BSFadeNode.obj | retail, object-file gap fill, high
FUN_00b4ed40_t* FUN_00b4ed40_t::BSFadeNode_ScalarDtor(unsigned char flags)
{
    FUN_00b4e1e0();
    if (flags & 1)
        __Dummy_00b6fef0(this, 0xe4);
    return this;
}

// @fnv 0x00b4e380
// src: XBOX_RETAIL_PDB 0x00b4e380
// pdb: BSFadeNode::KillSDM | BSFadeNode.obj | retail, object-file run extension, high
void __cdecl BSFadeNode_KillSDM()
{
    if (BSFadeNode::ms_pAlphaProperty.m_pObject)
    {
        BSFadeNode::ms_pAlphaProperty.m_pObject->DecRefCount();
        BSFadeNode::ms_pAlphaProperty.m_pObject = 0;
    }
    NiFixedString* animName = BSFadeNode::ms_pFadeNodeAnimationName;
    if (BSFadeNode::ms_pFadeNodeAnimationName)
    {
        BSFadeNode::ms_pFadeNodeAnimationName->~NiFixedString();
        g_memoryManager.Deallocate(animName);
    }
    BSFadeNode::ms_pFadeNodeAnimationName = 0;
}

extern int DAT_011f36ac;

bool __cdecl HasActiveRB(void* apScene);

struct FUN_00b4ea20_child
{
    unsigned char unk00[0xc];
    void Apply(void* arg);
};

struct FUN_00b4ea20_mid
{
    unsigned char unk00[0xc];
    FUN_00b4ea20_child* m_pChildObject;
};

struct FUN_00b4ea20_holder
{
    FUN_00b4ea20_mid* m_pMid;
};

class FUN_00b4ea20_cls
{
  public:
    unsigned char unk00[0xa0];
    FUN_00b4ea20_holder* m_pHolder;
    unsigned char unkA4[2];
    unsigned short m_uA6;
    unsigned char unkA8[0x18];
    float m_fC0;
    void Tail(float* UpdateData, int uFlags);
    void BSFadeNode_UpdateSelectedDownwardPass(float* UpdateData, int uFlags);
};

// @fnv 0x00b4ea20
// src: XBOX_PDB 0x00b4ea20
// pdb: BSFadeNode::UpdateSelectedDownwardPass | BSFadeNode.obj | retail, upstream name already matches, high
// pdb params: UpdateData, uFlags
// pdb locals: btestFrustum, pchild, pmanager, pcont
void FUN_00b4ea20_cls::BSFadeNode_UpdateSelectedDownwardPass(float* UpdateData, int uFlags)
{
    if (DAT_011ad7b4 == 0)
    {
        m_fC0 = *UpdateData;
        if (*UpdateData > 0.0f)
        {
            bool notSet = (HasActiveRB(this) == false);
            if (notSet)
            {
                if (m_uA6 > 0 && notSet)
                {
                    FUN_00b4ea20_mid* pMid = m_pHolder->m_pMid;
                    if (pMid != 0)
                    {
                        FUN_00b4ea20_child* pChild = pMid->m_pChildObject;
                        if (pChild != 0)
                        {
                            pChild->Apply(&DAT_011f36ac);
                        }
                    }
                }
            }
        }
    }
    Tail(UpdateData, uFlags);
}

#include "bsfadenode_viewer.inl"

void FUN_00a5dd70();

// @fnv 0x00b4ded0
// src: XBOX_PDB 0x00b4ded0
// pdb: BSFadeNode::UpdateDownwardPass | BSFadeNode.obj | debug, upstream name already matches, high
// pdb params: arUpdateData, aiFlags
void BSFadeNode_UpdateDownwardPass()
{
    FUN_00a5dd70();
}

void NiNode_LoadBinary();
// @fnv 0x00b4dee0
// src: XBOX_PDB 0x00b4dee0
// pdb: BSFadeNode::LoadBinary | BSFadeNode.obj | debug, upstream name already matches, high
// pdb params: arStream
void BSFadeNode_LoadBinary()
{
    NiNode_LoadBinary();
}

struct Cls00b4df20
{
    bool NiNode_IsEqual(Cls00b4df20* other);
    bool BSFadeNode_IsEqual(Cls00b4df20* apObject);
};

// @fnv 0x00b4df20
// src: XBOX_PDB 0x00b4df20
// pdb: BSFadeNode::IsEqual | BSFadeNode.obj | debug, upstream name already matches, high
// pdb params: apObject
// pdb locals: bres
bool Cls00b4df20::BSFadeNode_IsEqual(Cls00b4df20* apObject)
{
    return NiNode_IsEqual(apObject);
}

struct Fade
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    Bound* unk20;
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
    float unk8c;
    float unk90;
    float unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    float unkac;
    float unkb0;
    float unkb4;
    float unkb8;
    float unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    float unk110;
    bool BSFadeNode_CheckFadeRadius(Fade* apCamera, int abNoFade);
};
extern int DAT_011f9138;
void RecursiveSetPropertyFadeAlpha(Fade*, float);
// @fnv 0x00b4eb10
// src: XBOX_RETAIL_PDB 0x00b4eb10
// pdb: BSFadeNode::CheckFadeRadius | BSFadeNode.obj | retail, object-file gap fill, high
// pdb params: apCamera, abNoFade
// pdb locals: fFadePercent, ftestFarDist, ffadeAdjust, ftestNearDist, fdiff, kDiff, fSqrDist, fmult, fFadeDist
bool Fade::BSFadeNode_CheckFadeRadius(Fade* apCamera, int abNoFade)
{
    float alpha = 1.0f;
    if (DAT_011ad7b4)
    {
        float scale = apCamera->unk110;
        NiPoint3 vDelta;
        vDelta.x = unk8c - apCamera->unk8c;
        vDelta.y = unk90 - apCamera->unk90;
        vDelta.z = unk94 - apCamera->unk94;
        float mult = 1.0f;
        if (unkc4 > 0 && unkc4 < 11)
            mult = DAT_011ad7b8[unkc4];
        if (unkc4 == 6)
        {
            unk30 &= ~0x4000;
            unkb4 = unkb8 = 0.0f;
        }
        else
        {
            if (unkc4 == 10)
                return true;
            if (unkb0 > 2600.0f)
            {
                unkb0 = 2600.0f;
                unkac = 1300.0f;
                if (unkc8 < DAT_011f9138 - 20)
                {
                    unk30 &= ~0x4000;
                    unkb4 = unkb8 = 0.0f;
                }
            }
        }
        if (unk20)
            unkbc = unk20->radius;
        if (unkc4 == 1 || unkc4 == 5 || unkc4 == 4 || unkc4 == 6)
        {
            unkc8 = DAT_011f9138;
            return false;
        }
        if (mult > 0.0f)
        {
            scale /= mult;
            float dist = vDelta.FUN_00457990();
            if (dist < 0.0f)
                dist = 0.0f;
            dist *= scale;
            float nearDist = unkac * DAT_011ad7f4;
            float farDist = unkb0 * DAT_011ad7f4;
            if (dist > farDist)
                return false;
            if (dist > nearDist)
            {
                float range = farDist - nearDist;
                float fade = 1.0f - (dist - nearDist) / range;
                if (fade < DAT_011ad7f0)
                    return false;
            }
        }
        else if (mult == 0.0f)
        {
            unk30 |= 0x4000;
            unkb4 = unkb8 = 1.0f;
            RecursiveSetPropertyFadeAlpha(this, 1.0f);
            return true;
        }
    }
    unk30 |= 0x4000;
    unkb4 = unkb8 = alpha;
    RecursiveSetPropertyFadeAlpha(this, alpha);
    return true;
}

struct FUN_00b4e030_shell : public BSFadeNode
{
    bool IsWithinFadeDistance(NiCamera*, float);
};

// Checks whether the camera is within the node's fade distance, adjusted by a per-state factor, and returns true if the scaled distance is below the fade limit.
// @fnv 0x00b4e030
// pdb: BSFadeNode::ShouldUpdate | BSFadeNode.obj | debug, call graph, medium
// pdb params: apCamera, afDistMult
// pdb locals: ffadeAdjust, fdiff, kDiff, fSqrDist, fadeMult
bool FUN_00b4e030_shell::IsWithinFadeDistance(NiCamera* apCamera, float afDistMult)
{
    float ffadeAdjust = *(float*)((char*)apCamera + 0x110);
    if (*(int*)((char*)this + 0xc4) == 9)
        return false;
    if (*(int*)((char*)this + 0xc4) >= 0 && *(int*)((char*)this + 0xc4) < 11)
    {
        float fdiff = DAT_011ad7b8[*(int*)((char*)this + 0xc4)];
        if (fdiff != 0.0f)
            ffadeAdjust = ffadeAdjust / fdiff;
    }
    const LocalPt3& kA = *(LocalPt3*)((char*)this + 0x8c);
    const LocalPt3& kB = *(LocalPt3*)((char*)apCamera + 0x8c);
    LocalPt3 kDiff(kA.x - kB.x, kA.y - kB.y, kA.z - kB.z);
    float fDist = sqrtf(kDiff.Dot(kDiff)) * afDistMult;
    if (fDist < 0.0f)
        fDist = 0.0f;
    float fadeMult = fDist * ffadeAdjust;
    if (fadeMult > *(float*)((char*)this + 0xb0) * DAT_011ad7f4)
        return false;
    return true;
}

// This is a borrowed read. The matched renderer names its smart-pointer
// storage as bytes; the native renderer stores a pointer in the same slot.
NiAccumulator* NiRenderer::GetAccumulator() const
{
    NiAccumulator* accumulator;
    static_assert(sizeof(accumulator) == sizeof(m_spAccum), "renderer accumulator slot");
    std::memcpy(&accumulator, &m_spAccum, sizeof(accumulator));
    return accumulator;
}

namespace fnv_00b4e490 {

FNV_NI_LAYOUT_CHECK(BSFadeNode_near_offset, offsetof(BSFadeNode, fNearDistSqr), 0xac, 0xe8);
FNV_NI_LAYOUT_CHECK(BSFadeNode_frame_offset, offsetof(BSFadeNode, iFrameCounter), 0xc8, 0x104);
FNV_NI_LAYOUT_CHECK(FadeCamera_adjust_offset, offsetof(NiCamera, m_fLODAdjust), 0x110, 0x144);

// Unlike ordered nodes, fades group on the renderer's active accumulator.
static BSShaderAccumulator* GetFadeAccumulator()
{
    const NiRenderer* renderer = NiRenderer::ms_pRenderer;
    return renderer ? BSShaderAccumulator::FromAccumulator(renderer->GetAccumulator()) : nullptr;
}

extern float DAT_011f63a0;
extern int DAT_011f9138;

float BSMIN(float a, float b);
float BSMAX_00404010(float a, float b);

struct FadeNodeObj;
void RecursiveSetPropertyFadeAlpha(FadeNodeObj* apNode, float afAlpha);

struct FadeNodeObj : BSFadeNode
{
    bool IsFadedIn() const { return (m_uFlags & 0x4000u) != 0; }
    bool IsAlwaysFade() const { return (m_uFlags & 0x10000000u) != 0; }
    void BSFadeNode_OnVisible(NiCullingProcess& arCuller);
};

// Updates the fade state of a FadeNodeObj based on camera distance and fade thresholds, queueing a batch render when the fade target is in progress.
// @fnv 0x00b4e490
// src: XBOX_PDB 0x00b4e490
// pdb: BSFadeNode::OnVisible | BSFadeNode.obj | retail, upstream name already matches, high
// pdb params: arCuller
// pdb locals: diff, fadjusteddist, ftestnear, bspecialAlphaGroup, fdistance, ffadeperc, ftestfar, apCamera, ffadeadjust, fmaxA, fmult, paccum, pbsAccum
void FadeNodeObj::BSFadeNode_OnVisible(NiCullingProcess& arCuller)
{
    if (!DAT_011ad7b4 || (m_uFlags & 0x8000u))
    {
        NiNode::OnVisible(arCuller);
        return;
    }
    float fFadeAmount;
    if (eMultType == 6)
    {
        if (!IsFadedIn())
        {
            fFadeAmount = BSMIN(1.0f, BSMIN(DAT_011f63a0 / DAT_011ad7e4, DAT_011ad7f8) + fCurrentFade);
            fCurrentFade = fFadeAmount;
            RecursiveSetPropertyFadeAlpha(this, fFadeAmount);
            fLastFade = fCurrentFade;
            if (fCurrentFade >= 1.0f)
                m_uFlags |= 0x4000;
        }
        NiNode::OnVisible(arCuller);
        return;
    }

    float fMult = DAT_011ad7b8[eMultType];
    const NiCamera* pCamera = arCuller.m_pkCamera;
    float fDist;
    if (fMult > 0.0f)
    {
        fDist = pCamera->m_fLODAdjust / fMult;
    }
    else
    {
        fDist = 0.2f;
        m_uFlags |= 0x4000;
        fLastFade = fCurrentFade = 1.0f;
        RecursiveSetPropertyFadeAlpha(this, *(volatile float*)&fCurrentFade);
    }

    const auto& origin = m_kWorld.m_Translate;
    const auto& eye = pCamera->m_kWorld.m_Translate;
    LocalPt3 kDiff(origin.x - eye.x, origin.y - eye.y, origin.z - eye.z);
    fDist = kDiff.Length() * fDist;
    fFadeAmount = 1.0f;
    float fNear = fNearDistSqr * DAT_011ad7f4;
    if (fDist > fNear)
    {
        float fFar = fFarDistSqr * DAT_011ad7f4;
        fFadeAmount = 1.0f - (fDist - fNear) / (fFar - fNear);
    }
    if (eMultType == 10)
    {
        if (IsAlwaysFade())
            fFadeAmount = 1.0f;
        else
            fFadeAmount = 0.0f;
    }

    if (eMultType != 8 && iFrameCounter < DAT_011f9138 - 20 && fBoundRadius < 600.0f)
    {
        if (fFadeAmount > DAT_011ad7ec || (IsFadedIn() && fFadeAmount > DAT_011ad7f0))
        {
            RecursiveSetPropertyFadeAlpha(this, 1.0f);
            fLastFade = fCurrentFade = 1.0f;
            m_uFlags |= 0x4000;
        }
        else
        {
            RecursiveSetPropertyFadeAlpha(this, 0.0f);
            fLastFade = fCurrentFade = 0.0f;
            m_uFlags &= ~0x4000;
        }
    }
    iFrameCounter = DAT_011f9138;

    float fTarget = ::BSFadeNode_GetMaxAlpha(this);
    bool bFadeQueuedCur = false;
    if (IsFadedIn() && fTarget > 0.0f && fTarget < 1.0f)
    {
        if (BSShaderAccumulator* accumulator = GetFadeAccumulator())
        {
            const auto* bound = reinterpret_cast<const NiBound*>(m_kWorldBound);
            accumulator->StartGroupingAlphas(bound ? *bound : ::DAT_011f4288, true);
            bFadeQueuedCur = true;
            RecursiveSetPropertyFadeAlpha(this, fTarget);
            fLastFade = fCurrentFade = fTarget;
        }
    }
    else if ((!IsFadedIn() && fFadeAmount > DAT_011ad7ec) ||
             (fCurrentFade > 0.0f && fCurrentFade < 1.0f && fFadeAmount > DAT_011ad7ec))
    {
        fFadeAmount = BSMIN(1.0f, BSMIN(DAT_011f63a0 / DAT_011ad7e4, DAT_011ad7f8) + fCurrentFade);
        fCurrentFade = fFadeAmount;
        RecursiveSetPropertyFadeAlpha(this, fFadeAmount);
        fLastFade = fCurrentFade;
        if (fCurrentFade >= 1.0f)
            m_uFlags |= 0x4000;
    }
    else if ((IsFadedIn() && fFadeAmount < DAT_011ad7f0) ||
             (fCurrentFade < 1.0f && fCurrentFade > 0.0f && fFadeAmount < DAT_011ad7f0))
    {
        fCurrentFade = BSMAX_00404010(0.0f, fCurrentFade - BSMIN(DAT_011f63a0 / DAT_011ad7e8, DAT_011ad7f8));
        RecursiveSetPropertyFadeAlpha(this, fCurrentFade);
        fLastFade = fCurrentFade;
        if (fCurrentFade <= 0.0f)
            m_uFlags &= ~0x4000;
    }

    if (fCurrentFade > 0.0f && fTarget != 0.0f)
        NiNode::OnVisible(arCuller);
    if (bFadeQueuedCur)
    {
        // PC 0xb4e9ee re-reads the renderer slot after child traversal.
        if (BSShaderAccumulator* accumulator = GetFadeAccumulator())
            accumulator->StopGroupingAlphas();
    }
}
}  // namespace fnv_00b4e490

// @fnv 0x00b4df10
// pdb: BSFadeNode::SaveBinary | BSFadeNode.obj | debug, upstream name already matches, high
// pdb params: arStream
extern "C" void __cdecl NiNode_SaveBinary();
// src: XBOX_PDB 0x00b4df10
void __cdecl BSFadeNode_SaveBinary()
{
    NiNode_SaveBinary();
}
