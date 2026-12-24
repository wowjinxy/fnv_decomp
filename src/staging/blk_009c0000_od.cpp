
// src/staging/blk_009c0000_od.cpp - STAGING unit created 2026-10-16 by stage_units.py for functions with no attributed unit
// (128 KB address window, od code style). Not a real source path: move functions to their real units once identified.

#include "../../include/BSSimpleList.h"
#include "../../include/NiNode.h"
#include "../../include/TESObjectREFR.h"
#include "../../include/CombatTargetTimestamp.h"
#include "../../include/NiPoint3.h"
#include "../../include/NiPoint3.h"
#include "../../include/GO.h"
#include "../../include/InventoryStackRecord.h"
#include "../../include/PathingAvoidNodeArray.h"
#include "../../include/SL.h"
#include "../../include/Setting.h"
#include "../../include/CameraPathState.h"
#include "../CameraPathManager.h"

struct hkVector4;
void __cdecl SetNiPoint3FromHkVector4(hkVector4 const&, void*);
struct FUN_009c1a50_shell
{
    void* FUN_009c1a50();
    void __thiscall bhkPickData_NiGetLength(hkVector4 const& v);
};
// @fnv 0x009c1a20
// src: COMMUNITY 0x009c1a20
void __thiscall FUN_009c1a50_shell::bhkPickData_NiGetLength(hkVector4 const& aVector)
{
    SetNiPoint3FromHkVector4(aVector, FUN_009c1a50());
}

struct FUN_009c8600_Class
{
    bool __thiscall BGSCameraShot_IsFirstPerson();
};

// @fnv 0x009c8600
// src: COMMUNITY 0x009c8600
bool __thiscall FUN_009c8600_Class::BGSCameraShot_IsFirstPerson()
{
    return (reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x44)[0] & 8) ? true : false;
}

struct FUN_009c8620_class
{
    bool IsFlagSet() const;
};

// @fnv 0x009c8620
bool FUN_009c8620_class::IsFlagSet() const
{
    return (*(const int*)((const char*)this + 0x44) & 0x10) ? true : false;
}

struct Flt
{
    operator unsigned int();
};
struct FUN_009c8660_Class
{
    void BGSCameraShot_GetTargetNode();
};
// @fnv 0x009c8660
// src: XBOX_PDB 0x009c8660
// pdb: BGSCameraShot::GetTargetNode | DebugTextVATS.obj | debug, upstream name already matches, high
void FUN_009c8660_Class::BGSCameraShot_GetTargetNode()
{
    ((Flt*)((char*)this + 0x64))->operator unsigned int();
}

extern int DAT_01090874;

struct FUN_009ca6c0_class
{
    void SetVirtualTable_009ca6c0();
};

// @fnv 0x009ca6c0
// src: GUESS 0x009ca6c0 (confidence: low)
void FUN_009ca6c0_class::SetVirtualTable_009ca6c0()
{
    *(int*)this = (int)&DAT_01090874;
}

struct FUN_009d1b30_class
{
    float GetFloatAtOffset50() const;
};

// @fnv 0x009d1b30
float FUN_009d1b30_class::GetFloatAtOffset50() const
{
    return *(const float*)((const char*)this + 0x50);
}

struct FUN_006e4820_Class
{
    void IsLedgeCover_006e4820();
};

struct FUN_009d3370_Class
{
    void CombatCoverLocation_IsLedgeCover();
};

// @fnv 0x009d3370
// src: XBOX_PDB 0x009d3370
// pdb: CombatCoverLocation::IsLedgeCover | CombatCoverMap.obj | debug, upstream name already matches, high
void FUN_009d3370_Class::CombatCoverLocation_IsLedgeCover()
{
    ((FUN_006e4820_Class*)((char*)this + 0x14))->IsLedgeCover_006e4820();
}

struct FUN_009d7c40_Class
{
    int m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    int m_iThirdValue;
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
    int m_bc;
    int m_c0;
    int m_c4;
    int m_c8;
    int m_cc;
    int m_d0;
    int m_d4;
    int m_d8;
    int m_dc;
    int m_e0;
    int m_e4;
    int m_e8;
    void CombatState_TryReserveCoverLocation(int);
    void CombatState_TryReserveSecondaryCoverLocation();
};

// @fnv 0x009d7c40
// src: XBOX_PDB 0x009d7c40
// pdb: CombatState::TryReserveSecondaryCoverLocation | CombatProcedureMove.obj | debug, upstream name already matches, high
void FUN_009d7c40_Class::CombatState_TryReserveSecondaryCoverLocation()
{
    CombatState_TryReserveCoverLocation(m_e8);
}

struct FUN_009d7c60_class
{
    char GetByteAtOffsetE1();
};

// @fnv 0x009d7c60
char FUN_009d7c60_class::GetByteAtOffsetE1()
{
    return reinterpret_cast<char*>(this)[0xe1];
}

struct FUN_009d9f00_Class
{
    unsigned int __thiscall Projectile_GetSecondaryItemChange();
};

// @fnv 0x009d9f00
// src: XBOX_PDB 0x009d9f00
unsigned int __thiscall FUN_009d9f00_Class::Projectile_GetSecondaryItemChange()
{
    return *(unsigned int*)((char*)this + 0x144);
}

struct FUN_009d9f40_Class
{
    void* CombatGroup_GetLastSearchAreaUpdateTimer();
};

// @fnv 0x009d9f40
// src: XBOX_PDB 0x009d9f40
void* FUN_009d9f40_Class::CombatGroup_GetLastSearchAreaUpdateTimer()
{
    return reinterpret_cast<char*>(this) + 0xE0;
}

#include "../../include/PathBuilder.h"

// @fnv 0x009dfd50
// src: XBOX_PDB 0x009dfd50
void* PathBuilder::BSSimpleArray_VirtualPathingNode_1024_GetLast()
{
    return GetElementAddress30_006e8f40((char*)m_pAllocator - 1);
}


// VATS (singleton 0x011f2250, 0x48 bytes): the current weapon object is at +0x40, its extra data at +0x44;
// 0x009c8950 is VATS's command-playback update.
// pdb: class VATS, size 0x48 (here 0x1), 17 members
struct VATS
{
    void QuitVATSPlayback(bool abForceQuit, bool abFinishCommandPlayback);
    void SetPointers(void* pFirst, void* pSecond);
};

// @fnv 0x009c8a90
// pdb: VATS::QuitVATSPlayback | VATS.obj | debug, object-file gap fill, medium
// pdb params: apObject, apExtra
void VATS::SetPointers(void* pFirst, void* pSecond)
{
    *(void**)((char*)this + 0x40) = pFirst;
    *(void**)((char*)this + 0x44) = pSecond;
    QuitVATSPlayback(true, true);
}

struct FUN_009c1aa0_Class
{
    int m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    int m_iThirdValue;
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
    FUN_009c1aa0_Class& __thiscall ProcessEntries_009c1aa0(FUN_009c1aa0_Class const& src);
    void __thiscall FUN_009c1b00(int);
};
// Copies src into this: calls FUN_009c1b00 on src, copies 8 ints from offset 8 and m_40.
// @fnv 0x009c1aa0
// src: GUESS 0x009c1aa0 (confidence: low)
// pdb: hkpShapeRayCastOutput::operator= | Projectile.obj | debug, object-file run extension, low
// pdb params: __that
// pdb locals: S1
FUN_009c1aa0_Class& __thiscall FUN_009c1aa0_Class::ProcessEntries_009c1aa0(FUN_009c1aa0_Class const& aSource)
{
    FUN_009c1b00((int)&aSource);
    for (unsigned int i = 0; i < 8; ++i)
        ((int*)this)[i + 8] = ((int*)&aSource)[i + 8];
    m_40 = aSource.m_40;
    return *this;
}

struct T_
{
    void __thiscall SetValue(void*);
};
struct FUN_009c1b00
{
    void* m_iWordAt00;
    void* m_iWordAt04;
    void* m_8;
    void* m_iThirdValue;
    float m_10;
    int m_14;
    int m_18;
    int m_1c;
    FUN_009c1b00* __thiscall Set(FUN_009c1b00 const* s);
};
// @fnv 0x009c1b00
// pdb: hkpShapeRayCastCollectorOutput::operator= | Projectile.obj | debug, object-file run extension, low
// pdb params: __that
// pdb locals: S2
FUN_009c1b00* FUN_009c1b00::Set(FUN_009c1b00 const* apSource)
{
    ((T_*)this)->SetValue((void*)apSource);
    m_10 = apSource->m_10;
    m_14 = apSource->m_14;
    for (unsigned int i = 0; i < 2; ++i)
        ((int*)this)[6 + i] = ((int*)apSource)[6 + i];
    return this;
}

extern int DAT_01090568;
extern int DAT_01090584;
extern int DAT_01090594;
struct Call741e0
{
    void FUN_00c741e0(int);
};
struct FUN_009c6440_Class
{
    int ProjectileListener_ProjectileListener(int arInfo, int apProjectile);
};
// @fnv 0x009c6440
// src: EXE 0x009c6440
// pdb: ProjectileListener::ProjectileListener | ProjectileListener.obj | retail, upstream name already matches, high
// pdb params: arInfo, apProjectile
int FUN_009c6440_Class::ProjectileListener_ProjectileListener(int arInfo, int apProjectile)
{
    ((Call741e0*)this)->FUN_00c741e0(arInfo);
    *(int*)this = (int)&DAT_01090594;
    *(int*)((char*)this + 0x3e0) = (int)&DAT_01090584;
    *(int*)((char*)this + 0x410) = (int)&DAT_01090568;
    *(int*)((char*)this + 0x650) = apProjectile;
    return (int)this;
}

extern "C" NiAVObject* __cdecl bhkUtilFunctions_GetNiAVObject(NiAVObject* apCollidable);

// Converts object via FUN_00c7fa90 and, if the result is non-null, returns the TESObjectREFR obtained from it; otherwise returns null.
// @fnv 0x009c69e0
// pdb: ProjectileListener::GetObjectREFR | ProjectileListener.obj | debug, object-file run extension, low
// pdb params: apCollidable
// pdb locals: pav, pref
TESObjectREFR* GetReferenceFromObject(NiAVObject* object)
{
    TESObjectREFR* reference = 0;
    NiAVObject* converted = bhkUtilFunctions_GetNiAVObject(object);
    if (converted)
        reference = TESObjectREFR::GetReferenceFromNiAVObject(converted);
    return reference;
}

extern unsigned char DAT_011f9424;

// @fnv 0x009c7190
// src: XBOX_PDB 0x009c7190
void BSShaderManager_SetFullScreenMotionBlurVATS(unsigned char value)
{
    DAT_011f9424 = value;
}

extern unsigned char DAT_012677cc;

// @fnv 0x009c86a0
// src: XBOX_PDB 0x009c86a0
void bhkWorld_SetVatsReplay(unsigned char value)
{
    DAT_012677cc = value;
}

struct FUN_009ca4c0_shell
{
    void VATS_COMMAND_dtor();
};

void __cdecl Deallocate(void*);

struct FUN_009c8870_Class : FUN_009ca4c0_shell
{
    void* VATS_COMMAND_ScalarDtor(unsigned int flags);
};

// Calls FreeStoredPointer, then deallocates this if flags has bit 1 set, and returns this.
// @fnv 0x009c8870
// src: XBOX_DEBUG_PDB 0x009c8870
// pdb: VATS_COMMAND::`scalar deleting destructor' | VATS.obj | debug, call graph (shared callers), high
void* FUN_009c8870_Class::VATS_COMMAND_ScalarDtor(unsigned int flags)
{
    VATS_COMMAND_dtor();
    if (flags & 1)
        Deallocate(this);
    return this;
}

