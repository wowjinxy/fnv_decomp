// Distinct original implementations share reconstructed identifiers.
// Keep each matched body under its own address-qualified name.
#define Destroy Destroy_fnv_009bc890

// fallout/ai/combat/projectile.cpp: Projectile, BGSProjectile, Holder, PlayerCharacter and more (71 functions)
#include "../../../../include/NiColorA.h"

#include "../../../../include/NiMemObject.h"
#include "../../../../include/NiPoint3.h"
// In-class bodies of the former Point stand-in.
__forceinline NiPoint3::NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz)
{}
inline NiPoint3 NiPoint3::operator-() const
{
    return NiPoint3(-x, -y, -z);
}
__forceinline NiPoint3 NiPoint3::operator*(float scalar) const
{
    return NiPoint3(scalar * x, scalar * y, scalar * z);
}
__forceinline NiPoint3 NiPoint3::operator/(float scalar) const
{
    float inverse = 1.0f / scalar;
    return NiPoint3(x * inverse, y * inverse, z * inverse);
}
inline bool NiPoint3::operator==(const NiPoint3& other) const
{
    return other.x == x && other.y == y && other.z == z;
}
#include "../../../../include/NiRTTI.h"
#include "../../../../include/BSSimpleList.h"
#include "../../../../include/PROCESS_TYPE.h"
#include "../../../../include/Actor.h"
// ActorDeletionQueue_projectile: local type (was include/ActorDeletionQueue.h, which had no evidence of one real class); its methods are 0x0096d450 ProcessLists::AddReference, 0x0096d470 ProcessLists::RemoveReference, 0x0096d490 ProcessLists::GetSystemTimeClock
// PathfindQueueStorage_projectile: local type (was include/PathfindQueueStorage.h, which had no evidence of one real class); its methods are 0x0096aaf0 ProcessArray::RemoveActor
class MobileObject;

class PathfindQueueStorage_projectile
{
public:
    void ProcessArray_RemoveActor_0096aaf0(MobileObject* apObject, int aeLevel);
};

class MobileObject;
class ActorSV;
struct ReferenceView;

class ActorDeletionQueue_projectile
{
public:
    unsigned int pad;
    PathfindQueueStorage_projectile storage;
    unsigned char unk05[3];

    void ProcessLists_RemoveReference(MobileObject*, int);
    void ProcessLists_RemoveReference(ActorSV*, int);
    void ProcessLists_RemoveReference(ReferenceView*, int);
    float ProcessLists_GetSystemTimeClock();
    void ProcessLists_AddReference(MobileObject*, int, bool, bool, bool);
    void ProcessLists_AddReference(ActorSV*, int, bool, bool, ActorSV*);
};
#include "../../../../include/TESObjectCELL.h"
#include "../../../../include/BGSProjectile.h"
#include "../../../../include/BGSSaveFormBuffer.h"
#include "../../../../include/BSMultiBoundRoom.h"
#include "../../../../include/BaseProcess.h"
#include "../../../../include/Creature.h"
#include "../../../../include/FlameProjectile.h"
#include "../../../../include/BeamProjectile.h"
#include "../../../../include/HighProcess.h"
#include "../../../../include/MobileObject.h"
#include "../../../../include/NiAVObject.h"
#include "../../../../include/PathingRequest.h"
#include "../../../../include/PlayerCharacter.h"
#include "../../../../include/Projectile.h"
#include "../../../../include/NiPoint3.h"
#include "../../../../include/TESObjectLIGH.h"
// TESObjectWEAP forward-declares an enum where BaseProcess uses a typedef.
// This file only needs the weapon RTTI; isolate the unused weapon sound enum.
#define SOUND_LEVEL ProjectileWeaponSoundLevel
#include "../../../../include/TESObjectWEAP.h"
#undef SOUND_LEVEL
#include "../../../../include/BSOcclusionPlane.h"
#include "../../../../include/BSSoundHandle.h"
#include "../../../../include/EffectSetting.h"
#include "../../../../include/GO.h"
#include "../../../../include/InventoryStackRecord.h"
#include "../../../../include/NiNode.h"
#include "../../../../include/NiPlane.h"
#include "../../../../include/NiPointLight.h"
#include "../../../../include/NiTimeController.h"
#include "../../../../include/RecursiveSpinLock.h"
#include "../../../../include/Setting.h"
#include "../../../../include/TESObjectREFR.h"
#include "../../../../include/TESWorldSpace.h"
#include "../../../../include/NiPoint3.h"
#include "../../../../include/hkReferencedObject.h"
#include "../../../../include/hkpCharacterContext.h"



class TESFile;


class TESObjectREFR_LoadProxy
{
  public:
    bool Load(TESFile* apFile);
};


extern float DAT_01016970;
extern float DAT_01022958;
#include "../../../../include/ActorValueOwner.h"
#include "../../../../include/BGSLoadGameBuffer.h"
#include "../../../../include/FormChangeMask.h"
#include "../../../../include/CachedValuesOwner.h"
#include "../../../../include/ExtraDataList.h"
#include "../../../../include/NiAdditionalGeometryData.h"
#include "../../../../include/TESModel.h"

#include "../../../../include/BGSLoadFormBuffer.h"
#include "../../../../include/NP.h"
#include "../../../../include/NiPoint3.h"

// @fnv 0x0094df60
bool PlayerCharacter::IsSleepingOrResting()
{
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x654) > 0)
        return true;
    return false;
}

// Loads the projectile from a TESFile by delegating to the TESObjectREFR load proxy and returns the result.
// @fnv 0x009bd830
// pdb: Projectile::Load | Projectile.obj | debug, upstream name already matches, high
// pdb params: apFile
// pdb locals: bresult
bool Projectile::Load(TESFile* apFile)
{
    bool result = reinterpret_cast<TESObjectREFR_LoadProxy*>(this)->Load(apFile);
    return result;
}

// Returns true if the projectile's proximity trigger fires or the base Projectile check returns true.
// @fnv 0x009b4d40
// pdb: GrenadeProjectile::IsPermanent | GrenadeProjectile.obj | retail, vtable slot, high
bool FlameProjectile::IsProximityDetonationTriggered()
{
    typedef bool(__thiscall * IsProximityTriggeredFn)(FlameProjectile*);
    return ((IsProximityTriggeredFn)(*reinterpret_cast<void***>(this))[198])(this) ||
           reinterpret_cast<Projectile*>(this)->Projectile::IsProximityDetonationTriggered();
}

// @fnv 0x009bbc70
// pdb: Projectile::Projectile | Projectile.obj | debug, call graph (shared callers), high
// pdb params: abAdd
Projectile::Projectile(bool) : m_pMenuLight(0), m_pExplosionEffect(0), m_pActorCause(0)
{
    pCurrentProcess = 0;
    wordC8 = 0;
    floatCC = 1.0f;
    floatD0 = 1.0f;
    floatD4 = 0.0f;
    floatD8 = 0.0f;
    floatDC = 0.0f;
    floatE0 = 1.0f;
    float110 = 0.0f;
    floatEC = 0.0f;
    floatF0 = 0.0f;
    *reinterpret_cast<NiPoint3*>(&kMovementDirection) = *reinterpret_cast<const NiPoint3*>(&NiPoint3::ZERO);
    wordF8 = 0;
    wordFC = 0;
    word100 = 0;
    m_pMenuLight = 0;
    m_pExplosionEffect = 0;
    m_pActorCause = 0;
    byte118 = 0;
    float124 = 0.0f;
    floatE4 = DAT_01016970;
    floatE8 = 0.0f;
    byte90 = 0;
    m_kImpactTransform.ResetToIdentity();
    word140 = 0;
    word144 = 0;
    floatF4 = 1.0f;
    byte148 = 0;
    float14C = DAT_01022958;
    SetInitializationState(false);
}

// The shared Projectile has no declaration for this field accessor.
// @fnv 0x00453700
float __fastcall GetProjectileTransformFlag(Projectile* projectile)
{
    return projectile->TransformFlagFloatData;
}

struct blob1
{
    char b[1];
};
struct RayCastHitResult
{
    struct blob1 DidHit();
    void reset();
    char m_vHitNormal[16];
    float m_fHitFraction;
    int m_iExtraInfo;
    char m_auiShapeKeys[8];
};
typedef char _sizecheck_hkpShapeRayCastCollectorOutput[sizeof(RayCastHitResult) == 32 ? 1 : -1];
struct ShapeRayCastOutput : public RayCastHitResult
{
    void changeLevel(int);
    void setKey(unsigned int);
    void reset();
    void _reset();
    char m_uiShapeKeys[32];
    int m_uiShapeKeyIndex;
    char _pad_44[12];
};
typedef char _sizecheck_hkpShapeRayCastOutput[sizeof(ShapeRayCastOutput) == 80 ? 1 : -1];
struct WorldRayCastOutput : public ShapeRayCastOutput
{
    struct blob1 DidHit();
    void reset();
    void* m_pRootCollidable;
    char _pad_54[12];
};
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 231
typedef char _sizecheck_hkpWorldRayCastOutput[sizeof(WorldRayCastOutput) == 96 ? 1 : -1];
#endif
#line 232
struct FUN_009c1a70_shell : public WorldRayCastOutput
{
    WorldRayCastOutput* CopyRayCastResultAndRootCollidable(void*);
};

struct Dummy_009c1aa0
{
    void ProcessEntries_009c1aa0(void*);
};

// @fnv 0x009c1a70
// src: GUESS 0x009c1a70 (confidence: medium)
WorldRayCastOutput* FUN_009c1a70_shell::CopyRayCastResultAndRootCollidable(void* apSource)
{
    reinterpret_cast<Dummy_009c1aa0*>(this)->ProcessEntries_009c1aa0(apSource);
    m_pRootCollidable = static_cast<WorldRayCastOutput*>(apSource)->m_pRootCollidable;
    return this;
}

void __cdecl Deallocate(void*);
namespace p07 {
struct DtorStandIn
{
    void FUN_0083dec0();
};
struct DelStandIn
{
    void* Destroy(unsigned int flags);
};
// Calls FUN_0083dec0 on this, frees this when flags has bit 0 set, and returns this.
// @fnv 0x009bc890
// pdb: ProjectileTarget::`scalar deleting destructor' | Projectile.obj | retail, call graph (shared callers), high
void* DelStandIn::Destroy(unsigned int flags)
{
    ((DtorStandIn*)this)->FUN_0083dec0();
    if (flags & 1)
        Deallocate(this);
    return this;
}
}

class ActiveEffect;
class ActorMover;
class AlchemyItem;
struct BGSImpactDataSet;
class BGSPerk;
class BGSPerkEntry;
class BGSTextureSet;
class BSAnimGroupSequence;
class BSAnimNote;
class BSFaceGenAnimationData;
class CombatController;
class ActorCombatGroup;
class ContinuousBeamProjectile;
class EffectItem;
class FurnitureMark;
class IDebugText;
class MagicCaster;
class MagicItem;
class MagicProjectile;
class MagicTarget;
class PathingAvoidNodeArray;
class PathingLocation;
class QueuedFile;
class SpellItem;
class TESActorBase;
class TESBoundObject;
class TESClass;
class TESCombatStyle;
class TESFaction;
class TESIdleForm;
class TESObject;
class TESObjectBOOK;
class TESObjectCELL;
class TESPackage;
class TESRace;
class TESSkill;
class TESTopic;
class TargetEntry;
class TrespassPackage;
class WeaponObject;
class bhkCharacterController;
class bhkRagdollController;
class bhkRigidBody;
class hkStatisticsCollector;
class hkVector4;
class hkpRigidBody;
namespace fnv_0080f7b0 {
struct Animation;
struct BipedAnim;
struct CombatGroupCollection;
struct Crime;
struct DialogueResponse;
struct DetectionParameters;
struct BooleanFloatQuery;
struct MagicEffectCollection;
struct LocationDescriptor;
struct TrapEntry;
struct bhkRagdollPenetrationUtil;
struct PhysicsSimulationContext;
struct CharacterProxyConfiguration;
struct Vector4Data;
struct hkpCharacterProxy;
struct CharacterPhysicsController;
struct blob1
{
    char b[1];
};
struct blob12
{
    char b[12];
};

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 345
typedef char _sizecheck_ActorValueOwner[sizeof(ActorValueOwner) == 4 ? 1 : -1];
#endif
#line 346

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 347
typedef char _sizecheck_CachedValuesOwner[sizeof(CachedValuesOwner) == 4 ? 1 : -1];
#endif
#line 348
using ::NiMemObject;
typedef char _sizecheck_NiMemObject[sizeof(NiMemObject) == 1 ? 1 : -1];
// The shared MobileObject has no setter for this flag.
struct MobileObjectFlagSetter : MobileObject
{
    void SetThirdActorFlag(bool value);
};

// @fnv 0x0080f7b0
void MobileObjectFlagSetter::SetThirdActorFlag(bool bVal)
{
    *reinterpret_cast<char*>(&bRunsInLow) = static_cast<char>(bVal);
}
}  // namespace fnv_0080f7b0

struct FUN_00978f10_shell
{
    void __thiscall Projectile_IsEditorCreated();
    void __thiscall Projectile_IsPermanent();
};

// @fnv 0x00978f10
// src: COMMUNITY 0x00978f10
// pdb: Projectile::IsPermanent | BeamProjectile.obj | retail, upstream name already matches, high
void __thiscall FUN_00978f10_shell::Projectile_IsPermanent()
{
    Projectile_IsEditorCreated();
}

struct FUN_009bb940
{
    char _pad[0x1c];
    hkReferencedObject* ref;
    ~FUN_009bb940();
    void* FUN_009b3490(unsigned int flags);  // scalar deleting destructor
};

// Releases the referenced object if present and clears the pointer.
// @fnv 0x009bb940
// pdb: Projectile::ImpactData::~ImpactData | Projectile.obj | retail, object-file run extension, low
FUN_009bb940::~FUN_009bb940()
{
    if (this->ref)
        this->ref->removeReference();
    this->ref = 0;
}

struct FUN_009c19e0_shell
{
    int mFlags;
    bool __thiscall IsFlagSet();
};

// @fnv 0x009c19e0
// pdb: bhkPickData::GetFilter | Projectile.obj | debug, object-file run extension, low
bool __thiscall FUN_009c19e0_shell::IsFlagSet()
{
    return (mFlags & 0x4000) != 0;
}

struct hkVector4;
NiPoint3& __cdecl SetNiPoint3FromHkVector4(NiPoint3&, hkVector4 const&);
struct Proxy
{
    hkVector4 const& _ref_006815c0();
    NiPoint3& bhkPickData_NiGetFrom(NiPoint3&);
};
// @fnv 0x004585f0
// src: COMMUNITY 0x004585f0
// pdb: bhkPickData::GetFrom | TES.obj | debug, object-file run extension, low
// pdb params: arFrom
NiPoint3& Proxy::bhkPickData_NiGetFrom(NiPoint3& aPoint)
{
    return SetNiPoint3FromHkVector4(aPoint, _ref_006815c0());
}

struct hkVector4;

NiPoint3& __cdecl SetNiPoint3FromHkVector4(NiPoint3&, hkVector4 const&);

struct FUN_004587f0_shell
{
    hkVector4& bhkPickData_GethkTo();
    NiPoint3& bhkPickData_NiGetTo(NiPoint3& a);
};

// @fnv 0x004587f0
// src: COMMUNITY 0x004587f0
// pdb: bhkPickData::GetTo | TES.obj | debug, object-file run extension, low
// pdb params: arTo
NiPoint3& FUN_004587f0_shell::bhkPickData_NiGetTo(NiPoint3& aPoint)
{
    return SetNiPoint3FromHkVector4(aPoint, bhkPickData_GethkTo());
}

struct FUN_00458820_shell
{
    void bhkPickData_CalcTo();
    void* bhkPickData_GethkTo();
};

// @fnv 0x00458820
// src: COMMUNITY 0x00458820
// pdb: bhkPickData::GethkTo | TES.obj | debug, upstream name already matches, high
void* FUN_00458820_shell::bhkPickData_GethkTo()
{
    bhkPickData_CalcTo();
    return (void*)((char*)this + 0x10);
}


extern unsigned int DialogueRandom();
extern double g_d100;

// Computes a threshold from GetTargetRadius() times g_d100 and returns true if DialogueRandom() % 100 is below it.
// @fnv 0x004fdf60
bool PathingRequest::IsRandomBelowRadiusThreshold()
{
    unsigned int threshold = (unsigned int)(int)(GetTargetRadius() * g_d100);
    unsigned int random = DialogueRandom() % 100;
    if (random < threshold)
        return true;
    return false;
}

void __cdecl _Deallocate(void*);
// Runs the destructor (0x009bb940), then frees the object when the low flag bit is set, and returns the object pointer.
// @fnv 0x009b3490
// pdb: Projectile::ImpactData::`scalar deleting destructor' | FlameProjectile.obj | debug, object-file gap fill, medium
void* FUN_009bb940::FUN_009b3490(unsigned int flags)
{
    this->FUN_009bb940::~FUN_009bb940();
    if (flags & 1)
        _Deallocate(this);
    return this;
}


// @fnv 0x009bc870
// src: XBOX_PDB 0x009bc870
// pdb: BGSProjectile::GetSupersonic | Projectile.obj | debug, upstream name already matches, high
bool BGSProjectile::GetSupersonic()
{
    return this->GetFlag(0x80);
}


// @fnv 0x009c2e60
// pdb: BGSProjectile::GetPassThroughSmTransp | Projectile.obj | debug, call graph, high
bool BGSProjectile::IsFlag200Set() const
{
    return GetFlag(0x200);
}


struct ShadowSceneNode;
struct Flt
{
    operator unsigned int() const;
};

struct Holder
{
    char _pad[0x114];
    Flt m;
    void Projectile_FreeLight();
};
// @fnv 0x009c3e10
// src: COMMUNITY 0x009c3e10
// pdb: Projectile::DetachLight | Projectile.obj | debug, object-file gap fill, medium
void Holder::Projectile_FreeLight()
{
    if ((unsigned int)m)
    {
        ((ExtraDataList*)NiAdditionalGeometryData::GetShadowSceneNodeForIndex(0))
            ->Set3DObject((NiAVObject*)(unsigned int)m);
        ((NP*)&m)->operator=(static_cast<void*>(0));
    }
}

namespace fnv_009c3e60 {
float __cdecl BSMAX_00404010(float, float);
float __cdecl BSMIN(float, float);
struct Flt
{
    operator unsigned int() const;
};

struct Holder
{
    char _a[0xE0];
    float f0;
    char _b[0x114 - 0xE0 - 4];
    Flt f1;
    bool Projectile_IsFlagSet(int);
    void Projectile_UpdateLight();
};
// @fnv 0x009c3e60
// src: XBOX_PDB 0x009c3e60
// pdb: Projectile::UpdateLight | Projectile.obj | debug, upstream name already matches, high
void Holder::Projectile_UpdateLight()
{
    if ((unsigned int)f1)
    {
        if (Projectile_IsFlagSet(0x20))
        {
            ((NiPointLight*)(unsigned int)f1)->NiLight_SetDimmer(BSMAX_00404010(0.0f, BSMIN(1.0f, f0)));
        }
    }
}
}  // namespace fnv_009c3e60

struct ListNode9c
{
    bool _ref_008256d0();
    void* _ref_006815c0();
    ListNode9c* _ref_00726070();
};
struct Item9c
{
    void* item;
};
struct FUN_009c3ee0_shell
{
    Item9c* FindItemByKey(void* key);
};
// Walks the linked list starting at this+0x88 and returns the first record whose item equals key, or null.
// @fnv 0x009c3ee0
// pdb: Projectile::GetImpactData | Projectile.obj | debug, object-file gap fill, medium
// pdb params: apRef
// pdb locals: plist, presult, pdata
Item9c* FUN_009c3ee0_shell::FindItemByKey(void* key)
{
    Item9c* result = 0;
    ListNode9c* node = (ListNode9c*)((char*)this + 0x88);
    while (result == 0 && node != 0 && !node->_ref_008256d0())
    {
        Item9c* record = *(Item9c**)node->_ref_006815c0();
        node = node->_ref_00726070();
        if (record->item == key)
        {
            result = record;
        }
    }
    return result;
}

extern Setting originalRuntimeFloatSetting657;

// Returns (a * b + (1.0 - b) * *originalRuntimeFloatSetting657.Float()) * c, blending a with the runtime float setting and scaling by c.
// @fnv 0x009c3f50
// pdb: Projectile::ComputeSpeed | Projectile.obj | debug, object-file gap fill, medium
// pdb params: afSpeed, afPower, afSpeedMult
float __cdecl BlendWithSetting(float afValue, float afBlend, float afScale)
{
    return (afValue * afBlend + (1.0 - afBlend) * *originalRuntimeFloatSetting657.Float()) * afScale;
}

struct NiPoint3Helper
{
    float GetLengthSquared();
    void ComputeMagnitude();
};
struct Dummy009c4e60
{
    void Projectile_SetMovementDelta(NiPoint3 aDelta, bool abAddDistance);
};
// Stores a NiPoint3 at offset 0x104; if b is set, adds the helper's value at 0x104 to the float at 0x110, otherwise calls the helper's other method.
// @fnv 0x009c4e60
// src: XBOX_PDB 0x009c4e60
// pdb: Projectile::SetMovementDelta | Projectile.obj | retail, upstream name already matches, high
// pdb params: aDelta, abAddDistance
void Dummy009c4e60::Projectile_SetMovementDelta(NiPoint3 aDelta, bool abAddDistance)
{
    *(NiPoint3*)((char*)this + 0x104) = *(const NiPoint3*)&aDelta;
    if (abAddDistance)
    {
        *(float*)((char*)this + 0x110) += ((NiPoint3Helper*)((char*)this + 0x104))->GetLengthSquared();
    }
    else
    {
        ((NiPoint3Helper*)((char*)this + 0x104))->ComputeMagnitude();
    }
}

struct FUN_009c4f90_This
{
    void Projectile_StopCountdownSound();
};
// @fnv 0x009c4f90
// src: XBOX_RETAIL_PDB 0x009c4f90
// pdb: Projectile::StopCountdownSound | Projectile.obj | retail, object-file run extension, high
void FUN_009c4f90_This::Projectile_StopCountdownSound()
{
    if (reinterpret_cast<BSSoundHandle*>(reinterpret_cast<char*>(this) + 0x134)->IsValid())
    {
        reinterpret_cast<BSSoundHandle*>(reinterpret_cast<char*>(this) + 0x134)->Stop();
        if (reinterpret_cast<BSSoundHandle*>(reinterpret_cast<char*>(this) + 0x134)->IsValid())
            reinterpret_cast<BSSoundHandle*>(reinterpret_cast<char*>(this) + 0x134)->Release();
    }
}

struct S5870_Buf
{
    virtual unsigned char V0();
};
struct S5870_Impact
{
    void Projectile_FinishLoadGame(S5870_Buf*);
};
struct S5870_Base
{
    void MobileObject_FinishLoadGame(S5870_Buf*);
};
struct S5870_List
{
    struct S5870_Impact** _ref_006815c0();
    S5870_List* _ref_00726070();
};
struct S5870_Holder
{
    void Projectile_FinishLoadGame(S5870_Buf*);
};
// @fnv 0x009c5870
// src: XBOX_PDB 0x009c5870
void S5870_Holder::Projectile_FinishLoadGame(S5870_Buf* pBuffer)
{
    S5870_List* pCurrentElementNext;
    ((S5870_Base*)this)->MobileObject_FinishLoadGame(pBuffer);
    if (pBuffer->V0() >= 14)
    {
        pCurrentElementNext = (S5870_List*)((char*)this + 0x88);
        while (pCurrentElementNext)
        {
            S5870_Impact* pimpact;
            pimpact = *pCurrentElementNext->_ref_006815c0();
            if (pimpact)
                pimpact->Projectile_FinishLoadGame(pBuffer);
            pCurrentElementNext = pCurrentElementNext->_ref_00726070();
        }
    }
}