struct PathingRequestAvoidPointer
{
    PathingRequestAvoidPointer(PathingAvoidNodeArray*);
    ~PathingRequestAvoidPointer();
    PathingAvoidNodeArray* p;
    PathingRequestAvoidPointer& operator=(PathingRequestAvoidPointer const&);
};
struct FUN_009d7c80_Class
{
    bool CombatProcedureMove_CreatePath();
    void UpdateOutput(PathingRequestAvoidPointer*);
    bool CreatePath(PathingRequestAvoidPointer*);
};
// @fnv 0x009d7c80
// src: XBOX_PDB 0x009d7c80
// pdb: CombatProcedureMove::CreatePath | CombatProcedureMove.obj | debug, call graph, high
// pdb locals: spavoidNodeArray
bool FUN_009d7c80_Class::CombatProcedureMove_CreatePath()
{
    PathingRequestAvoidPointer t(0);
    UpdateOutput(&t);
    return CreatePath(&t);
}

extern int xiShotIndex;

struct FUN_009c6a30 : SL
{
    int a_8;
    int a_c;
    int a_10;
    float a_14;
    float a_18;
    int a_1c;
    int a_20;
    int a_24;
    int a_28;
    int a_2c;
    int a_30;
    GO a_34;
    bool a_38;
    int a_3c;
    int a_40;
    int a_44;
    FUN_009c6a30();
};

// @fnv 0x009c6a30
FUN_009c6a30::FUN_009c6a30() : a_34(0)
{
    a_8 = 0;
    xiShotIndex = 0;
    a_c = 0;
    a_10 = 0;
    a_14 = 0.0f;
    a_18 = 0.0f;
    a_1c = 0;
    a_20 = 0;
    a_24 = 0;
    a_28 = 0;
    a_2c = 0;
    a_34 = 0;
    a_38 = true;
    a_3c = 0;
    a_40 = 0;
    a_44 = 0;
}

struct CF845
{
    int m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    int m_iThirdValue;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    CF845(int);
};

struct FUN_009c1a00_Class
{
    int m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    int m_iThirdValue;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    CF845* __thiscall ConstructCF845(CF845* p);
};

// @fnv 0x009c1a00
// pdb: bhkPickData::GetLength | Projectile.obj | debug, object-file run extension, low
// pdb params: arLength
CF845* __thiscall FUN_009c1a00_Class::ConstructCF845(CF845* pObject)
{
    pObject->CF845::CF845(m_24);
    return pObject;
}

struct FUN_0058d510_class
{
    NiPoint3* GetTargetPos(NiPoint3*);
};


struct FUN_0070c3b0_Dummy
{
};

extern FUN_0070c3b0_Dummy* _g_thePlayer;
extern TESObjectREFR* DAT_011f21f0;

NiPoint3* __fastcall NiAVObject_GetWorldTranslate(int);
float __fastcall PlayerCharacter_GetEyeHeight(FUN_0070c3b0_Dummy*);

struct FUN_009c8ac0_class
{
    int m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    int m_iThirdValue;
    FUN_0058d510_class* m_10;

    NiPoint3* VATS_GetCamshotTargetPos(NiPoint3*);
};

// @fnv 0x009c8ac0
// src: COMMUNITY 0x009c8ac0
// pdb: VATS::GetTargetPos | VATS.obj | debug, object-file gap fill, medium
// pdb locals: pos
NiPoint3* FUN_009c8ac0_class::VATS_GetCamshotTargetPos(NiPoint3* result)
{
    NiPoint3 point = NiPoint3::ZERO;

    if (m_10)
    {
        // Output storage avoids introducing a default-constructor call in this /Od unit.
        float sourcePoint[sizeof(NiPoint3) / sizeof(float)];
        point = *m_10->GetTargetPos(reinterpret_cast<NiPoint3*>(sourcePoint));
    }

    if (point.HasEqualComponents(NiPoint3::ZERO))
    {
        float offset[sizeof(NiPoint3) / sizeof(float)];
        // The original Set at 0x00416870 returns this in EAX; preserve that result here.
        point = NiAVObject_GetWorldTranslate(DAT_011f21f0->GetReferenceType())
                    ->operator+(((*reinterpret_cast<NiPoint3*>(offset)).*reinterpret_cast<NiPoint3& (NiPoint3::*)(float, float, float)>(
                        &NiPoint3::Set))(0.0f, 0.0f, PlayerCharacter_GetEyeHeight(_g_thePlayer)));
    }

    *result = point;
    return result;
}

extern int DAT_01090aec;
struct FUN_009ca680
{
    FUN_009ca680();
};
struct FUN_009cbad0 : FUN_009ca680
{
    int m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    int m_iThirdValue;
    int m_10;
    float m_14;
    int m_18;
    int m_1c;
    FUN_009cbad0();
};
// Initializes the object: stores the address of DAT_01090aec and zeroes m_10, m_14 and m_1c.
// @fnv 0x009cbad0
// pdb: CombatProcedureAttackLow::CombatProcedureAttackLow | CombatProcedureAttackLow.obj | debug, call graph, medium
FUN_009cbad0::FUN_009cbad0()
{
    m_iWordAt00 = (int)&DAT_01090aec;
    m_10 = 0;
    m_14 = 0.0f;
    m_1c = 0;
}

extern float rangedMax;

struct FUN_009d1b90_Class
{
    char m_iWordAt00[0xa4];
    int m_a4;

    void SetNegatedTimestamp();
};

// @fnv 0x009d1b90
// pdb: CombatState::ClearFiringStartedTimeStamp | CombatProcedureAttackRanged.obj | debug, call graph, high
void FUN_009d1b90_Class::SetNegatedTimestamp()
{
    CombatTargetTimestamp timestampValue(-rangedMax);
    m_a4 = *reinterpret_cast<int*>(&timestampValue.fTimeStamp);
}

struct FUN_00997520_Class
{
    void CoverSearch_Set(int);
};
struct FUN_009d7c00_Class
{
    char pad[0x128];
    FUN_00997520_Class sub;
    void __thiscall ForwardToSub(int);
};
// @fnv 0x009d7c00
void FUN_009d7c00_Class::ForwardToSub(int aiValue)
{
    sub.CoverSearch_Set(aiValue);
}

struct FUN_009c5ee0_sub
{
    unsigned int unk00;
    void Init(int value);
};

class FUN_009c5ee0_cls
{
  public:
    unsigned int m_00;
    FUN_009c5ee0_sub m_04;
    NiPoint3 m_08;
    FUN_009c5ee0_cls* ProjectileTarget_ProjectileTarget();
};

// Clears m_00, calls m_04.Init(0), copies NiPoint3::ZERO into m_08, and returns this.
// @fnv 0x009c5ee0
// src: XBOX_PDB 0x009c5ee0
// pdb: ProjectileTarget::ProjectileTarget | Projectile.obj | debug, object-file run extension, low
FUN_009c5ee0_cls* FUN_009c5ee0_cls::ProjectileTarget_ProjectileTarget()
{
    m_00 = 0;
    m_04.Init(0);
    m_08 = NiPoint3::ZERO;
    return this;
}

struct OrientationSource
{
    float __thiscall GetGravity_00966980();
};
struct OrientationObject
{
    void** vtable;
    float __thiscall FUN_00931d70();
    void __thiscall MobileObject_SetLooking(float value);
    OrientationSource* __thiscall FUN_004181e0();
    void __thiscall SetOrientationFromDirection(NiPoint3 input);
};
extern "C" float __cdecl atanf(float);
extern "C" float __cdecl GetDirectionAngle(NiPoint3*);
extern "C" float __cdecl FUN_00408840(float);
extern const double DAT_01012060;
extern const double DAT_01018c00;
typedef void*(__thiscall* GetContextFn)(OrientationObject*);
typedef float(__thiscall* GetAngleFn)(OrientationObject*, int);
typedef void(__thiscall* SetAngleFn)(OrientationObject*, float);
// @fnv 0x009c6030
// pdb: Projectile::AimAtPoint | Projectile.obj | debug, object-file run extension, low
// pdb params: aTargetLocation
// pdb locals: fheading, delta, flooking, direction, fgravity
void OrientationObject::SetOrientationFromDirection(NiPoint3 aDirection)
{
    // The callee fills this storage; the original has no default-constructor call.
    float c[sizeof(NiPoint3) / sizeof(float)];
    aDirection.SubtractIntoVector(reinterpret_cast<NiPoint3*>(c), ((GetContextFn*)vtable)[125](this));
    NiPoint3 b = *reinterpret_cast<NiPoint3*>(c);
    b.Unitize_004a0c10();
    float e = ((GetAngleFn*)vtable)[175](this, 0);
    float d = FUN_00931d70();
    float a = FUN_004181e0()->GetGravity_00966980();
    if (a == DAT_01012060)
    {
        d = -atanf(b.z / (1.0f - b.z * b.z));
    }
    e = GetDirectionAngle(&b);
    if (a == DAT_01012060 || FUN_00408840(e - ((GetAngleFn*)vtable)[175](this, 0)) <= DAT_01018c00)
    {
        ((SetAngleFn*)vtable)[177](this, e);
    }
    MobileObject_SetLooking(d);
}