struct ST_00a59400
{
    void NiMatrix3_ToEulerAnglesZXY(float*, float*, float*);
};
struct ST_00931e50
{
    virtual void v0(float);
    virtual void v1(float);
    virtual void v2(float);
    virtual void v3(float);
    virtual void v4(float);
    virtual void v5(float);
    virtual void v6(float);
    virtual void v7(float);
    virtual void v8(float);
    virtual void v9(float);
    virtual void v10(float);
    virtual void v11(float);
    virtual void v12(float);
    virtual void v13(float);
    virtual void v14(float);
    virtual void v15(float);
    virtual void v16(float);
    virtual void v17(float);
    virtual void v18(float);
    virtual void v19(float);
    virtual void v20(float);
    virtual void v21(float);
    virtual void v22(float);
    virtual void v23(float);
    virtual void v24(float);
    virtual void v25(float);
    virtual void v26(float);
    virtual void v27(float);
    virtual void v28(float);
    virtual void v29(float);
    virtual void v30(float);
    virtual void v31(float);
    virtual void v32(float);
    virtual void v33(float);
    virtual void v34(float);
    virtual void v35(float);
    virtual void v36(float);
    virtual void v37(float);
    virtual void v38(float);
    virtual void v39(float);
    virtual void v40(float);
    virtual void v41(float);
    virtual void v42(float);
    virtual void v43(float);
    virtual void v44(float);
    virtual void v45(float);
    virtual void v46(float);
    virtual void v47(float);
    virtual void v48(float);
    virtual void v49(float);
    virtual void v50(float);
    virtual void v51(float);
    virtual void v52(float);
    virtual void v53(float);
    virtual void v54(float);
    virtual void v55(float);
    virtual void v56(float);
    virtual void v57(float);
    virtual void v58(float);
    virtual void v59(float);
    virtual void v60(float);
    virtual void v61(float);
    virtual void v62(float);
    virtual void v63(float);
    virtual void v64(float);
    virtual void v65(float);
    virtual void v66(float);
    virtual void v67(float);
    virtual void v68(float);
    virtual void v69(float);
    virtual void v70(float);
    virtual void v71(float);
    virtual void v72(float);
    virtual void v73(float);
    virtual void v74(float);
    virtual void v75(float);
    virtual void v76(float);
    virtual void v77(float);
    virtual void v78(float);
    virtual void v79(float);
    virtual void v80(float);
    virtual void v81(float);
    virtual void v82(float);
    virtual void v83(float);
    virtual void v84(float);
    virtual void v85(float);
    virtual void v86(float);
    virtual void v87(float);
    virtual void v88(float);
    virtual void v89(float);
    virtual void v90(float);
    virtual void v91(float);
    virtual void v92(float);
    virtual void v93(float);
    virtual void v94(float);
    virtual void v95(float);
    virtual void v96(float);
    virtual void v97(float);
    virtual void v98(float);
    virtual void v99(float);
    virtual void v100(float);
    virtual void v101(float);
    virtual void v102(float);
    virtual void v103(float);
    virtual void v104(float);
    virtual void v105(float);
    virtual void v106(float);
    virtual void v107(float);
    virtual void v108(float);
    virtual void v109(float);
    virtual void v110(float);
    virtual void v111(float);
    virtual void v112(float);
    virtual void v113(float);
    virtual void v114(float);
    virtual void v115(float);
    virtual void v116(float);
    virtual void v117(float);
    virtual void v118(float);
    virtual void v119(float);
    virtual void v120(float);
    virtual void v121(float);
    virtual void v122(float);
    virtual void v123(float);
    virtual void v124(float);
    virtual void v125(float);
    virtual void v126(float);
    virtual void v127(float);
    virtual void v128(float);
    virtual void v129(float);
    virtual void v130(float);
    virtual void v131(float);
    virtual void v132(float);
    virtual void v133(float);
    virtual void v134(float);
    virtual void v135(float);
    virtual void v136(float);
    virtual void v137(float);
    virtual void v138(float);
    virtual void v139(float);
    virtual void v140(float);
    virtual void v141(float);
    virtual void v142(float);
    virtual void v143(float);
    virtual void v144(float);
    virtual void v145(float);
    virtual void v146(float);
    virtual void v147(float);
    virtual void v148(float);
    virtual void v149(float);
    virtual void v150(float);
    virtual void v151(float);
    virtual void v152(float);
    virtual void v153(float);
    virtual void v154(float);
    virtual void v155(float);
    virtual void v156(float);
    virtual void v157(float);
    virtual void v158(float);
    virtual void v159(float);
    virtual void v160(float);
    virtual void v161(float);
    virtual void v162(float);
    virtual void v163(float);
    virtual void v164(float);
    virtual void v165(float);
    virtual void v166(float);
    virtual void v167(float);
    virtual void v168(float);
    virtual void v169(float);
    virtual void v170(float);
    virtual void v171(float);
    virtual void v172(float);
    virtual void v173(float);
    virtual void v174(float);
    virtual void v175(float);
    virtual void v176(float);
    virtual void vm(float);
    void MobileObject_SetLooking(float);
    void Projectile_SetProjectileOrientation(ST_00a59400*);
};
// @fnv 0x009c6330
// src: XBOX_PDB 0x009c6330
// pdb: Projectile::SetProjectileOrientation | Projectile.obj | retail, upstream name already matches, high
// pdb params: rot
// pdb locals: fy, fz, fx
void ST_00931e50::Projectile_SetProjectileOrientation(ST_00a59400* rot)
{
    float c;
    float b;
    float a;
    rot->NiMatrix3_ToEulerAnglesZXY(&b, &a, &c);
    vm(b);
    MobileObject_SetLooking(a);
}

struct FUN_00563200_Struct
{
    int pad[4];
    int field10;
    int MaskWithField(int);
};
// @fnv 0x00563200
int FUN_00563200_Struct::MaskWithField(int a)
{
    return field10 & a;
}

struct FUN_00644660_holder
{
    char _pad[0xE0];
    float _e0;
    float GetE0();
};
// @fnv 0x00644660
float FUN_00644660_holder::GetE0()
{
    return _e0;
}

struct FUN_009b4440_shell
{
    char _pad[256];
    unsigned int _val100;
    unsigned int Projectile_GetDesiredTarget();
};
// @fnv 0x009b4440
// src: XBOX_PDB 0x009b4440
unsigned int FUN_009b4440_shell::Projectile_GetDesiredTarget()
{
    return _val100;
}

struct FUN_009baba0_shell
{
    char pad[0x150];
    unsigned int val;
    bool MissileProjectile_IsPermanent();
};
// @fnv 0x009baba0
// src: COMMUNITY 0x009baba0
// pdb: MissileProjectile::IsPermanent | MissileProjectile.obj | retail, upstream name already matches, high
bool FUN_009baba0_shell::MissileProjectile_IsPermanent()
{
    return val == 4 || ((Projectile*)this)->Projectile::IsProximityDetonationTriggered();
}

struct FUN_009c0050_shell
{
    char _pad[0x154];
    int _field;
    void SetField(int value);
};

// @fnv 0x009c0050
void FUN_009c0050_shell::SetField(int value)
{
    _field = value;
}

struct FUN_009bba90_shell
{
    int m_00;
    char m_04[12];
    char m_10[12];
    int m_1c;
    int m_20;
    int m_24;
    char m_28;
    char m_29;
    short m_2a;
    short m_2c;

    void Projectile_ImpactData_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// @fnv 0x009bba90
// src: COMMUNITY 0x009bba90
// pdb: Projectile::ImpactData::LoadGame | Projectile.obj | retail, upstream name already matches, high
// pdb params: apLoadGameBuffer
void FUN_009bba90_shell::Projectile_ImpactData_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->ReadTypedData(static_cast<void*>(&m_04), 12u);
    apLoadGameBuffer->ReadTypedData(static_cast<void*>(&m_10), 12u);
    apLoadGameBuffer->ReadTypedData(static_cast<void*>(&m_20), 4u);
    apLoadGameBuffer->ReadTypedData(static_cast<void*>(&m_24), 4u);
    apLoadGameBuffer->ReadTypedData(static_cast<void*>(&m_28), 1u);
    if (apLoadGameBuffer->GetVersion() >= 0x11)
    {
        apLoadGameBuffer->ReadTypedData(static_cast<void*>(&m_2a), 2u);
        apLoadGameBuffer->ReadTypedData(static_cast<void*>(&m_2c), 2u);
    }
    apLoadGameBuffer->ReadFormIdentifier(this);
}

namespace fnv_009bbb40 {

int __cdecl GetHavokWorldObjectCountInSceneGraph(NiAVObject*);
hkReferencedObject* __cdecl FindCollisionObjectByIndex(NiAVObject*, int);
void __cdecl _fnv_call_845cc0(const char*, ...);

struct FUN_009bbb40_shell
{
    TESObjectREFR* m_00;
    char m_04[12];
    char m_10[12];
    hkReferencedObject* m_1c;
    int m_20;
    int m_24;
    char m_28;
    char m_29;
    short m_2a;
    short m_2c;

    void Projectile_FinishLoadGame(void* apLoadGameBuffer);
};

// @fnv 0x009bbb40
// src: XBOX_RETAIL_PDB 0x009bbb40
// pdb: Projectile::FinishLoadGame | Projectile.obj | retail, string-set bridge, high
// pdb params: apLoadGameBuffer
// pdb locals: plist, pimpact
void FUN_009bbb40_shell::Projectile_FinishLoadGame(void* apLoadGameBuffer)
{
    if (m_2a && m_2c != -1 && m_00)
    {
        short count = GetHavokWorldObjectCountInSceneGraph(reinterpret_cast<NiAVObject*>(m_00->GetNiNode()));
        if (m_2a != count)
        {
            _fnv_call_845cc0("AI: World object count has changed on object %s %08 from %i to %i", m_00->GetName(),
                             m_00->GetHavokWorldObjectCountInSceneGraph_0084e3a0(), m_2a, count);
        }
        else if (m_2c != -1)
        {
            m_1c = FindCollisionObjectByIndex(reinterpret_cast<NiAVObject*>(m_00->GetNiNode()), m_2c);
            if (m_1c)
                m_1c->addReference();
        }
    }
}
}  // namespace fnv_009bbb40

class NiObjectNET;
namespace fnv_009bdff0 {


void __cdecl TESObjectREFR_AddMasterParticleAddonNodes(TESObjectREFR*);
bool __cdecl TESObjectREFR_HasAddonFlags(NiNode*);

struct FUN_009bdff0_shell
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void vfn_1c8(int);
    virtual void v115();
    virtual NiAVObject* vfn_1d0();

    void UpdateNodeTransform(int, int);
    void Projectile_Init3D();
};

// @fnv 0x009bdff0
// src: XBOX_PDB 0x009bdff0
// pdb: Projectile::Init3D | Projectile.obj | retail, upstream name already matches, high
// pdb locals: pn
void FUN_009bdff0_shell::Projectile_Init3D()
{
    vfn_1c8(0);
    NiAVObject* pn = vfn_1d0();
    if (pn)
    {
        pn->NiAVObject_SetScale(1.0f);
        UpdateNodeTransform(1, 0);
        if (pn->IsSceneNode() && TESObjectREFR_HasAddonFlags(pn->IsSceneNode()))
            TESObjectREFR_AddMasterParticleAddonNodes((TESObjectREFR*)pn->IsSceneNode());
        NiTimeController::UpdateControllersForTarget((NiObjectNET*)pn);
    }
}
}  // namespace fnv_009bdff0

namespace fnv_009bf370 {


struct Dummy009c4e60
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual const NiPoint3* GetPos();

    void Projectile_SetMovementDelta(NiPoint3, bool);
};

struct FUN_009bf370_shell : Dummy009c4e60
{
    char pad_04[248];
    TESObjectREFR* m_fc;

    void MobileObject_Move(float, const NiPoint3&, int);
    void Projectile_Move(float afDeltaTime, NiPoint3 aDeltaMove);
};

// @fnv 0x009bf370
// src: XBOX_RETAIL_PDB 0x009bf370
// pdb: Projectile::Move | Projectile.obj | retail, object-file run extension, high
// pdb params: afDeltaTime
// pdb locals: rdeltaMove, fdelta
void FUN_009bf370_shell::Projectile_Move(float afDeltaTime, NiPoint3 aDeltaMove)
{
    NiPoint3 vecStartPos = *reinterpret_cast<const NiPoint3*>(GetPos());
    if (m_fc && m_fc->IsActor())
    {
        Actor* actor = (Actor*)m_fc;
        if (actor->GetActorValue(static_cast<ActorValue::Index>(0x33)) > 0)
        {
            afDeltaTime *= 1.0f / hkpCharacterContext::GetReferenceTimeStep();
        }
    }
    MobileObject_Move(afDeltaTime, aDeltaMove, 0xf);
    NiPoint3 vecEndPos = *reinterpret_cast<const NiPoint3*>(GetPos());
    Projectile_SetMovementDelta(((NiPoint3*)&vecEndPos)->operator-(*reinterpret_cast<const NiPoint3*>(&vecStartPos)), true);
}
}  // namespace fnv_009bf370

struct _ref_006815c0
{
    _ref_006815c0();
    char pad[12];
};

struct FUN_009bffb0
{
    int m_00;
    _ref_006815c0 m_04;
    _ref_006815c0 m_10;
    int m_1c;
    int m_20;
    int m_24;
    char m_28;
    char m_29;
    short m_2a;
    short m_2c;

    FUN_009bffb0();
};

// Initializes the object: zeroes m_00, sets m_04 to NiPoint3::ZERO, initializes the plane at m_10, and sets m_1c, m_20, m_24, m_28, m_29, m_2a and m_2c.
// @fnv 0x009bffb0
// pdb: Projectile::ImpactData::ImpactData | Projectile.obj | debug, call graph, high
FUN_009bffb0::FUN_009bffb0() : m_29(1)
{
    m_00 = 0;
    *(NiPoint3*)&m_04 = *(const NiPoint3*)&NiPoint3::ZERO;
    ((NiPlane*)&m_10)->HasEqualComponents(NiPoint3::ZERO);
    m_1c = 0;
    m_20 = 0x24;
    m_24 = 0xffffffff;
    m_28 = 0;
    m_2a = 0;
    m_2c = 0;
}

struct XActor
{
    void* GetActorBase();
};

struct FUN_009baf30_shell
{
    bool BGSProjectile_GetHasMuzzleFlash() const;
};


int __fastcall Projectile_GetShooter(char*);


void __cdecl MuzzleFlash_SpawnMuzzleFlash(void*, void*);

struct FUN_009c2ff0_shell
{
    void Projectile_SpawnMuzzleFlash();
};

// @fnv 0x009c2ff0
// src: XBOX_PDB 0x009c2ff0
// pdb: Projectile::SpawnMuzzleFlash | Projectile.obj | retail, upstream name already matches, high
// pdb locals: pref, pactor
void FUN_009c2ff0_shell::Projectile_SpawnMuzzleFlash()
{
    if (((FUN_009baf30_shell*)((XActor*)this)->GetActorBase())->BGSProjectile_GetHasMuzzleFlash() &&
        ((TESModel*)((BSMultiBoundRoom*)((XActor*)this)->GetActorBase())->TESCombatStyle_GetAdvancedData())->GetModelLength())
    {
        TESObjectREFR* ref = (TESObjectREFR*)Projectile_GetShooter((char*)this);
        Actor* actor = (ref && ref->IsActor()) ? (Actor*)ref : 0;

        if (ref && !ref->HasHealth(false) && !ref->GetHasKnockedState())
        {
            if (!actor || !actor->Actor_IsReloading())
            {
                MuzzleFlash_SpawnMuzzleFlash(ref, this);
            }
        }
    }
}

namespace fnv_009c30d0 {
struct S9b46c0
{
    bool Projectile_IsFlagSet(int);
};


struct FUN_009c30d0_shell
{
    char pad_00[0xfc];
    TESObjectREFR* m_fc;

    void NotifyActorIfEligible(Actor* apTarget, bool abFlag);
};

// If m_fc is an actor, checks a flag and target condition, then calls SpawnProjectile on the actor when the check passes.
// @fnv 0x009c30d0
// pdb: Projectile::CombatHit | Projectile.obj | debug, object-file gap fill, medium
// pdb params: apCollidee, abPowerAttack
// pdb locals: pshooterActor, bhitTarget
void FUN_009c30d0_shell::NotifyActorIfEligible(Actor* apTarget, bool abFlag)
{
    if (m_fc && m_fc->IsActor())
    {
        bool bResult = true;
        Actor* pActor = (Actor*)m_fc;
        if (!pActor->IsPlayerRef() && ((S9b46c0*)this)->Projectile_IsFlagSet(0x80000) && !pActor->IsCombatTargetHostile(apTarget))
            bResult = false;
        if (bResult)
            pActor->SpawnProjectile(apTarget, abFlag, this, 0);
    }
}
}  // namespace fnv_009c30d0

class TESFaction;
namespace fnv_009c3930 {
typedef int FIGHT_REACTION;


struct GlobalObject2_0040c150
{
    int* Int();
};
extern GlobalObject2_0040c150 g_011cee48;

int __fastcall Projectile_GetShooter(char*);

struct FUN_008b8290_shell
{
    int Actor_GetFactionRank(TESFaction*, bool);
};


struct FUN_009c3930_shell
{
    bool Projectile_GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction);
};

// @fnv 0x009c3930
// src: XBOX_RETAIL_PDB 0x009c3930
// pdb: Projectile::GetMineReactsToTarget | Projectile.obj | retail, call graph (shared callers), high
// pdb params: apTarget, apShooterActor, apOwnerFaction
// pdb locals: bcrimeCaused, bresult, bconsiderShooter, efactionFight
bool FUN_009c3930_shell::Projectile_GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction)
{
    bool bcrimeCaused;
    bool bresult = false;
    bool bconsiderShooter = *g_011cee48.Int() > 0;
    FIGHT_REACTION eFightReaction;

    bcrimeCaused = false;

    if (bconsiderShooter || apTarget != (Actor*)Projectile_GetShooter((char*)this))
    {
        if (!apTarget->HasHealth(false))
        {
            if (!apOwnerFaction || ((FUN_008b8290_shell*)apTarget)->Actor_GetFactionRank(apOwnerFaction, true) == -1)
            {
                eFightReaction =
                    apShooterActor
                        ? (FIGHT_REACTION)apShooterActor->GetReactionToActor(apTarget, &bcrimeCaused)
                        : (FIGHT_REACTION)0;
                if (eFightReaction == 0 || eFightReaction == 1)
                    bresult = true;
            }
        }
    }

    return bresult;
}
}  // namespace fnv_009c3930

namespace fnv_009c4ec0 {

struct XActor
{
    void* GetActorBase();
};

struct SoundH
{
    unsigned int _ref_0084e3a0();
};

struct S3c60
{
    int GetArchetype();
};


struct FUN_00933150_shell
{
    BSSoundHandle PlaySoundByFormID(unsigned int, bool, unsigned int, bool);
};

struct FUN_009c4ec0_shell
{
    void Projectile_StartCountdownSound();
};

// If the sound at offset 0x134 is invalid, copies a sound built from the actor base archetype's sound file ID into it.
// @fnv 0x009c4ec0
// src: XBOX_RETAIL_PDB 0x009c4ec0
// pdb: Projectile::StartCountdownSound | Projectile.obj | retail, object-file run extension, high
// pdb locals: isoundFileID
void FUN_009c4ec0_shell::Projectile_StartCountdownSound()
{
    if (!((BSSoundHandle*)((char*)this + 0x134))->IsValid())
    {
        if (((S3c60*)((XActor*)this)->GetActorBase())->GetArchetype())
        {
            unsigned int isoundFileID =
                ((SoundH*)((S3c60*)((XActor*)this)->GetActorBase())->GetArchetype())->_ref_0084e3a0();
            ((BSSoundHandle*)((char*)this + 0x134))
                ->operator=(((FUN_00933150_shell*)this)->PlaySoundByFormID(isoundFileID, false, 0x40000102, true));
        }
    }
}
}  // namespace fnv_009c4ec0

namespace fnv_009c5af0 {

float __fastcall TESObjectCELL_GetWaterHeight(void*);

struct _ref_006815c0
{
    _ref_006815c0();
    float x, y, z;
};

struct Proxy
{
    NiPoint3& bhkPickData_NiGetFrom(NiPoint3&);
};

struct FUN_004587f0_shell
{
    NiPoint3& bhkPickData_NiGetTo(NiPoint3&);
};


struct FUN_009c5af0_shell : BSOcclusionPlane
{
    bool Projectile_PickAutoWater(Proxy* apPickData, float* afWaterHitRatio);
};

// @fnv 0x009c5af0
// src: XBOX_DEBUG_PDB 0x009c5af0
// pdb: Projectile::PickAutoWater | Projectile.obj | debug, call graph, high
// pdb params: apPickData, afWaterHitRatio
// pdb locals: pcell, fwaterHeight, startPoint, endPoint, ftoWater, length
bool FUN_009c5af0_shell::Projectile_PickAutoWater(Proxy* apPickData, float* afWaterHitRatio)
{
    void* cell5 = (void*)GetCullResult();
    if (cell5 && ((TESObjectCELL*)cell5)->HasWater())
    {
        float fRate = TESObjectCELL_GetWaterHeight(cell5);
        _ref_006815c0 kPos9;
        apPickData->bhkPickData_NiGetFrom(*(NiPoint3*)&kPos9);
        _ref_006815c0 kPos2;
        ((FUN_004587f0_shell*)apPickData)->bhkPickData_NiGetTo(*(NiPoint3*)&kPos2);

        if (kPos9.z > fRate && kPos2.z <= fRate)
        {
            NiPoint3 kDiff2 = ((NiPoint3*)&kPos2)->operator-(*(NiPoint3*)&kPos9);
            float fDist = fRate - kPos9.z;
            *afWaterHitRatio = fDist / ((_ref_006815c0*)&kDiff2)->z;
            return true;
        }
    }
    return false;
}
}  // namespace fnv_009c5af0

namespace fnv_009c3d90 {


struct RefH
{
    bool IsDeleted() const;
};

struct XActor
{
    virtual void* V000() = 0;
    virtual void* V001() = 0;
    virtual void* V002() = 0;
    virtual void* V003() = 0;
    virtual void* V004() = 0;
    virtual void* V005() = 0;
    virtual void* V006() = 0;
    virtual void* V007() = 0;
    virtual void* V008() = 0;
    virtual void* V009() = 0;
    virtual void* V010() = 0;
    virtual void* V011() = 0;
    virtual void* V012() = 0;
    virtual void* V013() = 0;
    virtual void* V014() = 0;
    virtual void* V015() = 0;
    virtual void* V016() = 0;
    virtual void* V017() = 0;
    virtual void* V018() = 0;
    virtual void* V019() = 0;
    virtual void* V020() = 0;
    virtual void* V021() = 0;
    virtual void* V022() = 0;
    virtual void* V023() = 0;
    virtual void* V024() = 0;
    virtual void* V025() = 0;
    virtual void* V026() = 0;
    virtual void* V027() = 0;
    virtual void* V028() = 0;
    virtual void* V029() = 0;
    virtual void* V030() = 0;
    virtual void* V031() = 0;
    virtual void* V032() = 0;
    virtual void* V033() = 0;
    virtual void* V034() = 0;
    virtual void* V035() = 0;
    virtual void* V036() = 0;
    virtual void* V037() = 0;
    virtual void* V038() = 0;
    virtual void* V039() = 0;
    virtual void* V040() = 0;
    virtual void* V041() = 0;
    virtual void* V042() = 0;
    virtual void* V043() = 0;
    virtual void* V044() = 0;
    virtual void* V045() = 0;
    virtual void* V046() = 0;
    virtual void* V047() = 0;
    virtual void* V048() = 0;
    virtual void* V049() = 0;
    virtual void* V050() = 0;
    virtual void* V051() = 0;
    virtual void* V052() = 0;
    virtual void* V053() = 0;
    virtual void* V054() = 0;
    virtual void* V055() = 0;
    virtual void* V056() = 0;
    virtual void* V057() = 0;
    virtual void* V058() = 0;
    virtual void* V059() = 0;
    virtual void* V060() = 0;
    virtual void* V061() = 0;
    virtual void* V062() = 0;
    virtual void* V063() = 0;
    virtual void* V064() = 0;
    virtual void* V065() = 0;
    virtual void* V066() = 0;
    virtual void* V067() = 0;
    virtual void* V068() = 0;
    virtual void* V069() = 0;
    virtual void* V070() = 0;
    virtual void* V071() = 0;
    virtual void* V072() = 0;
    virtual void* V073() = 0;
    virtual void* V074() = 0;
    virtual void* V075() = 0;
    virtual void* V076() = 0;
    virtual void* V077() = 0;
    virtual void* V078() = 0;
    virtual void* V079() = 0;
    virtual void* V080() = 0;
    virtual void* V081() = 0;
    virtual void* V082() = 0;
    virtual void* V083() = 0;
    virtual void* V084() = 0;
    virtual void* V085() = 0;
    virtual void* V086() = 0;
    virtual void* V087() = 0;
    virtual void* V088() = 0;
    virtual void* V089() = 0;
    virtual void* V090() = 0;
    virtual void* V091() = 0;
    virtual void* V092() = 0;
    virtual void* V093() = 0;
    virtual void* V094() = 0;
    virtual void* V095() = 0;
    virtual void* V096() = 0;
    virtual void* V097() = 0;
    virtual void* V098() = 0;
    virtual void* V099() = 0;
    virtual void* V100() = 0;
    virtual void* V101() = 0;
    virtual void* V102() = 0;
    virtual void* V103() = 0;
    virtual void* V104() = 0;
    virtual void* V105() = 0;
    virtual void* V106() = 0;
    virtual void* V107() = 0;
    virtual void* V108() = 0;
    virtual void* V109() = 0;
    virtual void* V110() = 0;
    virtual void* V111() = 0;
    virtual void* V112() = 0;
    virtual void* V113() = 0;
    virtual void* V114() = 0;
    virtual void* V115() = 0;

    virtual void* VirtualResult() = 0;

    void* GetActorBase();
    void Projectile_AttachLight();
};

// @fnv 0x009c3d90
// src: XBOX_PDB 0x009c3d90
// pdb: Projectile::AttachLight | Projectile.obj | retail, upstream name already matches, high
void XActor::Projectile_AttachLight()
{
    if (this->VirtualResult())
    {
        if (reinterpret_cast<EffectSetting*>(this->GetActorBase())->GetLight() &&
            !reinterpret_cast<RefH*>(this)->IsDeleted())
        {
            reinterpret_cast<GO*>(reinterpret_cast<char*>(this) + 0x114)
                ->
                operator=(reinterpret_cast<TESObjectLIGH*>(reinterpret_cast<EffectSetting*>(this->GetActorBase())->GetLight())->GenDynamic(this, this->VirtualResult(), false));
        }
    }
}
}  // namespace fnv_009c3d90

namespace fnv_009bb970 {


int __cdecl GetHavokWorldObjectCountInSceneGraph(NiAVObject*);
int __cdecl GetHavokWorldObjectIndexInSceneGraph(NiAVObject*, void*);

struct FUN_009bb970_shell
{
    TESObjectREFR* m_object;
    unsigned char m_data4[12];
    unsigned char m_data10[12];
    void* m_field1c;
    unsigned int m_field20;
    unsigned int m_field24;
    unsigned char m_field28;
    unsigned char m_field29;
    unsigned short m_field2a;
    unsigned short m_field2c;

    void SaveToBuffer(BGSSaveFormBuffer*);
};

// Writes m_data4, m_data10, m_field20/24/28 to the buffer, computes m_field2a/m_field2c from m_object and m_field1c, saves them, then saves m_object's form ID.
// @fnv 0x009bb970
// pdb: Projectile::ImpactData::SaveGame | Projectile.obj | retail, object-file run extension, low
// pdb params: apSaveGameBuffer
void FUN_009bb970_shell::SaveToBuffer(BGSSaveFormBuffer* buffer)
{
    buffer->SaveData(&m_data4, 12, 0);
    buffer->SaveData(&m_data10, 12, 0);
    buffer->SaveData(&m_field20, 4, 0);
    buffer->SaveData(&m_field24, 4, 0);
    buffer->SaveData(&m_field28, 1, 0);

    m_field2a = 0;
    m_field2c = 0;

    if (m_object && m_field1c)
    {
        m_field2a = GetHavokWorldObjectCountInSceneGraph(m_object->GetNiNode());
        m_field2c = GetHavokWorldObjectIndexInSceneGraph(m_object->GetNiNode(), m_field1c);
    }

    buffer->SaveData(&m_field2a, 2, 0);
    buffer->SaveData(&m_field2c, 2, 0);
    buffer->SerializeFormData(m_object, 0);
}
}  // namespace fnv_009bb970

struct Matrix
{
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    Matrix FUN_0043f8d0(const Matrix&);
};
struct SceneNode
{
    void SetRotate_0043fa80(const Matrix&);
    void NiAVObject_SetTranslate(const NiPoint3&);
    void FUN_00450f90(bool);
    const Matrix& NiAVObject_GetWorldRotate();
    const NiPoint3& NiAVObject_GetWorldTranslate();
};
struct VirtualObject
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual SceneNode* v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual SceneNode* v131();
};
struct Owner : VirtualObject
{
};
struct BaseData
{
    float GetField90Float();
};
struct Path
{
    void FUN_0051b840(float);
};
struct PathHolder
{
    Path* value;
    Path* Modelloader_GetReferencedThis();
};
extern Owner* g_thePlayer;
// The shared Projectile header lacks these calls. Use their addresses with the original thiscall signatures.
namespace projectile_update_calls {
void __cdecl GetAge();                 // 0x00885bd0
void __cdecl Projectile_CheckExplosion();       // 0x009c3190
void __cdecl GetOwner();               // 0x00874480
void __cdecl SetRotation();            // 0x009c6330
void __cdecl SetPosition();            // 0x00575830
void __cdecl GetAlpha();               // 0x00644660
void __cdecl FinishProjectile();       // 0x009bc8f0
}

// PDB: 0x00979330 is BeamProjectile::UpdateProjectile.
// @fnv 0x00979330
// pdb: BeamProjectile::UpdateProjectile | BeamProjectile.obj | retail, upstream name already matches, high
// pdb params: afDelta
// pdb locals: pfireNode, p3d
void BeamProjectile::UpdateProjectile(float afDelta)
{
    if (FUN_00440d80())
        return;
    if (reinterpret_cast<float(__thiscall*)(Projectile*)>(&projectile_update_calls::GetAge)(this) == 0.0)
        reinterpret_cast<void(__thiscall*)(Projectile*, float)>(&projectile_update_calls::Projectile_CheckExplosion)(this, afDelta);
    SceneNode* node = reinterpret_cast<Owner*(__thiscall*)(Projectile*)>(&projectile_update_calls::GetOwner)(this) ? reinterpret_cast<Owner*(__thiscall*)(Projectile*)>(&projectile_update_calls::GetOwner)(this)->v131() : 0;
    SceneNode* parent = reinterpret_cast<SceneNode*>(GetNiNode());
    if (node && parent)
    {
        if (reinterpret_cast<Owner*(__thiscall*)(Projectile*)>(&projectile_update_calls::GetOwner)(this) == g_thePlayer)
        {
            parent->SetRotate_0043fa80(reinterpret_cast<Matrix&>(m_kImpactTransform.m_Rotate).FUN_0043f8d0(node->NiAVObject_GetWorldRotate()));
            reinterpret_cast<void(__thiscall*)(Projectile*, const Matrix&)>(&projectile_update_calls::SetRotation)(this, reinterpret_cast<Matrix&>(m_kImpactTransform.m_Rotate).FUN_0043f8d0(node->NiAVObject_GetWorldRotate()));
        }
        parent->NiAVObject_SetTranslate(node->NiAVObject_GetWorldTranslate());
        reinterpret_cast<void(__thiscall*)(Projectile*, const NiPoint3&)>(&projectile_update_calls::SetPosition)(this, node->NiAVObject_GetWorldTranslate());
    }
    if (reinterpret_cast<PathHolder*>(reinterpret_cast<char*>(this) + 0x150)->Modelloader_GetReferencedThis())
        reinterpret_cast<PathHolder*>(reinterpret_cast<char*>(this) + 0x150)->Modelloader_GetReferencedThis()->FUN_0051b840(reinterpret_cast<float(__thiscall*)(Projectile*)>(&projectile_update_calls::GetAlpha)(this));
    if (reinterpret_cast<float(__thiscall*)(Projectile*)>(&projectile_update_calls::GetAge)(this) > 5.0)
        reinterpret_cast<void(__thiscall*)(Projectile*)>(&projectile_update_calls::FinishProjectile)(this);
    if (byte90 && reinterpret_cast<float(__thiscall*)(Projectile*)>(&projectile_update_calls::GetAge)(this) >= reinterpret_cast<BaseData*>(FUN_004181e0())->GetField90Float())
    {
        if (reinterpret_cast<SceneNode*>(GetNiNode()))
            reinterpret_cast<SceneNode*>(GetNiNode())->FUN_00450f90(true);
        reinterpret_cast<void(__thiscall*)(Projectile*)>(&projectile_update_calls::FinishProjectile)(this);
    }
}

namespace fnv_009bd860 {
struct ObjX;
struct Player965
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual ObjX* GetTarget();
    void PlayerCharacter_ApplyAutoAimActor(void* apProjectile, ObjX* apReleaseObj, float* apHeading, float* apLooking, float* apOrigin, float afStartHeading, float afStartLooking);
};
extern Player965* g_thePlayer;

struct ListEntryX
{
    int unk00;
    unsigned char byte4;
};
struct GlobalMgrX
{
    unsigned int CallGetFlags();
    ListEntryX* VATS_GetCurrentAction();
};
extern GlobalMgrX DAT_011f2250;

struct ObjX9c5
{
    ObjX9c5();
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};

struct PtrX
{
    operator void*() const;
    void* p;
};

struct ProjX
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual ObjX* GetDefTarget();
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    float f24;
    int unk28;
    float f2c;
    float f30;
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
    int unk110;
    int unk114;
    int unk118;
    PtrX visual;
    bool Projectile_IsFlagSet(int);
    void SetObj(ObjX9c5*);
    void Finish(int, int);
    void Projectile_AimProjectile();
};

// Chooses a target (player target or default), optionally sets a new object, spawns the visual via g_thePlayer when absent, then calls Finish(1, 0).
// @fnv 0x009bd860
// src: XBOX_PDB 0x009bd860
// pdb: Projectile::AimProjectile | Projectile.obj | retail, upstream name already matches, high
// pdb locals: baim, pfireObj
void ProjX::Projectile_AimProjectile()
{
    bool bShouldUpdate = true;
    if (Projectile_IsFlagSet(4) && !Projectile_IsFlagSet(8) && DAT_011f2250.CallGetFlags() != 4)
        bShouldUpdate = false;
    if (bShouldUpdate)
    {
        ObjX* target = g_thePlayer->GetTarget();
        if (!target)
            target = GetDefTarget();
        if ((Projectile_IsFlagSet(0x40000) || !Projectile_IsFlagSet(4)) && DAT_011f2250.CallGetFlags() == 4 &&
            DAT_011f2250.VATS_GetCurrentAction() && DAT_011f2250.VATS_GetCurrentAction()->byte4)
        {
            SetObj(new ObjX9c5());
        }
        if (!visual)
            g_thePlayer->PlayerCharacter_ApplyAutoAimActor(this, target, &f2c, &f24, &f30, 1.175494351e-38F, 1.175494351e-38F);
        Finish(1, 0);
    }
}
}  // namespace fnv_009bd860

namespace fnv_009c2c80 {
struct NiAVObj_S;
struct NiNode_S;

struct ColFilter
{
    int filter;
    ColFilter(int f);
    int GetLayer();
    bool IsFlagSet();
};

struct FlagHolder
{
    bool IsFlagSet();
};

struct WorldObj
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
    virtual int vfn94();
};

struct WorldObjF : WorldObj
{
    ColFilter GetFilter();
};

struct FlagWorld
{
    FlagHolder GetFilterF();
};

struct ColObj
{
    WorldObjF* GetWorldObject();
};

struct CdBody
{
    int GetCollisionFilterInfo();
};

struct RefObj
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
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual NiNode_S* Get3D();
};

struct PlayerChar : RefObj
{
    NiNode_S* GetNode(bool firstPerson);
};

struct ProjData
{
    int GetType();
    bool IsFlagA() const;
    bool IsFlagB();
};

extern PlayerChar* g_thePlayer;
extern NiRTTI bhkCollisionBox_ms_RTTI; // src: XBOX_RETAIL_PDB 0x01268444 (old: DAT_01268444/g_01268444/g_kRTTI9C64/g_pcCBEA40Name)

void* GetEntity(CdBody* body);
WorldObjF* GetUserData(void* apEnt);
bool IsKindOfRTTI(const NiRTTI* rtti, WorldObjF* obj);
ColObj* FindCollisionObject(NiNode_S* ap3D);

// @fnv 0x009c2c80
// src: XBOX_DEBUG_PDB 0x009c2c80
// pdb: Projectile::IsValidImpact | Projectile.obj | debug, call graph, high
// pdb params: apCollidee, apTargetCollidable, apProjectile, apProjectileBase
// pdb locals: pph, pbp, pcol, pav, pfirstbody, emotion
bool __cdecl Projectile_IsValidImpact(RefObj* apCollidee, CdBody* apTargetCollidable, int apProjectile, ProjData* apProjectileBase)
{
    void* entityTmp = apTargetCollidable ? GetEntity(apTargetCollidable) : 0;
    WorldObjF* worldObj4 = entityTmp ? GetUserData(entityTmp) : 0;
    if (worldObj4)
    {
        if (IsKindOfRTTI(&bhkCollisionBox_ms_RTTI, worldObj4))
        {
            return false;
        }
        else if (worldObj4->GetFilter().GetLayer() == 0x1e)
        {
            NiNode_S* node2 = apCollidee ? apCollidee->Get3D() : 0;
            if (apCollidee == g_thePlayer)
            {
                node2 = g_thePlayer->GetNode(false);
            }
            ColObj* colObj = FindCollisionObject(node2);
            WorldObjF* refWorldVal = colObj ? colObj->GetWorldObject() : 0;
            if (refWorldVal)
            {
                if (!refWorldVal->GetFilter().IsFlagSet() && refWorldVal->vfn94())
                {
                    return false;
                }
            }
        }
        else
        {
            return false;
        }
    }
    if (apProjectileBase && apTargetCollidable)
    {
        if (ColFilter(apTargetCollidable->GetCollisionFilterInfo()).GetLayer() == 0x1a ||
            ColFilter(apTargetCollidable->GetCollisionFilterInfo()).GetLayer() == 0x1c)
        {
            int type = apProjectileBase->GetType();
            if (type != 0x20000 && (type != 0x10000 || apProjectileBase->IsFlagA() || apProjectileBase->IsFlagB()))
            {
                return false;
            }
        }
    }
    return true;
}
}  // namespace fnv_009c2c80

float sin_004e44b0(float);
float cos(float);
// Fills count output points around center using yaw, pitch, spread, radius and offset to vary the spherical direction per index.
// @fnv 0x009c3f90
// pdb: Projectile::GetConeEndpoints | Projectile.obj | debug, object-file gap fill, medium
// pdb params: aPoints, aiNumPoints, akOrigin, afHeading, afLooking, afSpread, afRange, afAngleOffset
// pdb locals: i, fheading, fzCos, fxSin, dir, flooking, fxCos, fzSin, fangle
void GenerateSpherePoints(NiPoint3* output, int count, NiPoint3 center, float yaw, float pitch, float spread,
                          float radius, float offset)
{
    for (int p = 0; p < count; ++p)
    {
        float h = (float)p / count * 6.2831854820251465 + offset;
        float s = sin_004e44b0(h) * spread + pitch;
        float q = cos(h) * spread + yaw;
        float i = cos(s);
        float eb = sin_004e44b0(s);
        float cf = cos(q);
        float a = sin_004e44b0(q);
        NiPoint3 f(a * i, cf * i, -eb);
        output[p] = center + f * radius;
    }
}


extern RecursiveSpinLock g_lock9c;
struct Mob9c;
struct ProcessLists9c
{
    void RemoveActor(Mob9c* apActor, int aWhichList);
    void AddActor(Mob9c* actor, int a, bool b, bool c, bool d);
};
extern ProcessLists9c g_processLists9c;
struct Mob9c
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void SetProcessFlag(int);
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
    BaseProcess* process;
    bool Projectile_MoveToHigh();
};

// @fnv 0x009c47d0
// src: COMMUNITY 0x009c47d0
// pdb: Projectile::MovetoHigh | Projectile.obj | retail, vtable slot, high
// pdb locals: pNewProcess, aeCurrentList
bool Mob9c::Projectile_MoveToHigh()
{
    g_lock9c.Lock(0);
    if (process)
    {
        int level = process->GetProcessLevel();
        g_processLists9c.RemoveActor(this, level);
    }
    HighProcess* pHighProcess = new HighProcess;
    pHighProcess->Copy(process);
    delete process;
    process = pHighProcess;
    g_processLists9c.AddActor(this, 0, 0, 0, 0);
    g_lock9c.BSSpinLock_Unlock();
    SetProcessFlag(0);
    process->ClearIdleAnimation();
    return true;
}

extern RecursiveSpinLock g_projectileLock_9c4a40;

struct Process_9c4a40
{
    int GetProcessLevel();
};

extern ActorDeletionQueue_projectile DAT_011e0e80;


// 0x0092c950 constructs MiddleLowProcess (0xC8); its shared header has no constructor declaration.
struct LevelTwoProcess : BaseProcess
{
    LevelTwoProcess();
    char processData[0xC8 - sizeof(BaseProcess)];
};

struct Owner_9c4a40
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
    BaseProcess* process;
    bool Projectile_MoveToMiddleLow();
};

// @fnv 0x009c4a40
// src: COMMUNITY 0x009c4a40
// pdb: Projectile::MovetoMiddleLow | Projectile.obj | retail, vtable slot, high
// pdb locals: pNewProcess, aeCurrentList
bool Owner_9c4a40::Projectile_MoveToMiddleLow()
{
    g_projectileLock_9c4a40.Lock(0);
    if (process)
    {
        int level = process->GetProcessLevel();
        DAT_011e0e80.ProcessLists_RemoveReference((MobileObject*)this, level);
    }
    BaseProcess* newProcess = new LevelTwoProcess;
    newProcess->Copy(process);
    delete process;
    process = newProcess;
    DAT_011e0e80.ProcessLists_AddReference((MobileObject*)this, 2, 0, 0, 0);
    g_projectileLock_9c4a40.BSSpinLock_Unlock();
    return true;
}

struct ExplosionSource
{
    float FUN_00477900();
    float FUN_006a78f0();
};
struct ProjectileBaseCalls
{
    ExplosionSource* BGSProjectile_GetExplosion();
    bool GetHasExplosion();
    bool FUN_00975300();
};
struct ProjectileCalls
{
    bool Projectile_IsFlagSet(int);
    ProjectileBaseCalls* FUN_004181e0();
    float GetFieldE4Float();
};
extern Setting setting11cf3f0, setting11cea74, setting11ceabc, setting11cf764;
float CombatFormulas_CalcExplosionDamageDistance(float, float, float);
extern float DAT_0108e2b0;
struct FUN_009a52f0_shell
{
    void AddOrUpdateItem(ProjectileCalls*, float, float, float, float);
    void CombatThreatMap_AddThreat(ProjectileCalls*);
};
// Checks the projectile's explosion source and, when its radius and length pass the settings thresholds, computes elapsed/duration and calls AddOrUpdateItem.
// @fnv 0x009a52f0
// pdb: CombatThreatMap::AddThreat | CombatThreatMap.obj | retail, object-file run extension, high; the overload AddThreat(Projectile*) at 0x82718118 (the link's own address, 0x82717810, is the 5-argument overload next to it); 0x009a54a0 is AddThreat(TESObjectREFR*, BGSExplosion*, float)
// pdb params: apProjectile
// pdb locals: pexplosion, pprojectileBase, fdamage, fradius, fendTime, fstartTime
void FUN_009a52f0_shell::CombatThreatMap_AddThreat(ProjectileCalls* apProjectile) // src: XBOX_RETAIL_PDB 0x009a52f0
{
    if (apProjectile->Projectile_IsFlagSet(1))
        return;
    ProjectileBaseCalls* base = apProjectile->FUN_004181e0();
    ExplosionSource* source = base->BGSProjectile_GetExplosion();
    if (base->GetHasExplosion() && source)
    {
        float length = source->FUN_00477900();
        float radius = source->FUN_006a78f0();
        if (radius >= *setting11cf3f0.Float())
        {
            length = CombatFormulas_CalcExplosionDamageDistance(length, radius, *setting11cf3f0.Float());
            if (length >= *setting11cea74.Float())
            {
                float elapsed = 0.0f;
                float duration = DAT_0108e2b0;
                if (base->FUN_00975300())
                {
                    if (apProjectile->GetFieldE4Float() != 3.4028234663852886e+38)
                    {
                        duration = apProjectile->GetFieldE4Float() + 1.0;
                        if (duration > *setting11ceabc.Float())
                            elapsed = duration - *setting11ceabc.Float();
                    }
                    else
                        duration = *setting11cf764.Float();
                }
                if (duration > 0.0)
                    AddOrUpdateItem(apProjectile, length, elapsed, duration, radius);
            }
        }
    }
}

struct PrjPoint3
{
    float x;
    float y;
    float z;

    PrjPoint3();
};

struct PrjTransform
{
    float m_afRotate[9];
    PrjPoint3 m_kTranslate;
    float m_fScale;

    PrjTransform();
    void ResetToIdentity();
};

struct PrjList
{
    void* pItem;
    PrjList* pNext;

    PrjList();
    ~PrjList();
};

struct PrjNode;
struct PrjNodePtr
{
    PrjNode* p;

    PrjNodePtr(PrjNode* apObject = 0);
    ~PrjNodePtr();
    PrjNodePtr& operator=(PrjNode* apObject);
};

struct PrjCause;
struct PrjCausePtr
{
    PrjCause* p;

    PrjCausePtr(PrjCause* apObject = 0);
    ~PrjCausePtr();
    PrjCausePtr& operator=(PrjCause* apObject);
};


struct PrjSetting
{
    float* Float();
};

struct PrjItemForm;

struct PrjItemEntry
{
    double GetValue(int aiUnk);
    PrjItemForm* GetType();
    float ItemChange_GetModifiedAttackDamage(struct PrjAVOwner* apActor, float afDamageMultiplier, bool abIgnoreExplosion);
    bool HasMod(int aiMod);
};

struct PrjProcess
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00C();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01C();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02C();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03C();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04C();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05C();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06C();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07C();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08C();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09C();
    virtual void v0A0();
    virtual void v0A4();
    virtual void v0A8();
    virtual void v0AC();
    virtual void v0B0();
    virtual void v0B4();
    virtual void v0B8();
    virtual void v0BC();
    virtual void v0C0();
    virtual void v0C4();
    virtual void v0C8();
    virtual void v0CC();
    virtual void v0D0();
    virtual void v0D4();
    virtual void v0D8();
    virtual void v0DC();
    virtual void v0E0();
    virtual void v0E4();
    virtual void v0E8();
    virtual void v0EC();
    virtual void v0F0();
    virtual void v0F4();
    virtual void v0F8();
    virtual void v0FC();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10C();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11C();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12C();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13C();
    virtual void v140();
    virtual void v144();
    virtual PrjItemEntry* GetWeaponInfo();
};

struct PrjRef
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00C();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01C();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02C();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03C();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04C();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05C();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06C();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07C();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08C();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09C();
    virtual void v0A0();
    virtual void v0A4();
    virtual void v0A8();
    virtual void v0AC();
    virtual void v0B0();
    virtual void v0B4();
    virtual void v0B8();
    virtual void v0BC();
    virtual void v0C0();
    virtual void v0C4();
    virtual void v0C8();
    virtual void v0CC();
    virtual void v0D0();
    virtual void v0D4();
    virtual void v0D8();
    virtual void v0DC();
    virtual void v0E0();
    virtual void v0E4();
    virtual void v0E8();
    virtual void v0EC();
    virtual void v0F0();
    virtual void v0F4();
    virtual void v0F8();
    virtual void v0FC();
    virtual bool IsActor();
    PrjProcess* GetCurrentProcess();
};

struct PrjAVOwner
{
    int unk00;
};

struct PrjActor : PrjRef
{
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
    PrjAVOwner kAVOwner;

    bool IsPlayerTeammate();
};

struct PrjPlayer : PrjActor
{
    PrjItemEntry* GetAmmoInfo();
    bool IsAiming();
};

struct PrjWeaponClip
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual unsigned short GetClipSize();
};

struct PrjWeaponFlags
{
    bool BGSAmmoForm_IsRockItLauncher();
};

struct PrjWeapon
{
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
    PrjWeaponClip kClip;
    int unk0A0;
    PrjWeaponFlags kFlags;

    unsigned char GetDamageForActor(bool bUseModValue, int bIgnoreAmmo, PrjActor* apWeaponHolder);
};

struct PrjFormBase
{
    virtual void Fv00();
    int unk004;
    int unk008;
    int unk00C;
    int unk010;
    int unk014;
};

struct PrjChildCell
{
    virtual void Cv00();
};

struct PrjMobile : PrjFormBase, PrjChildCell
{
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
    int iUnk68;
    int unk06C;
    int unk070;
    int unk074;
    int unk078;
    int unk07C;
    int unk080;
    int unk084;

    PrjMobile();
    virtual ~PrjMobile();
    void SetLocationOnReference(const PrjPoint3& arPos);
    void SetAngleX(float afAngle);
    void SetAngleZ(float afAngle);
    void SetAngleY(float afy);
    void SetBaseForm(void* apForm);
    PrjActor* GetShooter();
    PrjWeapon* GetLoadedForm();
    void SetAmmo(PrjItemEntry* apAmmo);
    void SetFlag(int aiFlag, int aiValue);
    void SetMobileType(int aiUnk);
};

extern float g_fPrjMaxDistance;
extern float g_fPrjDefault14C;
extern const PrjPoint3 g_kPrjZero;
extern PrjPlayer* g_pPrjPlayer;
extern PrjSetting g_kPrjSpreadScale;
extern PrjSetting g_kPrjSpreadBase;
unsigned int __cdecl PrjGetItemCount(PrjItemForm* apForm);
float __cdecl PrjGetAmmoSpread(PrjItemForm* apForm, bool abIsHardcore);
float __cdecl PrjMax(float afA, float afB);

struct FUN_009bbef0 : PrjMobile
{
    PrjList kList88;
    bool bUnk90;
    PrjTransform kTransform94;
    int iUnkC8;
    float fUnkCC;
    float fUnkD0;
    float fUnkD4;
    float fUnkD8;
    float fBodyPartChance;
    float fUnkE0;
    float fImpulseRadiusSquared;
    float fUnkE8;
    int unkEC;
    int unkF0;
    float fRateScale;
    void* pWeaponEntry;
    PrjRef* pSource;
    int iUnk100;
    PrjPoint3 kPoint104;
    float fUnk110;
    PrjNodePtr spNode114;
    int unk118;
    PrjNodePtr spNode11C;
    PrjCausePtr spCause120;
    float fUnk124;
    BSSoundHandle kSound128;
    BSSoundHandle kSound134;
    int iUnk140;
    int iUnk144;
    bool bUnk148;
    float fUnk14C;