struct InputX
{
    void Rumble(int aeAction);
};
struct OSX
{
    InputX* GetInput();
};
struct TimerX
{
    float GetMovementDelta();
    void SetMult(float afMult, bool abForce);
};
struct IdleX
{
    int GetControllerSequence();
};
struct IdleCtlX
{
    IdleX* GetIdle();
    int GetState();
    int IsDone();
};
struct IdlePtrX
{
    IdleCtlX* Get();
};
struct SeqHolderX
{
    void* GetSeq(int i);
};
struct AnimX
{
    char _pad00[0x124];
    IdlePtrX kIdle;
    void PlayIdle(IdleX* apIdleForm, int aeSection);
    SeqHolderX* GetHolder();
    unsigned short GetGroup(int aiArg);
};
struct EntryX
{
    void* GetType();
    unsigned char HasMod(int aiMod);
};
struct ProcessX
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00c();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01c();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02c();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03c();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04c();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05c();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06c();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07c();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08c();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09c();
    virtual void v0a0();
    virtual void v0a4();
    virtual void v0a8();
    virtual void v0ac();
    virtual void v0b0();
    virtual void v0b4();
    virtual void v0b8();
    virtual void v0bc();
    virtual void v0c0();
    virtual void v0c4();
    virtual void v0c8();
    virtual void v0cc();
    virtual void v0d0();
    virtual void v0d4();
    virtual void v0d8();
    virtual void v0dc();
    virtual void v0e0();
    virtual void v0e4();
    virtual void v0e8();
    virtual void v0ec();
    virtual void v0f0();
    virtual void v0f4();
    virtual void v0f8();
    virtual void v0fc();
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
    virtual void v13c();
    virtual void v140();
    virtual void v144();
    virtual EntryX* GetEquipped();
    virtual void v14c();
    virtual void v150();
    virtual void v154();
    virtual void v158();
    virtual void v15c();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v16c();
    virtual void v170();
    virtual void v174();
    virtual void v178();
    virtual void v17c();
    virtual void v180();
    virtual void v184();
    virtual void v188();
    virtual void v18c();
    virtual void* GetCombatTarget(int aiVoice);
    virtual void v194();
    virtual void v198();
    virtual void v19c();
    virtual void v1a0();
    virtual void v1a4();
    virtual void v1a8();
    virtual void v1ac();
    virtual void v1b0();
    virtual void v1b4();
    virtual void v1b8();
    virtual void v1bc();
    virtual void v1c0();
    virtual void v1c4();
    virtual void v1c8();
    virtual void v1cc();
    virtual void v1d0();
    virtual void v1d4();
    virtual void v1d8();
    virtual void v1dc();
    virtual void v1e0();
    virtual void v1e4();
    virtual void v1e8();
    virtual void v1ec();
    virtual void v1f0();
    virtual void v1f4();
    virtual void v1f8();
    virtual void v1fc();
    virtual void v200();
    virtual void v204();
    virtual void v208();
    virtual void v20c();
    virtual void v210();
    virtual void v214();
    virtual void v218();
    virtual void v21c();
    virtual void v220();
    virtual void v224();
    virtual void v228();
    virtual void v22c();
    virtual void v230();
    virtual void v234();
    virtual void v238();
    virtual void v23c();
    virtual void v240();
    virtual void v244();
    virtual void v248();
    virtual void v24c();
    virtual void v250();
    virtual void v254();
    virtual void v258();
    virtual void v25c();
    virtual void v260();
    virtual void v264();
    virtual void v268();
    virtual void v26c();
    virtual void v270();
    virtual void v274();
    virtual void v278();
    virtual void v27c();
    virtual void v280();
    virtual void v284();
    virtual void v288();
    virtual void v28c();
    virtual void v290();
    virtual void v294();
    virtual void v298();
    virtual void v29c();
    virtual void v2a0();
    virtual void v2a4();
    virtual void v2a8();
    virtual void v2ac();
    virtual void v2b0();
    virtual void v2b4();
    virtual void v2b8();
    virtual void v2bc();
    virtual void v2c0();
    virtual void v2c4();
    virtual void v2c8();
    virtual void v2cc();
    virtual void v2d0();
    virtual void v2d4();
    virtual void v2d8();
    virtual void v2dc();
    virtual void v2e0();
    virtual void v2e4();
    virtual void v2e8();
    virtual void v2ec();
    virtual void v2f0();
    virtual void v2f4();
    virtual void v2f8();
    virtual void v2fc();
    virtual void v300();
    virtual void v304();
    virtual void v308();
    virtual void v30c();
    virtual void v310();
    virtual void v314();
    virtual void v318();
    virtual void v31c();
    virtual void v320();
    virtual void v324();
    virtual void v328();
    virtual void v32c();
    virtual void v330();
    virtual void v334();
    virtual void v338();
    virtual void v33c();
    virtual void v340();
    virtual void v344();
    virtual void v348();
    virtual void v34c();
    virtual void v350();
    virtual void v354();
    virtual void v358();
    virtual void v35c();
    virtual void v360();
    virtual void v364();
    virtual void v368();
    virtual void v36c();
    virtual void v370();
    virtual void v374();
    virtual void v378();
    virtual void v37c();
    virtual void v380();
    virtual void v384();
    virtual void v388();
    virtual void v38c();
    virtual void v390();
    virtual void v394();
    virtual void v398();
    virtual void v39c();
    virtual void v3a0();
    virtual void v3a4();
    virtual void v3a8();
    virtual void v3ac();
    virtual void v3b0();
    virtual void v3b4();
    virtual void v3b8();
    virtual void v3bc();
    virtual void v3c0();
    virtual void v3c4();
    virtual void v3c8();
    virtual void v3cc();
    virtual void v3d0();
    virtual void v3d4();
    virtual void v3d8();
    virtual void v3dc();
    virtual void v3e0();
    virtual void v3e4();
    virtual void v3e8();
    virtual void v3ec();
    virtual void v3f0();
    virtual void v3f4();
    virtual void v3f8();
    virtual void v3fc();
    virtual void v400();
    virtual void v404();
    virtual void v408();
    virtual void v40c();
    virtual void v410();
    virtual void v414();
    virtual void v418();
    virtual void v41c();
    virtual void v420();
    virtual void v424();
    virtual void v428();
    virtual void v42c();
    virtual void v430();
    virtual void v434();
    virtual void v438();
    virtual void v43c();
    virtual void v440();
    virtual void v444();
    virtual void v448();
    virtual void v44c();
    virtual void v450();
    virtual void v454();
    virtual void v458();
    virtual void v45c();
    virtual void v460();
    virtual void v464();
    virtual void v468();
    virtual void v46c();
    virtual void v470();
    virtual void v474();
    virtual void v478();
    virtual void v47c();
    virtual void v480();
    virtual void v484();
    virtual void v488();
    virtual void v48c();
    virtual void v490();
    virtual void v494();
    virtual void v498();
    virtual void v49c();
    virtual void v4a0();
    virtual void v4a4();
    virtual void v4a8();
    virtual void v4ac();
    virtual void v4b0();
    virtual void v4b4();
    virtual void v4b8();
    virtual void v4bc();
    virtual void v4c0();
    virtual void v4c4();
    virtual void v4c8();
    virtual void v4cc();
    virtual void v4d0();
    virtual void v4d4();
    virtual void v4d8();
    virtual void v4dc();
    virtual void v4e0();
    virtual void v4e4();
    virtual void v4e8();
    virtual void v4ec();
    virtual void v4f0();
    virtual void v4f4();
    virtual void v4f8();
    virtual void v4fc();
    virtual void v500();
    virtual void v504();
    virtual void v508();
    virtual void v50c();
    virtual void v510();
    virtual void v514();
    virtual void v518();
    virtual void v51c();
    virtual void v520();
    virtual void v524();
    virtual void v528();
    virtual void v52c();
    virtual void v530();
    virtual void v534();
    virtual void v538();
    virtual void v53c();
    virtual void v540();
    virtual void v544();
    virtual void v548();
    virtual void v54c();
    virtual void v550();
    virtual void v554();
    virtual void v558();
    virtual void v55c();
    virtual void v560();
    virtual void v564();
    virtual void v568();
    virtual void v56c();
    virtual void v570();
    virtual void v574();
    virtual void v578();
    virtual void v57c();
    virtual void v580();
    virtual void v584();
    virtual void v588();
    virtual void v58c();
    virtual void v590();
    virtual void v594();
    virtual void v598();
    virtual void v59c();
    virtual void v5a0();
    virtual void v5a4();
    virtual void v5a8();
    virtual void v5ac();
    virtual void v5b0();
    virtual void v5b4();
    virtual void v5b8();
    virtual void v5bc();
    virtual void v5c0();
    virtual void v5c4();
    virtual void v5c8();
    virtual void v5cc();
    virtual void v5d0();
    virtual void v5d4();
    virtual void v5d8();
    virtual void v5dc();
    virtual void v5e0();
    virtual void v5e4();
    virtual void v5e8();
    virtual void v5ec();
    virtual void v5f0();
    virtual void v5f4();
    virtual void v5f8();
    virtual void v5fc();
    virtual void v600();
    virtual void v604();
    virtual void v608();
    virtual void v60c();
    virtual void v610();
    virtual void v614();
    virtual void v618();
    virtual void v61c();
    virtual void v620();
    virtual void v624();
    virtual void v628();
    virtual void v62c();
    virtual void v630();
    virtual void v634();
    virtual void v638();
    virtual void v63c();
    virtual void v640();
    virtual void v644();
    virtual void v648();
    virtual void v64c();
    virtual void v650();
    virtual void v654();
    virtual void v658();
    virtual void v65c();
    virtual void v660();
    virtual void v664();
    virtual void v668();
    virtual void v66c();
    virtual void v670();
    virtual void v674();
    virtual void v678();
    virtual void v67c();
    virtual void v680();
    virtual void v684();
    virtual void v688();
    virtual void v68c();
    virtual void v690();
    virtual void v694();
    virtual void v698();
    virtual void v69c();
    virtual void v6a0();
    virtual void v6a4();
    virtual void v6a8();
    virtual void v6ac();
    virtual void v6b0();
    virtual void v6b4();
    virtual void v6b8();
    virtual void v6bc();
    virtual void v6c0();
    virtual void v6c4();
    virtual void v6c8();
    virtual void v6cc();
    virtual void* GetPartNode(int aiPart);
    virtual void v6d4();
    virtual void v6d8();
    virtual void v6dc();
    virtual void Unequip(int aiArg);
};
struct Obj3DX
{
    void* GetObject3D();
};
// Body-part lookup: GetDefaultPart/GetPartByIndex bind to BGSBodyPartData helpers 0x005e50f0/0x005e5130.
struct DialogueBodyPartLookup
{
    void* GetRotate();
    Obj3DX* GetPartByIndex(int aeIndex);
    Obj3DX* GetDefaultPart(int aiArg);
};
struct ActorBaseX
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00c();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01c();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02c();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03c();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04c();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05c();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06c();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07c();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08c();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09c();
    virtual void v0a0();
    virtual void v0a4();
    virtual void v0a8();
    virtual void v0ac();
    virtual void v0b0();
    virtual void v0b4();
    virtual void v0b8();
    virtual void v0bc();
    virtual void v0c0();
    virtual void v0c4();
    virtual void v0c8();
    virtual void v0cc();
    virtual void v0d0();
    virtual void v0d4();
    virtual void v0d8();
    virtual void v0dc();
    virtual void v0e0();
    virtual void v0e4();
    virtual void v0e8();
    virtual void v0ec();
    virtual void v0f0();
    virtual void v0f4();
    virtual void v0f8();
    virtual void v0fc();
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
    virtual void v13c();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v14c();
    virtual void v150();
    virtual void v154();
    virtual void v158();
    virtual void v15c();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v16c();
    virtual void v170();
    virtual void v174();
    virtual void v178();
    virtual void v17c();
    virtual DialogueBodyPartLookup* GetModelFilePath();
};
struct RefX
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00c();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01c();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02c();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03c();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04c();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05c();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06c();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07c();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08c();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09c();
    virtual void v0a0();
    virtual void v0a4();
    virtual void v0a8();
    virtual void v0ac();
    virtual void v0b0();
    virtual void v0b4();
    virtual void v0b8();
    virtual void v0bc();
    virtual void v0c0();
    virtual void v0c4();
    virtual void v0c8();
    virtual void v0cc();
    virtual void v0d0();
    virtual void v0d4();
    virtual void v0d8();
    virtual void v0dc();
    virtual void v0e0();
    virtual void v0e4();
    virtual void v0e8();
    virtual void v0ec();
    virtual void v0f0();
    virtual void v0f4();
    virtual void v0f8();
    virtual void v0fc();
    virtual bool IsActor();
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
    virtual void v13c();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v14c();
    virtual void v150();
    virtual void v154();
    virtual void v158();
    virtual void v15c();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v16c();
    virtual void v170();
    virtual void v174();
    virtual void v178();
    virtual void v17c();
    virtual void v180();
    virtual void v184();
    virtual void v188();
    virtual void v18c();
    virtual void v190();
    virtual void v194();
    virtual void v198();
    virtual void v19c();
    virtual void v1a0();
    virtual void v1a4();
    virtual void v1a8();
    virtual void v1ac();
    virtual void v1b0();
    virtual void v1b4();
    virtual void v1b8();
    virtual void v1bc();
    virtual void v1c0();
    virtual void v1c4();
    virtual void v1c8();
    virtual void v1cc();
    virtual void* Get3D();
    virtual void v1d4();
    virtual void v1d8();
    virtual void v1dc();
    virtual void v1e0();
    virtual void v1e4();
    virtual void v1e8();
    virtual void v1ec();
    virtual void v1f0();
    virtual void v1f4();
    virtual void v1f8();
    virtual void v1fc();
    virtual void v200();
    virtual void v204();
    virtual void v208();
    virtual void v20c();
    virtual void v210();
    virtual void v214();
    virtual void v218();
    virtual void v21c();
    virtual void v220();
    virtual void v224();
    virtual void v228();
    virtual bool IsDead(bool abArg);
    virtual bool IsKnocked();
    virtual bool IsSwimmingV();
    virtual void v238();
    virtual void v23c();
    virtual void v240();
    virtual void v244();
    virtual void v248();
    virtual void v24c();
    virtual void v250();
    virtual void v254();
    virtual void v258();
    virtual void v25c();
    virtual void v260();
    virtual void v264();
    virtual void v268();
    virtual void v26c();
    virtual void v270();
    virtual void v274();
    virtual void v278();
    virtual void v27c();
    virtual void v280();
    virtual void v284();
    virtual void v288();
    virtual void v28c();
    virtual void v290();
    virtual void v294();
    virtual void v298();
    virtual void v29c();
    virtual void v2a0();
    virtual void v2a4();
    virtual void v2a8();
    virtual void v2ac();
    virtual void v2b0();
    virtual void v2b4();
    virtual void v2b8();
    virtual void v2bc();
    virtual void v2c0();
    virtual void v2c4();
    virtual void v2c8();
    virtual void v2cc();
    virtual void v2d0();
    virtual void v2d4();
    virtual void v2d8();
    virtual void v2dc();
    virtual void v2e0();
    virtual void v2e4();
    virtual void v2e8();
    virtual void v2ec();
    virtual void v2f0();
    virtual void v2f4();
    virtual void v2f8();
    virtual void v2fc();
    virtual void v300();
    virtual void v304();
    virtual void v308();
    virtual void Update3D();
    virtual void v310();
    virtual void v314();
    virtual void v318();
    virtual void v31c();
    virtual void v320();
    virtual void v324();
    virtual void v328();
    virtual void v32c();
    virtual void v330();
    virtual void v334();
    virtual void v338();
    virtual void ApplyRecoil(float afAmount);
    virtual void v340();
    virtual void v344();
    virtual void v348();
    virtual void v34c();
    virtual void v350();
    virtual void v354();
    virtual void v358();
    virtual void v35c();
    virtual void v360();
    virtual void v364();
    virtual void v368();
    virtual void v36c();
    virtual void v370();
    virtual void v374();
    virtual void v378();
    virtual void v37c();
    virtual void v380();
    virtual void v384();
    virtual void v388();
    virtual void v38c();
    virtual void v390();
    virtual void v394();
    virtual void v398();
    virtual void v39c();
    virtual void v3a0();
    virtual void v3a4();
    virtual void v3a8();
    virtual void v3ac();
    virtual void v3b0();
    virtual void v3b4();
    virtual void v3b8();
    virtual void v3bc();
    virtual void v3c0();
    virtual void v3c4();
    virtual void v3c8();
    virtual void v3cc();
    virtual void v3d0();
    virtual void v3d4();
    virtual void v3d8();
    virtual void v3dc();
    virtual void v3e0();
    virtual void v3e4();
    virtual void v3e8();
    virtual void Equip(void* apItem, int aiCount, unsigned char acMod, int aiArg);
    ProcessX* GetProcess();
    AnimX* GetAnimation();
    int GetAnimAction();
    bool IsWeaponOut();
    void SetWeaponOut(bool abOut);
    bool IsSwimming();
    bool IsInWater();
    void ForceSneak(int aiMoveMode, bool abValue);
    void SetSneak(bool abSet);
    void SetControls(int abFirst);
    void* GetLoadedForm();
    void AddAV(int aeAV, float afValue);
    int GetVoiceType();
    ActorBaseX* GetActorBase();
    bool GetDismembered(int aeLimb);
    bool HasFlag(int aiFlag);
    void ClearFlag(int aiFlag, int aiArg);
};
struct PartDataX
{
    int iActionIndex[4];
    int iPart;
};
struct TopicX
{
    int iType;
    short sPad4;
    bool bSkip;
    bool bPad7;
    bool bPickResultFound;
    bool bPad9[3];
    RefX* pActor;
    int iPart;
    PartDataX* pPartData;
    int iPad18;
    int iPad1c;
    float fRecoil;
    bool bSkip2;
};
struct ShotSubX
{
    void* GetFirst();
};
struct ShotX
{
    char _pad00[0x30];
    ShotSubX kList;
    bool IsActive();
    int GetCount();
    void BGSCameraShot_FreeCamera();
    float GetDuration();
    bool IsPlayerShot();
    float GetTime();
    int GetActionType();
    void InitCamera(RefX* apTargetRef, int aeZoom);
    bool UsesCombatTarget();
    void PerformAction(void* apTarget);
    void SetTarget(void* apTarget);
    int HasActionRef();
    int GetActionRefHandle();
    int HasTargetRef();
    bool IsSneakShot();
    void* GetImod();
    void Update(float afTime);
    float GetTimeMult() const;
};
struct ImodX
{
    void Update(void* apList, float afStrength, float afMult, void* apTarget);
    void SetActive(bool abActive);
};
struct FadeX
{
    void SetAlpha(float afAlpha);
};
struct TargetsX
{
    void Add(RefX* apVictim);
};
struct TopicListX
{
    TopicX* pItem;
    TopicListX* pNext;
    bool IsEmpty();
    TopicX*& GetItem();
};
struct DialogueCameraX : public TopicListX
{
    int iState;
    BSSimpleList<BGSCameraShot*>* pShots;
    ShotX* pShot;
    float fShotTime;
    float fShotDelay;
    RefX* pSpeakerRef;
    RefX* m_pReference;
    IdleX* m_pIdleForm;
    ImodX* pImod;
    FadeX* pFade;
    int iPad30[3];
    int iPerk;
    bool Advance();
    void StartTopic(TopicX* apTopic);
    void EndShot(int apProjectile);
    void UpdateMeleeAttack(TopicX* apCommand);
    void UpdateShot(TopicX* apTopic);
    void Reset(bool abArg1, bool abArg2);
    bool VATS_IsMeleeCommand(TopicX* apCommand);
    void AdvanceTopic();
    void Close(int aiArg, bool abArg);
    int GetState();
    void VATS_Update();
};
void __cdecl xSetDialogueActive(bool abActive);
float __cdecl xGetFrameScale();
float __cdecl xGetTimeScale();
bool __cdecl xIsGreeting(int aiType);
bool __cdecl xIsGoodbye(int aiType);
bool __cdecl xIsGroupDone(unsigned short asGroup);
void* __cdecl xGetNode(void* apRoot, void* apObject);
ImodX* __cdecl xTriggerImod(void* apMod, float afStrength, void* apTarget);
void __cdecl xApplyPerkModifiers(int aeEntry, RefX* apActor, void* apWeapon, RefX* apTarget, float* apValue);
extern OSX* xpOS;
extern TimerX xkTimer;
extern RefX* xpSpeaker;
extern RefX* xpPlayer;
extern RefX* xpCombatTarget;
extern TopicX* xpLastTopic;
extern int xiShotIndex;
extern int xiCamMode;
extern RefX* xpSpecialA;
extern RefX* xpSpecialB;
extern bool xbWeaponPending;
extern int xiTopicCount;
extern Setting xsShotMin, xsShotDelay, xsImodStrength, xsFadeAlpha, xsCloseDelay;
extern float xfTotalTime;
extern float xfShotElapsed;
extern bool xbSlowMo;
extern float xfSlowMoAmount;
extern float xfSlowMoStart;
extern bool xbRumble;
extern bool xbAnimStarted;
extern float xfCloseTimer;
extern void* xpDefaultWeapon;
extern TargetsX xkTargets;
// @fnv 0x009c7240
// src: XBOX_PDB 0x009c7240
void DialogueCameraX::VATS_Update()
{
    void* qObI;
    float qXGDO;
    bool qVar;
    void* qQirx;
    float qRBAdC;
    void* qVCM;
    Obj3DX* qoqcoe;
    void* qBMjHz;
    DialogueBodyPartLookup* qgqKr;
    RefX* qXSF;
    void* qfpzU;
    void* qZNIZJV;
    void* qOFvKuu;
    void* qhQRuW;
    void* qpydTG;
    bool qrUCJDN;
    bool qBLsiu;
    bool qAXSCg;
    bool qbfQdhM;
    ProcessX* qXMUYT;
    IdleCtlX* qpia;
    TopicX* qJDuOZ;
    InputX* qxQHW;
    float qfTOqo;

    xSetDialogueActive(iState == 4);
    if (iState != 4)
        return;
    if (!IsEmpty())
    {
        qJDuOZ = GetItem();
        qxQHW = xpOS->GetInput();
        qXMUYT = xpSpeaker->GetProcess();
        qbfQdhM = false;
        xpCombatTarget = qJDuOZ->pActor;
        if (pShot && pShot->IsActive() && fShotDelay > 0.0)
        {
            fShotDelay -= xkTimer.GetMovementDelta() / xGetTimeScale();
            if (fShotDelay < 0.0)
            {
                fShotDelay = 0.0f;
                qAXSCg = true;
                while (qAXSCg && xiShotIndex > pShot->GetCount())
                    qAXSCg = Advance();
            }
        }
        else if (pShot && qJDuOZ != xpLastTopic)
        {
            pShot->BGSCameraShot_FreeCamera();
            xiShotIndex = 0;
            pShot = 0;
            pShots = 0;
            fShotTime = 0.0f;
            fShotDelay = 0.0f;
        }
        if (pShot && fShotTime > 0.0)
        {
            fShotTime -= xkTimer.GetMovementDelta() / xGetTimeScale();
            if (fShotTime <= 0.0)
            {
                qbfQdhM = true;
                fShotTime = 0.0f;
                fShotDelay = 0.0f;
            }
        }
        if (!pShots || qbfQdhM)
        {
            qBLsiu = false;
            if (!pShots)
            {
                qBLsiu = true;
                StartTopic(qJDuOZ);
                if (g_forcedCameraPath)
                {
                    g_currentCameraPath = g_forcedCameraPath;
                }
                else if (g_queuedCameraPath)
                {
                    g_currentCameraPath = g_queuedCameraPath;
                    g_queuedCameraPath = 0;
                }
                else
                {
                    g_currentCameraPath = DAT_011ca700->GetCameraPathToPlay(
                        reinterpret_cast<TESObjectREFR*>(xpSpeaker), reinterpret_cast<TESObjectREFR*>(qJDuOZ->pActor));
                }
                if (g_currentCameraPath)
                {
                    if (g_currentCameraPath->GetZoomDefault())
                        xiCamMode = 0;
                    else if (g_currentCameraPath->GetZoomDisable())
                        xiCamMode = 1;
                    else if (g_currentCameraPath->IsFlag2Set())
                        xiCamMode = 2;
                }
                else
                {
                    xiCamMode = 0;
                }
                if (g_currentCameraPath)
                    pShots = g_currentCameraPath->GetShotList();
                else
                    pShots = 0;
            }
            if (pShots)
            {
                if (qbfQdhM)
                {
                    qrUCJDN = Advance();
                    if (!qrUCJDN)
                    {
                        if ((xpSpeaker == xpSpecialA && qJDuOZ->bSkip) || (xpSpeaker == xpSpecialB && qJDuOZ->bSkip2))
                            qJDuOZ->bPickResultFound = false;
                        else
                            EndShot(0);
                    }
                }
                else
                {
                    pShot = reinterpret_cast<ShotX*>(pShots->GetItem());
                    if (pShot && pShot->GetDuration() > fShotDelay)
                        fShotDelay = pShot->GetDuration();
                    if (pShot && pShot->IsPlayerShot())
                        xpPlayer->SetControls(1);
                    else
                        xbWeaponPending = true;
                }
            }
            if (qBLsiu)
                UpdateMeleeAttack(qJDuOZ);
            xpLastTopic = qJDuOZ;
            if (xiTopicCount > 1)
                xiTopicCount = 0;
        }
        qpia = xpSpeaker->GetAnimation()->kIdle.Get();
        if (m_pIdleForm && (!qpia || qpia->GetIdle() != m_pIdleForm || (qpia->GetState() >= 2 && qpia->IsDone() == 0)))
        {
            xpSpeaker->GetAnimation()->PlayIdle(m_pIdleForm, m_pIdleForm->GetControllerSequence());
        }
        if (pShot)
        {
            if (!pShot->IsActive())
            {
                UpdateShot(qJDuOZ);
                if (pShot && (xiShotIndex >= pShot->GetCount() || pShot->GetCount() == 3))
                {
                    fShotTime = pShot->GetTime();
                    if (fShotTime <= 0.0010000000474974513)
                    {
                        fShotTime = *xsShotMin.Float();
                        xfShotElapsed = 0.0f;
                    }
                    if (*xsShotDelay.Float() > fShotDelay)
                        fShotDelay = *xsShotDelay.Float();
                    if (!qJDuOZ->pActor || (!pShot->GetActionType() && qJDuOZ->iType != 0x12))
                    {
                        pShot->InitCamera(xpSpeaker, xiCamMode);
                    }
                    else
                    {
                        pShot->InitCamera(qJDuOZ->pActor, xiCamMode);
                    }
                    qZNIZJV = xpSpeaker->GetAnimation()->GetHolder()->GetSeq(0);
                    qpydTG = 0;
                    qhQRuW = 0;
                    qfpzU = 0;
                    if (pShot->UsesCombatTarget())
                    {
                        qpydTG = xpSpeaker->GetProcess()->GetCombatTarget(xpSpeaker->GetVoiceType());
                    }
                    if (qJDuOZ->pActor)
                    {
                        qhQRuW = qJDuOZ->pActor->Get3D();
                        if (qJDuOZ->pActor->IsActor())
                        {
                            qXSF = qJDuOZ->pActor;
                            qgqKr = qXSF->GetActorBase()->GetModelFilePath();
                            if (qgqKr)
                            {
                                qBMjHz = qgqKr->GetRotate();
                                qoqcoe = 0;
                                if (qJDuOZ->pPartData->iPart != -1)
                                {
                                    qoqcoe = qgqKr->GetPartByIndex(qJDuOZ->iPart);
                                    if (qoqcoe)
                                    {
                                        if (qXSF->GetDismembered(qJDuOZ->pPartData->iPart))
                                        {
                                            qVCM = qXSF->GetProcess()->GetPartNode(qJDuOZ->pPartData->iPart);
                                            if (qVCM)
                                                qfpzU = xGetNode(qVCM, qoqcoe->GetObject3D());
                                        }
                                        else
                                        {
                                            qfpzU = xGetNode(qhQRuW, qoqcoe->GetObject3D());
                                        }
                                    }
                                }
                                if (!qfpzU)
                                {
                                    qoqcoe = qgqKr->GetDefaultPart(0);
                                    if (qoqcoe)
                                        qfpzU = xGetNode(qhQRuW, qoqcoe->GetObject3D());
                                }
                            }
                        }
                    }
                    switch (pShot->GetActionType())
                    {
                    case 0:
                        if (qpydTG)
                            pShot->PerformAction(qpydTG);
                        else
                            pShot->PerformAction(qZNIZJV);
                        break;
                    case 2:
                        if (qfpzU)
                            pShot->PerformAction(qfpzU);
                        else if (qhQRuW)
                            pShot->PerformAction(qhQRuW);
                        else if (qpydTG)
                            pShot->PerformAction(qpydTG);
                        else
                            pShot->PerformAction(qZNIZJV);
                        break;
                    case 1:
                        if (!pShot->HasActionRef())
                        {
                            if (pSpeakerRef)
                                pShot->PerformAction(pSpeakerRef->Get3D());
                            else if (m_pReference)
                                pShot->PerformAction(m_pReference->Get3D());
                            else if (qpydTG)
                                pShot->SetTarget(qpydTG);
                            else
                                pShot->SetTarget(qZNIZJV);
                        }
                        break;
                    }
                    switch (pShot->GetActionRefHandle())
                    {
                    case 0:
                        if (qpydTG)
                            pShot->SetTarget(qpydTG);
                        else
                            pShot->SetTarget(qZNIZJV);
                        break;
                    case 2:
                        if (qfpzU)
                            pShot->SetTarget(qfpzU);
                        else if (qhQRuW)
                            pShot->SetTarget(qhQRuW);
                        else if (qpydTG)
                            pShot->SetTarget(qpydTG);
                        else
                            pShot->SetTarget(qZNIZJV);
                        break;
                    case 1:
                        if (!pShot->HasTargetRef())
                        {
                            if (pSpeakerRef)
                            {
                                if (pShot->IsSneakShot() && pSpeakerRef->HasFlag(0x10))
                                {
                                    pSpeakerRef->ClearFlag(0x10, 0);
                                    pSpeakerRef->Update3D();
                                }
                                pShot->SetTarget(pSpeakerRef->Get3D());
                            }
                            else if (m_pReference)
                            {
                                if (pShot->IsSneakShot() && pSpeakerRef->HasFlag(0x10))
                                {
                                    m_pReference->ClearFlag(0x10, 0);
                                    m_pReference->Update3D();
                                }
                                pShot->SetTarget(m_pReference->Get3D());
                            }
                            else if (qpydTG)
                            {
                                pShot->SetTarget(qpydTG);
                            }
                            else
                            {
                                pShot->SetTarget(qZNIZJV);
                            }
                        }
                        break;
                    }
                    qOFvKuu = pShot->GetImod();
                    if (pImod)
                    {
                        pImod->Update(pShot->kList.GetFirst(), *xsImodStrength.Float(), 1.0f, qOFvKuu);
                    }
                    else
                    {
                        pImod = xTriggerImod(pShot->kList.GetFirst(), 1.0f, qOFvKuu);
                        if (pImod)
                            pImod->SetActive(true);
                    }
                    if (pShot && !pShot->IsActive())
                        Advance();
                }
            }
            if (xbSlowMo && xfSlowMoAmount == 0.0)
                xfSlowMoStart = xfTotalTime;
            xfTotalTime += xkTimer.GetMovementDelta() / xGetTimeScale();
            xfShotElapsed += xkTimer.GetMovementDelta() / xGetTimeScale();
            if (xfShotElapsed > *xsShotMin.Float())
                Reset(false, false);
            if (pShot && pShot->IsActive())
            {
                if (xbWeaponPending)
                {
                    xpPlayer->SetControls(0);
                    xbWeaponPending = false;
                }
                pShot->Update(xfTotalTime);
                if (xbSlowMo)
                    xkTimer.SetMult(0.0001f, false);
                else if (xpLastTopic && xpLastTopic->iType == 0x12)
                    xkTimer.SetMult(0.3f, false);
                else
                    xkTimer.SetMult(pShot->GetTimeMult(), false);
                qRBAdC = xfSlowMoAmount;
                if (qRBAdC > 0.5)
                    qRBAdC = 1.0f - qRBAdC;
                pFade->SetAlpha(qRBAdC * *xsFadeAlpha.Float());
            }
            else
            {
                xkTimer.SetMult(1.0f, false);
            }
        }
        qfTOqo = 0.0f;
        if (xIsGreeting(qJDuOZ->iType))
        {
            if (!VATS_IsMeleeCommand(qJDuOZ) && !xIsGoodbye(qJDuOZ->iType) && qJDuOZ->iType != 6 &&
                xpPlayer->GetAnimAction() != 9 && xpPlayer->GetAnimAction() != 0x11)
            {
                qxQHW->Rumble(6);
                xbRumble = true;
            }
            else
            {
                xbRumble = false;
            }
            if (!qJDuOZ->bPickResultFound)
            {
                qVar = false;
                if (!pShot || fShotDelay == 0.0)
                {
                    if (VATS_IsMeleeCommand(qJDuOZ))
                    {
                        UpdateShot(qJDuOZ);
                        if (xpSpeaker->GetAnimAction() == -1 || xIsGroupDone(xpSpeaker->GetAnimation()->GetGroup(4)))
                            qVar = true;
                    }
                    else if (!m_pReference)
                    {
                        qVar = true;
                    }
                }
                if (qVar)
                {
                    qfTOqo = qJDuOZ->fRecoil;
                    AdvanceTopic();
                    qJDuOZ = 0;
                }
            }
            qQirx = 0;
            if (qXMUYT->GetEquipped())
                qQirx = qXMUYT->GetEquipped()->GetType();
        }
        else if (xbAnimStarted)
        {
            if (xpSpeaker->GetAnimAction() == -1)
            {
                qfTOqo = qJDuOZ->fRecoil;
                AdvanceTopic();
                qJDuOZ = 0;
            }
        }
        else
        {
            switch (qJDuOZ->iType)
            {
            case 13:
                if (xpSpeaker->GetAnimAction() == -1)
                {
                    xpSpeaker->SetWeaponOut(!xpSpeaker->IsWeaponOut());
                    xbAnimStarted = true;
                }
                break;
            case 9:
                if (xpSpeaker->GetAnimAction() == -1)
                {
                    if (qXMUYT->GetEquipped())
                    {
                        xpSpeaker->Equip(qXMUYT->GetEquipped()->GetType(), 2, qXMUYT->GetEquipped()->HasMod(2), 0);
                        qXMUYT->Unequip(0);
                    }
                    xbAnimStarted = true;
                }
                break;
            case 10:
            case 11:
                if (xpSpeaker->GetAnimAction() == -1)
                {
                    if (!xpSpeaker->IsSwimmingV() && !xpSpeaker->IsDead(false) && !xpSpeaker->IsKnocked() &&
                        !xpSpeaker->IsSwimming() && !xpSpeaker->IsInWater())
                    {
                        if (xpSpeaker == xpPlayer)
                            xpPlayer->ForceSneak(0x400, qJDuOZ->iType == 10);
                        else
                            xpSpeaker->SetSneak(qJDuOZ->iType == 10);
                    }
                    qfTOqo = qJDuOZ->fRecoil;
                    AdvanceTopic();
                    qJDuOZ = 0;
                }
                break;
            }
        }
        if (qfTOqo > 0.0)
        {
            xpPlayer->ApplyRecoil(qfTOqo);
            qfTOqo = 0.0f;
        }
    }
    if (IsEmpty())
    {
        if (xfCloseTimer == 0.0)
        {
            xfCloseTimer = *xsCloseDelay.Float();
        }
        else
        {
            xfCloseTimer -= xkTimer.GetMovementDelta() * xGetFrameScale() / xGetTimeScale();
            if (xfCloseTimer <= 0.0)
            {
                xkTimer.SetMult(1.0f, false);
                if (xpSpeaker == xpSpecialA || xpSpeaker == xpSpecialB || xpSpeaker->GetAnimAction() == -1 ||
                    xpSpeaker->GetAnimAction() == 7 || xpSpeaker->GetAnimAction() == 9 ||
                    xpSpeaker->GetAnimAction() == 0xf || xpSpeaker->GetAnimAction() == 0x11)
                {
                    Close(0, false);
                    if (iPerk > 0)
                    {
                        qXGDO = 0.0f;
                        qObI = xpPlayer->GetLoadedForm();
                        xApplyPerkModifiers(0x23, xpPlayer, qObI ? qObI : xpDefaultWeapon, xpPlayer, &qXGDO);
                        if (qXGDO > 0.0)
                            xpPlayer->AddAV(0xc, qXGDO);
                        iPerk = 0;
                    }
                    xfCloseTimer = 0.0f;
                }
            }
            else
            {
                xfTotalTime += xkTimer.GetMovementDelta() / xGetTimeScale();
                if (pShot && pShot->IsActive())
                    pShot->Update(xfTotalTime);
                if (xbSlowMo)
                    xkTimer.SetMult(0.0001f, false);
                else if (pShot && pShot->IsActive())
                    xkTimer.SetMult(pShot->GetTimeMult(), false);
                else
                    xkTimer.SetMult(1.0f, false);
                if (xbRumble && xpPlayer->GetAnimAction() != 9 && xpPlayer->GetAnimAction() != 0x11)
                    xpOS->GetInput()->Rumble(6);
            }
        }
    }
    if (xpCombatTarget && GetState())
        xkTargets.Add(xpCombatTarget);
}


class FUN_009c8b90_sub
{
  public:
    int Q();
    int R();
    void S(int v);
    void T(int v);
};

class FUN_009c8b90_cls
{
  public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    FUN_009c8b90_sub* m_pEntryObject;
    int unk14;
    int unk18;
    TESObjectREFR* m_1c;
    void VATS_SetFirstProjectile(TESObjectREFR* apProjectile);
};

// @fnv 0x009c8b90
// src: XBOX_PDB 0x009c8b90
// pdb: VATS::SetFirstProjectile | VATS.obj | retail, upstream name already matches, high
// pdb params: apProjectile
void FUN_009c8b90_cls::VATS_SetFirstProjectile(TESObjectREFR* apProjectile)
{
    if (m_pEntryObject != 0)
    {
        if (m_pEntryObject->Q() == 1)
        {
            if (apProjectile != 0)
            {
                m_pEntryObject->S(reinterpret_cast<int>(apProjectile->GetNiNode()));
            }
            else
            {
                m_pEntryObject->S(0);
            }
        }
        if (m_pEntryObject->R() == 1)
        {
            if (apProjectile != 0)
            {
                m_pEntryObject->T(reinterpret_cast<int>(apProjectile->GetNiNode()));
            }
            else
            {
                m_pEntryObject->T(0);
            }
        }
    }
    m_1c = apProjectile;
}