    FUN_009bbef0(void* apBaseForm, PrjRef* apSource, void* apWeaponEntry, PrjPoint3 akPos, float afAngleX,
                 float afAngleZ);
    virtual ~FUN_009bbef0();
};

// Initialises a projectile: sets its position and angles, base form, weapon entry, spread and rate scale, ammo, and clears its runtime state.
// @fnv 0x009bbef0
// pdb: Projectile::Projectile | Projectile.obj | debug, object-file gap fill, medium
// pdb params: apProjectileBase, apShooter, apFromWeapon, aOrigin, afZAngle, afXAngle
// pdb locals: bModSplit, pweaponIC, pactor, pitem, fdamageWeightBonus, pshooterActor
FUN_009bbef0::FUN_009bbef0(void* apBaseForm, PrjRef* apSource, void* apWeaponEntry, PrjPoint3 akPos, float afAngleX,
                           float afAngleZ)
{
    iUnk68 = 0;
    SetLocationOnReference(akPos);
    SetAngleX(afAngleX);
    SetAngleZ(afAngleZ);
    SetAngleY(0.0f);
    pSource = apSource;
    iUnk100 = 0;
    pWeaponEntry = 0;
    fUnkCC = 1.0f;
    fUnkD0 = 1.0f;
    fBodyPartChance = 0.0f;
    fUnkD4 = 0.0f;
    fUnkE0 = 1.0f;
    fImpulseRadiusSquared = g_fPrjMaxDistance;
    fUnkE8 = 0.0f;
    spNode11C = 0;
    spCause120 = 0;
    bUnk90 = false;
    iUnk140 = 0;
    iUnk144 = 0;
    fRateScale = 1.0f;
    bUnk148 = false;
    fUnk14C = g_fPrjDefault14C;
    SetBaseForm(apBaseForm);

    if (apWeaponEntry)
    {
        PrjItemEntry* pWeaponInfo = 0;
        bool bHasMod = false;
        pWeaponEntry = apWeaponEntry;
        fBodyPartChance = GetLoadedForm()->kClip.GetClipSize();
        PrjActor* pShooter2 = 0;
        if (GetShooter() && GetShooter()->IsActor())
        {
            pShooter2 = GetShooter();
            if (pShooter2->GetCurrentProcess())
            {
                pWeaponInfo = pShooter2->GetCurrentProcess()->GetWeaponInfo();
                if (pWeaponInfo)
                {
                    fRateScale = pWeaponInfo->GetValue(0) / PrjGetItemCount(pWeaponInfo->GetType());
                    fBodyPartChance = pWeaponInfo->ItemChange_GetModifiedAttackDamage(pShooter2 ? &pShooter2->kAVOwner : 0, 1.0f, true);
                    bHasMod = pWeaponInfo->HasMod(0xc);
                }
            }
        }
        fBodyPartChance = fBodyPartChance / GetLoadedForm()->GetDamageForActor(bHasMod, 0, pShooter2);
        if (bHasMod)
            fBodyPartChance = fBodyPartChance * 1.3;
    }

    if (GetShooter() == g_pPrjPlayer && GetLoadedForm() && GetLoadedForm()->kFlags.BGSAmmoForm_IsRockItLauncher())
    {
        PrjItemEntry* pAmmoInfo = g_pPrjPlayer->GetAmmoInfo();
        if (pAmmoInfo)
        {
            SetAmmo(pAmmoInfo);
            if (pAmmoInfo->GetType())
            {
                float fAmmoSpread =
                    *g_kPrjSpreadScale.Float() *
                    PrjMax(*g_kPrjSpreadBase.Float(), PrjGetAmmoSpread(pAmmoInfo->GetType(), g_pPrjPlayer->IsAiming()));
                fBodyPartChance += PrjMax(0.0f, fAmmoSpread);
            }
        }
    }

    iUnkC8 = 0;
    fUnkD8 = 0.0f;
    fUnk110 = 0.0f;
    kPoint104 = g_kPrjZero;
    spNode114 = 0;
    fUnk124 = 0.0f;
    kTransform94.ResetToIdentity();
    if (pSource && pSource->IsActor())
    {
        PrjActor* pSourceActor = (PrjActor*)pSource;
        if (pSourceActor->IsPlayerTeammate())
            SetFlag(0x80000, 1);
    }
    SetMobileType(0);
}

void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);
struct P062Object;
struct P062Ammo;
struct P062Scene;
struct P062Cause;
struct FUN_00416870
{
    float x, y, z;
    FUN_00416870(float, float, float);
    FUN_00416870 operator+(const FUN_00416870&) const;
};
struct FUN_006815c0
{
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    FUN_006815c0();
    void FUN_004a0c90(float);
    FUN_00416870 FUN_004b4500(const FUN_00416870&);
};
struct FUN_00414430
{
    float r, g, b, a;
    FUN_00414430(float, float, float, float);
};
struct P062Scene
{
    void UpdateProperties();
    const FUN_00416870& NiAVObject_GetWorldTranslate();
    void NiAVObject_SetTranslate(const FUN_00416870&);
};
struct P062Values
{
    virtual void v0();
    virtual void v1();
    virtual int value(int);
};

struct P062Object
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual bool IsActor();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual P062Object* equipment();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void SetCause(P062Cause*);
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual P062Scene* scene();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void* soundContext();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void SetExtra(void*);
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual float scale(bool);
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void Initialize();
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
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    P062Values values;
    unsigned int unka8;
    unsigned int unkac;
    unsigned int unkb0;
    unsigned int unkb4;
    unsigned int unkb8;
    unsigned int unkbc;
    unsigned int unkc0;
    unsigned int unkc4;
    unsigned int unkc8;
    unsigned int unkcc;
    unsigned int unkd0;
    unsigned int unkd4;
    unsigned int unkd8;
    unsigned int unkdc;
    unsigned int unke0;
    unsigned int unke4;
    unsigned int unke8;
    unsigned int unkec;
    unsigned int unkf0;
    unsigned int unkf4;
    unsigned int unkf8;
    unsigned int unkfc;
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
    BSSoundHandle sound;
    unsigned int unk134;
    unsigned int unk138;
    unsigned int unk13c;
    unsigned int unk140;
    unsigned int unk144;
    unsigned char soundReady;
    float soundPercent;
    void FlameProjectile_ResetExpirationTimer();
    float FUN_00453700();
    void Projectile_SetSpeedMult(float);
    bool HasEffect(int);
    float GetEffectValue(int, int);
    int FUN_00446390();
    int GetField19C();
    P062Object* FUN_008d8520();
    void Projectile_SetSpreadHeading(float);
    void Projectile_SetSpreadLooking(float);
    void Projectile_SetFlag(int, bool);
    void SetObject(void*);
    void FUN_00567ad0(void*);
    bool TESObjectWEAP_IsThrownWeapon();
    float PlayerCharacter_GetProjectileReleaseTimer();
    void Projectile_SetPower(float);
    void FiredProjectile(P062Object*);
    bool Projectile_IsFlagSet(int);
};
struct P062Ammo
{
    int BGSProjectile_GetMotionType();
    P062Ammo* FUN_004fd3e0();
    bool GetSupersonic();
    bool FUN_00975300();
    float FUN_0045cd80();
    int TESSound_GetFilename();
    unsigned char GetField45();
};
struct FUN_009b7af0 : P062Object
{
    unsigned int unk150;
    unsigned int unk154;
    unsigned int unk158;
    unsigned int unk15c;
    FUN_009b7af0(P062Ammo*, P062Object*, P062Object*, NiPoint3, float, float);
};
struct FUN_009b4020 : P062Object
{
    unsigned int unk150;
    FUN_009b4020(P062Ammo*, P062Object*, P062Object*, NiPoint3, float, float);
};
struct FUN_00979070 : P062Object
{
    unsigned int unk150;
    FUN_00979070(P062Ammo*, P062Object*, P062Object*, NiPoint3, float, float);
};
struct FUN_009ab090 : P062Object
{
    unsigned int unk150;
    unsigned int unk154;
    FUN_009ab090(P062Ammo*, P062Object*, P062Object*, NiPoint3, float, float);
};
struct FUN_009b31f0 : P062Object
{
    unsigned int unk150;
    unsigned int unk154;
    FUN_009b31f0(P062Ammo*, P062Object*, P062Object*, NiPoint3, float, float);
};
struct FUN_0066e010
{
    unsigned int referenceCount;
    P062Object* owner;
    unsigned int field08;
    unsigned int field0c;
    unsigned int field10;
    unsigned int field14;
    unsigned int field18;
    FUN_0066e010(P062Object*);
};

struct P062Audio
{
    BSSoundHandle BSAudio_GetSoundHandleByFilename(int, int, P062Ammo*);
    // BSAudio's shared declaration still returns a legacy sound handle for this overload.
    BSSoundHandle BSAudio_GetSoundHandleByFilename(const char*, unsigned int, void*);
};
P062Audio* __cdecl BSAudio_QInstance();
P062Object* __cdecl Projectile_FindExistingProjectile(P062Object*, P062Ammo*);
void __cdecl FUN_005e58f0(int, P062Object*, P062Object*, float*);
float __cdecl FUN_00716440();
void* __cdecl FUN_0058db10(int);
float __cdecl BSMIN(float, float);
struct P062Setting
{
    float* Setting_Float_00403e20();
};
extern P062Setting DAT_011cf9c8;
extern P062Setting DAT_011cf32c;
extern P062Setting DAT_011cee00;
extern P062Setting DAT_011f210c;
extern P062Object* DAT_011dea3c;
extern bool DAT_011f20a4;
struct P062World
{
    void FUN_00458e20(P062Scene*, float);
};
extern P062World* DAT_011dea10;
P062Scene* __cdecl CreateOctahedron(float, const FUN_00414430&, bool);
P062Scene* __cdecl MakeLine(const FUN_00416870&, const FUN_00414430&, const FUN_00416870&, const FUN_00414430&,
                                bool);
struct P062Queue
{
    P062Object* FUN_00825c00(P062Object*);
};
extern P062Queue* DAT_011f1958;
struct P062Queued
{
    void CombatThreatMap_AddThreat();
};

// @fnv 0x009bca60
// src: XBOX_DEBUG_PDB 0x009bca60
// pdb: Projectile::Launch | Projectile.obj | debug, call graph, high
// pdb params: apProjectileBase, apShooter, apShooterCombatController, apFromWeapon, aOrigin, afZAngle, afXAngle, apPickCache, apHomingTarget, abAlwaysHit, abDoNoDamage, afSpreadHeading, afSpreadLooking, apParentCell
// pdb locals: pprojectile, binitialize, pflame, pitem, iStrReq, playStr, fStrengthMult, fEntrySpeed, actor, pfaction, pdebug, rot, color
P062Object* __cdecl Projectile_Launch(P062Ammo* apProjectileBase, P062Object* apShooter, P062Object* apShooterCombatController, P062Object* apFromWeapon,
                                     NiPoint3 aOrigin, float afZAngle, float afXAngle, void* apPickCache, int apHomingTarget,
                                     bool abAlwaysHit, bool abDoNoDamage, float afSpreadHeading, float afSpreadLooking, void* apParentCell)
{
    P062Object* projectile = 0;
    bool initialize = true;
    if (apProjectileBase)
    {
        switch (apProjectileBase->BGSProjectile_GetMotionType())
        {
        case 0x10000:
            projectile = new FUN_009b7af0(apProjectileBase, apShooter, apFromWeapon, *reinterpret_cast<NiPoint3*>(&aOrigin), afZAngle, afXAngle);
            break;
        case 0x20000:
            projectile = new FUN_009b4020(apProjectileBase, apShooter, apFromWeapon, *reinterpret_cast<NiPoint3*>(&aOrigin), afZAngle, afXAngle);
            break;
        case 0x40000:
            projectile = new FUN_00979070(apProjectileBase, apShooter, apFromWeapon, *reinterpret_cast<NiPoint3*>(&aOrigin), afZAngle, afXAngle);
            break;
        case 0x100000:
            projectile = new FUN_009ab090(apProjectileBase, apShooter, apFromWeapon, *reinterpret_cast<NiPoint3*>(&aOrigin), afZAngle, afXAngle);
            break;
        case 0x80000:
            projectile = Projectile_FindExistingProjectile(apShooter, apProjectileBase);
            if (projectile)
            {
                P062Object* reused = projectile;
                reused->FlameProjectile_ResetExpirationTimer();
                initialize = false;
            }
            else
            {
                projectile = new FUN_009b31f0(apProjectileBase, apShooter, apFromWeapon, *reinterpret_cast<NiPoint3*>(&aOrigin), afZAngle, afXAngle);
            }
            break;
        }
    }
    if (apShooter == DAT_011dea3c && apFromWeapon)
    {
        P062Object* equipped = DAT_011dea3c->FUN_008d8520()->equipment();
        if (equipped && equipped->HasEffect(9))
            projectile->Projectile_SetSpeedMult(projectile->FUN_00453700() * apFromWeapon->GetEffectValue(9, 0));
        if (apFromWeapon->FUN_00446390() == 13)
        {
            int required = apFromWeapon->GetField19C();
            int skill = DAT_011dea3c->values.value(5);
            float multiplier = 1.0f + (skill - required) * *DAT_011cf9c8.Setting_Float_00403e20();
            projectile->Projectile_SetSpeedMult(projectile->FUN_00453700() * multiplier);
        }
    }
    if (projectile && apShooter && apShooter->IsActor())
    {
        P062Object* multiplier = apShooter;
        float actor = 1.0f;
        FUN_005e58f0(0x3b, apShooter, apFromWeapon, &actor);
        if (actor != 1.0)
            projectile->Projectile_SetSpeedMult(projectile->FUN_00453700() * actor);
        if (multiplier->values.value(0x33) > 0)
            projectile->Projectile_SetSpeedMult(projectile->FUN_00453700() * (1.0f / FUN_00716440()));
    }
    if (projectile)
    {
        projectile->Projectile_SetSpreadHeading(afSpreadHeading);
        projectile->Projectile_SetSpreadLooking(afSpreadLooking);
    }
    if (projectile)
        projectile->Projectile_SetFlag(0x20000, abDoNoDamage);
    if (projectile && initialize)
    {
        if (apShooter && apShooter->IsActor())
            projectile->SetCause((P062Cause*)new FUN_0066e010(apShooter));
        projectile->SetObject(apPickCache);
        if (apShooter == DAT_011dea3c)
        {
            void* effect = FUN_0058db10(6);
            if (effect)
                projectile->FUN_00567ad0(effect);
            if (apFromWeapon->TESObjectWEAP_IsThrownWeapon())
                projectile->Projectile_SetPower(BSMIN(
                    1.0f, *DAT_011cf32c.Setting_Float_00403e20() + *DAT_011cee00.Setting_Float_00403e20() * DAT_011dea3c->PlayerCharacter_GetProjectileReleaseTimer()));
        }
        if (apShooterCombatController)
            apShooterCombatController->FiredProjectile(projectile);
        if (apHomingTarget)
            projectile->unk100 = apHomingTarget;
        if (abAlwaysHit)
            projectile->Projectile_SetFlag(0x1000, true);
        if (apParentCell)
            projectile->SetExtra(apParentCell);
        projectile->Initialize();
    }
    if (projectile && apProjectileBase && apProjectileBase->FUN_004fd3e0())
    {
        if (!apProjectileBase->GetSupersonic() && !(apProjectileBase->FUN_00975300() && !(apProjectileBase->FUN_0045cd80() <= 0.0)))
        {
            projectile->sound.operator=(
                BSAudio_QInstance()->BSAudio_GetSoundHandleByFilename(apProjectileBase->FUN_004fd3e0()->TESSound_GetFilename(), 0x40000012, apProjectileBase->FUN_004fd3e0()));
            projectile->sound.SetPosition(*reinterpret_cast<const NiPoint3*>(apShooter->soundContext()));
            projectile->sound.SetObjectToFollow(reinterpret_cast<::NiAVObject*>(projectile->scene()));
            projectile->soundPercent = apProjectileBase->FUN_004fd3e0()->GetField45() * 100;
        }
        if (projectile->Projectile_IsFlagSet(1))
        {
            projectile->sound.Play(true);
            projectile->soundReady = true;
        }
    }
    else if (projectile && projectile->Projectile_IsFlagSet(1))
    {
        projectile->soundReady = true;
    }
    if (DAT_011f20a4 && projectile && projectile->scene())
    {
        FUN_00414430 color(1.0f, 0.0f, 0.0f, 0.6f);
        P062Scene* geometry = CreateOctahedron(4.0f, color, true);
        geometry->UpdateProperties();
        geometry->NiAVObject_SetTranslate(projectile->scene()->NiAVObject_GetWorldTranslate());
        DAT_011dea10->FUN_00458e20(geometry, *DAT_011f210c.Setting_Float_00403e20());
        FUN_006815c0 rotation;
        rotation.FUN_004a0c90(projectile->scale(false));
        color = FUN_00414430(1.0f, 1.0f, 0.0f, 0.6f);
        geometry =
            MakeLine(projectile->scene()->NiAVObject_GetWorldTranslate(), color,
                         projectile->scene()->NiAVObject_GetWorldTranslate() + rotation.FUN_004b4500(FUN_00416870(0.0f, 1000.0f, 0.0f)),
                         color, true);
        DAT_011dea10->FUN_00458e20(geometry, *DAT_011f210c.Setting_Float_00403e20());
    }
    if (projectile)
        ((P062Queued*)DAT_011f1958->FUN_00825c00(projectile))->CombatThreatMap_AddThreat();
    return projectile;
}

namespace fnv_009bda10 {
struct SystemSettings
{
    bool BGSSaveLoadGame_GetSaveGameLoading();
};
extern SystemSettings* DAT_011ddf38;
struct TimingState
{
    void* GetAVEffect();
    float FUN_009a7c40();
    float BGSProjectile_GetExplosionTimer();
};
struct StateFlags
{
    int BGSProjectile_GetMotionType();
};
struct SpawnedResource
{
    SpawnedResource();
    unsigned int field000;
    unsigned int field004;
    unsigned int field008;
    unsigned int field00C;
    unsigned int field010;
    unsigned int field014;
    unsigned int field018;
    unsigned int field01C;
    unsigned int field020;
    unsigned int field024;
    unsigned int field028;
    unsigned int field02C;
    unsigned int field030;
    unsigned int field034;
    unsigned int field038;
    unsigned int field03C;
    unsigned int field040;
    unsigned int field044;
    unsigned int field048;
    unsigned int field04C;
    unsigned int field050;
    unsigned int field054;
    unsigned int field058;
    unsigned int field05C;
    unsigned int field060;
    unsigned int field064;
    unsigned int field068;
    unsigned int field06C;
    unsigned int field070;
    unsigned int field074;
    unsigned int field078;
    unsigned int field07C;
    unsigned int field080;
    unsigned int field084;
    unsigned int field088;
    unsigned int field08C;
    unsigned int field090;
    unsigned int field094;
    unsigned int field098;
    unsigned int field09C;
    unsigned int field0A0;
    unsigned int field0A4;
    unsigned int field0A8;
    unsigned int field0AC;
    unsigned int field0B0;
    unsigned int field0B4;
    unsigned int field0B8;
    unsigned int field0BC;
    unsigned int field0C0;
    unsigned int field0C4;
    unsigned int field0C8;
    unsigned int field0CC;
    unsigned int field0D0;
    unsigned int field0D4;
    unsigned int field0D8;
    unsigned int field0DC;
    unsigned int field0E0;
    unsigned int field0E4;
    unsigned int field0E8;
    unsigned int field0EC;
    unsigned int field0F0;
    unsigned int field0F4;
    unsigned int field0F8;
    unsigned int field0FC;
    unsigned int field100;
    unsigned int field104;
    unsigned int field108;
    unsigned int field10C;
    unsigned int field110;
    unsigned int field114;
    unsigned int field118;
    unsigned int field11C;
    unsigned int field120;
    unsigned int field124;
    unsigned int field128;
    unsigned int field12C;
    unsigned int field130;
    unsigned int field134;
    unsigned int field138;
    unsigned int field13C;
    unsigned int field140;
    unsigned int field144;
    unsigned int field148;
    unsigned int field14C;
    unsigned int field150;
    unsigned int field154;
    unsigned int field158;
    unsigned int field15C;
    unsigned int field160;
    unsigned int field164;
    unsigned int field168;
    unsigned int field16C;
    unsigned int field170;
    unsigned int field174;
    unsigned int field178;
    unsigned int field17C;
    unsigned int field180;
    unsigned int field184;
    unsigned int field188;
    unsigned int field18C;
    unsigned int field190;
    unsigned int field194;
    unsigned int field198;
    unsigned int field19C;
    unsigned int field1A0;
    unsigned int field1A4;
    unsigned int field1A8;
    unsigned int field1AC;
    unsigned int field1B0;
    unsigned int field1B4;
    unsigned int field1B8;
    unsigned int field1BC;
    unsigned int field1C0;
    unsigned int field1C4;
    unsigned int field1C8;
    unsigned int field1CC;
    unsigned int field1D0;
    unsigned int field1D4;
    unsigned int field1D8;
    unsigned int field1DC;
    unsigned int field1E0;
    unsigned int field1E4;
    unsigned int field1E8;
    unsigned int field1EC;
    unsigned int field1F0;
    unsigned int field1F4;
    unsigned int field1F8;
    unsigned int field1FC;
    unsigned int field200;
    unsigned int field204;
    unsigned int field208;
    unsigned int field20C;
    unsigned int field210;
    unsigned int field214;
    unsigned int field218;
    unsigned int field21C;
    unsigned int field220;
    unsigned int field224;
    unsigned int field228;
    unsigned int field22C;
    unsigned int field230;
    unsigned int field234;
    unsigned int field238;
    unsigned int field23C;
    unsigned int field240;
    unsigned int field244;
    unsigned int field248;
    unsigned int field24C;
    unsigned int field250;
    unsigned int field254;
    unsigned int field258;
    unsigned int field25C;
    unsigned int field260;
    unsigned int field264;
    unsigned int field268;
    unsigned int field26C;
    unsigned int field270;
    unsigned int field274;
    unsigned int field278;
    unsigned int field27C;
    unsigned int field280;
    unsigned int field284;
    unsigned int field288;
    unsigned int field28C;
    unsigned int field290;
    unsigned int field294;
    unsigned int field298;
    unsigned int field29C;
    unsigned int field2A0;
    unsigned int field2A4;
    unsigned int field2A8;
    unsigned int field2AC;
    unsigned int field2B0;
    unsigned int field2B4;
    unsigned int field2B8;
    unsigned int field2BC;
    unsigned int field2C0;
    unsigned int field2C4;
    unsigned int field2C8;
    unsigned int field2CC;
    unsigned int field2D0;
    unsigned int field2D4;
    unsigned int field2D8;
    unsigned int field2DC;
    unsigned int field2E0;
    unsigned int field2E4;
    unsigned int field2E8;
    unsigned int field2EC;
    unsigned int field2F0;
    unsigned int field2F4;
    unsigned int field2F8;
    unsigned int field2FC;
    unsigned int field300;
    unsigned int field304;
    unsigned int field308;
    unsigned int field30C;
    unsigned int field310;
    unsigned int field314;
    unsigned int field318;
    unsigned int field31C;
    unsigned int field320;
    unsigned int field324;
    unsigned int field328;
    unsigned int field32C;
    unsigned int field330;
    unsigned int field334;
    unsigned int field338;
    unsigned int field33C;
    unsigned int field340;
    unsigned int field344;
    unsigned int field348;
    unsigned int field34C;
    unsigned int field350;
    unsigned int field354;
    unsigned int field358;
    unsigned int field35C;
    unsigned int field360;
    unsigned int field364;
    unsigned int field368;
    unsigned int field36C;
    unsigned int field370;
    unsigned int field374;
    unsigned int field378;
    unsigned int field37C;
    unsigned int field380;
    unsigned int field384;
    unsigned int field388;
    unsigned int field38C;
    unsigned int field390;
    unsigned int field394;
    unsigned int field398;
    unsigned int field39C;
    unsigned int field3A0;
    unsigned int field3A4;
    unsigned int field3A8;
    unsigned int field3AC;
    unsigned int field3B0;
    unsigned int field3B4;
    unsigned int field3B8;
    unsigned int field3BC;
    unsigned int field3C0;
    unsigned int field3C4;
    unsigned int field3C8;
    unsigned int field3CC;
    unsigned int field3D0;
    unsigned int field3D4;
    unsigned int field3D8;
    unsigned int field3DC;
    unsigned int field3E0;
    unsigned int field3E4;
    unsigned int field3E8;
    unsigned int field3EC;
    unsigned int field3F0;
    unsigned int field3F4;
    unsigned int field3F8;
    unsigned int field3FC;
    unsigned int field400;
    unsigned int field404;
    unsigned int field408;
    unsigned int field40C;
    unsigned int field410;
    unsigned int field414;
    unsigned int field418;
    unsigned int field41C;
    unsigned int field420;
    unsigned int field424;
    unsigned int field428;
    unsigned int field42C;
    unsigned int field430;
    unsigned int field434;
    unsigned int field438;
    unsigned int field43C;
    unsigned int field440;
    unsigned int field444;
    unsigned int field448;
    unsigned int field44C;
    unsigned int field450;
    unsigned int field454;
    unsigned int field458;
    unsigned int field45C;
    unsigned int field460;
    unsigned int field464;
    unsigned int field468;
    int FUN_0045cd60();
};
struct ActionTarget
{
    void BSFadeNode_TurnFadeNodeOn();
};
struct CameraObject
{
    void FUN_00548230(void*, int);
};
struct GameVector;
struct ActionObject
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual unsigned int GetAmount();
    virtual ActionTarget* GetTarget();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void ApplyVector(GameVector*, int);
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual bool IsEnabled();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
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
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void slot161();
    virtual void slot162();
    virtual void slot163();
    virtual void slot164();
    virtual void slot165();
    virtual void slot166();
    virtual void slot167();
    virtual void slot168();
    virtual void slot169();
    virtual void slot170();
    virtual void slot171();
    virtual void slot172();
    virtual void slot173();
    virtual void slot174();
    virtual void slot175();
    virtual void slot176();
    virtual void slot177();
    virtual void slot178();
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
    virtual void slot183();
    virtual void slot184();
    virtual void slot185();
    virtual void slot186();
    virtual void slot187();
    virtual void slot188();
    virtual void slot189();
    virtual void slot190();
    virtual void slot191();
    virtual void slot192();
    virtual void slot193();
    virtual void slot194();
    virtual void slot195();
    virtual void slot196();
    virtual void slot197();
    virtual void slot198();
    virtual void slot199();
    virtual void slot200();
    virtual void slot201();
    virtual void slot202();
    virtual void slot203();
    virtual void slot204();
    virtual void slot205();
    virtual void slot206();
    virtual void slot207();
    virtual void slot208();
    virtual void slot209();
    virtual void slot210();
    virtual void slot211();
    virtual void slot212();
    virtual void slot213();
    virtual void slot214();
    virtual void slot215();
    virtual bool IsType();
    bool Actor_GetIronSights();
};
struct ModifierSource
{
    bool IsFlag4Set();
};
struct RuntimeSettings
{
    float* Setting_Float_00403e20();
};
extern RuntimeSettings DAT_011ce5f4;
struct RuntimeQueue
{
    void ProcessLists_AddReference(void*, int, int, int, int);
    void* GetOffset70Ptr();
};