struct FUN_009d1b70_Class
{
    char pad_0[0xa4];
    CombatTargetTimestamp m_a4;
    CombatTargetTimestamp GetA4();
};
// @fnv 0x009d1b70
CombatTargetTimestamp FUN_009d1b70_Class::GetA4()
{
    return m_a4;
}

extern "C" double DAT_0108e058;


struct FUN_009d4f50_obj
{
    bool CombatController_GetAttackerCanSneak();
    TESObjectREFR* CombatController_GetTarget();
    TESObjectREFR* GetFieldBC();
};

struct FUN_009d4f50_cls
{
    int unk00;
    FUN_009d4f50_obj* m_04;
    bool CombatProcedureEngageTarget_CanAttackerSneak();
};

// @fnv 0x009d4f50
// src: XBOX_PDB 0x009d4f50
// pdb: CombatProcedureEngageTarget::CanAttackerSneak | CombatProcedureEngageTarget.obj | retail, upstream name already matches, high
// pdb locals: targetVec, targetLoc, attackerLoc
bool FUN_009d4f50_cls::CombatProcedureEngageTarget_CanAttackerSneak()
{
    // Keep the original uninitialized vector buffers and explicit output-parameter call.
    float local24[sizeof(NiPoint3) / sizeof(float)];
    float local18[sizeof(NiPoint3) / sizeof(float)];
    float local0c[sizeof(NiPoint3) / sizeof(float)];
    if (!m_04->CombatController_GetAttackerCanSneak())
    {
        return false;
    }
    *reinterpret_cast<NiPoint3*>(local18) = *static_cast<const TESObjectREFR*>(m_04->CombatController_GetTarget())->GetPos();
    *reinterpret_cast<NiPoint3*>(local0c) = *static_cast<const TESObjectREFR*>(m_04->GetFieldBC())->GetPos();
    reinterpret_cast<NiPoint3*>(local18)->SubtractIntoVector(reinterpret_cast<NiPoint3*>(local24), local0c);
    if (reinterpret_cast<NiPoint3*>(local24)->FUN_004a7290() < DAT_0108e058)
    {
        return false;
    }
    return true;
}