struct ProjectileRuntime;
struct RuntimeObserver
{
    void FUN_005ae3d0(ProjectileRuntime* const&);
};
struct GameVector
{
    GameVector(float, int, int);
    float x, y, z;
};
extern float DAT_011c3c08;
extern int DAT_011dea3c;
extern bool __cdecl BGSDestructibleObjectForm_IsDestructible(void*);
extern void __cdecl RecursiveSetPropertyFadeAlpha(unsigned int, float);

extern void* __cdecl operator new(unsigned int);
struct ActionConsumer
{
    void MarkGeometryDataMutable(ActionObject*);
};
struct ProjectileRuntime : Projectile
{
    void Projectile_Initialize();
    bool TESForm_IsStillLoading();
    bool Projectile_IsFlagSet(unsigned int);
    int Sky_GetMode();
    TimingState* FUN_004181e0();
    void InterfaceManager_SetCrosshairRef(void*);
    StateFlags* BGSSaveFormBuffer_GetForm();
    void FUN_004846a0(int);
    void FUN_00484ab0(int);
    void Projectile_SetFlag(int, int);
    void* FUN_008d6f30();
    void Projectile_Init3D();
    void Projectile_AttachLight();
    void Projectile_SpawnMuzzleFlash();
    bool Projectile_CheckShotBehindWall();
    bool FUN_009bdf80();
    void Projectile_TestProjectileInTriggerZone();
    void Projectile_AimProjectile();
    void UpdateNodePlacement();
    void Projectile_UpdateInstant();


};

// @fnv 0x009bda10
// src: XBOX_PDB 0x009bda10
// pdb: Projectile::Initialize | Projectile.obj | retail, upstream name already matches, high
// pdb locals: bcreateProcess, proj, bbehindWall, bloadingSaveGame, plist, pshooterActor, pbeam, UpdateData
void ProjectileRuntime::Projectile_Initialize()
{
    bool inactive = DAT_011ddf38->BGSSaveLoadGame_GetSaveGameLoading() || TESForm_IsStillLoading() || Projectile_IsFlagSet(0x10000);
    if (!Sky_GetMode())
    {
        InterfaceManager_SetCrosshairRef(FUN_004181e0()->GetAVEffect());
    }
    if (BGSDestructibleObjectForm_IsDestructible(BGSSaveFormBuffer_GetForm()))
    {
        FUN_004846a0(1);
    }
    FUN_00484ab0(1);
    Projectile_SetFlag(0x10000, 1);
    if (Projectile_GetShooter(reinterpret_cast<char*>(this)) && !inactive)
    {
        SetParentCell(reinterpret_cast<TESObjectCELL*>(
            reinterpret_cast<ProjectileRuntime*>(Projectile_GetShooter(reinterpret_cast<char*>(this)))->FUN_008d6f30()));
    }
    byte118 = 0;
    unsigned char newlyCreated = pCurrentProcess == 0;
    if (newlyCreated)
    {
        pCurrentProcess = reinterpret_cast<BaseProcess*>(new SpawnedResource);
    }
    if (!Projectile_IsFlagSet(2) && pCurrentProcess != 0)
    {
        if (reinterpret_cast<SpawnedResource*>(pCurrentProcess)->FUN_0045cd60() <= 1)
        {
            if (!reinterpret_cast<ActionObject*>(GetNiNode()))
                Projectile_Init3D();
            AnimateNiNode();
            if (reinterpret_cast<ActionObject*>(GetNiNode()))
            {
                if (reinterpret_cast<ActionObject*>(GetNiNode())->GetTarget())
                {
                    reinterpret_cast<ActionObject*>(GetNiNode())->GetTarget()->BSFadeNode_TurnFadeNodeOn();
                }
                else
                {
                    RecursiveSetPropertyFadeAlpha(reinterpret_cast<ActionObject*>(GetNiNode())->GetAmount(), 1.0f);
                }
            }
        }
    }
    if (FUN_008d6f30())
    {
        reinterpret_cast<CameraObject*>(FUN_008d6f30())->FUN_00548230(this, 0);
    }
    Projectile_AttachLight();
    if (!inactive)
        Projectile_SpawnMuzzleFlash();
    if (newlyCreated)
        DAT_011e0e80.ProcessLists_AddReference(this, 0, 0, 0, 0);
    if (Projectile_IsFlagSet(0x80))
    {
        RuntimeObserver* observer =
            static_cast<RuntimeObserver*>(reinterpret_cast<RuntimeQueue*>(&DAT_011e0e80)->GetOffset70Ptr());
        if (observer)
        {
            observer->FUN_005ae3d0(this);
        }
    }
    floatD4 = FUN_004181e0()->FUN_009a7c40();
    if (!inactive && wordFC && reinterpret_cast<ActionObject*>(wordFC)->IsEnabled())
    {
        ActionObject* current = reinterpret_cast<ActionObject*>(wordFC);
        if (current->IsType() && current->Actor_GetIronSights() && wordF8 &&
            reinterpret_cast<ModifierSource*>(wordF8)->IsFlag4Set())
        {
            floatD4 *= *DAT_011ce5f4.Setting_Float_00403e20();
        }
    }
    bool skipUpdateB = false;
    if (!inactive && Projectile_IsFlagSet(0x100))
    {
        skipUpdateB = Projectile_CheckShotBehindWall();
    }
    if (!FUN_009bdf80())
    {
        floatE4 = FUN_004181e0()->BGSProjectile_GetExplosionTimer();
    }
    if (!skipUpdateB && !inactive)
    {
        Projectile_TestProjectileInTriggerZone();
        if (Projectile_GetShooter(reinterpret_cast<char*>(this)) == DAT_011dea3c)
            Projectile_AimProjectile();
        UpdateNodePlacement();
        if (Projectile_IsFlagSet(1))
            Projectile_UpdateInstant();
    }
    StateFlags* flags5 = BGSSaveFormBuffer_GetForm();
    if (flags5->BGSProjectile_GetMotionType() == 0x40000)
    {
        ActionConsumer* firstOwner = reinterpret_cast<ActionConsumer*>(this);
        firstOwner->MarkGeometryDataMutable(reinterpret_cast<ActionObject*>(GetNiNode()));
    }
    else if (flags5->BGSProjectile_GetMotionType() == 0x100000)
    {
        ActionConsumer* secondOwner = reinterpret_cast<ActionConsumer*>(this);
        secondOwner->MarkGeometryDataMutable(reinterpret_cast<ActionObject*>(GetNiNode()));
    }
    reinterpret_cast<::Projectile*>(this)->HandleTracer();
    if (reinterpret_cast<ActionObject*>(GetNiNode()))
    {
        GameVector parameters(DAT_011c3c08, 1, 0);
        reinterpret_cast<ActionObject*>(GetNiNode())->ApplyVector(&parameters, 0);
    }
    m_pExplosionEffect = static_cast<NiRefObject*>(0);
}
}  // namespace fnv_009bda10

namespace fnv_009bf190 {
struct ActionState
{
    bool FUN_004fd420();
};
struct UIManager
{
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void AdvanceFade();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void ShowMenu(void* owner, int, int, int, int, int);
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual void Unused61();
    virtual void Unused62();
    virtual void Unused63();
    virtual void Unused64();
    virtual void Unused65();
    virtual void Unused66();
    virtual void Unused67();
    virtual void Unused68();
    virtual void Unused69();
    virtual void Unused70();
    virtual void Unused71();
    virtual void Unused72();
    virtual void Unused73();
    virtual void Unused74();
    virtual void Unused75();
    virtual void Unused76();
    virtual void Unused77();
    virtual void Unused78();
    virtual void Unused79();
    virtual void Unused80();
    virtual void Unused81();
    virtual void Unused82();
    virtual void Unused83();
    virtual void Unused84();
    virtual void Unused85();
    virtual void Unused86();
    virtual void Unused87();
    virtual void Unused88();
    virtual void Unused89();
    virtual void Unused90();
    virtual void Unused91();
    virtual void Unused92();
    virtual void Unused93();
    virtual void Unused94();
    virtual void Unused95();
    virtual void Unused96();
    virtual void Unused97();
    virtual void Unused98();
    virtual void Unused99();
    virtual void Unused100();
    virtual void Unused101();
    virtual void Unused102();
    virtual void Unused103();
    virtual void Unused104();
    virtual void Unused105();
    virtual void Unused106();
    virtual void Unused107();
    virtual void Unused108();
    virtual void Unused109();
    virtual void Unused110();
    virtual void Unused111();
    virtual void Unused112();
    virtual void Unused113();
    virtual void Unused114();
    virtual void Unused115();
    virtual void Unused116();
    virtual void Unused117();
    virtual void Unused118();
    virtual void Unused119();
    virtual void Unused120();
    virtual void Unused121();
    virtual void Unused122();
    virtual void Unused123();
    virtual void Unused124();
    virtual void Unused125();
    virtual void Unused126();
    virtual void Unused127();
    virtual void Unused128();
    virtual void Unused129();
    virtual void Unused130();
    virtual void Unused131();
    virtual void Unused132();
    virtual void Unused133();
    virtual void Unused134();
    virtual void Unused135();
    virtual void Unused136();
    virtual void Unused137();
    virtual void Unused138();
    virtual void Unused139();
    virtual void Unused140();
    virtual void Unused141();
    virtual void Unused142();
    virtual void Unused143();
    virtual void Unused144();
    virtual void Unused145();
    virtual void Unused146();
    virtual void Unused147();
    virtual void Unused148();
    virtual void Unused149();
    virtual void Unused150();
    virtual void Unused151();
    virtual void Unused152();
    virtual void Unused153();
    virtual void Unused154();
    virtual void Unused155();
    virtual void Unused156();
    virtual void Unused157();
    virtual void Unused158();
    virtual void Unused159();
    virtual void Unused160();
    virtual void Unused161();
    virtual void Unused162();
    virtual void Unused163();
    virtual void Unused164();
    virtual void Unused165();
    virtual void Unused166();
    virtual void Unused167();
    virtual void Unused168();
    virtual void SetMenuData(void* owner, int mode, int, int, int, int);
    virtual void Unused170();
    virtual void Unused171();
    virtual void Unused172();
    virtual void Unused173();
    virtual void Unused174();
    virtual void Unused175();
    virtual void Unused176();
    virtual void Unused177();
    virtual void Unused178();
    virtual void Unused179();
    virtual void Unused180();
    virtual void Unused181();
    virtual void Unused182();
    virtual void Unused183();
    virtual void Unused184();
    virtual void Unused185();
    virtual void Unused186();
    virtual void Unused187();
    virtual void Unused188();
    virtual void Unused189();
    virtual void Unused190();
    virtual void Unused191();
    virtual void Unused192();
    virtual void Unused193();
    virtual void Unused194();
    virtual void Unused195();
    virtual void Unused196();
    virtual void Unused197();
    virtual void Unused198();
    virtual void Unused199();
    virtual void Unused200();
    virtual void Unused201();
    virtual void Unused202();
    virtual void Unused203();
    virtual void Unused204();
    virtual void Unused205();
    virtual void Unused206();
    virtual void Unused207();
    virtual void Unused208();
    virtual void Unused209();
    virtual void Unused210();
    virtual void Unused211();
    virtual void Unused212();
    virtual void Unused213();
    virtual void Unused214();
    virtual void Unused215();
    virtual void Unused216();
    virtual void Unused217();
    virtual void Unused218();
    virtual void Unused219();
    virtual void Unused220();
    virtual void Unused221();
    virtual void Unused222();
    virtual void Unused223();
    virtual void Unused224();
    virtual void SetEnabled(int);
};
struct MenuObject
{
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void AdvanceFade();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual void Unused61();
    virtual void Unused62();
    virtual void Unused63();
    virtual bool CanShow();
    UIManager* FUN_008d8520();
};
struct GameScreen
{
    bool Projectile_IsFlagSet(unsigned int);
    ActionState* FUN_004181e0(unsigned int);
    double FUN_00885bd0();
    void Projectile_SetFlag(unsigned int, int);
    MenuObject* Projectile_GetDesiredTarget();
    void Projectile_UpdateInInventory();
};
extern Setting DAT_011ced88;
struct UIController
{
    UIController* FUN_00825c00(GameScreen*);
    void CombatThreatMap_AddThreat();
};
extern UIController* DAT_011f1958;
int __cdecl GetTopicSubTypeName(int, int);

// @fnv 0x009bf190
// src: XBOX_PDB 0x009bf190
// pdb: Projectile::UpdateInInventory | Projectile.obj | retail, upstream name already matches, high
// pdb locals: pactorTarget, pTopic
void GameScreen::Projectile_UpdateInInventory()
{
    int menuData;
    MenuObject* currentMenu;
    if (Projectile_IsFlagSet(0x400))
    {
        if (!FUN_004181e0(0x400)->FUN_004fd420())
        {
            if (FUN_00885bd0() > *DAT_011ced88.Float())
            {
                if (!Projectile_IsFlagSet(0x800))
                {
                    Projectile_SetFlag(0x800, 1);
                    DAT_011f1958->FUN_00825c00(this)->CombatThreatMap_AddThreat();
                    if (Projectile_GetDesiredTarget())
                    {
                        if (Projectile_GetDesiredTarget()->CanShow())
                        {
                            currentMenu = Projectile_GetDesiredTarget();
                            if (currentMenu->FUN_008d8520())
                            {
                                currentMenu->FUN_008d8520()->SetEnabled(1);
                                menuData = GetTopicSubTypeName(2, 5);
                                currentMenu->FUN_008d8520()->SetMenuData(currentMenu, menuData, 0, 0, 0, 0);
                                currentMenu->FUN_008d8520()->ShowMenu(currentMenu, 0, 2, 1, 1, 1);
                            }
                        }
                    }
                }
            }
        }
    }
}
}  // namespace fnv_009bf190


struct WorldObject
{
    void* GetReferenceFlags();
    void FUN_00c90510();
};
struct Collision
{
    WorldObject* bhkNiCollisionObject_GetWorldObject();
};
struct BodyPart
{
    Collision* NiAVObject_GetCollisionObject();
};
struct NodeName
{
    const char* FUN_0043b1b0();
};
struct Node
{
    NodeName& FUN_00413f40();
    void UpdateProperties();
    void NiAVObject_SetTranslate(NiPoint3 const&);
};
struct Obj
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual bool IsActor();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual const char* GetName();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual NiPoint3& GetPosition();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void Mark(bool);
    BodyPart* Actor_GetClosestBone(NiPoint3, NiPoint3);
    int Actor_GetDamageLocation(BodyPart*);
    void TESObjectREFR_SetTargeted(bool);
    int GetFormEditorIDLength();
    const char* TESObjectREFR_GetFullName();
    unsigned GetHavokWorldObjectCountInSceneGraph_0084e3a0();
    int GetNextListItem();
};
struct CF845
{
    CF845(int);
    bool CFilter_QBipLayer();
    int CFilter_GetGroup();
    int CFilter_GetLayer();
    int value;
};
struct Shape
{
    int bhkShape_GetSubshapeMaterial(int);
};
struct Buffer
{
    int hkpCollidable_getCollisionFilterInfo();
    void* hkpCollidable_getOwner();
    int hkpCollidable_getType();
    void* Modelloader_GetReferencedThis();
};
struct Body
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BodyPart* v3();
};
Body* __cdecl GetAVObjectForCollidable(Buffer*);
struct Wrapper
{
    void* Modelloader_GetReferencedThis();
    int value;
};
struct Ref
{
    Node* FUN_0044ddc0();
};
Ref* __cdecl FindFirstCollisionObject(void*);
Shape* __cdecl bhkShape_Getbhk(void*);
struct Hit
{
    Obj* ref;
    NiPoint3 point, normal;
    void* collision;
    int material, part;
    bool unk28, unk29;
    short unk2a, unk2c;
    Hit();
};
struct DebugSetting
{
    unsigned char* FUN_00408d60();
};
extern DebugSetting g_011f20b8, g_011f20ec;
struct FloatSetting
{
    float* Setting_Float_00403e20();
};
extern FloatSetting g_011f210c;
struct Impact
{
    void SpawnGroupNodeNearPlayer();
};
struct TESProxy
{
    int TES_GetLandMaterialType(NiPoint3 const&);
    Impact* DetailedActorPathHandler_GetCurrentNodeIndex(NiPoint3, float);
    void FUN_00458e20(Node*, float);
};
extern TESProxy* g_TES;
struct Queue
{
    void TaskQueueInterface_QueueAddRipple(float, NiPoint3 const*);
};
Queue* __cdecl FUN_004537b0();
bool __cdecl AILinearTaskThreadManager_ShouldQueue3DTask();
void __cdecl ProgramFlow(const char*, ...);
struct RefPair
{
    Obj* ref;
    Wrapper node;
};

struct HitList
{
    void FUN_005ae3d0(Hit*&);
    int head, next;
};
Node* __cdecl CreateOctahedron(float, NiColorA const&, bool);
Node* __cdecl MakeLine(NiPoint3 const&, NiColorA const&, NiPoint3 const&, NiColorA const&, bool);
struct ProjectileHit
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual int Kind();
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
    HitList hits;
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
    Obj* target;
    NiPoint3 position;
    bool Projectile_IsFlagSet(int);
    RefPair* MiddleHighProcess_GetCurrentFurniture();
    int FUN_009c0070();
    void SetField(int);
    float FUN_00885bd0();
    Creature* Sky_GetMode();
    Obj* Projectile_GetShooter();
    void ContinuousBeamProjectile_SetKill(Obj*);
    bool ProcessHit(Obj*, NiPoint3 const&, NiPoint3 const&, Buffer*, int, int);
};
// @fnv 0x009bf5a0
// pdb: Projectile::AddImpact | Projectile.obj | retail, vtable slot, high
// pdb params: apCollidee, aContactPoint, aContactNormal, apTargetCollidable, aiKey, aeForceMaterial
// pdb locals: pdata, bvatsSuccess, pclosestBone, pactor, pcollObj, emat, phitAVObject, bhitLandHeightField, pshape, ptarget, ptargetCol, ptargetObject, pcbeam, shotsFired, pdebug, color
bool ProjectileHit::ProcessHit(Obj* apCollidee, NiPoint3 const& aContactPoint, NiPoint3 const& aContactNormal, Buffer* apTargetCollidable, int aiKey,
                               int aeForceMaterial)
{
    Hit* hit = (Hit*)new FUN_009bffb0;
    if (Projectile_IsFlagSet(0x1000) && target && hit->ref != target)
    {
        hit->ref = target;
        hit->collision = 0;
        *reinterpret_cast<NiPoint3*>(&hit->point) = *reinterpret_cast<const NiPoint3*>(&target->GetPosition());
        *reinterpret_cast<NiPoint3*>(&hit->normal) = *reinterpret_cast<const NiPoint3*>(&static_cast<const NiPoint3&>(position).GetNegatedVector());
        hit->normal.Unitize_004a0c10();
        hit->part = 0;
        hit->material = 0;
        if (target->IsActor())
        {
            hit->material = 6;
            Obj* actor = target;
            BodyPart* body = actor->Actor_GetClosestBone(*reinterpret_cast<const NiPoint3*>(&(hit->point - position)), *reinterpret_cast<const NiPoint3*>(&hit->point));
            if (body)
            {
                hit->part = actor->Actor_GetDamageLocation(body);
                Collision* collision = body->NiAVObject_GetCollisionObject();
                hit->collision = collision->bhkNiCollisionObject_GetWorldObject() ? collision->bhkNiCollisionObject_GetWorldObject()->GetReferenceFlags() : 0;
            }
            if (hit->collision)
                ((WorldObject*)hit->collision)->FUN_00c90510();
        }
    }
    else
    {
        hit->ref = apCollidee;
        *reinterpret_cast<NiPoint3*>(&hit->point) = *reinterpret_cast<const NiPoint3*>(&aContactPoint);
        *reinterpret_cast<NiPoint3*>(&hit->normal) = *reinterpret_cast<const NiPoint3*>(&aContactNormal);
        hit->collision = apTargetCollidable ? apTargetCollidable->hkpCollidable_getOwner() : 0;
        if (hit->collision)
        {
            ((WorldObject*)hit->collision)->FUN_00c90510();
            if (apCollidee && apCollidee->IsActor() && apTargetCollidable->hkpCollidable_getType() == 1 &&
                CF845(apTargetCollidable->hkpCollidable_getCollisionFilterInfo()).CFilter_QBipLayer())
            {
                Body* body = GetAVObjectForCollidable(apTargetCollidable);
                Obj* actor = apCollidee;
                hit->part = actor->Actor_GetDamageLocation(body->v3());
            }
        }
        int hitMaterial = aeForceMaterial;
        if (apTargetCollidable && aeForceMaterial == 0x24)
        {
            bool special = CF845(apTargetCollidable->hkpCollidable_getCollisionFilterInfo()).CFilter_GetGroup() == 1;
            if (special)
                hitMaterial = g_TES->TES_GetLandMaterialType(aContactPoint);
            else
            {
                Shape* shape = bhkShape_Getbhk(apTargetCollidable->Modelloader_GetReferencedThis());
                if (shape)
                    hitMaterial = shape->bhkShape_GetSubshapeMaterial(aiKey);
            }
            if (CF845(apTargetCollidable->hkpCollidable_getCollisionFilterInfo()).CFilter_GetLayer() == 11)
                hitMaterial = 8;
        }
        hit->material = hitMaterial;
        if (hitMaterial == 8)
        {
            if (!AILinearTaskThreadManager_ShouldQueue3DTask())
                g_TES->DetailedActorPathHandler_GetCurrentNodeIndex(*reinterpret_cast<const NiPoint3*>(&aContactPoint), 0.01f)->SpawnGroupNodeNearPlayer();
            else
                FUN_004537b0()->TaskQueueInterface_QueueAddRipple(0.01f, &aContactPoint);
        }
    }
    bool valid = true;
    if (*g_011f20b8.FUN_00408d60() && MiddleHighProcess_GetCurrentFurniture())
    {
        Body* expectedObject = GetAVObjectForCollidable(apTargetCollidable);
        Ref* ref = FindFirstCollisionObject(MiddleHighProcess_GetCurrentFurniture()->node.Modelloader_GetReferencedThis());
        Node* expected = ref ? ref->FUN_0044ddc0() : 0;
        Obj* actual = MiddleHighProcess_GetCurrentFurniture()->ref;
        valid = apCollidee == actual && (void*)expectedObject == (void*)expected;
        ProgramFlow("Targetted VATS Projectile Result: %s", valid ? "SUCCESS" : "FAILURE");
        ProgramFlow("Target Ref ID:\t%s %08X", actual->GetFormEditorIDLength() ? actual->GetName() : actual->TESObjectREFR_GetFullName(),
                     actual->GetHavokWorldObjectCountInSceneGraph_0084e3a0());
        ProgramFlow("Target Part:\t%s", expected ? expected->FUN_00413f40().FUN_0043b1b0() : "");
        ProgramFlow("Hit Ref ID:\t\t%s %08X",
                     apCollidee ? (apCollidee->GetFormEditorIDLength() ? apCollidee->GetName() : apCollidee->TESObjectREFR_GetFullName()) : "Land",
                     apCollidee ? apCollidee->GetHavokWorldObjectCountInSceneGraph_0084e3a0() : 0);
        ProgramFlow("Hit Part:\t\t%s\n", expectedObject ? ((Node*)expectedObject)->FUN_00413f40().FUN_0043b1b0() : "");
    }
    if (hit->ref)
        hit->ref->TESObjectREFR_SetTargeted(true);
    if (Kind() == 5)
    {
        ProjectileHit* projectile = this;
        if (projectile)
        {
            int count = projectile->FUN_009c0070();
            if (FUN_00885bd0() > count / Sky_GetMode()->TESObjectWEAP_GetShotsPerSecond())
            {
                Obj* actor = Projectile_GetShooter();
                if (actor)
                    actor->Mark(true);
                projectile->SetField(count + 1);
                if (hit->ref && hit->ref->IsActor())
                    hit->unk29 = true;
                else
                    hit->unk29 = false;
                if (actor->GetNextListItem() < 1)
                    projectile->ContinuousBeamProjectile_SetKill(actor);
            }
            else
                hit->unk29 = false;
        }
    }
    if (*g_011f20ec.FUN_00408d60() || *g_011f20b8.FUN_00408d60())
    {
        NiColorA color(0, 0, 1, 0.1f);
        if (hit->ref && hit->ref->IsActor())
            color = NiColorA(0, 1, 0, 0.1f);
        if (!valid)
            color = NiColorA(1, 0, 0, 0.65f);
        if (hit->unk29)
            color = NiColorA(0.5f, 0, 0, 0.65f);
        Node* node = CreateOctahedron(5.0f, color, true);
        node->UpdateProperties();
        node->NiAVObject_SetTranslate(hit->point);
        g_TES->FUN_00458e20(node, *g_011f210c.Setting_Float_00403e20());
        node = MakeLine(hit->point, color, hit->point + hit->normal * 24.0f, color, true);
        g_TES->FUN_00458e20(node, *g_011f210c.Setting_Float_00403e20());
    }
    hits.FUN_005ae3d0(hit);
    return true;
}

struct ZPoint
{
    float x, y, z;
    ZPoint();
    void FUN_004a0c90(float);
};
struct ZMatrix
{
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    ZMatrix();
    void FUN_004a0c90(float);
};
struct ZHit
{
    int unk00;
    ZPoint position;
    ZPoint normal;
};
struct ZList
{
    ZHit** _ref_006815c0();
    bool _ref_008256d0();
    int unk00, unk04;
};
struct ZScene
{
    bool GetAppCulled_00456610();
    ZMatrix* _ref_00461130();
};
struct ZExplosion
{
    float FUN_006a78f0();
    void* BGSExplosion_GetSoundLevelValue();
};
struct ZBase
{
    bool GetHasExplosion();
    ZExplosion* BGSProjectile_GetExplosion();
    bool GetHasExplosionAltTrigger() const;
    float GetExplosionProximity() const;
    bool GetHasExplosionDetonates() const;
    int BGSProjectile_GetMotionType();
};
struct ZSetting
{
    float* Float();
};
extern ZSetting originalRuntimeFloatSetting686, originalRuntimeFloatSetting687, originalRuntimeFloatSetting688;
struct ZIntSetting
{
    int* Int();
};
extern ZIntSetting g_011d0fe4;
struct ZMode
{
    unsigned int FUN_0044ddc0();
};
extern ZMode DAT_011f2250;
extern ZMatrix DAT_011a9448;
extern int DAT_01030e48;
struct ZObject;
struct ZProcess
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual void event(ZObject*, ZPoint, void*, int, ZObject*);
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();
    virtual void v257();
    virtual void v258();
    virtual void v259();
    virtual void v260();
    virtual void v261();
    virtual void v262();
    virtual void v263();
    virtual void v264();
    virtual void v265();
    virtual void v266();
    virtual void v267();
    virtual void v268();
    virtual void v269();
    virtual void v270();
    virtual void v271();
    virtual void v272();
    virtual void v273();
    virtual void v274();
    virtual void v275();
    virtual void v276();
    virtual void v277();
    virtual void v278();
    virtual void v279();
    virtual void v280();
    virtual void v281();
    virtual void v282();
    virtual void v283();
    virtual void v284();
    virtual void v285();
    virtual void v286();
    virtual void v287();
    virtual void v288();
    virtual void v289();
    virtual void v290();
    virtual void v291();
    virtual void v292();
    virtual void v293();
    virtual void v294();
    virtual void v295();
    virtual void v296();
    virtual void v297();
    virtual void v298();
    virtual void v299();
    virtual void v300();
    virtual void v301();
    virtual void v302();
    virtual void v303();
    virtual void v304();
    virtual void v305();
    virtual void v306();
    virtual void v307();
    virtual void v308();
    virtual void v309();
    virtual void v310();
    virtual void v311();
    virtual void v312();
    virtual void v313();
    virtual void v314();
    virtual void v315();
    virtual void v316();
    virtual void v317();
    virtual void v318();
    virtual void v319();
    virtual void v320();
    virtual void v321();
    virtual void v322();
    virtual void v323();
    virtual void v324();
    virtual void v325();
    virtual void v326();
    virtual void v327();
    virtual void v328();
    virtual void v329();
    virtual void v330();
    virtual void v331();
    virtual void v332();
    virtual void v333();
    virtual void v334();
    virtual void v335();
    virtual void v336();
    virtual void v337();
    virtual void v338();
    virtual void v339();
    virtual void v340();
    virtual void v341();
    virtual void v342();
    virtual void v343();
    virtual void v344();
    virtual void v345();
    virtual void v346();
    virtual void v347();
    virtual void v348();
    virtual void v349();
    virtual void v350();
    virtual void v351();
    virtual void v352();
    virtual void v353();
    virtual void v354();
    virtual void v355();
    virtual void v356();
    virtual void v357();
    virtual void v358();
    virtual void v359();
    virtual void v360();
    virtual void v361();
    virtual void v362();
    virtual void v363();
    virtual void v364();
    virtual void v365();
    virtual void v366();
    virtual void v367();
    virtual void v368();
    virtual void v369();
    virtual void v370();
    virtual void v371();
    virtual void v372();
    virtual void v373();
    virtual void v374();
    virtual void v375();
    virtual void v376();
    virtual void v377();
    virtual void v378();
    virtual void v379();
    virtual void v380();
    virtual void v381();
    virtual void v382();
    virtual void v383();
    virtual void v384();
    virtual void v385();
    virtual void v386();
    virtual void v387();
    virtual void v388();
    virtual void v389();
    virtual void v390();
    virtual void v391();
    virtual void v392();
    virtual void v393();
    virtual void v394();
    virtual void v395();
    virtual void v396();
    virtual void v397();
    virtual void v398();
    virtual void v399();
    virtual void v400();
    virtual void v401();
    virtual void v402();
    virtual void v403();
    virtual void v404();
    virtual void v405();
    virtual void v406();
    virtual void v407();
    virtual void v408();
    virtual void v409();
    virtual void v410();
    virtual void v411();
    virtual void v412();
    virtual void v413();
    virtual void v414();
    virtual void v415();
    virtual void v416();
    virtual void v417();
    virtual void v418();
    virtual void v419();
    virtual void v420();
    virtual void v421();
    virtual void v422();
    virtual void v423();
    virtual void v424();
    virtual void v425();
    virtual void v426();
    virtual void v427();
    virtual void v428();
    virtual void v429();
    virtual void v430();
    virtual void v431();
    virtual void v432();
    virtual void v433();
    virtual void v434();
    virtual void v435();
    virtual void v436();
    virtual void v437();
    virtual void v438();
    virtual void v439();
    virtual void v440();
    virtual void v441();
    virtual void v442();
    virtual void v443();
    virtual void v444();
    virtual void v445();
    virtual void v446();
    virtual void v447();
    virtual void v448();
    virtual void v449();
    virtual void v450();
    virtual void v451();
    virtual void v452();
    virtual void v453();
    virtual void v454();
    virtual void v455();
    virtual void v456();
    virtual void v457();
    virtual void v458();
    virtual void hit(ZObject*, float);
};
struct ZObject
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual bool IsActor();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual ZScene* GetScene();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual ZPoint* GetPosition();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void Release();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual bool IsPlayer();
    ZProcess* FUN_008d8520();
    void Kill(ZObject*, float);
};
extern ZObject* _g_thePlayer;
struct ZResult
{
    void Explosion_SetClosestPointNormal(ZPoint);
    void Explosion_SetSourceWeapon(unsigned int);
};
struct ZProjectile : ZObject
{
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
    ZList impacts;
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
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    float timere4;
    float timere8;
    ZBase* FUN_004181e0();
    bool Projectile_IsFlagSet(int);
    bool Projectile_CheckExplosionProximity();
    void TESObjectREFR_SetLight_005726e0(ZScene*, bool);
    void Projectile_StartCountdownSound();
    void Projectile_StopCountdownSound();
    void Projectile_FindBlastNodes(ZScene*, ZPoint*);
    void* FUN_008d6f30();
    ZObject* Projectile_GetShooter();
    unsigned int Sky_GetMode();
    void Projectile_Kill();
    ZObject* Projectile_GetDesiredTarget();
    void Projectile_CheckExplosion(float afDelta);
};
ZScene* BSUtilities_GetObjectByName(ZScene*, int*);
float RandomFloatTwoPi();
ZMatrix BSUtilities_GetRotationZToVectorTranspose(ZPoint);
ZResult* CreateProjectileRef(ZExplosion*, ZObject*, int, void*, ZPoint, ZMatrix);
void FUN_004d5c60(int);
// @fnv 0x009c3190
// src: XBOX_RETAIL_PDB 0x009c3190
// pdb: Projectile::CheckExplosion | Projectile.obj | retail, string-set bridge, high
// pdb params: afDelta
// pdb locals: bspawn, pobj, pcell, pexplosion, rotation, location, frand, pdata, krandrot, pactor, pshooter
void ZProjectile::Projectile_CheckExplosion(float afDelta)
{
    if (FUN_004181e0()->GetHasExplosion() && FUN_004181e0()->BGSProjectile_GetExplosion() && !Projectile_IsFlagSet(0x200))
    {
        bool detonate2 = false;
        if (FUN_004181e0()->GetHasExplosionAltTrigger())
        {
            if (timere4 != 3.4028234663852886e38 || FUN_004181e0()->GetExplosionProximity() == 0.0 || Projectile_CheckExplosionProximity())
            {
                timere4 -= afDelta;
                if (timere4 <= 0.0)
                    detonate2 = true;
                else
                {
                    timere8 -= afDelta;
                    if (timere8 <= 0.0)
                    {
                        ZScene* marker = BSUtilities_GetObjectByName(GetScene(), &DAT_01030e48);
                        if (marker)
                            TESObjectREFR_SetLight_005726e0(GetScene(), marker->GetAppCulled_00456610());
                        if (timere4 > *originalRuntimeFloatSetting686.Float())
                            timere8 = *originalRuntimeFloatSetting687.Float();
                        else
                            timere8 =
                                *originalRuntimeFloatSetting688.Float() +
                                (timere4 / *originalRuntimeFloatSetting686.Float()) *
                                    (*originalRuntimeFloatSetting687.Float() - *originalRuntimeFloatSetting688.Float());
                        Projectile_StartCountdownSound();
                    }
                }
            }
            else
                Projectile_StopCountdownSound();
        }
        else if (Projectile_IsFlagSet(0x100000))
            detonate2 = true;
        else if (!FUN_004181e0()->GetHasExplosionDetonates() && !impacts._ref_008256d0())
            detonate2 = true;
        if (detonate2)
        {
            ZPoint position8;
            ZMatrix rotationX;
            if ((*g_011d0fe4.Int() > 0 || Projectile_IsFlagSet(0x2000)) && !impacts._ref_008256d0())
            {
                ZHit* impact8 = *impacts._ref_006815c0();
                float angle = RandomFloatTwoPi();
                ZMatrix temp;
                temp.FUN_004a0c90(angle);
                rotationX = BSUtilities_GetRotationZToVectorTranspose(impact8->normal);
                position8 = impact8->position;
            }
            else
            {
                position8 = *GetPosition();
                rotationX = GetScene() ? *GetScene()->_ref_00461130() : DAT_011a9448;
                Projectile_FindBlastNodes(GetScene(), &position8);
            }
            void* cell6 = FUN_008d6f30();
            ZResult* result3 =
                CreateProjectileRef(FUN_004181e0()->BGSProjectile_GetExplosion(), !Projectile_IsFlagSet(0x400) ? Projectile_GetShooter() : 0, 0, cell6,
                                    position8, rotationX);
            if (result3 && !impacts._ref_008256d0() && FUN_004181e0()->BGSProjectile_GetMotionType() == 0x10000)
                result3->Explosion_SetClosestPointNormal((*impacts._ref_006815c0())->normal);
            if (result3 && Sky_GetMode())
                result3->Explosion_SetSourceWeapon(Sky_GetMode());
            if (Projectile_IsFlagSet(0x8000))
            {
                if (DAT_011f2250.FUN_0044ddc0() == 4)
                    Release();
                Projectile_Kill();
            }
            if (FUN_004181e0()->BGSProjectile_GetExplosion()->FUN_006a78f0() > 0.0 && Projectile_IsFlagSet(0x400) && Projectile_GetDesiredTarget() &&
                Projectile_GetDesiredTarget()->IsActor())
            {
                ZObject* victim = Projectile_GetDesiredTarget();
                ZObject* killer3 = Projectile_GetShooter() && Projectile_GetShooter()->IsActor() ? Projectile_GetShooter() : 0;
                if (killer3->IsPlayer())
                {
                    FUN_004d5c60(14);
                    if (victim->FUN_008d8520())
                        victim->FUN_008d8520()->hit(_g_thePlayer, DAT_01022958);
                }
                victim->Kill(killer3, 0.0f);
                _g_thePlayer->FUN_008d8520()->event(_g_thePlayer, *victim->GetPosition(),
                                                    FUN_004181e0()->BGSProjectile_GetExplosion()->BGSExplosion_GetSoundLevelValue(), 2, victim);
            }
        }
    }
}

namespace fnv_009c4b60 {


class Base_0092c950
{
  public:
    virtual ~Base_0092c950();
    virtual void FUN_0092c950(Base_0092c950*);
    Base_0092c950();

  private:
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
};
extern RecursiveSpinLock DAT_011f11a0;
extern ActorDeletionQueue_projectile DAT_011e0e80;
struct MobileObjectProcessReplacement : public MobileObject
{
    bool Projectile_MoveToLow();
};

// @fnv 0x009c4b60
// src: COMMUNITY 0x009c4b60
// pdb: Projectile::MovetoLow | Projectile.obj | retail, vtable slot, high
// pdb locals: pNewProcess, aeCurrentList
bool MobileObjectProcessReplacement::Projectile_MoveToLow()
{
    DAT_011f11a0.Lock(0);
    if (this->pCurrentProcess != 0)
    {
        PROCESS_TYPE level = static_cast<PROCESS_TYPE>(((BaseProcess*)this->pCurrentProcess)->GetProcessLevel());
        DAT_011e0e80.ProcessLists_RemoveReference(this, level);
    }
    Base_0092c950* newProcess = new Base_0092c950();
    newProcess->FUN_0092c950((Base_0092c950*)this->pCurrentProcess);

    delete (Base_0092c950*)this->pCurrentProcess;
    this->pCurrentProcess = reinterpret_cast<BaseProcess*>(newProcess);
    DAT_011e0e80.ProcessLists_AddReference(this, 3, 0, 0, 0);
    DAT_011f11a0.BSSpinLock_Unlock();
    return true;
}
}  // namespace fnv_009c4b60

struct RemForm;

struct RemEntry
{
    RemForm* pForm;
};

struct RemListNode
{
    RemEntry* pItem;
    RemListNode* pNext;

    bool IsEmpty();
    RemEntry** GetItem();
    RemListNode* GetNext();
};

struct RemPending
{
    RemForm* pForm;

    ~RemPending();
};

struct RemOwner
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
    RemListNode kList;

    RemForm* Projectile_GetDesiredTarget();
    void Projectile_SetDesiredTarget(int aiValue);
    bool Projectile_IsFlagSet(int aiFlag);
    void Projectile_Kill();
    RemForm* Projectile_GetShooter();
    RemPending* MiddleHighProcess_GetCurrentFurniture();
    void SetWhich(RemPending* apPending);
    void Projectile_CheckRefDeleted(RemForm* apDeletedRef);
};

// @fnv 0x009c4c80
// src: XBOX_PDB 0x009c4c80
// pdb: Projectile::CheckRefDeleted | Projectile.obj | retail, upstream name already matches, high
// pdb params: apDeletedRef
// pdb locals: bfound, impactList, pdata
void RemOwner::Projectile_CheckRefDeleted(RemForm* apDeletedRef)
{
    if (Projectile_GetDesiredTarget() == apDeletedRef)
    {
        Projectile_SetDesiredTarget(0);
        if (Projectile_IsFlagSet(0x400))
            Projectile_Kill();
    }

    if (!kList.IsEmpty())
    {
        bool bFound4 = false;
        RemListNode* pIter6 = &kList;
        while (!bFound4 && pIter6 && !pIter6->IsEmpty())
        {
            RemEntry* pEntry = *pIter6->GetItem();
            pIter6 = pIter6->GetNext();
            if (pEntry->pForm == apDeletedRef)
            {
                Projectile_Kill();
                bFound4 = true;
            }
        }
    }

    if (Projectile_GetShooter() == apDeletedRef)
        Projectile_Kill();

    if (MiddleHighProcess_GetCurrentFurniture() && MiddleHighProcess_GetCurrentFurniture()->pForm == apDeletedRef)
    {
        delete MiddleHighProcess_GetCurrentFurniture();
        SetWhich(0);
    }
}


TESForm* __cdecl TESForm_GetFormByNumericID(unsigned int);
ActorCause* __cdecl ActorCause_GetActorCauseByID(unsigned int);
struct LoadBuf52 : BGSLoadFormBuffer
{
    unsigned int FUN_008648a0();
    void FUN_00864a20(void*, unsigned int);
    unsigned int FUN_00864a60();
};
struct FUN_0076b630
{
    int unk00;
    int unk04;
    int unk08;
    FUN_0076b630();
    ~FUN_0076b630();
    void ItemChange_LoadGame_(LoadBuf52*);
    unsigned int FUN_0044ddc0();
    void ClearExtraDataList();
    void* FUN_004459e0(unsigned int);
};
struct List52
{
    void FUN_00905820(FUN_009bffb0*&);
};
struct LoadProjectile52 : Projectile
{
    void MobileObject_LoadGame(LoadBuf52*);
    void LoadProjectile(LoadBuf52*);
};
// Loads projectile fields from a save buffer, including weapon, position, transform, cause, an optional extra object and a list of items, gated by version.
// @fnv 0x009c52f0
// pdb: Projectile::LoadGame | Projectile.obj | retail, vtable slot, high
// pdb params: apLoadGameBuffer
// pdb locals: iactorCauseID, bhasSecondaryItemChange, isaveGameCount, iloop, pimpact
void LoadProjectile52::LoadProjectile(LoadBuf52* buffer)
{
    MobileObject_LoadGame(buffer);
    buffer->ReadTypedData(static_cast<void*>(&wordC8), 4u);
    buffer->ReadTypedData(static_cast<void*>(&floatCC), 4u);
    buffer->ReadTypedData(static_cast<void*>(&floatD4), 4u);
    buffer->ReadTypedData(static_cast<void*>(&floatD0), 4u);
    buffer->ReadTypedData(static_cast<void*>(&floatD8), 4u);
    buffer->ReadTypedData(static_cast<void*>(&floatDC), 4u);
    buffer->ReadTypedData(static_cast<void*>(&floatE0), 4u);
    buffer->ReadTypedData(static_cast<void*>(&floatE4), 4u);
    buffer->ReadTypedData(static_cast<void*>(&floatE8), 4u);
    wordF8 = (unsigned int)dynamic_cast<TESObjectWEAP*>(TESForm_GetFormByNumericID(buffer->FUN_008648a0()));
    buffer->ReadFormIdentifier(static_cast<void*>(&wordFC));
    buffer->ReadFormIdentifier(static_cast<void*>(&word100));
    buffer->ReadTypedData(static_cast<void*>(&kMovementDirection), 12u);
    buffer->ReadTypedData(static_cast<void*>(&float110), 4u);
    buffer->ReadTypedData(static_cast<void*>(&byte118), 1u);
    buffer->ReadTypedData(static_cast<void*>(&float124), 4u);
    buffer->FUN_00864a20(&m_kImpactTransform, 36);
    if (buffer->GetVersion() >= 13)
    {
        buffer->ReadTypedData(static_cast<void*>(&m_kImpactTransform.m_Translate), 12u);
        buffer->ReadTypedData(static_cast<void*>(&m_kImpactTransform.m_fScale), 4u);
    }
    if (buffer->GetVersion() >= 8)
    {
        buffer->ReadTypedData(static_cast<void*>(&floatEC), 4u);
        buffer->ReadTypedData(static_cast<void*>(&floatF0), 4u);
    }
    if (buffer->GetVersion() >= 14)
        buffer->ReadTypedData(static_cast<void*>(&floatF4), 4u);
    unsigned int causeId = -1;
    buffer->ReadTypedData(static_cast<void*>(&causeId), 4u);
    m_pActorCause = ActorCause_GetActorCauseByID(causeId);
    if (buffer->GetVersion() >= 3)
    {
        bool hasExtra = false;
        buffer->ReadTypedData(static_cast<void*>(&hasExtra), 1u);
        if (hasExtra)
        {
            word144 = (unsigned int)new FUN_0076b630;
            ((FUN_0076b630*)word144)->ItemChange_LoadGame_(buffer);
            if (!((FUN_0076b630*)word144)->FUN_0044ddc0())
            {
                ((FUN_0076b630*)word144)->ClearExtraDataList();
                delete (FUN_0076b630*)word144;
                word144 = 0;
            }
        }
    }
    if (buffer->GetVersion() >= 14)
    {
        unsigned int count = buffer->FUN_00864a60();
        for (unsigned int index = 0; index < count; ++index)
        {
            FUN_009bffb0* item = new FUN_009bffb0;
            ((FUN_009bba90_shell*)item)->Projectile_ImpactData_LoadGame(buffer);
            if (!GetNiNode())
                item->m_28 = 0;
            ((List52*)&kImpacts)->FUN_00905820(item);
        }
    }
    if (buffer->GetVersion() >= 16)
        buffer->ReadTypedData(static_cast<void*>(&byte90), 1u);
}

TESForm* __cdecl TESForm_GetFormByNumericID(unsigned int auiFormId);

struct LoadItem9c5
{
    void SandBoxChoiceListItem_InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

struct LoadNode9c5
{
    LoadItem9c5* m_item;
    LoadNode9c5* m_pkNext;

    LoadItem9c5*& FUN_006815c0();
};

LoadNode9c5* __fastcall FUN_00726070(LoadNode9c5* pkNode);

struct LoadExtra9c5
{
    void FUN_004bef60(BGSLoadFormBuffer* pkBuffer);
};

struct FUN_009c5740_shell
{
    char pad000[0x88];
    LoadNode9c5 m_kList;
    char pad090[0xfc - 0x90];
    TESObjectREFR* m_pkRef0;
    TESObjectREFR* m_pkRef1;
    char pad104[0x144 - 0x104];
    LoadExtra9c5* m_pkExtra;

    void MobileObject_InitLoadGame(BGSLoadFormBuffer* pkBuffer);
    void LoadForm(BGSLoadFormBuffer* apLoadGameBuffer);
};

// Loads the form via FUN_00932b70, resolves m_pkRef0/m_pkRef1, loads m_pkExtra, and for version >= 0xe iterates m_kList loading each item.
// @fnv 0x009c5740
// pdb: Projectile::InitLoadGame | Projectile.obj | retail, vtable slot, high
// pdb params: apLoadGameBuffer
// pdb locals: plist, pimpact
void FUN_009c5740_shell::LoadForm(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MobileObject_InitLoadGame(apLoadGameBuffer);
    m_pkRef0 = m_pkRef0 ? dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID((unsigned int)m_pkRef0)) : 0;
    m_pkRef1 = m_pkRef1 ? dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID((unsigned int)m_pkRef1)) : 0;
    if (m_pkExtra)
        m_pkExtra->FUN_004bef60(apLoadGameBuffer);
    if (apLoadGameBuffer->GetVersion() >= 0xe)
    {
        LoadNode9c5* pkNode = &m_kList;
        while (pkNode)
        {
            LoadItem9c5* pkItem = pkNode->FUN_006815c0();
            if (pkItem)
                pkItem->SandBoxChoiceListItem_InitLoadGame(apLoadGameBuffer);
            pkNode = FUN_00726070(pkNode);
        }
    }
}