struct LinkedObject
{
    void __thiscall CopyElementsTo(void* aDestArray);
};

struct FUN_009d9ee0_Class
{
    void __thiscall PathingRequestLOS_SetIgnoreLocations(LinkedObject* aLocations);
};

// @fnv 0x009d9ee0
// src: XBOX_PDB 0x009d9ee0
// pdb: PathingRequestLOS::SetIgnoreLocations | CombatProcedureSearch.obj | debug, upstream name already matches, high
// pdb params: aLocations
void FUN_009d9ee0_Class::PathingRequestLOS_SetIgnoreLocations(LinkedObject* aLocations)
{
    aLocations->CopyElementsTo(reinterpret_cast<char*>(this) + 0xb4);
}

struct RefPtrStub
{
    void* m_pObject;
    RefPtrStub(void* object);
    ~RefPtrStub();
    RefPtrStub& operator=(void* object);
};

struct QueuePtrStub
{
    void* m_pObject;
    QueuePtrStub(void* pObject);
    ~QueuePtrStub();
    QueuePtrStub& operator=(void* object);
};

struct PathLocStub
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
    PathLocStub();
    ~PathLocStub();
};

class FUN_009dad00
{
  public:
    NiPoint3 pos04;
    NiPoint3 pos10;
    RefPtrStub ptr1C;
    RefPtrStub ptr20;
    int unk24;
    int unk28;
    int unk2C;
    QueuePtrStub queue30;
    int unk34;
    int unk38;
    int unk3C;
    unsigned short unk40;
    unsigned short unk42;
    PathLocStub loc44;
    int unk6C;
    char unk70;
    char unk71;
    char unk72;
    char unk73;
    char unk74;
    char unk75;
    char unk76;
    char unk77;
    char unk78;
    int unk7C;
    int unk80;
    int unk84;

    FUN_009dad00(int param);
    virtual ~FUN_009dad00();
    void Reset(int);
};

// Initializes the object's fields: zeroes pointers and positions, stores param in unk28, sets unk34 to 0x101, calls Reset(0), and sets unk40/unk42 to 0xffff.
// @fnv 0x009dad00
// pdb: ActorMover::ActorMover | ActorMover.obj | debug, object-file run extension, low
// pdb params: apActor
FUN_009dad00::FUN_009dad00(int param)
    : pos04(NiPoint3::ZERO), pos10(NiPoint3::ZERO), ptr1C(0), ptr20(0), queue30(0), unk6C(0)
{
    unk28 = param;
    ptr1C = 0;
    ptr20 = 0;
    queue30 = 0;
    unk24 = 0;
    unk2C = 0;
    unk34 = 0x101;
    Reset(0);
    unk40 = 0xffff;
    unk42 = 0xffff;
    unk75 = 0;
    unk77 = 0;
    unk72 = 0;
    unk74 = 0;
    unk76 = 0;
    unk73 = 0;
    unk71 = 0;
    unk78 = 0;
    unk38 = 0;
    unk3C = 0;
    unk7C = 0;
    unk80 = 0;
    unk84 = 0;
}

extern void* DAT_0109231c;

struct FUN_009dfd70_Sub
{
    int unk00;

    FUN_009dfd70_Sub(int aFlag);
    ~FUN_009dfd70_Sub();
};

struct FUN_009dfd70_cls
{
    void* m_vptr;
    int m_04;
    int m_08;
    FUN_009dfd70_Sub m_0c;
    FUN_009dfd70_Sub m_10;

    FUN_009dfd70_cls(int aA, int aB);
};

// Initializes the object: sets the vtable pointer, stores aA in m_04 and aB in m_08, and default-constructs m_0c and m_10 with 0.
// @fnv 0x009dfd70
FUN_009dfd70_cls::FUN_009dfd70_cls(int aA, int aB) : m_vptr(&DAT_0109231c), m_04(aA), m_08(aB), m_0c(0), m_10(0)
{}

struct FUN_009dfe40_Sub
{
    int unk00;

    FUN_009dfe40_Sub(int aValue);
    ~FUN_009dfe40_Sub();
};

struct FUN_009dfe40_Tail
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;

    FUN_009dfe40_Tail(int aValue);
};

struct FUN_009dfe40_cls
{
    virtual ~FUN_009dfe40_cls();
    int m_04;
    int m_08;
    FUN_009dfe40_Sub m_0c;
    FUN_009dfe40_Tail m_10;

    FUN_009dfe40_cls(int a1, int a2, int a3, int a4);
};

// Initializes m_04, m_08, m_0c and m_10 from the four constructor arguments.
// @fnv 0x009dfe40
// pdb: ActorPathHandler::ActorPathHandler | ActorPathHandler.obj | debug, object-file gap fill, medium
// pdb params: apActor, apActorMover, apPath, apRequest
FUN_009dfe40_cls::FUN_009dfe40_cls(int aiField04, int aiField08, int aiSubValue, int aiTailValue)
    : m_04(aiField04), m_08(aiField08), m_0c(aiSubValue), m_10(aiTailValue)
{}

class SubObj_b4171
{
  public:
    unsigned int m_00;
    ~SubObj_b4171();
};

class FUN_009dfed0_cls
{
  public:
    virtual void Update();
    unsigned int m_04;
    unsigned int m_08;
    SubObj_b4171 m_0c;
    SubObj_b4171 m_10;
    ~FUN_009dfed0_cls();
};

// @fnv 0x009dfed0
// pdb: ActorPathHandler::~ActorPathHandler | ActorPathHandler.obj | retail, call graph, high
FUN_009dfed0_cls::~FUN_009dfed0_cls()
{}

namespace fnv_009ca680 {
extern int DAT_01090874;
class FUN_009ca680
{
  public:
    int* m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    int m_iThirdValue;
    FUN_009ca680();
};
// @fnv 0x009ca680
FUN_009ca680::FUN_009ca680()
{
    m_iWordAt00 = &DAT_01090874;
    m_iWordAt04 = 0;
    m_8 = 0;
    m_iThirdValue = 0;
}
}  // namespace fnv_009ca680

struct FUN_009c6b30 : BSSimpleList<int>
{
    char pad[0x34 - 8];
    NiPointer<NiNode> m_spNode;
    void FUN_009c6ba0();
    ~FUN_009c6b30();
};
// @fnv 0x009c6b30
FUN_009c6b30::~FUN_009c6b30()
{
    FUN_009c6ba0();
}