namespace fnv_009bf470 {
struct V3;
struct Pt9bf
{
    float x, y, z;
};
struct FUN_00440460_S
{
    void NiAVObject_SetTranslate(const V3*);
};

class B006815c0
{
  public:
    B006815c0();
    float m[9];
    void FUN_00a59660(float, float, float);
};
struct ST_00a59400
{
    void NiMatrix3_ToEulerAnglesZXY(float*, float*, float*);
};
struct FUN_00444d00_Class
{
    bool Projectile_IsFlagSet(int);
};
struct FUN_009b7010_shell
{
    NiPoint3& Projectile_GetMovementDirection(NiPoint3&);
};
void* __fastcall NiAVObject_GetRotate_006a9540(char*);
float __cdecl NiASin_004b54c0(float);


class Ref9bf
{
  public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual NiAVObject* Get3D();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual V3* GetPos();
    void UpdateNodeTransform(bool abSyncRotation, bool abDoArcReorientation);
};

// Updates the 3D node position from GetPos, optionally applies rotation from GetAngleOnReference, and optionally aligns the node when flag 0x40 is set.
// @fnv 0x009bf470
// pdb: Projectile::Sync3DWithReference | Projectile.obj | retail, call graph, high
// pdb params: abSyncRotation, abDoArcReorientation
// pdb locals: p3d, angle, rot, fy, fz, fx
void Ref9bf::UpdateNodeTransform(bool abSyncRotation, bool abDoArcReorientation)
{
    NiAVObject* pkNodeX = Get3D();
    if (pkNodeX)
    {
        ((FUN_00440460_S*)pkNodeX)->NiAVObject_SetTranslate(GetPos());
        if (abSyncRotation)
        {
            Pt9bf kAngleValue = (const Pt9bf&)((TESObjectREFR*)this)->GetAngleOnReference();
            B006815c0 kRotX;
            kRotX.FUN_00a59660(kAngleValue.z, kAngleValue.x, kAngleValue.y);
            pkNodeX->SetRotate_0043fa80(&kRotX);
        }
        if (abDoArcReorientation && ((FUN_00444d00_Class*)this)->Projectile_IsFlagSet(0x40))
        {
            B006815c0 kAlign_ = *(B006815c0*)NiAVObject_GetRotate_006a9540((char*)pkNodeX);
            float fX, fNewY, fZ;
            ((ST_00a59400*)&kAlign_)->NiMatrix3_ToEulerAnglesZXY(&fX, &fNewY, &fZ);
            float kNewPos[3];
            fNewY = -NiASin_004b54c0(((Pt9bf&)((FUN_009b7010_shell*)this)->Projectile_GetMovementDirection(*reinterpret_cast<NiPoint3*>(kNewPos))).z);
            kAlign_.FUN_00a59660(fX, fNewY, fZ);
            pkNodeX->SetRotate_0043fa80(&kAlign_);
        }
    }
}
}  // namespace fnv_009bf470

namespace fnv_009ab390 {
struct PVPoint
{
    float x, y, z;
    PVPoint SubtractIntoVector(const PVPoint& kOther) const;  // operator-
    void Unitize_004a0c10();                                // Unitize
};

class FUN_00416870_Offset
{
  public:
    float x, y, z;
    FUN_00416870_Offset(float fX, float fY, float fZ);
};

struct PVCamResult
{
    int unk00;
    int unk04;
    int unk08;
    const PVPoint* ComputeValue_00524c40();
};
class PVCamera
{
  public:
    PVCamResult NiAVObject_GetWorldRotate(const FUN_00416870_Offset& kIntersectionOffset);
};
PVCamera* Main_WorldRootCamera();

class PVAimNode
{
  public:
    void NiMatrix3_ToEulerAnglesZXY(float* rfZAngle, float* rfXAngle, float* rfYAngle);
};
class PVNode
{
  public:
    PVAimNode* NiAVObject_GetWorldRotate();
    const PVPoint* NiAVObject_GetWorldTranslate();
};

class PVWeapon
{
  public:
    bool HasEffect(int iFlag);
};

class PVProcess
{
  public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual PVWeapon* GetLoadedForm();  // +0x148
    virtual void v0x53();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual void v08c();
    virtual void v08d();
    virtual void v08e();
    virtual void v08f();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v09a();
    virtual void v09b();
    virtual void v09c();
    virtual void v09d();
    virtual void v09e();
    virtual void v09f();
    virtual void v0a0();
    virtual void v0a1();
    virtual void v0a2();
    virtual void v0a3();
    virtual void v0a4();
    virtual void v0a5();
    virtual void v0a6();
    virtual void v0a7();
    virtual void v0a8();
    virtual void v0a9();
    virtual void v0aa();
    virtual void v0ab();
    virtual void v0ac();
    virtual void v0ad();
    virtual void v0ae();
    virtual void v0af();
    virtual void v0b0();
    virtual void v0b1();
    virtual void v0b2();
    virtual void v0b3();
    virtual void v0b4();
    virtual void v0b5();
    virtual void v0b6();
    virtual void v0b7();
    virtual void v0b8();
    virtual void v0b9();
    virtual void v0ba();
    virtual void v0bb();
    virtual void v0bc();
    virtual void v0bd();
    virtual void v0be();
    virtual void v0bf();
    virtual void v0c0();
    virtual void v0c1();
    virtual void v0c2();
    virtual void v0c3();
    virtual void v0c4();
    virtual void v0c5();
    virtual void v0c6();
    virtual void v0c7();
    virtual void v0c8();
    virtual void v0c9();
    virtual void v0ca();
    virtual void v0cb();
    virtual void v0cc();
    virtual void v0cd();
    virtual void v0ce();
    virtual void v0cf();
    virtual void v0d0();
    virtual void v0d1();
    virtual void v0d2();
    virtual void v0d3();
    virtual void v0d4();
    virtual void v0d5();
    virtual void v0d6();
    virtual void v0d7();
    virtual void v0d8();
    virtual void v0d9();
    virtual void v0da();
    virtual void v0db();
    virtual void v0dc();
    virtual void v0dd();
    virtual void v0de();
    virtual void v0df();
    virtual void v0e0();
    virtual void v0e1();
    virtual void v0e2();
    virtual void v0e3();
    virtual void v0e4();
    virtual void v0e5();
    virtual void v0e6();
    virtual void v0e7();
    virtual void v0e8();
    virtual void v0e9();
    virtual void v0ea();
    virtual void v0eb();
    virtual void v0ec();
    virtual void v0ed();
    virtual void v0ee();
    virtual void v0ef();
    virtual void v0f0();
    virtual void v0f1();
    virtual void v0f2();
    virtual void v0f3();
    virtual void v0f4();
    virtual void v0f5();
    virtual void v0f6();
    virtual void v0f7();
    virtual void v0f8();
    virtual void v0f9();
    virtual void v0fa();
    virtual void v0fb();
    virtual void v0fc();
    virtual void v0fd();
    virtual void v0fe();
    virtual void v0ff();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v10a();
    virtual float GetSpread();  // +0x42c
};

class PVPackageData
{
  public:
    bool InterfaceManager_GetMenuMode();
};
class PVPackage
{
  public:
    PVPackageData* TESPackage_GetUseWeaponPackageData();
};

class PVOwner
{
  public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual bool IsActor();  // +0x100
    virtual void v0x41();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual PVNode* GetAimNode();  // +0x20c
    virtual void v0x84();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual void v08c();
    virtual void v08d();
    virtual void v08e();
    virtual void v08f();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v09a();
    virtual void v09b();
    virtual void v09c();
    virtual void v09d();
    virtual void v09e();
    virtual void v09f();
    virtual void v0a0();
    virtual void v0a1();
    virtual void v0a2();
    virtual void v0a3();
    virtual void v0a4();
    virtual void v0a5();
    virtual void v0a6();
    virtual void v0a7();
    virtual void v0a8();
    virtual void v0a9();
    virtual void v0aa();
    virtual void v0ab();
    virtual void v0ac();
    virtual void v0ad();
    virtual void v0ae();
    virtual float GetCurrentTargetDistance(int iValue);  // +0x2bc
    float FUN_00931d70();
    PVPackage* FUN_009344a0();
    PVProcess* FUN_008d8520();
    float Actor_GetGunSkill(int aeType);
    bool Actor_GetIronSights();
    PVPoint CopyVectorAtOffsetD30();
};
extern PVOwner* DAT_011dea3c;

struct PVWeaponStats
{
    float TESObjectWEAP_GetMinSpreadDegrees(bool bModValue);
    float TESObjectWEAP_GetSpread(bool bFlag);
    bool IsFlag4Set();
};
struct PVFloatSetting
{
    float* Setting_Float_00403e20();
};
extern PVFloatSetting DAT_011ce23c;
float GetDirectionAngle(const PVPoint* pkDir);
float asinf_004b5530(float _X);
float FUN_00476b70(float afMin, float afMax);
float sin_004e44b0(float fAngleDifference);
float FUN_004e4470(float fAngleDifference);

class PVModel
{
  public:
    void FUN_0051b840(float fValue);
    void FOHUDEffectManager_SetBlurIntensityHUD(float fValue);
};
struct PVModelPtr
{
    PVModel* m_pObject;
    PVModel* Modelloader_GetReferencedThis();
};

class PVProjectile
{
  public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void* GetNode3D();  // +0x1d0
    virtual void v0x75();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual void v08c();
    virtual void v08d();
    virtual void v08e();
    virtual void v08f();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v09a();
    virtual void v09b();
    virtual void v09c();
    virtual void v09d();
    virtual void v09e();
    virtual void v09f();
    virtual void v0a0();
    virtual void v0a1();
    virtual void v0a2();
    virtual void v0a3();
    virtual void v0a4();
    virtual void v0a5();
    virtual void v0a6();
    virtual void v0a7();
    virtual void v0a8();
    virtual void v0a9();
    virtual void v0aa();
    virtual void v0ab();
    virtual void v0ac();
    virtual void v0ad();
    virtual void v0ae();
    virtual void v0af();
    virtual void v0b0();
    virtual void v0b1();
    virtual void v0b2();
    virtual void v0b3();
    virtual void v0b4();
    virtual void v0b5();
    virtual void v0b6();
    virtual void v0b7();
    virtual void v0b8();
    virtual void v0b9();
    virtual void v0ba();
    virtual void v0bb();
    virtual void v0bc();
    virtual void v0bd();
    virtual void v0be();
    virtual void v0bf();
    virtual void v0c0();
    virtual void v0c1();
    virtual void v0c2();
    virtual void Unk_30c();  // +0x30c
    virtual void v0xc4();
    virtual void v0c5();
    virtual void v0c6();
    virtual void v0c7();
    virtual void v0c8();
    virtual void v0c9();
    virtual void Unk_328();  // +0x328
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
    PVPoint m_kPos;  // +0x30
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
    int unk0ec;
    int unk0f0;
    int unk0f4;
    int unk0f8;
    int unk0fc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
    int unk12c;
    int unk130;
    int unk134;
    int unk138;
    int unk13c;
    int unk140;
    int unk144;
    int unk148;
    int unk14c;
    PVModelPtr m_spModel;  // +0x150

    bool FUN_00440d80();
    void Projectile_CheckExplosion(float afDelta);
    PVOwner* Projectile_GetShooter();
    bool Projectile_IsFlagSet(int iFlag);
    float GetE0();
    void Projectile_Kill();
    PVWeaponStats* Sky_GetMode();
    void TESObjectREFR_SetAngleOnReferenceZ(float fValue);
    void TESObjectREFR_SetAngleOnReferenceX(float fValue);
    void TESObjectREFR_SetAngleOnReferenceY(float afy);
    void TESObjectREFR_SetLocationOnReference(const PVPoint* pkPos);
    void UpdateNodeTransform(int abSyncRotation, int abDoArcReorientation);
    void Projectile_SetRange(float fValue);
    float GetFirstLightParameter();
    void ContinuousBeamProjectile_UpdateProjectile(float afDelta);
};

// @fnv 0x009ab390
// src: COMMUNITY 0x009ab390
// pdb: ContinuousBeamProjectile::UpdateProjectile | ContinuousBeamProjectile.obj | retail, upstream name already matches, high
// pdb params: afDelta
// pdb locals: pfireNode, pactor, p3d, faimLooking, faimHeading, kdirection, funused, balwaysHit, ppack, ppackData, pactorAIProcess, bUseSpreadMod, fdriftRad, fradius, pweaponItem, fskill, frandomAngle, fwobble, fspreadRad, bRoot, pcam
void PVProjectile::ContinuousBeamProjectile_UpdateProjectile(float afDelta)
{
    if (FUN_00440d80())
        return;
    Projectile_CheckExplosion(afDelta);
    PVOwner* pkActor = Projectile_GetShooter()->IsActor() ? Projectile_GetShooter() : 0;
    PVNode* pkAimNode = Projectile_GetShooter() ? Projectile_GetShooter()->GetAimNode() : 0;
    if (Projectile_IsFlagSet(0x20) && GetE0() < 0.01)
        Projectile_Kill();
    if (pkActor)
    {
        float fCurrentSpeed = pkActor->FUN_00931d70();
        float fYaw = pkActor->GetCurrentTargetDistance(0);
        if (pkActor == DAT_011dea3c)
        {
            PVPoint kWorldPosition = DAT_011dea3c->CopyVectorAtOffsetD30().SubtractIntoVector(m_kPos);
            kWorldPosition.Unitize_004a0c10();
            fYaw = GetDirectionAngle(&kWorldPosition);
            fCurrentSpeed = -asinf_004b5530(kWorldPosition.z);
        }
        else
        {
            float fRoll;
            pkAimNode->NiAVObject_GetWorldRotate()->NiMatrix3_ToEulerAnglesZXY(&fYaw, &fCurrentSpeed, &fRoll);
        }
        {
            bool bNoSpread = false;
            PVPackage* pkPackageTmp = pkActor ? pkActor->FUN_009344a0() : 0;
            if (pkPackageTmp)
            {
                PVPackageData* pkData = pkPackageTmp->TESPackage_GetUseWeaponPackageData();
                if (pkData)
                    bNoSpread = pkData->InterfaceManager_GetMenuMode();
            }
            else
                bNoSpread = Projectile_IsFlagSet(0x1000);
            if (!bNoSpread)
            {
                PVProcess* pkProcess = pkActor ? pkActor->FUN_008d8520() : 0;
                PVWeapon* pkWeaponCur = pkProcess ? pkProcess->GetLoadedForm() : 0;
                float fSkill = pkActor ? pkActor->Actor_GetGunSkill(1) : *DAT_011ce23c.Setting_Float_00403e20();
                bool bScopedVal = false;
                if (pkActor && pkActor->FUN_008d8520() && pkWeaponCur && pkWeaponCur->HasEffect(3))
                    bScopedVal = true;
                float fBodyPartChance =
                    (Sky_GetMode()->TESObjectWEAP_GetMinSpreadDegrees(bScopedVal) + Sky_GetMode()->TESObjectWEAP_GetSpread(bScopedVal) * fSkill) *
                    0.017453292f;
                float fUnusedTmp = pkActor->Actor_GetGunSkill(2);
                float fExtraOut = pkActor->FUN_008d8520()->GetSpread();
                fBodyPartChance += fExtraOut;
                float fRadiusBase = FUN_00476b70(0.0f, fBodyPartChance);
                float fAngleDifference = FUN_00476b70(0.0f, 6.2831855f);
                fCurrentSpeed += sin_004e44b0(fAngleDifference) * fRadiusBase;
                fYaw += FUN_004e4470(fAngleDifference) * fRadiusBase;
            }
        }
        TESObjectREFR_SetAngleOnReferenceZ(fYaw);
        TESObjectREFR_SetAngleOnReferenceX(fCurrentSpeed);
        TESObjectREFR_SetAngleOnReferenceY(0.0f);
    }
    void* pvNode3D = GetNode3D();
    if (pkAimNode && pvNode3D)
    {
        bool bFirstPerson = false;
        if (Sky_GetMode()->IsFlag4Set() && pkActor->Actor_GetIronSights() && pkActor == DAT_011dea3c)
            bFirstPerson = true;
        PVCamera* pkCameraTmp = Main_WorldRootCamera();
        if (bFirstPerson && pkCameraTmp)
        {
            static FUN_00416870_Offset s_kOffset(0.0f, -15.0f, 0.0f);
            TESObjectREFR_SetLocationOnReference(pkCameraTmp->NiAVObject_GetWorldRotate(s_kOffset).ComputeValue_00524c40());
        }
        else
            TESObjectREFR_SetLocationOnReference(((PVNode*)pkAimNode)->NiAVObject_GetWorldTranslate());
    }
    UpdateNodeTransform(1, 0);
    Projectile_SetRange(10000.0f);
    Unk_328();
    Unk_30c();
    if (m_spModel.Modelloader_GetReferencedThis())
    {
        m_spModel.Modelloader_GetReferencedThis()->FUN_0051b840(GetE0());
        m_spModel.Modelloader_GetReferencedThis()->FOHUDEffectManager_SetBlurIntensityHUD(GetFirstLightParameter());
    }
}
}  // namespace fnv_009ab390

extern double DAT_010290d0;

struct Matrix9b34
{
    float m_afEntry[9];
    Matrix9b34 FUN_0043f8d0(const Matrix9b34& kOther) const;
};

struct AVObject9b34
{
    const Matrix9b34& NiAVObject_GetWorldRotate();
    const NiPoint3& NiAVObject_GetWorldTranslate();
};

struct Node9b34
{
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void* GetUserData();
    void SetRotate_0043fa80(const Matrix9b34& kRotate);
    void NiAVObject_SetTranslate(const NiPoint3& kTranslate);
    void FUN_00450f90(bool bCulled);
};

void __cdecl TESObjectREFR_AddMasterParticleAddonNodes(void* apNode);
void __cdecl TESObjectREFR_RemoveMasterParticleAddonNodes(void* apNode);

struct Parent9b34
{
    virtual void P000();
    virtual void P001();
    virtual void P002();
    virtual void P003();
    virtual void P004();
    virtual void P005();
    virtual void P006();
    virtual void P007();
    virtual void P008();
    virtual void P009();
    virtual void P010();
    virtual void P011();
    virtual void P012();
    virtual void P013();
    virtual void P014();
    virtual void P015();
    virtual void P016();
    virtual void P017();
    virtual void P018();
    virtual void P019();
    virtual void P020();
    virtual void P021();
    virtual void P022();
    virtual void P023();
    virtual void P024();
    virtual void P025();
    virtual void P026();
    virtual void P027();
    virtual void P028();
    virtual void P029();
    virtual void P030();
    virtual void P031();
    virtual void P032();
    virtual void P033();
    virtual void P034();
    virtual void P035();
    virtual void P036();
    virtual void P037();
    virtual void P038();
    virtual void P039();
    virtual void P040();
    virtual void P041();
    virtual void P042();
    virtual void P043();
    virtual void P044();
    virtual void P045();
    virtual void P046();
    virtual void P047();
    virtual void P048();
    virtual void P049();
    virtual void P050();
    virtual void P051();
    virtual void P052();
    virtual void P053();
    virtual void P054();
    virtual void P055();
    virtual void P056();
    virtual void P057();
    virtual void P058();
    virtual void P059();
    virtual void P060();
    virtual void P061();
    virtual void P062();
    virtual void P063();
    virtual void P064();
    virtual void P065();
    virtual void P066();
    virtual void P067();
    virtual void P068();
    virtual void P069();
    virtual void P070();
    virtual void P071();
    virtual void P072();
    virtual void P073();
    virtual void P074();
    virtual void P075();
    virtual void P076();
    virtual void P077();
    virtual void P078();
    virtual void P079();
    virtual void P080();
    virtual void P081();
    virtual void P082();
    virtual void P083();
    virtual void P084();
    virtual void P085();
    virtual void P086();
    virtual void P087();
    virtual void P088();
    virtual void P089();
    virtual void P090();
    virtual void P091();
    virtual void P092();
    virtual void P093();
    virtual void P094();
    virtual void P095();
    virtual void P096();
    virtual void P097();
    virtual void P098();
    virtual void P099();
    virtual void P100();
    virtual void P101();
    virtual void P102();
    virtual void P103();
    virtual void P104();
    virtual void P105();
    virtual void P106();
    virtual void P107();
    virtual void P108();
    virtual void P109();
    virtual void P110();
    virtual void P111();
    virtual void P112();
    virtual void P113();
    virtual void P114();
    virtual void P115();
    virtual void P116();
    virtual void P117();
    virtual void P118();
    virtual void P119();
    virtual void P120();
    virtual void P121();
    virtual void P122();
    virtual void P123();
    virtual void P124();
    virtual void P125();
    virtual void P126();
    virtual void P127();
    virtual void P128();
    virtual void P129();
    virtual void P130();
    virtual AVObject9b34* GetAttachNode();
};


// PDB: 0x009b34c0 is FlameProjectile::UpdateProjectile; the shared header lacks its override declaration.
// A by-value argument preserves thiscall's stack float while fastcall passes the projectile in ECX.
struct FlameUpdateArguments
{
    float timeDelta;
};
// @fnv 0x009b34c0
// pdb: FlameProjectile::UpdateProjectile | FlameProjectile.obj | retail, vtable slot, high
// pdb params: afDelta
// pdb locals: pfireNode, p3d
void __fastcall UpdateFlameProjectile(FlameProjectile* projectile, FlameUpdateArguments args)
{
    if (projectile->FUN_00440d80())
        return;
    AVObject9b34* pkRoot = reinterpret_cast<Parent9b34*(__thiscall*)(Projectile*)>(&projectile_update_calls::GetOwner)(projectile) ? reinterpret_cast<Parent9b34*(__thiscall*)(Projectile*)>(&projectile_update_calls::GetOwner)(projectile)->GetAttachNode() : 0;
    Node9b34* pkNode = reinterpret_cast<Node9b34*>(projectile->GetNiNode());
    if (pkRoot && pkNode)
    {
        pkNode->SetRotate_0043fa80(reinterpret_cast<Matrix9b34&>(projectile->m_kImpactTransform.m_Rotate).FUN_0043f8d0(pkRoot->NiAVObject_GetWorldRotate()));
        reinterpret_cast<void(__thiscall*)(Projectile*, const Matrix9b34&)>(&projectile_update_calls::SetRotation)(projectile, reinterpret_cast<Matrix9b34&>(projectile->m_kImpactTransform.m_Rotate).FUN_0043f8d0(pkRoot->NiAVObject_GetWorldRotate()));
        pkNode->NiAVObject_SetTranslate(pkRoot->NiAVObject_GetWorldTranslate());
        reinterpret_cast<void(__thiscall*)(Projectile*, const NiPoint3&)>(&projectile_update_calls::SetPosition)(projectile, pkRoot->NiAVObject_GetWorldTranslate());
    }
    if (*reinterpret_cast<float*>(reinterpret_cast<char*>(projectile) + 0x150) == 0.0)
    {
        projectile->IsProximityDetonationTriggered();
        reinterpret_cast<void(__thiscall*)(Projectile*, float)>(&projectile_update_calls::Projectile_CheckExplosion)(projectile, args.timeDelta);
    }
    if (*reinterpret_cast<float*>(reinterpret_cast<char*>(projectile) + 0x150) == 0.0)
    {
        TESObjectREFR_AddMasterParticleAddonNodes(reinterpret_cast<Node9b34*>(projectile->GetNiNode())->GetUserData());
        reinterpret_cast<Node9b34*>(projectile->GetNiNode())->FUN_00450f90(false);
    }
    else if (*reinterpret_cast<float*>(reinterpret_cast<char*>(projectile) + 0x150) > DAT_010290d0)
    {
        reinterpret_cast<Node9b34*>(projectile->GetNiNode())->FUN_00450f90(true);
        TESObjectREFR_RemoveMasterParticleAddonNodes(reinterpret_cast<Node9b34*>(projectile->GetNiNode())->GetUserData());
    }
    *reinterpret_cast<float*>(reinterpret_cast<char*>(projectile) + 0x150) += args.timeDelta;
    if (*reinterpret_cast<float*>(reinterpret_cast<char*>(projectile) + 0x150) > 1.0)
    {
        if (projectile->kImpacts.IsEmpty() || projectile->byte90)
            reinterpret_cast<void(__thiscall*)(Projectile*)>(&projectile_update_calls::FinishProjectile)(projectile);
    }
}

class ActorCauseHelper
{
  public:
    unsigned int FUN_00825c00();
};

class NiPointerCauseHelper
{
  public:
    ActorCauseHelper* Modelloader_GetReferencedThis();
};

class Unk144Helper
{
  public:
    void SavePerkList(BGSSaveFormBuffer* buf);
};

class ItemChangeHelper
{
  public:
    void SaveToBuffer(BGSSaveFormBuffer* buf);
};

class ListNodeHelper
{
  public:
    ListNodeHelper* FUN_006815c0();
    ListNodeHelper* FUN_00726070();
    ItemChangeHelper* item;
};

class ProjectileHelper : public Projectile
{
  public:
    void MobileObject_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    void SaveProjectile(BGSSaveFormBuffer* apSaveGameBuffer);
};