namespace ProjectileImpact {

struct ImpPoint
{
    float x, y, z;
    ImpPoint();
    ImpPoint(float afX, float afY, float afZ);
    ImpPoint SubtractIntoVector(const ImpPoint& arOther) const;
    float FUN_00457990() const;
    void Unitize_004a0c10();
    float DotProduct(const ImpPoint& arOther) const;
};

struct ImpRotation
{
    ImpPoint GetNegatedVector() const;
};

struct ImpCamera
{
    ImpPoint* NiAVObject_GetWorldTranslate();
};

struct ImpExtraList;

struct ImpTarget
{
    virtual void a000();
    virtual void a001();
    virtual void a002();
    virtual void a003();
    virtual void a004();
    virtual void a005();
    virtual void a006();
    virtual void a007();
    virtual void a008();
    virtual void a009();
    virtual void a00a();
    virtual void a00b();
    virtual void a00c();
    virtual void a00d();
    virtual void a00e();
    virtual void a00f();
    virtual void a010();
    virtual void a011();
    virtual void a012();
    virtual void a013();
    virtual void a014();
    virtual void a015();
    virtual void a016();
    virtual void a017();
    virtual void a018();
    virtual void a019();
    virtual void a01a();
    virtual void a01b();
    virtual void a01c();
    virtual void a01d();
    virtual void a01e();
    virtual void a01f();
    virtual void a020();
    virtual void a021();
    virtual void a022();
    virtual void a023();
    virtual void a024();
    virtual void a025();
    virtual void a026();
    virtual void a027();
    virtual void a028();
    virtual void a029();
    virtual void a02a();
    virtual void a02b();
    virtual void a02c();
    virtual void a02d();
    virtual void a02e();
    virtual void a02f();
    virtual void a030();
    virtual void a031();
    virtual void a032();
    virtual void a033();
    virtual void a034();
    virtual void a035();
    virtual void a036();
    virtual void a037();
    virtual void a038();
    virtual void a039();
    virtual void a03a();
    virtual void a03b();
    virtual void a03c();
    virtual void a03d();
    virtual void a03e();
    virtual void a03f();
    virtual bool IsActor();
    ImpExtraList* BSFile_GetDevice();
};

struct ImpSoundDesc
{
    void* TESSound_GetFilename();
};

struct ImpTexture
{
    virtual void t000();
    virtual void t001();
    virtual void t002();
    virtual void t003();
    virtual void t004();
    virtual const char* FUN_vt14();
};

struct ImpImpact
{
    char pad00[0x18];
    ImpTexture kTexture;
    void* FUN_006733e0();
    float BGSImpactData_GetDecalMinWidth();
    float BGSImpactData_GetDecalMaxWidth();
    float GetNestedValue();
    unsigned char BGSImpactData_GetIsAlphaBlend();
    unsigned char CallMemberAtOffset54();
    unsigned char BGSImpactData_GetIsParallax();
    unsigned char BGSImpactData_GetParallaxPasses();
    float FUN_004a41c0();
    float FUN_004a40e0();
    float TESCombatStyle_GetWeaponMinRangeMult();
    unsigned int GetNextFromSubobject();
    int FUN_005f36f0();
    float GetEndKeyTime_00508100();
    int GetGlobalValue();
    ImpSoundDesc* GetField4C();
    ImpSoundDesc* GetGrass();
};

struct ImpImpactSet
{
    ImpImpact* TESObjectWEAP_GetImpactData(int aehkMatType);
};

struct ImpSurface
{
    void* Modelloader_GetReferencedThis();
    void* hkpCollidable_getCollisionFilterInfo();
};

struct ImpHit
{
    char pad00[8];
    ImpSurface* pSurfaceInfo;
    int iMaterialIndex;
};

struct ImpHitList
{
    int FUN_00726070();
    ImpHit* GetElementPointer16(int aiIndex);
};

struct ImpResults
{
    int iData[70];
    ImpResults();
    ~ImpResults();
    ImpHitList* FUN_00413f40();
};

struct ImpDecal
{
    void DecalCaster_SetCustomPickCollisions(int aeCustomPick);
    void DecalCaster_SetCollision(int aeLayer, int abEnable);
    void DecalCaster_Add(void* apWorld);
    void DecalCaster_GetPenetrations(ImpPoint* arPos, ImpResults* arCollector);
};

struct ImpCell
{
    void* TESObjectCELL_GetbhkWorld();
};

struct ImpMaterialSet
{
    virtual void s000();
    virtual void s001();
    virtual void s002();
    virtual void s003();
    virtual void s004();
    virtual void s005();
    virtual void s006();
    virtual void s007();
    virtual void s008();
    virtual void s009();
    virtual void s00a();
    virtual void s00b();
    virtual void s00c();
    virtual void s00d();
    virtual void s00e();
    virtual void s00f();
    virtual void s010();
    virtual void s011();
    virtual void s012();
    virtual void s013();
    virtual void s014();
    virtual void s015();
    virtual void s016();
    virtual void s017();
    virtual void s018();
    virtual void s019();
    virtual void s01a();
    virtual void s01b();
    virtual void s01c();
    virtual void s01d();
    virtual void s01e();
    virtual void s01f();
    virtual void s020();
    virtual void s021();
    virtual void s022();
    virtual void s023();
    virtual void s024();
    virtual void s025();
    virtual void s026();
    virtual void s027();
    virtual void s028();
    virtual void s029();
    virtual void s02a();
    virtual void s02b();
    virtual void s02c();
    virtual void s02d();
    virtual void s02e();
    virtual void s02f();
    virtual void s030();
    virtual void s031();
    virtual void s032();
    virtual void s033();
    virtual void s034();
    virtual void s035();
    virtual void s036();
    virtual void s037();
    virtual int FUN_vte0(int aiIndex);
};

struct ImpMaterial
{
    virtual void m000();
    virtual void m001();
    virtual void m002();
    virtual void m003();
    virtual void m004();
    virtual void m005();
    virtual void m006();
    virtual void m007();
    virtual void m008();
    virtual void m009();
    virtual void m00a();
    virtual void m00b();
    virtual void m00c();
    virtual void m00d();
    virtual void m00e();
    virtual void m00f();
    virtual void m010();
    virtual void m011();
    virtual void m012();
    virtual void m013();
    virtual void m014();
    virtual void m015();
    virtual void m016();
    virtual void m017();
    virtual void m018();
    virtual void m019();
    virtual void m01a();
    virtual void m01b();
    virtual void m01c();
    virtual void m01d();
    virtual void m01e();
    virtual void m01f();
    virtual void m020();
    virtual void m021();
    virtual void m022();
    virtual void m023();
    virtual void m024();
    virtual void m025();
    virtual void m026();
    virtual void m027();
    virtual void m028();
    virtual void m029();
    virtual void m02a();
    virtual void m02b();
    virtual void m02c();
    virtual void m02d();
    virtual void m02e();
    virtual void m02f();
    virtual void m030();
    virtual void m031();
    virtual void m032();
    virtual ImpMaterialSet* FUN_vtcc();
    int bhkShape_QMaterial();
};

struct ImpSkin
{
    int iData;
    ImpSkin(void* apObject);
    int CFilter_GetGroup();
};

struct ImpAttach
{
    ImpAttach* NiAVObject_GetParent();
};

struct ImpAttachHandle
{
    int iData[2];
    ImpAttachHandle();
    ImpAttach* Modelloader_GetReferencedThis();
};

struct ImpDecalParams
{
    ImpPoint kPosOut;
    ImpPoint kNormal;
    int iPad18[4];
    ImpAttach* pAttach;
    int iPad2c;
    void* m_pDecalData;
    int iPad34;
    float m_fGlyphWidthInPixels;
    float m_fGlyphExtent;
    float m_fProjectionDepth;
    float fPathHeading;
    int iPad48;
    float fParallax;
    int iPad50;
    float m_fShininess;
    float m_fSpecularStrength;
    int iPad5c;
    ImpPoint kColor;
    int iPad6c;
    unsigned char m_ucClipIdentifier;
    unsigned char ucPad71;
    unsigned char ucPad72;
    unsigned char ucFlagA;
    unsigned char ucFlagB;
    unsigned char ucFlagC;
    unsigned char ucFlagD;
    unsigned char ucPad77;
    unsigned char ucPad78;
    unsigned char ucSkinned;
    unsigned char ucPad7a;
    unsigned char ucPad7b;
    ImpDecalParams();
};

struct ImpDecalManager
{
    void TESObjectCELL_AddDecal(ImpDecalParams* arDecalData, int aeDecalType, int abForceAdd);
};

struct ImpDecalSystem
{
    ImpDecalManager* TES_GetCellForPoint(ImpPoint kPosOut);
};

struct ImpShooterProcess
{
    virtual void x000();
    virtual void x001();
    virtual void x002();
    virtual void x003();
    virtual void x004();
    virtual void x005();
    virtual void x006();
    virtual void x007();
    virtual void x008();
    virtual void x009();
    virtual void x00a();
    virtual void x00b();
    virtual void x00c();
    virtual void x00d();
    virtual void x00e();
    virtual void x00f();
    virtual void x010();
    virtual void x011();
    virtual void x012();
    virtual void x013();
    virtual void x014();
    virtual void x015();
    virtual void x016();
    virtual void x017();
    virtual void x018();
    virtual void x019();
    virtual void x01a();
    virtual void x01b();
    virtual void x01c();
    virtual void x01d();
    virtual void x01e();
    virtual void x01f();
    virtual void x020();
    virtual void x021();
    virtual void x022();
    virtual void x023();
    virtual void x024();
    virtual void x025();
    virtual void x026();
    virtual void x027();
    virtual void x028();
    virtual void x029();
    virtual void x02a();
    virtual void x02b();
    virtual void x02c();
    virtual void x02d();
    virtual void x02e();
    virtual void x02f();
    virtual void x030();
    virtual void x031();
    virtual void x032();
    virtual void x033();
    virtual void x034();
    virtual void x035();
    virtual void x036();
    virtual void x037();
    virtual void x038();
    virtual void x039();
    virtual void x03a();
    virtual void x03b();
    virtual void x03c();
    virtual void x03d();
    virtual void x03e();
    virtual void FUN_vtfc(struct ImpShooter* apShooter, ImpPoint kPosOut, int aiValue, int a4, int a5);
};

struct ImpShooter
{
    ImpShooterProcess* FUN_008d8520();
};

struct ImpOwnerRef
{
    ImpShooter* Modelloader_GetReferencedThis();
};

struct ImpSound
{
    int iData[3];
    ~ImpSound();
    void FUN_00ad8b60(float afX, float afY, float afZ);
    void FUN_00ad8830(int abLoopPlayback);
};

struct ImpAudio
{
    ImpSound BSAudio_GetSoundHandleByFilename(void* apFilename, int aiTypeFlags, ImpSoundDesc* apSettingsContext);
};

extern Setting DAT_011ce26c;
extern ImpDecalSystem* DAT_011dea10;
extern char DAT_011f4a20;
ImpCamera* Main_WorldRootCamera();
bool Main_GetSceneIsComplex();
bool __cdecl PointInFrustum(ImpPoint aTestLocation, ImpCamera* apCamera, float afDistance);
void __cdecl Script_SetActionFlag(void* apOwner, ImpExtraList* apExtra, int aiFlags);
float __cdecl FUN_00476b70(float afMin, float afMax);
ImpDecal* __cdecl FUN_00622a70(float afSize, int aiFlags);
float __cdecl RandomFloatTwoPi();
float __cdecl FUN_00406cc0(float afValue);
ImpMaterial* __cdecl bhkShape_Getbhk(void* apShape);
void* __cdecl hkpGetRigidBody(ImpSurface* apSurface);
ImpAttachHandle __cdecl bhkWorldObject_GetProperty(void* apObject, void* apType);
ImpAttach* __cdecl bhkUtilFunctions_GetNiAVObject(ImpSurface* apCollidable);
void* __cdecl TESObjectREFR_FindReferenceFor3D(ImpAttach* apAttach);
bool __cdecl BGSDecalManager_IsValidDecalImpact(void* apCollidee, int aeDecalType);
ImpPoint __cdecl FUN_004a3760(float afScale, const ImpPoint& arPoint);
void __cdecl BSTempEffectParticle_Spawn(ImpCell* apCell, float afLifetime, const char* apParticleFilename, ImpPoint aVector, ImpPoint aPosition,
                          float afScale, int aiFlags, int apFollowObject);
ImpAudio* BSAudio_QInstance();

struct ImpProjectile
{
    virtual void p000();
    virtual void p001();
    virtual void p002();
    virtual void p003();
    virtual void p004();
    virtual void p005();
    virtual void p006();
    virtual void p007();
    virtual void p008();
    virtual void p009();
    virtual void p00a();
    virtual void p00b();
    virtual void p00c();
    virtual void p00d();
    virtual void p00e();
    virtual void p00f();
    virtual void p010();
    virtual void p011();
    virtual void p012();
    virtual void p013();
    virtual void p014();
    virtual void p015();
    virtual void p016();
    virtual void p017();
    virtual void p018();
    virtual void p019();
    virtual void p01a();
    virtual void p01b();
    virtual void p01c();
    virtual void p01d();
    virtual void p01e();
    virtual void p01f();
    virtual void p020();
    virtual void p021();
    virtual void p022();
    virtual void p023();
    virtual void p024();
    virtual void p025();
    virtual void p026();
    virtual void p027();
    virtual void p028();
    virtual void p029();
    virtual void p02a();
    virtual void p02b();
    virtual void p02c();
    virtual void p02d();
    virtual void p02e();
    virtual void p02f();
    virtual void p030();
    virtual void p031();
    virtual void p032();
    virtual void p033();
    virtual void p034();
    virtual void p035();
    virtual void p036();
    virtual void p037();
    virtual void p038();
    virtual void p039();
    virtual void p03a();
    virtual void p03b();
    virtual void p03c();
    virtual void p03d();
    virtual void p03e();
    virtual void p03f();
    virtual void p040();
    virtual void p041();
    virtual void p042();
    virtual void p043();
    virtual void p044();
    virtual void p045();
    virtual void p046();
    virtual void p047();
    virtual void p048();
    virtual void p049();
    virtual void p04a();
    virtual void p04b();
    virtual void p04c();
    virtual void p04d();
    virtual void p04e();
    virtual void p04f();
    virtual void p050();
    virtual void p051();
    virtual void p052();
    virtual void p053();
    virtual void p054();
    virtual void p055();
    virtual void p056();
    virtual void p057();
    virtual void p058();
    virtual void p059();
    virtual ImpOwnerRef* FUN_vt168();
    char pad04[0xf4];
    ImpImpactSet* pImpacts;
    char padfc[8];
    ImpRotation kRotationBasis;
    char pad105[0x1f];
    float m_fLifetime;