// Serializes projectile fields, cause reference, optional extra data and item-change list into the save buffer.
// @fnv 0x009c4ff0
// pdb: Projectile::SaveGame | Projectile.obj | retail, vtable slot, high
// pdb params: apSaveGameBuffer
// pdb locals: bhasSecondaryItemChange, iactorCauseID, plist, isaveGameBufferPos, isaveGameCount, pimpact
void ProjectileHelper::SaveProjectile(BGSSaveFormBuffer* apSaveGameBuffer)
{
    this->MobileObject_SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->FUN_00865e50(&this->wordC8, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatCC, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatD4, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatD0, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatD8, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatDC, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatE0, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatE4, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatE8, 4, 0);
    apSaveGameBuffer->FUN_00865df0((void*)this->wordF8, 0);
    apSaveGameBuffer->FUN_00865df0((void*)this->wordFC, 0);
    apSaveGameBuffer->FUN_00865df0((void*)this->word100, 0);
    apSaveGameBuffer->FUN_00865e50(&this->kMovementDirection, 0xc, 0);
    apSaveGameBuffer->FUN_00865e50(&this->float110, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->byte118, 1, 0);
    apSaveGameBuffer->FUN_00865e50(&this->float124, 4, 0);
    apSaveGameBuffer->SaveQuaternion(&this->m_kImpactTransform, 0x24, 0);
    apSaveGameBuffer->FUN_00865e50(&this->m_kImpactTransform.m_Translate, 0xc, 0);
    apSaveGameBuffer->FUN_00865e50(&this->m_kImpactTransform.m_fScale, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatEC, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatF0, 4, 0);
    apSaveGameBuffer->FUN_00865e50(&this->floatF4, 4, 0);

    unsigned int causeRef5 = ((NiPointerCauseHelper*)&this->m_pActorCause)->Modelloader_GetReferencedThis()
                                 ? ((NiPointerCauseHelper*)&this->m_pActorCause)->Modelloader_GetReferencedThis()->FUN_00825c00()
                                 : 0xFFFFFFFF;
    apSaveGameBuffer->FUN_00865e50(&causeRef5, 4, 0);

    bool hasUnkA = (bool)this->word144;
    apSaveGameBuffer->FUN_00865e50(&hasUnkA, 1, 0);
    if (hasUnkA)
    {
        ((Unk144Helper*)this->word144)->SavePerkList(apSaveGameBuffer);
    }

    unsigned int count2 = 0;
    unsigned int pos5 = apSaveGameBuffer->StartVariableSizedValue();
    ListNodeHelper* curr = (ListNodeHelper*)&this->kImpacts;
    while (curr)
    {
        ItemChangeHelper* item = curr->FUN_006815c0()->item;
        if (item)
        {
            item->SaveToBuffer(apSaveGameBuffer);
            count2++;
        }
        curr = curr->FUN_00726070();
    }
    apSaveGameBuffer->SaveVariableSizedValue_00865ff0(count2, pos5);
    apSaveGameBuffer->FUN_00865e50(&this->byte90, 1, 0);
}

struct LoadBuffer9c58
{
    bool FUN_00562d00();
};

struct ListItem9c58
{
    ~ListItem9c58();
    int m_kNextStreamField[4];
};



struct Owned9c58
{
    ~Owned9c58();
    int m_kNextStreamField[4];
};


// Reverts the mobile object, clears impacts and owned data, and restores projectile defaults.
// @fnv 0x009c58e0
// src: COMMUNITY 0x009c58e0
// pdb: Projectile::Revert | Projectile.obj | retail, vtable slot, high
// pdb params: apLoadGameBuffer
void Projectile::RevertBGS_009c58e0(BGSLoadFormBuffer* pkBuffer)
{
    MobileObject::Revert(pkBuffer);
    while (!kImpacts.IsEmpty())
    {
        delete reinterpret_cast<BSSimpleList<ListItem9c58*>*>(&kImpacts)->GetItem();
        kImpacts.RemoveHead();
    }
    wordC8 = 0;
    floatCC = 1.0f;
    floatD0 = 1.0f;
    floatD4 = 0.0f;
    floatD8 = 0.0f;
    floatDC = 0.0f;
    floatE0 = 1.0f;
    float110 = 0.0f;
    *reinterpret_cast<NiPoint3*>(&kMovementDirection) = *reinterpret_cast<const NiPoint3*>(&NiPoint3::ZERO);
    wordF8 = 0;
    wordFC = 0;
    word100 = 0;
    reinterpret_cast<NiPointer<NiAVObject>*>(&m_pMenuLight)->operator=(0);
    reinterpret_cast<NiPointer<NiAVObject>*>(&m_pExplosionEffect)->operator=(0);
    m_pActorCause = 0;
    byte118 = 0;
    float124 = 0.0f;
    floatE4 = DAT_01016970;
    floatE8 = 0.0f;
    floatF4 = 1.0f;
    byte90 = 0;
    m_kImpactTransform.ResetToIdentity();
    word140 = 0;
    delete reinterpret_cast<Owned9c58*>(word144);
    word144 = 0;
    if (reinterpret_cast<LoadBuffer9c58*>(pkBuffer)->FUN_00562d00())
        Do3DLoaded();
}

namespace fnv_009b41b0 {
struct SoundDataDummy
{
    int v0;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
};

struct SoundObj
{
    SoundDataDummy CopyBig();
    char* TESSound_GetFilename();
};


struct FloatSetting
{
    float* Float();
};
struct DataHandler
{
    bool FUN_00469860(unsigned int);
};

extern "C" char DAT_011cee0c;
extern "C" char DAT_011cf534;
extern "C" void* DAT_011c3f2c;

unsigned int bhkCollisionFilter_GetNewSystemGroup();
void bhkWorld_SetGroup(void*, unsigned int, int, int);
int GetFlagMask(int);

struct S9b41b0
{
    char pad0[0x14c];
    bool b150;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void* v1d0();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual NiPoint3* v1f4();
    bool FUN_00440d80();
    float FUN_00885bd0();
    unsigned GetHavokWorldObjectCountInSceneGraph_0084e3a0();
    S9b41b0* Projectile_GetDesiredTarget();
    void Projectile_Kill();
    void Projectile_UpdateInInventory();
    bool Projectile_IsFlagSet(int);
    void TESObjectREFR_SetLocationOnReference(NiPoint3 const&);
    void Projectile_CheckExplosion(float);
    BGSProjectile* FUN_004181e0();
    void Update(float afDelta);
};

// Updates state, may play a sound once, selects f from state and settings, then calls UpdateDetonation(t).
// @fnv 0x009b41b0
// pdb: GrenadeProjectile::UpdateProjectile | GrenadeProjectile.obj | retail, vtable slot, high
// pdb params: afDelta
// pdb locals: fdeathAge, sndHandle
void S9b41b0::Update(float afDelta)
{
    if (FUN_00440d80())
        return;
    if (!b150 && FUN_00885bd0() > 1.0)
    {
        bhkWorld_SetGroup(v1d0(), bhkCollisionFilter_GetNewSystemGroup(), 1, 0);
        b150 = 1;
        if (FUN_004181e0() && FUN_004181e0()->FUN_004fd3e0() &&
            !GetFlagMask(reinterpret_cast<SoundObj*>(FUN_004181e0()->FUN_004fd3e0())->CopyBig().v4))
        {
            BSSoundHandle h = BSAudio_QInstance()->BSAudio_GetSoundHandleByFilename(reinterpret_cast<SoundObj*>(FUN_004181e0()->FUN_004fd3e0())->TESSound_GetFilename(),
                                                                    0x102, reinterpret_cast<void*>(FUN_004181e0()->FUN_004fd3e0()));
            h.SetPosition(*v1f4());
            h.Play(false);
        }
    }
    float f;
    f = 0.0f;
    if (FUN_004181e0()->FUN_00975300() && FUN_004181e0()->FUN_0045cd80() > 0.0)
        f = *((FloatSetting*)&DAT_011cee0c)->Float();
    else if (FUN_004181e0()->GetHasExplosionDetonates_005de080())
        f = *((FloatSetting*)&DAT_011cee0c)->Float();
    else
        f = *((FloatSetting*)&DAT_011cf534)->Float();
    if (f != 0.0 && f < FUN_00885bd0() && ((DataHandler*)DAT_011c3f2c)->FUN_00469860(GetHavokWorldObjectCountInSceneGraph_0084e3a0()))
        Projectile_Kill();
    if (Projectile_IsFlagSet(0x400) && Projectile_GetDesiredTarget())
    {
        Projectile_UpdateInInventory();
        TESObjectREFR_SetLocationOnReference(*Projectile_GetDesiredTarget()->v1f4());
    }
    Projectile_CheckExplosion(afDelta);
}
}  // namespace fnv_009b41b0


class ObjB300
{
  public:
    float Projectile_GetSpeed();
    void Projectile_Move(float afDeltaTime, NiPoint3 aDeltaMove);
    void ApplyScale(float fScale);
};

// Scales the object's speed by fScale along the Y axis and applies the resulting vector via ApplySpeedAndVector.
// @fnv 0x009bf300
// pdb: Projectile::CombatHit | Projectile.obj | retail, object-file run extension, low
// pdb note: debug build links it to Projectile::Move
// pdb params: apCollidee, abPowerAttack
// pdb locals: pshooterActor, bhitTarget
void ObjB300::ApplyScale(float fScale)
{
    float fA = fScale;
    NiPoint3 kVec(0.0f, Projectile_GetSpeed() * fA, 0.0f);
    Projectile_Move(fA, kVec);
}

namespace fnv_009c39e0 {

struct Virtuals
{
    virtual void unk000();
    virtual void unk004();
    virtual void unk008();
    virtual void unk00C();
    virtual void unk010();
    virtual void unk014();
    virtual void unk018();
    virtual void unk01C();
    virtual void unk020();
    virtual void unk024();
    virtual void unk028();
    virtual void unk02C();
    virtual void unk030();
    virtual void unk034();
    virtual void unk038();
    virtual void unk03C();
    virtual void unk040();
    virtual void unk044();
    virtual void unk048();
    virtual void unk04C();
    virtual void unk050();
    virtual void unk054();
    virtual void unk058();
    virtual void unk05C();
    virtual void unk060();
    virtual void unk064();
    virtual void unk068();
    virtual void unk06C();
    virtual void unk070();
    virtual void unk074();
    virtual void unk078();
    virtual void unk07C();
    virtual void unk080();
    virtual void unk084();
    virtual void unk088();
    virtual void unk08C();
    virtual void unk090();
    virtual void unk094();
    virtual void unk098();
    virtual void unk09C();
    virtual void unk0A0();
    virtual void unk0A4();
    virtual void unk0A8();
    virtual void unk0AC();
    virtual void unk0B0();
    virtual void unk0B4();
    virtual void unk0B8();
    virtual void unk0BC();
    virtual void unk0C0();
    virtual void unk0C4();
    virtual void unk0C8();
    virtual void unk0CC();
    virtual void unk0D0();
    virtual void unk0D4();
    virtual void unk0D8();
    virtual void unk0DC();
    virtual void unk0E0();
    virtual void unk0E4();
    virtual void unk0E8();
    virtual void unk0EC();
    virtual void unk0F0();
    virtual void unk0F4();
    virtual void unk0F8();
    virtual void unk0FC();
    virtual bool IsActor();
    virtual void unk104();
    virtual void unk108();
    virtual void unk10C();
    virtual void unk110();
    virtual void unk114();
    virtual void unk118();
    virtual void unk11C();
    virtual void unk120();
    virtual void unk124();
    virtual void unk128();
    virtual void unk12C();
    virtual void unk130();
    virtual void unk134();
    virtual void unk138();
    virtual void unk13C();
    virtual void unk140();
    virtual void unk144();
    virtual void unk148();
    virtual void unk14C();
    virtual void unk150();
    virtual void unk154();
    virtual void unk158();
    virtual void unk15C();
    virtual void unk160();
    virtual void unk164();
    virtual void unk168();
    virtual void unk16C();
    virtual void unk170();
    virtual void unk174();
    virtual void unk178();
    virtual void unk17C();
    virtual void unk180();
    virtual void unk184();
    virtual void unk188();
    virtual void unk18C();
    virtual void unk190();
    virtual void unk194();
    virtual void unk198();
    virtual void unk19C();
    virtual bool IsDead(int);
    virtual void unk1A4();
    virtual void unk1A8();
    virtual void unk1AC();
    virtual void unk1B0();
    virtual void unk1B4();
    virtual void unk1B8();
    virtual void unk1BC();
    virtual void unk1C0();
    virtual void unk1C4();
    virtual void unk1C8();
    virtual void unk1CC();
    virtual void unk1D0();
    virtual void unk1D4();
    virtual void unk1D8();
    virtual void unk1DC();
    virtual void unk1E0();
    virtual void unk1E4();
    virtual void unk1E8();
    virtual void unk1EC();
    virtual void unk1F0();
    virtual const NiPoint3& Position();
    virtual void unk1F8();
    virtual void unk1FC();
    virtual void unk200();
    virtual void unk204();
    virtual void unk208();
    virtual void unk20C();
    virtual void unk210();
    virtual void unk214();
    virtual bool IsCreature();
};


struct ActorBase
{
    float FUN_0045cd80();
    float BGSProjectile_GetExplosionTimer();
};
struct Cell
{
    bool FUN_00425fd0();
};
struct Form
{
    int FUN_00401170();
};
union SettingValue
{
    float value;
    int integer;
};

extern Setting DAT_011cf7e0, DAT_011cf7ac;
extern Actor* DAT_011dea3c;
struct Actors
{
    unsigned int ProcessArray_GetProcessLevelTail(int);
    Actor* ProcessArray_GetItem(unsigned int);
};
struct Manager
{
    Actors* FUN_00717e50();
};
extern Manager DAT_011e0e80;
void __cdecl FUN_005e58f0(int, Actor*, ActorBase*, float*);
unsigned int __cdecl FUN_00487f50();
struct Proj : Virtuals
{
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
    float unkE4;
    int unkE8;
    int unkEC;
    int unkF0;
    int unkF4;
    int unkF8;
    Actor* unkFC;
    ActorBase* FUN_004181e0();
    Cell* FUN_008d6f30();
    Form* TESObjectREFR_GetOwner();
    bool Projectile_IsFlagSet(unsigned int);
    void Projectile_SetFlag(unsigned int, bool);
    bool Projectile_GetMineReactsToTarget(Actor*, Actor*, Form*);
    bool Projectile_CheckExplosionProximity();
};
// Checks for an eligible actor within radius; if none is found, checks the player with a chance roll.
// @fnv 0x009c39e0
// src: XBOX_PDB 0x009c39e0
// pdb: Projectile::CheckExplosionProximity | Projectile.obj | retail, upstream name already matches, high
// pdb locals: ptestFightActor, fsqrProximity, pownerFaction, fproximity, pmob, bretVal, powner, eownerType, i, fsqrDistance, pactor, ftriggerChance
bool Proj::Projectile_CheckExplosionProximity()
{
    float radius1 = FUN_004181e0()->FUN_0045cd80();
    if (FUN_008d6f30() && !FUN_008d6f30()->FUN_00425fd0())
        radius1 *= *DAT_011cf7e0.Setting_Float_00403e20();
    float radiusSq2 = radius1 * radius1;
    Actor* candidate1 = 0;
    bool found = false;
    Actor* ownerActor53 = 0;
    Form* ownerForm4 = 0;
    if (unkFC && unkFC->IsActor())
        ownerActor53 = unkFC;
    else
    {
        Form* owner = TESObjectREFR_GetOwner();
        if (owner)
        {
            int type = owner->FUN_00401170();
            if (type == 8)
                ownerForm4 = owner;
        }
    }
    for (unsigned int i = 0; i < DAT_011e0e80.FUN_00717e50()->ProcessArray_GetProcessLevelTail(0); ++i)
    {
        candidate1 = DAT_011e0e80.FUN_00717e50()->ProcessArray_GetItem(i);
        Actor* actor = (candidate1 && candidate1->IsActor()) ? candidate1 : 0;
        if (!actor)
            continue;
        if (actor->DoesFly_0087f390())
            continue;
        if (actor->GetIsChildSize(false))
            continue;
        if (actor->GetGhost_008ace90())
            continue;
        float distance = (*reinterpret_cast<const NiPoint3*>(static_cast<const MobileObject*>(candidate1)->GetPos())).SubtractIntoVector(Position()).FUN_004a7290();
        if (distance < radiusSq2 && Projectile_GetMineReactsToTarget(actor, ownerActor53, ownerForm4))
        {
            found = true;
            break;
        }
    }
    if (!Projectile_IsFlagSet(0x4000) && !found)
    {
        candidate1 = DAT_011dea3c;
        float distancePlayer = (*reinterpret_cast<const NiPoint3*>(static_cast<const MobileObject*>(candidate1)->GetPos())).SubtractIntoVector(Position()).FUN_004a7290();
        if (distancePlayer < radiusSq2 && Projectile_GetMineReactsToTarget(DAT_011dea3c, ownerActor53, ownerForm4))
        {
            float chance = 100.0f;
            FUN_005e58f0(4, DAT_011dea3c, FUN_004181e0(), &chance);
            if (FUN_00487f50() % 100 < (unsigned int)chance)
                found = true;
            else
                Projectile_SetFlag(0x4000, true);
        }
    }
    if (found && candidate1)
    {
        if (candidate1->IsCharacter() || candidate1 == DAT_011dea3c)
            unkE4 = *DAT_011cf7ac.Setting_Float_00403e20() +
                    FUN_004181e0()->BGSProjectile_GetExplosionTimer() * candidate1->GetActorValueAsInteger(35) / 100.0f;
        else
            unkE4 = *DAT_011cf7ac.Setting_Float_00403e20();
    }
    return found;
}
}  // namespace fnv_009c39e0

class TESActorBase;
namespace fnv_009bc470 {
// This unit uses the projectile-specific deleting destructor at 0x009b3490.
class ProjectileInventoryStackRecordLifetime : public InventoryStackRecord
{
public:
    ~ProjectileInventoryStackRecordLifetime();
};
// This entry uses the projectile-specific deleting destructor at 0x009b3490.
// The shared InventoryStackRecord deleting destructor targets 0x004459e0.


bool TESObjectREFR_HasAddonFlags(NiNode*);
void TESObjectREFR_RemoveMasterParticleAddonNodes(NiNode*);


class FUN_009c4f90_This
{
  public:
    void Projectile_StopCountdownSound();
};


class VATS
{
  public:
    void* FUN_00441110();
    void VATS_SetFirstProjectile(int);
    void* BGSSaveFormBuffer_GetForm();
    void SetValue(int);
};
extern VATS DAT_011f2250;

class FUN_00444d00_Class
{
  public:
    bool Projectile_IsFlagSet(int);
};




class FUN_004610f0_Class
{
  public:
    BSSimpleList<Projectile*>* GetOffset70Ptr();
};
extern FUN_004610f0_Class DAT_011e0e80;


class FUN_009b4440_shell
{
  public:
    Actor* Projectile_GetDesiredTarget();
};

class Holder
{
  public:
    void Projectile_FreeLight();
};

class DH
{
  public:
    bool TESDataHandler_GetClearingData();
};
extern DH* g_dataHandler;

class ST_009333e0
{
  public:
    void MobileObject_CleanUpOtherMobileObjects(bool);
};

class WorldSpaceTarget
{
  public:
    void CombatThreatMap_RemoveThreat(Projectile*);
};

extern TESWorldSpace* BGSSaveLoadGlobalDataWorldspacePtr;

class Class140
{
  public:
    ~Class140();
};

class Class144
{
  public:
    ~Class144();
};

// Deletes word144, list entries, and word140; clears 3D and cause pointers and conditionally calls actor methods.
}  // namespace fnv_009bc470

// @fnv 0x009bc470
// pdb: Projectile::~Projectile | Projectile.obj | retail, upstream name already matches, high
// pdb locals: plist, pactorTarget, pdata
Projectile::~Projectile()
{
    using namespace fnv_009bc470;
    if (word144)
    {
        delete reinterpret_cast<Class144*>(pRockItLauncherEntry);
    }
    word144 = 0;

    if (reinterpret_cast<TESObjectREFR*>(this)->Get3DSimple() &&
        reinterpret_cast<TESObjectREFR*>(this)->Get3DSimple()->IsSceneNode() &&
        TESObjectREFR_HasAddonFlags(reinterpret_cast<TESObjectREFR*>(this)->Get3DSimple()->IsSceneNode()))
    {
        TESObjectREFR_RemoveMasterParticleAddonNodes(reinterpret_cast<TESObjectREFR*>(this)->Get3DSimple()->IsSceneNode());
    }
    reinterpret_cast<TESObjectREFR*>(this)->TESObjectREFR::Set3D(0, 1);

    reinterpret_cast<fnv_009bc470::FUN_009c4f90_This*>(this)->Projectile_StopCountdownSound();

    if (reinterpret_cast<Actor*>(this)->GetActorBase() &&
        !reinterpret_cast<BGSProjectile*>(reinterpret_cast<Actor*>(this)->GetActorBase())->GetSupersonic())
    {
        reinterpret_cast<BSSoundHandle*>(&kSound)->FadeOutAndRelease(1000);
    }

    if (fnv_009bc470::DAT_011f2250.FUN_00441110() == this)
    {
        fnv_009bc470::DAT_011f2250.VATS_SetFirstProjectile(0);
    }
    if (fnv_009bc470::DAT_011f2250.BGSSaveFormBuffer_GetForm() == this)
    {
        fnv_009bc470::DAT_011f2250.SetValue(0);
    }

    if (reinterpret_cast<FUN_00444d00_Class*>(this)->Projectile_IsFlagSet(0x80))
    {
        BSSimpleList<Projectile*>* pList = fnv_009bc470::DAT_011e0e80.GetOffset70Ptr();
        if (pList)
        {
            pList->Remove(this);
        }
    }

    if (reinterpret_cast<FUN_00444d00_Class*>(this)->Projectile_IsFlagSet(0x400) &&
        reinterpret_cast<fnv_009bc470::FUN_009b4440_shell*>(this)->Projectile_GetDesiredTarget())
    {
        if (reinterpret_cast<fnv_009bc470::FUN_009b4440_shell*>(this)->Projectile_GetDesiredTarget()->IsActor())
        {
            Actor* shooter = reinterpret_cast<fnv_009bc470::FUN_009b4440_shell*>(this)->Projectile_GetDesiredTarget();
            if (shooter->GetCurrentAIProcess())
            {
                shooter->GetCurrentAIProcess()->Virtual384(0);
            }
        }
        reinterpret_cast<fnv_009bc470::FUN_009b4440_shell*>(this)->Projectile_GetDesiredTarget()->RemoveItem(
            reinterpret_cast<TESForm*>(reinterpret_cast<Actor*>(this)->GetActorBase()), 0, 1, 0, 0, 0, 0, 0, 1, 0);
    }

    reinterpret_cast<fnv_009bc470::Holder*>(this)->Projectile_FreeLight();

    while (!reinterpret_cast<BSSimpleList<InventoryStackRecord*>*>(&kImpacts)->IsEmpty())
    {
        InventoryStackRecord* item = reinterpret_cast<BSSimpleList<InventoryStackRecord*>*>(&kImpacts)->GetItem();
        delete reinterpret_cast<ProjectileInventoryStackRecordLifetime*>(item);
        reinterpret_cast<BSSimpleList<InventoryStackRecord*>*>(&kImpacts)->RemoveHead();
    }

    if (!g_dataHandler->TESDataHandler_GetClearingData())
    {
        reinterpret_cast<ST_009333e0*>(this)->MobileObject_CleanUpOtherMobileObjects(0);
        reinterpret_cast<fnv_009bc470::WorldSpaceTarget*>(BGSSaveLoadGlobalDataWorldspacePtr->FUN_00825c00())->CombatThreatMap_RemoveThreat(this);
    }

    if (word140)
    {
        delete reinterpret_cast<Class140*>(pProjectileTarget);
        word140 = 0;
    }

    m_pExplosionEffect = 0;
    m_pActorCause = 0;
}


struct NiRTTI;
extern NiRTTI const _g_01202e7c;

bool __cdecl NiObject_IsKindOf(NiRTTI const*, NiAVObject*);
int __fastcall NiAVObject_GetWorldTranslate(int);

struct ProjectileBlastSearch
{
    bool Projectile_FindBlastNodes(NiAVObject* apRoot, NiPoint3& aBlastPosition);
};

// Recursively searches apRoot and its children for a node matching _g_01202e7c, copying its position into aBlastPosition when found.
// @fnv 0x009c6380
// src: XBOX_PDB 0x009c6380
// pdb: Projectile::FindBlastNodes | Projectile.obj | retail, upstream name already matches, high
// pdb params: apRoot, aBlastPosition
// pdb locals: pnode, bblastNodeFound, i
bool ProjectileBlastSearch::Projectile_FindBlastNodes(NiAVObject* apRoot, NiPoint3& aBlastPosition)
{
    if (!apRoot)
        return false;

    NiNode* pnode;
    bool bblastNodeFound = false;

    if (NiObject_IsKindOf(&_g_01202e7c, apRoot))
    {
        bblastNodeFound = true;
        *(NiPoint3*)&aBlastPosition = *(NiPoint3*)NiAVObject_GetWorldTranslate((int)apRoot);
    }

    pnode = apRoot->IsSceneNode();
    if (pnode)
    {
        for (unsigned int i = 0; !bblastNodeFound && i < pnode->GetNumChildren(); ++i)
        {
            bblastNodeFound |= Projectile_FindBlastNodes(pnode->GetAt(i), aBlastPosition);
        }
    }

    return bblastNodeFound;
}