    ImpCell* FUN_008d6f30();
    void ApplyImpact(ImpTarget* apTarget, ImpPoint* apPos, ImpPoint* apNormal, int a4, int aiMaterial);
};

// Applies impact decals, splatter, and sounds to the target surface at apPos using pImpacts and aiMaterial.
// @fnv 0x009c20e0
// pdb: Projectile::SpawnCollisionEffects | Projectile.obj | debug, object-file gap fill, medium
// pdb params: apCollidee, aContactPoint, aContactNormal, apTargetCollidable, aeMaterial
// pdb locals: distance, bcreateParticles, emat, pimpactData, pcause, pimpactSound1, pset, pimpactSound2, pcell, pw, dir, pcaster, origin, collector, csubtex, ihits, frotation, plastCol, I, pcol, ekey, ematerialB, pshape, pshapeCol ...
void ImpProjectile::ApplyImpact(ImpTarget* apTarget, ImpPoint* apPos, ImpPoint* apNormal, int a4, int aiMaterial)
{
    bool bSplatterTmp = true;
    ImpPoint kDelta = apPos->SubtractIntoVector(*Main_WorldRootCamera()->NiAVObject_GetWorldTranslate());
    if (Main_GetSceneIsComplex() || kDelta.FUN_00457990() > *DAT_011ce26c.Setting_Float_00403e20() ||
        !PointInFrustum(*apPos, Main_WorldRootCamera(), 32.0f))
        bSplatterTmp = false;
    if (!apTarget || !apTarget->IsActor())
    {
        if (apTarget)
        {
            Script_SetActionFlag(this, apTarget->BSFile_GetDevice(), 0x80);
            if (pImpacts)
                Script_SetActionFlag(pImpacts, apTarget->BSFile_GetDevice(), 0x100);
        }
        int iMaterial = aiMaterial;
        ImpImpact* pImpactTmp = pImpacts ? pImpacts->TESObjectWEAP_GetImpactData(iMaterial) : 0;
        if (pImpactTmp)
        {
            void* m_pDecalData = pImpactTmp->FUN_006733e0();
            if (m_pDecalData)
            {
                ImpPoint kNormal = *apNormal;
                kNormal.Unitize_004a0c10();
                ImpPoint kPosOut = *apPos;
                if (m_fLifetime == 0.0)
                    m_fLifetime = FUN_00476b70(pImpactTmp->BGSImpactData_GetDecalMinWidth(), pImpactTmp->BGSImpactData_GetDecalMaxWidth());
                ImpDecal* pNewDecal = FUN_00622a70(m_fLifetime, 1);
                pNewDecal->DecalCaster_SetCustomPickCollisions(0);
                pNewDecal->DecalCaster_SetCollision(8, 0);
                pNewDecal->DecalCaster_SetCollision(0x1d, 0);
                ImpCell* pCellPtr = FUN_008d6f30();
                void* pCellNode = pCellPtr ? pCellPtr->TESObjectCELL_GetbhkWorld() : 0;
                if (pCellNode)
                {
                    pNewDecal->DecalCaster_Add(pCellNode);
                    ImpResults kResultsVal;
                    pNewDecal->DecalCaster_GetPenetrations(apPos, &kResultsVal);
                    int iTheCount = kResultsVal.FUN_00413f40()->FUN_00726070();
                    float fPathHeading = RandomFloatTwoPi();
                    unsigned char m_ucClipIdentifier = (int)FUN_00406cc0(FUN_00476b70(0.0f, 4.0f));
                    ImpSurface* pLastSurface = 0;
                    for (int i = 0; i < iTheCount; i++)
                    {
                        ImpSurface* pSurfaceInfo = kResultsVal.FUN_00413f40()->GetElementPointer16(i)->pSurfaceInfo;
                        if (pSurfaceInfo)
                        {
                            int iSurfaceMaterialCur = aiMaterial;
                            int iMaterialIndex = kResultsVal.FUN_00413f40()->GetElementPointer16(i)->iMaterialIndex;
                            if (iMaterialIndex != -1)
                            {
                                ImpMaterial* pMaterial = bhkShape_Getbhk(pSurfaceInfo->Modelloader_GetReferencedThis());
                                if (!pMaterial)
                                    continue;
                                ImpMaterialSet* pSet = pMaterial->FUN_vtcc();
                                if (pSet)
                                    iSurfaceMaterialCur = pSet->FUN_vte0(iMaterialIndex);
                            }
                            else
                            {
                                ImpMaterial* pSingle = bhkShape_Getbhk(pSurfaceInfo->Modelloader_GetReferencedThis());
                                if (!pSingle)
                                    continue;
                                iSurfaceMaterialCur = pSingle->bhkShape_QMaterial();
                            }
                            if (iSurfaceMaterialCur == aiMaterial && pSurfaceInfo != pLastSurface)
                            {
                                pLastSurface = pSurfaceInfo;
                                bool bHasAnimation = ImpSkin(pSurfaceInfo->hkpCollidable_getCollisionFilterInfo()).CFilter_GetGroup() == 1;
                                ImpAttach* pAttach = 0;
                                if (bHasAnimation)
                                {
                                    void* pSkinRoot = hkpGetRigidBody(pSurfaceInfo);
                                    if (pSkinRoot)
                                    {
                                        pAttach = bhkWorldObject_GetProperty(pSkinRoot, &DAT_011f4a20).Modelloader_GetReferencedThis();
                                        if (pAttach && pAttach->NiAVObject_GetParent())
                                            pAttach = pAttach->NiAVObject_GetParent();
                                    }
                                }
                                else
                                {
                                    pAttach = bhkUtilFunctions_GetNiAVObject(pSurfaceInfo);
                                }
                                void* pGeometryRef = TESObjectREFR_FindReferenceFor3D(pAttach);
                                if (!bHasAnimation &&
                                    (!pGeometryRef || !BGSDecalManager_IsValidDecalImpact(pGeometryRef, 1)))
                                    continue;
                                ImpDecalManager* pManager = DAT_011dea10->TES_GetCellForPoint(*apPos);
                                ImpDecalParams kParamsCur;
                                kParamsCur.kPosOut = kPosOut;
                                kParamsCur.kNormal = kNormal;
                                kParamsCur.m_fGlyphWidthInPixels = m_fLifetime;
                                kParamsCur.m_fGlyphExtent = m_fLifetime;
                                kParamsCur.m_fProjectionDepth = pImpactTmp->GetNestedValue();
                                kParamsCur.pAttach = pAttach;
                                kParamsCur.m_pDecalData = m_pDecalData;
                                kParamsCur.fPathHeading = fPathHeading;
                                kParamsCur.m_ucClipIdentifier = m_ucClipIdentifier;
                                kParamsCur.ucFlagC = pImpactTmp->BGSImpactData_GetIsAlphaBlend();
                                kParamsCur.ucFlagB = pImpactTmp->CallMemberAtOffset54();
                                kParamsCur.ucFlagA = pImpactTmp->BGSImpactData_GetIsParallax();
                                kParamsCur.fParallax = pImpactTmp->FUN_004a41c0();
                                kParamsCur.ucFlagD = pImpactTmp->BGSImpactData_GetParallaxPasses();
                                kParamsCur.m_fShininess = pImpactTmp->FUN_004a40e0();
                                kParamsCur.m_fSpecularStrength = pImpactTmp->TESCombatStyle_GetWeaponMinRangeMult();
                                kParamsCur.kColor = ImpPoint(
                                    (unsigned char)(pImpactTmp->GetNextFromSubobject() & 0xff) / 255.0,
                                    (unsigned char)(((unsigned short)pImpactTmp->GetNextFromSubobject() >> 8) & 0xff) /
                                        255.0,
                                    (unsigned char)((pImpactTmp->GetNextFromSubobject() >> 16) & 0xff) / 255.0);
                                if (iSurfaceMaterialCur == 3)
                                    kParamsCur.ucSkinned = 1;
                                pManager->TESObjectCELL_AddDecal(&kParamsCur, 1, 0);
                            }
                        }
                    }
                    if (iTheCount > 0)
                        m_fLifetime = 0.0f;
                    pNewDecal = 0;
                }
            }
            if (bSplatterTmp)
            {
                const char* pTexture = pImpactTmp->kTexture.FUN_vt14();
                if (pTexture && *pTexture)
                {
                    ImpPoint kWorldPosition;
                    switch (pImpactTmp->FUN_005f36f0())
                    {
                    case 0:
                        kWorldPosition = *apNormal;
                        kWorldPosition.Unitize_004a0c10();
                        break;
                    case 1:
                        kWorldPosition = kRotationBasis.GetNegatedVector();
                        kWorldPosition.Unitize_004a0c10();
                        break;
                    case 2: {
                        ImpPoint kForward = kRotationBasis.GetNegatedVector();
                        kForward.Unitize_004a0c10();
                        ImpPoint kSurface = *apNormal;
                        kSurface.Unitize_004a0c10();
                        kWorldPosition =
                            FUN_004a3760(2.0 * kSurface.DotProduct(kForward), kSurface).SubtractIntoVector(kForward);
                        break;
                    }
                    default:
                        kWorldPosition = *apNormal;
                        kWorldPosition.Unitize_004a0c10();
                    }
                    BSTempEffectParticle_Spawn(FUN_008d6f30(), pImpactTmp->GetEndKeyTime_00508100(), pTexture, kWorldPosition, *apPos, 1.0f, 7,
                                 0);
                }
            }
            ImpOwnerRef* pOwnerResult = FUN_vt168();
            if (pOwnerResult && pOwnerResult->Modelloader_GetReferencedThis())
            {
                ImpShooter* WeaponHitData = pOwnerResult->Modelloader_GetReferencedThis();
                if (WeaponHitData->FUN_008d8520())
                    WeaponHitData->FUN_008d8520()->FUN_vtfc(WeaponHitData, *apPos, pImpactTmp->GetGlobalValue(), 0, 0);
            }
            ImpSoundDesc* SoundAssetTmp = pImpactTmp->GetField4C();
            if (SoundAssetTmp)
            {
                ImpSound kSound = BSAudio_QInstance()->BSAudio_GetSoundHandleByFilename(SoundAssetTmp->TESSound_GetFilename(), 0x4102, SoundAssetTmp);
                kSound.FUN_00ad8b60(apPos->x, apPos->y, apPos->z);
                kSound.FUN_00ad8830(0);
            }
            ImpSoundDesc* pSound2New = pImpactTmp->GetGrass();
            if (pSound2New)
            {
                ImpSound kSound2 = BSAudio_QInstance()->BSAudio_GetSoundHandleByFilename(pSound2New->TESSound_GetFilename(), 0x4102, pSound2New);
                kSound2.FUN_00ad8b60(apPos->x, apPos->y, apPos->z);
                kSound2.FUN_00ad8830(0);
            }
        }
    }
}

}
