#include "../../include/TESPackage.h"
#include "../../include/TESSaveLoadGame.h"
#include "../../include/PackageTargetRecord.h"
#include "../../include/PackageTargetRecord.h"
// TESConditionSave_package: local type (was include/TESConditionSave.h, which had no evidence of one real class); its methods are 0x00680910 TESCondition::Save
class TESConditionSave_package
{
public:
    void Save();
};
#include "../../include/BSShaderNoLightingProperty.h"
#include "../../include/BGSAcousticSpace.h"

enum DIALOGUE_EMOTION;
enum SIT_SLEEP_STATE;
#include "../../include/BaseProcess.h"
#include "../../include/NiPoint3.h"
#include "../../include/TESObjectWEAP.h"
#include "../../include/TESEscortPackageData.h"
#include "../../include/TESDataHandler.h"
#include "../../include/ImageSpaceModifierInstanceDOF.h"
#include "../../include/FormChangeMask.h"
#include "../../include/BGSLoadFormBuffer.h"
#include "../../include/Actor.h"
#include "../../include/ActorValueOwner.h"
#include "../../include/BGSIdleCollection.h"
#include "../../include/BGSSaveLoadGame.h"
#include "../../include/BaseFormComponent.h"
#include "../../include/CachedValuesOwner.h"
#include "../../include/Data.h"

#include "../../include/MobileObject.h"
#include "../../include/NiPoint3.h"
#include "../../include/PerkEntryConditionSet.h"
#include "../../include/PlayerCharacter.h"
#include "../../include/Script.h"
#include "../../include/Setting.h"
#include "../../include/TES.h"

#include "../../include/TESForm.h"
#include "../../include/TESQuest.h"
#include "../../include/TESFullName.h"
#include "../../include/TESObjectCELL.h"
#include "../../include/TESObjectREFR.h"

#include "../../include/TESTexture.h"
#include "../../include/TESTopicInfo.h"
#include "../../include/TESUseWeaponPackageData.h"
#include "../../include/TESPackageData.h"
#include "../../include/BSOcclusionPlane.h"
#include "../../include/EnchantmentItem.h"
#include "../../include/NiPoint3.h"
#include "../../include/TESDialoguePackageData.h"
#include "../../include/TESPatrolPackageData.h"

// fallout_shared/package.cpp (140 functions)

// fallout_shared/package_decls.h: declares TESObjectREFR, MobileObject, PackageTargetRecord, DurationData, TESPackage and more


class DurationData
{
  public:
    unsigned int time, duration;
    DurationData();
    ~DurationData();
    void Copy(DurationData*);
};
#include "../../include/PTYPE.h"
extern float gPackageLocationRadius;
class TimeGlobal
{
  public:
    float FUN_0084d030();
};

// @fnv 0x006e25d0
float TESPackage::GetPackageDefaultFloat()
{
    return gPackageLocationRadius;
}
// @fnv 0x00670f90
bool TESPackage::IsMustReachLocation()
{
    if (PackData & 0x400)
    {
        return true;
    }
    else
    {
        return false;
    }
}
// @fnv 0x00674dd0
bool TESPackage::UsesPackageAnimation()
{
    if (PackData & 0x4000)
    {
        return true;
    }
    else
    {
        return false;
    }
}
// @fnv 0x00674e40
bool TESPackage::IsFlag10000Set()
{
    if (PackData & 0x8000)
    {
        return true;
    }
    else
    {
        return false;
    }
}
// Returns data as a TESPatrolPackageData pointer when GetPackType() equals 13, otherwise returns null.
// @fnv 0x00675920
// pdb: TESPackage::GetPatrolPackageData | Package.obj | debug, call graph, high
const TESPatrolPackageData* TESPackage::GetPackagePatrolData()
{
    if (GetPackType() == 13)
        return reinterpret_cast<TESPatrolPackageData*>(pPackData);
    return 0;
}
// Sets or clears bit 0 of flags according to value.
// @fnv 0x005bbd60
// src: XBOX_PDB 0x005bbd60
void ImageSpaceModifierInstanceDOF::ImageSpaceModifierInstance_SetPermanent(bool value)
{
    if (value)
        iFlags |= 1;
    else
        iFlags &= ~1;
}
// Returns true when GetPackType() is one of the package types 18-25, 27-29 or 31-36, otherwise false.
// @fnv 0x00678610
// pdb: TESPackage::IsInterruptPackage | Package.obj | debug, call graph, high
// pdb locals: bflag
bool TESPackage::IsPackageBlockingGreeting()
{
    bool result = false;
    switch (GetPackType())
    {
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 27:
    case 28:
    case 29:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
        result = true;
        break;
    }
    return result;
}
// @fnv 0x006759e0
// src: XBOX_RETAIL_PDB 0x006759e0
// pdb: TESPackage::ComputeInitialTarget | Package.obj | retail, call graph (shared callers), high
// pdb params: apMob
// pdb locals: ptarget
TESObjectREFR* TESPackage::ComputeInitialTarget(MobileObject* apMob)
{
    TESObjectREFR* result = 0;
    if (GetTarget())
    {
        switch (GetTarget()->GetTargetKind())
        {
        case 0:
            result = GetTarget()->GetReferenceTarget();
            break;
        case 3:
            result = apMob->GetLinkedRef();
            break;
        }
    }
    return result;
}
// Copies the schedule from source into this package's schedule, or copies an empty schedule when source is null.
// @fnv 0x00673180
// pdb: TESPackage::SetPackageSchedule | Package.obj | retail, object-file run extension, high
// pdb params: apPackSched
// pdb locals: temp
void TESPackage::CopyScheduleFrom(DurationData* apPackSched)
{
    if (apPackSched)
        reinterpret_cast<DurationData*>(&packSched)->Copy(apPackSched);
    else
    {
        DurationData empty;
        reinterpret_cast<DurationData*>(&packSched)->Copy(&empty);
    }
}
// @fnv 0x006709d0
// pdb: TESPackage::InitializeData | Package.obj | retail, vtable slot, high
void TESPackage::ResetFormData()
{
    PackData = 0;
    *reinterpret_cast<unsigned short*>(&specificFlags) = 0;
    behaviorFlags = 0;
    pPackLoc = 0;
    pPackTarg = 0;
    pIdleCollection = 0;
    pCombatStyle = 0;
    pPackData = 0;
    CopyScheduleFrom(0);
    ePROCEDURE_TYPE = ~0u;
    type = 255;
    SetTrespassEnabled(false);
}
// @fnv 0x006728a0
// pdb: TESPackage::GetAcquireRadius | Package.obj | retail, call graph (shared callers), medium
// pdb params: apActor, afResult
// pdb locals: ptarg, frad
bool TESPackage::GetPackageSearchRadius(MobileObject* actor, float& radius)
{
    radius = 0.0f;
    if (GetPackType() == 12)
    {
        radius = (float)FUN_00676280(actor);
        return true;
    }
    PackageTargetRecord* target = GetTarget();
    if (!target)
        return false;
    float value = ((TimeGlobal*)target)->FUN_0084d030();
    if (value <= 0.0)
        return false;
    radius = value;
    return true;
}
// @fnv 0x00673890
// src: XBOX_PDB 0x00673890
bool TESPackage::SandboxGetLocationIsLinkedRef()
{
    return *reinterpret_cast<unsigned short*>(&specificFlags) & 0x40;
}
// @fnv 0x00674d20
// src: XBOX_PDB 0x00674d20
bool TESPackage::AmbushGetLocationAtLinkedRef()
{
    return *reinterpret_cast<unsigned short*>(&specificFlags) & 0x2;
}
// @fnv 0x00670ed0
// src: XBOX_PDB 0x00670ed0
bool TESPackage::GetUnlockDoorsAtStart()
{
    if (PackData & 0x40)
    {
        return true;
    }
    else
    {
        return false;
    }
}
// @fnv 0x00670ef0
bool TESPackage::IsFlag10Set()
{
    if (PackData & 0x10)
    {
        return true;
    }
    else
    {
        return false;
    }
}
// @fnv 0x00670f40
// src: XBOX_PDB 0x00670f40
bool TESPackage::GetLockDoorsAtLocation()
{
    if (PackData & 0x20)
    {
        return true;
    }
    else
    {
        return false;
    }
}
// @fnv 0x00670f10
bool TESPackage::IsFlag80Set()
{
    if (PackData & 0x80)
    {
        return true;
    }
    else
    {
        return false;
    }
}
// @fnv 0x00670f60
// src: XBOX_PDB 0x00670f60
bool TESPackage::GetUnlockDoorsAtLocation()
{
    if (PackData & 0x100)
    {
        return true;
    }
    else
    {
        return false;
    }
}
// @fnv 0x00674d40
bool TESPackage::IsMustComplete()
{
    if (PackData & 0x800)
    {
        return true;
    }
    else
    {
        return false;
    }
}


// @fnv 0x00671a20
// src: XBOX_PDB 0x00671a20
void TESPackage::SetDrawWeaponFlag(bool enabled)
{
    enabled ? PackData |= 0x800000 : PackData &= ~0x800000;
}

struct BGSSaveFormBuffer;
struct LocationDescriptor;

struct TESTopic;

// Returns the bool at offset 0x11 of data when the package type is 0xf or 0x1c, otherwise false.
// @fnv 0x006727b0
// src: XBOX_PDB 0x006727b0
// pdb: TESPackage::GetDialogueDoNotControlTarget | Package.obj | debug, upstream name already matches, high
// pdb locals: bControl, pdata
bool TESPackage::GetDialogueDoNotControlTarget()
{
    bool bControl = false;
    if (GetPackType() == 0xf || GetPackType() == 0x1c)
    {
        char* pdata = reinterpret_cast<char*>(pPackData);
        if (pdata)
        {
            bControl = *reinterpret_cast<bool*>(pdata + 0x11);
        }
    }
    return bControl;
}

struct FUN_00672930_flags
{
    int GetFlags();
};
struct FUN_00672930_cls
{
    PackageTargetRecord* GetTarget();
    unsigned int GetDaysPassed();
    int TESPackage_GetInitialTargetCount();
};
// @fnv 0x00672930
// src: XBOX_PDB 0x00672930
// pdb: TESPackage::GetInitialTargetCount | Package.obj | retail, upstream name already matches, high
// pdb locals: ptarget, count
int FUN_00672930_cls::TESPackage_GetInitialTargetCount()
{
    PackageTargetRecord* ptarget = GetTarget();
    int count;
    if (!ptarget)
        return 0;
    if (ptarget->GetTargetKind() == 0 || ptarget->GetTargetKind() == 3)
        return 1;
    count = ((FUN_00672930_flags*)ptarget)->GetFlags();
    if (count > 0)
        return count;
    if (GetDaysPassed() == 0x1c)
        return 1;
    if (GetDaysPassed() == 2 || GetDaysPassed() == 3 || GetDaysPassed() == 0x1a)
        return 0x7fffffff;
    return 0;
}

struct BGSSaveFormBuffer;
struct LocationDescriptor;

struct TESTopic;

// Returns a pointer stored inside the package data at an offset that depends on GetPackType(), or null when data is absent or the type is unhandled.
// @fnv 0x00672dd0
// pdb: TESPackage::GetPackageSecondLocation | Package.obj | debug, upstream name already matches, high
// pdb locals: pdata
LocationDescriptor* TESPackage::GetPackageSecondLocation()
{
    if (pPackData && (GetPackType() == 0xF || GetPackType() == 0x1C))
    {
        struct Data0C
        {
            int pad[3];
            LocationDescriptor* loc;
        };
        Data0C* pdata = (Data0C*)pPackData;
        return pdata->loc;
    }
    else if (pPackData && GetPackType() == 3)
    {
        struct Data04
        {
            int pad;
            LocationDescriptor* loc;
        };
        Data04* pdata = (Data04*)pPackData;
        return pdata->loc;
    }
    else if (pPackData && GetPackType() == 2)
    {
        struct Data04
        {
            int pad;
            LocationDescriptor* loc;
        };
        Data04* pdata = (Data04*)pPackData;
        return pdata->loc;
    }
    else if (pPackData && GetPackType() == 9)
    {
        struct Data04
        {
            int pad;
            LocationDescriptor* loc;
        };
        Data04* pdata = (Data04*)pPackData;
        return pdata->loc;
    }
    else if (pPackData && GetPackType() == 8)
    {
        struct Data04
        {
            int pad;
            LocationDescriptor* loc;
        };
        Data04* pdata = (Data04*)pPackData;
        return pdata->loc;
    }
    else if (pPackData && GetPackType() == 1)
    {
        struct Data04
        {
            int pad;
            LocationDescriptor* loc;
        };
        Data04* pdata = (Data04*)pPackData;
        return pdata->loc;
    }
    else if (pPackData && GetPackType() == 0x10)
    {
        struct Data08
        {
            int pad[2];
            LocationDescriptor* loc;
        };
        Data08* pdata = (Data08*)pPackData;
        return pdata->loc;
    }
    return 0;
}

struct BoundHolder
{
    int GetBoundingRadius();
};
struct BGSMessageInitAccess
{
    BoundHolder* GetIconFormID();
};
struct RefArg
{
    TESObjectREFR* p;
};
// @fnv 0x006737a0
// src: XBOX_PDB 0x006737a0
// pdb: TESPackage::IsReadyToRun | Package.obj | retail, upstream name already matches, high
// pdb params: apActor
bool __fastcall TESPackage_IsReadyToRun(TESPackage* self, RefArg aRefArg)
{
    switch (self->GetPackType())
    {
    case 6:
        return (((BGSMessageInitAccess*)self)->GetIconFormID()->GetBoundingRadius() == 6 && !aRefArg.p->GetLinkedRef())
                   ? 0
                   : 1;
    case 13:
        return (((BGSMessageInitAccess*)self)->GetIconFormID()->GetBoundingRadius() == 6 && !aRefArg.p->GetLinkedRef())
                   ? 0
                   : 1;
    case 12:
        return ((self->SandboxGetLocationIsLinkedRef() || (((BGSMessageInitAccess*)self)->GetIconFormID() &&
                                          ((BGSMessageInitAccess*)self)->GetIconFormID()->GetBoundingRadius() == 6)) &&
                !aRefArg.p->GetLinkedRef())
                   ? 0
                   : 1;
    }
    return true;
}



extern TESDataHandler* g_dataHandler;
unsigned int __fastcall _ref_0084e3a0(void*);

// @fnv 0x00674d70
// pdb: TESPackage::SetIsCreated | Package.obj | debug, call graph, medium
// pdb params: abVal
void TESPackage::SetMustComplete(bool abVal)
{
    if (g_dataHandler->FormIDExists(_ref_0084e3a0(this)))
    {
        if (abVal)
            PackData |= 0x800;
        else
            PackData &= ~0x800;
    }
}

// Sets or clears bit 0x4000 in the flags field depending on set.
// @fnv 0x00674e00
void TESPackage::SetFlag4000(bool set)
{
    if (set)
        PackData |= 0x4000;
    else
        PackData &= ~0x4000;
}

struct ActiveEffect;

struct AlchemyItem;
struct EffectItem;
struct MagicCaster;
struct MagicItem;
struct MagicEffectCollection;
struct MagicProjectile;
struct MagicTarget;
struct NiNode;
struct SpellItem;
struct TESBoundObject;

struct hkpRigidBody;
struct blob12
{
    char b[12];
};

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 565
typedef char _sizecheck_ActorValueOwner[sizeof(ActorValueOwner) == 4 ? 1 : -1];
#endif
#line 566

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 567
typedef char _sizecheck_CachedValuesOwner[sizeof(CachedValuesOwner) == 4 ? 1 : -1];
#endif
#line 568

struct Sky;

struct VTable0x11c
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
    virtual bool v71();
};

// Returns true when apActor is non-null and its log date object's v71 virtual call returns true; otherwise false.
// @fnv 0x00677760
// src: COMMUNITY 0x00677760
// pdb: TESPackage::HasActorCompletedPackage | Package.obj | debug, upstream name already matches, high
// pdb params: apActor
// pdb locals: bflag
bool TESPackage::HasActorCompletedPackage(Actor* apActor)
{
    bool bHasResultObj = false;
    if (apActor && reinterpret_cast<TES*>(apActor)->GetLogDate())
    {
        bHasResultObj = reinterpret_cast<VTable0x11c*>(reinterpret_cast<TES*>(apActor)->GetLogDate())->v71();
    }
    return bHasResultObj;
}

class ActiveEffect;
class AlchemyItem;
class BGSSaveFormBuffer;
class EffectItem;
class MagicCaster;
class MagicItem;
class MagicProjectile;
class MagicTarget;
class NiNode;
class SpellItem;
class TESBoundObject;
class hkpRigidBody;
class TESObjectSTAT;
namespace fnv_00678670 {

struct MagicEffectCollection;

struct blob12
{
    char b[12];
};
struct LocationDescriptor
{
    int GetLocType();
    void SetLocationType(int);
    void SetRadius(unsigned int);
    TESObjectREFR* GetLocationReference();
    TESObjectCELL* GetLocationCellReference();
    TESForm* GetLocationObject();
    int GetSearchRadius();
    void SetLocRef(TESObjectREFR*);
    void SetLocCell(TESObjectCELL*);
    void SetLocObject(TESForm*);
    void SetLocObjectType(int);
    void Copy(LocationDescriptor*, bool);
    bool Compare(LocationDescriptor*);
    void Save(int);
    void InitItem(TESForm*);
    bool IsLocationGeneric();
    bool GetIsValidLocation(TESForm*);
    bool IsRadiusNonZero();
    TESObjectREFR* ResolveLocationReference(MobileObject*);
    bool IsRefAtLocationTrigger(MobileObject*, TESObjectREFR*, bool*);
    unsigned short GetSaveSize();
    void SaveGame(BGSSaveFormBuffer*);
    void SaveGame();
    void LoadGame(BGSLoadFormBuffer*);
    void LoadGame();
    void InitLoadGame(BGSLoadFormBuffer*);
    void InitLoadGame();
    unsigned int GetRadius();
    void* __vecDelDtor(unsigned int);
    char m_ucLocationType;
    char _pad_1[3];
    unsigned int m_pLocationData;
    int eObjType;
};
typedef char _sizecheck_PackageLocation[sizeof(LocationDescriptor) == 12 ? 1 : -1];

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 722
typedef char _sizecheck_ActorValueOwner[sizeof(ActorValueOwner) == 4 ? 1 : -1];
#endif
#line 723

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 724
typedef char _sizecheck_CachedValuesOwner[sizeof(CachedValuesOwner) == 4 ? 1 : -1];
#endif
#line 725

struct BGSMessageInitAccess
{
    unsigned int GetIconFormID();
};

extern TESObjectSTAT* DAT_011ca244;
extern TESObjectSTAT* DAT_011ca248;
extern Setting g_011cde98;

struct TESPackage_ext
{
    LocationDescriptor* GetPackageSecondLocation();
};

struct TESObjectREFR_v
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
    virtual bool IsActor_v100();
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
    virtual int GetSitSleepState_v214();
};

bool __fastcall Call_FUN_00568680(TESObjectREFR*);
float __fastcall Call_GetModelBoundSize_float(TESObjectREFR*);
int __fastcall Call_GetModelBoundSize_int(void*);
LocationDescriptor* __fastcall Call_GetPackageSecondLocation(TESPackage*);
TESObjectSTAT* __fastcall _FNV_GetObjectReference(TESObjectREFR*);

// @fnv 0x00678670
// pdb: TESPackage::GetPackageRadiusActorToLocation | Package.obj | retail, call graph, high
// pdb params: apMobileObject, abSecondLoc
// pdb locals: iRadius, ploc, pRef, pact
} // namespace fnv_00678670

float TESPackage::GetPackageLocationRadius(MobileObject* apMobileObject, bool abSecondLoc)
{
    using namespace fnv_00678670;
    fnv_00678670::LocationDescriptor* ploc = abSecondLoc ? Call_GetPackageSecondLocation(this)
                                           : (fnv_00678670::LocationDescriptor*)((fnv_00678670::BGSMessageInitAccess*)this)->GetIconFormID();
    int m_iSearchRadius = 0;
    if (ploc)
    {
        m_iSearchRadius = ploc->GetRadius();
        m_iSearchRadius = ploc->GetRadius();
        if (m_iSearchRadius == 0 && ploc)
        {
            TESObjectREFR* pRef = ploc->ResolveLocationReference(apMobileObject);
            if (pRef)
            {
                if (Call_FUN_00568680(pRef))
                {
                    m_iSearchRadius = 10;
                }
                else if (((fnv_00678670::TESObjectREFR_v*)pRef)->IsActor_v100())
                {
                    fnv_00678670::TESObjectREFR_v* pact = (fnv_00678670::TESObjectREFR_v*)pRef;
                    if (pact->GetSitSleepState_v214() == 9)
                    {
                        m_iSearchRadius = 90;
                    }
                    else
                    {
                        m_iSearchRadius = (int)Call_GetModelBoundSize_float(pRef) + 20;
                    }
                }
                else if (_FNV_GetObjectReference(pRef) == DAT_011ca248 || _FNV_GetObjectReference(pRef) == DAT_011ca244)
                {
                    m_iSearchRadius = 20;
                }
                else
                {
                    m_iSearchRadius = (int)Call_GetModelBoundSize_float(pRef) + 20;
                }
                if (m_iSearchRadius < 0)
                {
                    m_iSearchRadius = 0;
                }
            }
            else if (Call_GetModelBoundSize_int(ploc) == 3)
            {
                m_iSearchRadius = 10;
            }
        }
        if (m_iSearchRadius == 0)
        {
            m_iSearchRadius = *g_011cde98.Int();
        }
    }
    return (float)m_iSearchRadius;
}



struct FUN_00678cc0_shell : public DurationData
{
    int GetSecondByte();
};

// @fnv 0x00678cc0
int FUN_00678cc0_shell::GetSecondByte()
{
    return *((signed char*)this + 1);
}

struct FUN_00678ce0_shell : public DurationData
{
    char Main_GameReset();
};

// @fnv 0x00678ce0
// src: XBOX_PDB 0x00678ce0
char FUN_00678ce0_shell::Main_GameReset()
{
    return *((char*)this + 2);
}

struct FUN_00678d00_shell : public TESPackage
{
    bool TESPackage_GetShouldReserveTarget();
};

// pdb: class Calendar, size 0x1c (here 0x1), 7 members
class Calendar
{
  public:
    unsigned int GetDaysPassed();
};

// Returns true when GetDaysPassed() is 2-5 or 26, false otherwise.
// @fnv 0x00678d00
// src: COMMUNITY 0x00678d00
// pdb: TESPackage::GetShouldReserveTarget | Package.obj | debug, upstream name already matches, high
bool FUN_00678d00_shell::TESPackage_GetShouldReserveTarget()
{
    switch ((int)reinterpret_cast<Calendar*>(this)->GetDaysPassed())
    {
    case 2:
    case 3:
    case 4:
    case 5:
    case 26:
        return true;
    default:
        return false;
    }
}

class EnchantmentItem;
template <class T> class BSSimpleList;
namespace fnv_00678d40 {



class Calendar
{
  public:
    int GetGameDayOfWeek();
};

extern Calendar g_calendar;

struct PackageSchedule_Caller : public DurationData
{
    int GetSecondByte();
};

// @fnv 0x00678d40
// pdb: TESPackage::IsitDayofTheWeek | Package.obj | debug, object-file gap fill, medium
// pdb params: bTestPreviousDay
// pdb locals: cday, abflag, ecurrentday, pSchedule
} // namespace fnv_00678d40

bool TESPackage::IsScheduledForDay(bool bTestPreviousDay)
{
    using namespace fnv_00678d40;
    DurationData* pSchedule = (DurationData*)((TESDataHandler*)this)->GetEnchantmentItemList();
    char cDayToCheck = g_calendar.GetGameDayOfWeek();
    if (bTestPreviousDay)
    {
        cDayToCheck -= 1;
        if (cDayToCheck < 0)
            cDayToCheck = 6;
    }
    int ecurrentday = ((fnv_00678d40::PackageSchedule_Caller*)pSchedule)->GetSecondByte();
    bool abflag = false;
    switch (ecurrentday)
    {
    case 0:
        if (cDayToCheck == 0)
            abflag = true;
        break;
    case 1:
        if (cDayToCheck == 1)
            abflag = true;
        break;
    case 2:
        if (cDayToCheck == 2)
            abflag = true;
        break;
    case 3:
        if (cDayToCheck == 3)
            abflag = true;
        break;
    case 4:
        if (cDayToCheck == 4)
            abflag = true;
        break;
    case 5:
        if (cDayToCheck == 5)
            abflag = true;
        break;
    case 6:
        if (cDayToCheck == 6)
            abflag = true;
        break;
    case 7:
        abflag = true;
        if (cDayToCheck == 0 || cDayToCheck == 6)
            abflag = false;
        break;
    case 8:
        if (cDayToCheck == 0 || cDayToCheck == 6)
            abflag = true;
        break;
    case 9:
        if (cDayToCheck == 1 || cDayToCheck == 3 || cDayToCheck == 5)
            abflag = true;
        break;
    case 10:
        if (cDayToCheck == 2 || cDayToCheck == 4)
            abflag = true;
        break;
    }
    return abflag;
}



struct FUN_00678ec0_shell : public TESPackage
{
    bool TESPackage_IsTargetAnActor(MobileObject*);
};


unsigned char __fastcall _FNV_GetFormType(TESForm*);

struct PackageTarget_ext
{
    TESForm* GetTargetForm();
    PACKAGE_OBJECT_TYPE GetTargetObjectType();
};

struct TESObjectREFR_vtbl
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
    virtual bool IsActor();
};

// @fnv 0x00678ec0
// src: XBOX_PDB 0x00678ec0
// pdb: TESPackage::IsTargetAnActor | Package.obj | retail, upstream name already matches, high
// pdb params: apActor
// pdb locals: bflag, pTarget, etype
bool FUN_00678ec0_shell::TESPackage_IsTargetAnActor(MobileObject* apActor)
{
    bool bHasResultObj = false;
    PackageTargetRecord* pTarget = GetTarget();
    if (!pTarget)
        return false;

    switch (pTarget->GetTargetKind())
    {
    case 0:
        if (pTarget->GetReferenceTarget() && ((TESObjectREFR_vtbl*)pTarget->GetReferenceTarget())->IsActor())
            bHasResultObj = true;
        break;
    case 3:
        if (apActor->GetLinkedRef())
            bHasResultObj = ((TESObjectREFR_vtbl*)apActor->GetLinkedRef())->IsActor();
        break;
    case 1: {
        unsigned char etype = ::_FNV_GetFormType(((PackageTarget_ext*)pTarget)->GetTargetForm());
        if (etype == 0x2A || etype == 0x2B)
            bHasResultObj = true;
    }
    break;
    case 2: {
        PACKAGE_OBJECT_TYPE etype = ((PackageTarget_ext*)pTarget)->GetTargetObjectType();
        switch (etype)
        {
        case 14:
        case 15:
            bHasResultObj = true;
            break;
        }
    }
    break;
    }
    return bHasResultObj;
}


int __fastcall _FNV_GetFormType(void*);
bool __fastcall TESObjectWEAP_IsMeleeWeapon(TESObjectWEAP*);

struct DummyForm3C
{
    struct Sub3C
    {
        virtual void v0();
        virtual bool v1();
    };
    char pad[0x3c];
    Sub3C sub;
};

// @fnv 0x00679ba0
// src: COMMUNITY 0x00679ba0
// pdb: TESPackage::GetObjectTypeFromForm | Package.obj | retail, upstream name already matches, high
// pdb params: apForm
// pdb locals: aeType, ppotion, pingr, pweap
int __cdecl TESPackage_GetObjectTypeFromForm(void* apForm)
{
    int res = 0;
    if (apForm)
    {
        switch (_FNV_GetFormType(apForm))
        {
        case 0x15:
            res = 1;
            break;
        case 0x19:
            res = 3;
            break;
        case 0x1b:
            res = 5;
            break;
        case 0x1c:
            res = 6;
            break;
        case 0x1e:
            res = 8;
            break;
        case 0x1f:
        case 0x32:
        case 0x67:
            res = 9;
            break;
        case 0x26:
            res = 0xa;
            break;
        case 0x27:
            res = 0xb;
            break;
        case 0x2a:
            res = 0xe;
            break;
        case 0x2b:
            res = 0xf;
            break;
        case 0x2e:
            res = 0x10;
            break;
        case 0x2f: {
            DummyForm3C* pAlchemyForm = (DummyForm3C*)apForm;
            if (pAlchemyForm->sub.v1())
                res = 0x12;
            else
                res = 0x11;
            break;
        }
        case 0x1d: {
            DummyForm3C* pIngredientForm = (DummyForm3C*)apForm;
            if (pIngredientForm->sub.v1())
                res = 0x12;
            else
                res = 7;
            break;
        }
        case 0x1a:
            res = 4;
            break;
        case 0x18:
            res = 2;
            break;
        case 0x28: {
            res = 0xc;
            TESObjectWEAP* pWeapon = (TESObjectWEAP*)apForm;
            if (pWeapon)
            {
                if (TESObjectWEAP_IsMeleeWeapon(pWeapon))
                    res = 0x16;
                else if (pWeapon->IsRangedWeapon())
                    res = 0x17;
            }
            break;
        }
        case 0x29:
            res = 0xd;
            break;
        case 0x6c:
        case 0x73:
        case 0x74:
            res = 9;
            break;
        case 0x14:
            res = 0x18;
            break;
        }
    }
    return res;
}

struct FUN_0067a380_shell : public TESPackage
{
    bool TESPackage_GetSelectiveFalloutBehavior();
};

// @fnv 0x0067a380
// src: XBOX_PDB 0x0067a380
// pdb: TESPackage::GetObjectTypeName | Package.obj | debug, object-file run extension, low
bool FUN_0067a380_shell::TESPackage_GetSelectiveFalloutBehavior()
{
    return (*(unsigned int*)((char*)this + 0x1c) & 0x1000) ? true : false;
}

struct FUN_0067a3a0_shell : public TESPackage
{
    void TESPackage_SetSelectiveFalloutBehavior(bool);
};

// Sets or clears bit 0x1000 in the flags field at offset 0x1c according to enabled.
// @fnv 0x0067a3a0
// src: XBOX_PDB 0x0067a3a0
void FUN_0067a3a0_shell::TESPackage_SetSelectiveFalloutBehavior(bool enabled)
{
    enabled ? *(unsigned int*)((char*)this + 0x1c) |= 0x1000 : *(unsigned int*)((char*)this + 0x1c) &= ~0x1000;
}


// @fnv 0x0067a3f0
bool TESPackage::HasFlag400000()
{
    return (PackData & 0x400000) ? true : false;
}

struct FUN_0067a460_shell : public TESPackage
{
    bool TESPackage_GetDrawWeaponFlag();
};

// @fnv 0x0067a460
// src: XBOX_PDB 0x0067a460
bool FUN_0067a460_shell::TESPackage_GetDrawWeaponFlag()
{
    return (*(unsigned int*)((char*)this + 0x1c) & 0x800000) ? true : false;
}


// @fnv 0x0067a480
// src: XBOX_PDB 0x0067a480
bool TESPackage::GetAlwaysRun()
{
    return (PackData & 0x2000) ? true : false;
}

struct FUN_0067a4f0_shell : public TESPackage
{
    bool TESPackage_GetAlwaysSneak();
};

// @fnv 0x0067a4f0
// src: XBOX_PDB 0x0067a4f0
bool FUN_0067a4f0_shell::TESPackage_GetAlwaysSneak()
{
    return (*(unsigned int*)((char*)this + 0x1c) & 0x20000) ? true : false;
}

struct FUN_0067a690_shell : public TESPackage
{
    bool HasFlag100000();
};

// @fnv 0x0067a690
bool FUN_0067a690_shell::HasFlag100000()
{
    return (*(unsigned int*)((char*)this + 0x1c) & 0x100000) ? true : false;
}

struct FUN_0067a700_shell : public TESPackage
{
    bool TESPackage_GetContinueDuringCombat();
};

// @fnv 0x0067a700
// src: XBOX_PDB 0x0067a700
bool FUN_0067a700_shell::TESPackage_GetContinueDuringCombat()
{
    return (*(unsigned int*)((char*)this + 0x1c) & 0x4000000) ? true : false;
}

struct FUN_0067a720_shell : public TESPackage
{
    void SetFlag4000000(bool);
};

// @fnv 0x0067a720
void FUN_0067a720_shell::SetFlag4000000(bool abVal)
{
    abVal ? *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x1c) |= 0x4000000
          : *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x1c) &= ~0x4000000;
}


// @fnv 0x0067a770
bool TESPackage::IsNotFlag8000000()
{
    return (PackData & 0x8000000) ? false : true;
}

struct FUN_0067a850_shell : public TESPackage
{
    bool TESPackage_GetFOEnableHellosToPlayer();
};

// @fnv 0x0067a850
// src: COMMUNITY 0x0067a850
bool FUN_0067a850_shell::TESPackage_GetFOEnableHellosToPlayer()
{
    return (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x22) & 1) ? true : false;
}

struct FUN_0067a8d0_shell : public TESPackage
{
    bool TESPackage_GetFOEnableRandomConversations();
};

// @fnv 0x0067a8d0
// src: COMMUNITY 0x0067a8d0
bool FUN_0067a8d0_shell::TESPackage_GetFOEnableRandomConversations()
{
    return (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x22) & 2) ? true : false;
}

struct FUN_0067a950_shell : public TESPackage
{
    bool TESPackage_GetFOEnableObserveCombatBehavior();
};

// @fnv 0x0067a950
// src: COMMUNITY 0x0067a950
bool FUN_0067a950_shell::TESPackage_GetFOEnableObserveCombatBehavior()
{
    return (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x22) & 4) ? true : false;
}

struct FUN_0067aa50_shell : public TESPackage
{
    bool TESPackage_GetFOEnableReactionToPlayerActions();
};

// @fnv 0x0067aa50
// src: COMMUNITY 0x0067aa50
bool FUN_0067aa50_shell::TESPackage_GetFOEnableReactionToPlayerActions()
{
    return (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x22) & 0x10) ? true : false;
}

struct FUN_0067aad0_shell : public TESPackage
{
    bool TESPackage_GetFOEnableFriendlyFireComments();
};

// @fnv 0x0067aad0
// src: COMMUNITY 0x0067aad0
bool FUN_0067aad0_shell::TESPackage_GetFOEnableFriendlyFireComments()
{
    return (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x22) & 0x20) ? true : false;
}

struct FUN_0067ab50_shell : public TESPackage
{
    bool HasFlag40();
};

// @fnv 0x0067ab50
bool FUN_0067ab50_shell::HasFlag40()
{
    return (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x22) & 0x40) ? true : false;
}

// @fnv 0x0067abd0
unsigned char __fastcall IsPackageFlag80Set(TESPackage* pThis)
{
    return (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pThis) + 0x22) & 0x80) != 0;
}

struct FUN_0067ac50_shell : public TESPackage
{
    bool TESPackage_GetFOEnableAvoidRadiationBehavior();
};

// @fnv 0x0067ac50
// src: XBOX_PDB 0x0067ac50
bool FUN_0067ac50_shell::TESPackage_GetFOEnableAvoidRadiationBehavior()
{
    return (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x22) & 0x100) ? true : false;
}

struct BGSSaveFormBuffer;
struct Crime;


// pdb: class Date, size 0x4 (here 0x1), 2 members
struct Date
{
    ~Date();
};

struct PackedByteIntRecord
{
    void* Endian();
};
struct FUN_00670b30
{
    ~FUN_00670b30();
};
struct FUN_00670b60
{
    ~FUN_00670b60();
};
struct FUN_00670a50_VObj
{
    virtual ~FUN_00670a50_VObj();
};
// @fnv 0x00670a50
// pdb: TESPackage::ClearData | Package.obj | retail, vtable slot, high
void TESPackage::DestroyPackage()
{
    delete reinterpret_cast<FUN_00670b30*>(pPackLoc);
    delete reinterpret_cast<Date*>(pPackTarg);
    delete reinterpret_cast<FUN_00670b60*>(pIdleCollection);
    delete reinterpret_cast<FUN_00670a50_VObj*>(pPackData);
    ((PerkEntryConditionSet*)((PackedByteIntRecord*)this)->Endian())->InitializeConditionItems();
    ((Date*)this)->Date::~Date();
}

void __cdecl Deallocate(void*);
namespace p07 {
struct DtorStandIn
{
    void FUN_0083dec0();
};
struct DelStandIn
{
    void* FUN_00670b30(unsigned int flags);
};
// Runs the destructor on this object, frees it when flags has bit 0 set, and returns this.
// @fnv 0x00670b30
// pdb: PackageLocation::`scalar deleting destructor' | Package.obj | debug, call graph, high
void* DelStandIn::FUN_00670b30(unsigned int flags)
{
    ((DtorStandIn*)this)->FUN_0083dec0();
    if (flags & 1)
        Deallocate(this);
    return this;
}
}


struct FUN_006801a0_shell
{
    void PackageTarget_Copy(PackageTargetRecord*);
};

// @fnv 0x00672fc0
// src: XBOX_PDB 0x00672fc0
// pdb: TESPackage::SetPackageTarget | Package.obj | retail, upstream name already matches, high
// pdb params: apPackTarg
void TESPackage::SetPackageTarget(PackageTargetRecord* apPackTarg)
{
    if (apPackTarg)
    {
        if (!*(PackageTargetRecord**)((char*)this + 0x30))
            *(PackageTargetRecord**)((char*)this + 0x30) = new PackageTargetRecord;
        ((FUN_006801a0_shell*)*(PackageTargetRecord**)((char*)this + 0x30))->PackageTarget_Copy(apPackTarg);
    }
    else
    {
        delete *(PackageTargetRecord**)((char*)this + 0x30);
        *(PackageTargetRecord**)((char*)this + 0x30) = 0;
    }
}

class ActiveEffect;
class AlchemyItem;
struct BGSEncounterZone;
class BGSLightingTemplate;
struct BGSMusicType;
class BGSSaveFormBuffer;
class BSFile;
class BSMultiBoundNode;
class BSPortalGraph;
class CellMopp;
class EffectItem;
class ExtraDataList;
class FormRecordHeader;
class HWND__;
class InteriorData;
class IntSeenData;
struct InventoryChanges;
class MagicCaster;
class MagicItem;
class MagicProjectile;
class MagicTarget;
class NavMeshCollection;
class NiAVObject;
class NiCamera;
class NiColor;
class NiNode;
class NiPick;
class NiRenderedTexture;
class SeenData;
class SpellItem;
class TESActorBase;
class TESBoundObject;
class TESClimate;
class TESFile;
class TESGlobal;
struct TESImageSpace;
class TESObject;
class TESObjectLAND;
class TESRegionObjectBase;
struct TESWaterForm;
class TESWorldSpace;
class bhkWorld;
class hkpRigidBody;
class TESObjectSTAT;
namespace fnv_006768d0 {


struct CHUNK;
struct Crime;
struct CellRecord;
struct ExteriorData;
struct TESFileGroup;
struct ImpactSwap;
struct LoadedCellData;
struct MagicEffectCollection;



struct TESRegionList;
struct RegionPoint;
struct _D3DLOCKED_RECT;
struct BhkPickData;
struct bhkWorldM;
struct blob8
{
    char b[8];
};
struct blob12
{
    char b[12];
};
struct FUN_006768d0_shell : public TESPackage
{
    bool CheckPackageLocation(MobileObject*, MobileObject*, bool, float, bool);
};

struct VT
{
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void p15();
    virtual void p16();
    virtual void p17();
    virtual void p18();
    virtual void p19();
    virtual void p20();
    virtual void p21();
    virtual void p22();
    virtual void p23();
    virtual void p24();
    virtual void p25();
    virtual void p26();
    virtual void p27();
    virtual void p28();
    virtual void p29();
    virtual void p30();
    virtual void p31();
    virtual void p32();
    virtual void p33();
    virtual void p34();
    virtual void p35();
    virtual void p36();
    virtual void p37();
    virtual void p38();
    virtual void p39();
    virtual void p40();
    virtual void p41();
    virtual void p42();
    virtual void p43();
    virtual void p44();
    virtual void p45();
    virtual void p46();
    virtual void p47();
    virtual void p48();
    virtual void p49();
    virtual void p50();
    virtual void p51();
    virtual void p52();
    virtual void p53();
    virtual void p54();
    virtual void p55();
    virtual void p56();
    virtual void p57();
    virtual void p58();
    virtual void p59();
    virtual void p60();
    virtual void p61();
    virtual void p62();
    virtual void p63();
    virtual bool IsActor();
    virtual void p65();
    virtual void p66();
    virtual void p67();
    virtual void p68();
    virtual void p69();
    virtual void p70();
    virtual void p71();
    virtual void p72();
    virtual void p73();
    virtual void p74();
    virtual void p75();
    virtual void p76();
    virtual void p77();
    virtual void p78();
    virtual void p79();
    virtual void p80();
    virtual void p81();
    virtual void p82();
    virtual void p83();
    virtual void p84();
    virtual void p85();
    virtual void p86();
    virtual void p87();
    virtual void p88();
    virtual void p89();
    virtual void p90();
    virtual void p91();
    virtual void p92();
    virtual void p93();
    virtual void p94();
    virtual void p95();
    virtual void p96();
    virtual void p97();
    virtual void p98();
    virtual void p99();
    virtual void p100();
    virtual void p101();
    virtual void p102();
    virtual void p103();
    virtual void p104();
    virtual void p105();
    virtual void p106();
    virtual void p107();
    virtual void p108();
    virtual void p109();
    virtual void p110();
    virtual void p111();
    virtual void p112();
    virtual void p113();
    virtual void p114();
    virtual void p115();
    virtual void p116();
    virtual void p117();
    virtual void p118();
    virtual void p119();
    virtual void p120();
    virtual void p121();
    virtual void p122();
    virtual void p123();
    virtual void p124();
    virtual NiPoint3* f1f4();
    virtual void p126();
    virtual void p127();
    virtual void p128();
    virtual void p129();
    virtual void p130();
    virtual void p131();
    virtual void p132();
    virtual int f214();
    virtual void p134();
    virtual void p135();
    virtual void p136();
    virtual void p137();
    virtual void p138();
    virtual void p139();
    virtual void p140();
    virtual void p141();
    virtual void p142();
    virtual void p143();
    virtual void p144();
    virtual void p145();
    virtual void p146();
    virtual void p147();
    virtual void p148();
    virtual void p149();
    virtual void p150();
    virtual void p151();
    virtual void p152();
    virtual void p153();
    virtual void p154();
    virtual void p155();
    virtual void p156();
    virtual void p157();
    virtual void p158();
    virtual void p159();
    virtual void p160();
    virtual void p161();
    virtual void p162();
    virtual void p163();
    virtual bool f290();
    virtual void p165();
    virtual void p166();
    virtual void p167();
    virtual void p168();
    virtual void p169();
    virtual void p170();
    virtual void p171();
    virtual void p172();
    virtual void p173();
    virtual void p174();
    virtual void p175();
    virtual void p176();
    virtual void p177();
    virtual void p178();
    virtual bool f2cc(NiPoint3*, float, bool, bool);
    virtual void p180();
    virtual void p181();
    virtual void p182();
    virtual void p183();
    virtual void p184();
    virtual void p185();
    virtual void p186();
    virtual void p187();
    virtual void p188();
    virtual void p189();
    virtual void p190();
    virtual void p191();
    virtual void p192();
    virtual void p193();
    virtual void p194();
    virtual void p195();
    virtual void p196();
    virtual void p197();
    virtual void p198();
    virtual void p199();
    virtual void p200();
    virtual void p201();
    virtual void p202();
    virtual void p203();
    virtual void p204();
    virtual void p205();
    virtual void p206();
    virtual void p207();
    virtual void p208();
    virtual void p209();
    virtual void p210();
    virtual void p211();
    virtual void p212();
    virtual void p213();
    virtual void p214();
    virtual void p215();
    virtual void p216();
    virtual void p217();
    virtual void p218();
    virtual void p219();
    virtual void p220();
    virtual void p221();
    virtual void p222();
    virtual void p223();
    virtual void p224();
    virtual void p225();
    virtual void p226();
    virtual void p227();
    virtual void p228();
    virtual void p229();
    virtual void p230();
    virtual void p231();
    virtual void p232();
    virtual void p233();
    virtual void p234();
    virtual void p235();
    virtual void p236();
    virtual void p237();
    virtual void p238();
    virtual void p239();
    virtual void p240();
    virtual void p241();
    virtual void p242();
    virtual void p243();
    virtual void p244();
    virtual void p245();
    virtual void p246();
    virtual void p247();
    virtual void p248();
    virtual void p249();
    virtual void p250();
    virtual void p251();
    virtual void p252();
    virtual void p253();
    virtual void p254();
    virtual void p255();
    virtual void p256();
    virtual void p257();
    virtual void p258();
    virtual void p259();
    virtual void p260();
    virtual void p261();
    virtual void p262();
    virtual void p263();
    virtual void p264();
    virtual void p265();
    virtual void p266();
    virtual void p267();
    virtual void p268();
    virtual void p269();
    virtual void p270();
    virtual void p271();
    virtual void p272();
    virtual void p273();
    virtual void p274();
    virtual void p275();
    virtual void p276();
    virtual void p277();
    virtual void p278();
    virtual void p279();
    virtual void p280();
    virtual void p281();
    virtual void p282();
    virtual void p283();
    virtual void p284();
    virtual void p285();
    virtual void p286();
    virtual void p287();
    virtual void p288();
    virtual void p289();
    virtual void p290();
    virtual void p291();
    virtual void p292();
    virtual void p293();
    virtual void p294();
    virtual void p295();
    virtual void p296();
    virtual void p297();
    virtual void p298();
    virtual void p299();
    virtual void p300();
    virtual void p301();
    virtual void p302();
    virtual void p303();
    virtual void p304();
    virtual void p305();
    virtual void p306();
    virtual void p307();
    virtual void p308();
    virtual NiPoint3* f4d4();
};

struct LocationDescriptor
{
    unsigned int PackageLocation_GetRadius();
    bool LookupAndStore(MobileObject*, MobileObject*, bool*);
};
struct BoundHolder
{
    int GetBoundingRadius();
};

extern Setting g_011cde98;
TESObjectSTAT* __fastcall _FNV_GetObjectReference(TESObjectREFR*);
int __fastcall _FNV_GetFormType(TESForm*);
extern TESObjectSTAT* DAT_011ca244;
extern TESObjectSTAT* DAT_011ca248;

struct Proc_S
{
    void* GetNext();
};

struct RefH
{
    bool TESObjectREFR_IsFurniture();
};
struct PathingPoint
{
    float GetDistance();
};
struct TESObjectREFR_H
{
    float GetBoundingRadius();
    TESWorldSpace* GetParentWorldSpace();
    TESObjectCELL* GetTarget();
};
extern double _gModifierZero;
extern double g_d100;
// The point is initialized from the shared return-by-value method at its first use.
struct Frame
{
    Actor* apActor;
    int m_iSearchRadius;
    char pad0_0;
    char pad0_1;
    bool bsamespace;
    bool bGoodPt;
    TESObjectREFR* pRef;
    TESObjectCELL* pactorintcell;
    char pad1_0;
    char pad1_1;
    char pad1_2;
    bool btriggered;
    TESObjectCELL* plocintcell;
    char pad2_0;
    char pad2_1;
    char pad2_2;
    bool bexactpos;
    TESWorldSpace* plocworld;
    LocationDescriptor* pLoc;
};
struct FrameTail
{
    TESWorldSpace* pactorworld;
    char pad3_0;
    char pad3_1;
    char pad3_2;
    bool boverride;
};
} // namespace fnv_006768d0

// TESPackage vtable 0x0106847c, slot 79, points to 0x006768d0.
// @fnv 0x006768d0
// pdb: TESPackage::IsActorAtLocation | Package.obj | retail, vtable slot, high
// pdb params: apMobileObject, bignoredistance, afExtraRadius, bInfurniture
// pdb locals: apActor, iRadius, bsamespace, boverride, pRef, pactorintcell, btriggered, plocintcell, bGoodPt, plocworld, pLoc, loccoord, pactorworld, bexactpos, pFurniture, pact, ffudge, dist
bool TESPackage::IsActorWithinPackageRadius(Actor* apMobileObject, bool bignoredistance, float afExtraRadius,
                                          bool bInfurniture)
{
    using namespace fnv_006768d0;
    FrameTail locationContext;
    Frame frame;

    if (!apMobileObject)
        return false;
    frame.apActor = 0;
    if (((VT*)apMobileObject)->IsActor())
        frame.apActor = (Actor*)apMobileObject;
    if (!bInfurniture && frame.apActor)
    {
        if (((VT*)frame.apActor)->f214() == 4 || ((VT*)frame.apActor)->f214() == 9)
            bInfurniture = true;
    }
    frame.pLoc = (fnv_006768d0::LocationDescriptor*)((Script*)this)->GetText();
    if (frame.pLoc && ((fnv_006768d0::BoundHolder*)frame.pLoc)->GetBoundingRadius() == 3 && !((VT*)apMobileObject)->f290())
        return true;
    frame.plocworld = (::TESWorldSpace*)this->GetPackageWorldSpace(apMobileObject);
    frame.plocintcell = this->GetPackageLocationCell(apMobileObject);
    if (frame.plocintcell && !frame.plocintcell->IsInterior())
        frame.plocintcell = 0;
    locationContext.pactorworld = ((TESObjectREFR_H*)apMobileObject)->GetParentWorldSpace();
    frame.pactorintcell = ((TESObjectREFR_H*)apMobileObject)->GetTarget();
    if (frame.pactorintcell && !frame.pactorintcell->IsInterior())
        frame.pactorintcell = 0;
    frame.bsamespace = false;
    if (frame.pactorintcell || frame.plocintcell)
    {
        if (frame.pactorintcell == frame.plocintcell)
        {
            frame.bsamespace = true;
            if (frame.pLoc && ((fnv_006768d0::BoundHolder*)frame.pLoc)->GetBoundingRadius() == 1)
                return true;
        }
    }
    else if (locationContext.pactorworld == frame.plocworld)
    {
        frame.bsamespace = true;
    }
    if (!frame.bsamespace)
        return false;
    frame.btriggered = false;
    if (frame.pLoc && (double)frame.pLoc->PackageLocation_GetRadius() == _gModifierZero)
    {
        if (frame.pLoc->LookupAndStore(apMobileObject, apMobileObject, &frame.btriggered))
            return frame.btriggered;
    }
    frame.m_iSearchRadius = this->FUN_00676280(apMobileObject);
    if (bignoredistance)
    {
        frame.m_iSearchRadius = 0;
    }
    else if (afExtraRadius != -1.0)
    {
        frame.m_iSearchRadius += (int)afExtraRadius;
    }
    if (frame.m_iSearchRadius > 0)
        bInfurniture = false;
    locationContext.boverride = false;
    NiPoint3 loccoord = this->GetPackageLocationPosition((MobileObject*)frame.apActor);
    frame.pRef = 0;
    if (frame.pLoc)
        frame.pRef = this->GetLocationReference_00676140(apMobileObject);
    if (frame.m_iSearchRadius == 0 && frame.pLoc)
    {
        if (frame.pRef)
        {
            ::TESObjectSTAT* pBase;
            pBase = 0;
            if (((RefH*)frame.pRef)->TESObjectREFR_IsFurniture())
                pBase = _FNV_GetObjectReference(frame.pRef);
            if (pBase && ((TES*)apMobileObject)->GetLogDate() && ((VT*)((TES*)apMobileObject)->GetLogDate())->f4d4())
            {
                if (!((Proc_S*)((TES*)apMobileObject)->GetLogDate())->GetNext())
                    loccoord = *((VT*)((TES*)apMobileObject)->GetLogDate())->f4d4();
                frame.m_iSearchRadius = 20;
                locationContext.boverride = true;
            }
            else if (_FNV_GetObjectReference(frame.pRef) == DAT_011ca248 ||
                     _FNV_GetObjectReference(frame.pRef) == DAT_011ca244)
            {
                frame.m_iSearchRadius = 20;
                locationContext.boverride = true;
            }
            else if (((VT*)frame.pRef)->IsActor())
            {
                Actor* pact;
                pact = (Actor*)frame.pRef;
                if (((VT*)pact)->f214() == 9)
                {
                    frame.m_iSearchRadius = 90;
                    locationContext.boverride = true;
                }
                else
                {
                    frame.m_iSearchRadius = (int)((TESObjectREFR_H*)frame.pRef)->GetBoundingRadius() + 20;
                }
            }
            else
            {
                float ffudge;
                ffudge = 20.0f;
                switch (fnv_006768d0::_FNV_GetFormType((TESForm*)_FNV_GetObjectReference(frame.pRef)))
                {
                case 0x15:
                case 0x1b:
                case 0x20:
                case 0x21:
                    ffudge = 0.0f;
                    break;
                }
                frame.m_iSearchRadius = (int)((TESObjectREFR_H*)frame.pRef)->GetBoundingRadius() + (int)ffudge;
                if (frame.m_iSearchRadius < 0)
                    frame.m_iSearchRadius = 0;
            }
        }
        else if (((fnv_006768d0::BoundHolder*)frame.pLoc)->GetBoundingRadius() == 3)
        {
            locationContext.boverride = true;
            frame.m_iSearchRadius = 10;
        }
    }
    if (this->FUN_00676280(apMobileObject) <= 0x14 && frame.pRef)
    {
        if (_FNV_GetObjectReference(frame.pRef) == DAT_011ca248 || _FNV_GetObjectReference(frame.pRef) == DAT_011ca244)
            locationContext.boverride = true;
    }
    if (frame.m_iSearchRadius == 0)
        frame.m_iSearchRadius = *g_011cde98.Int();
    frame.bexactpos = false;
    frame.bGoodPt = false;
    if (bInfurniture && frame.pRef && ((RefH*)frame.pRef)->TESObjectREFR_IsFurniture() && ((TES*)apMobileObject)->GetLogDate() &&
        ((VT*)((TES*)apMobileObject)->GetLogDate())->f4d4())
    {
        NiPoint3 dist = loccoord - *((VT*)frame.apActor)->f1f4();
        if ((((PathingPoint*)&dist)->GetDistance() < g_d100 && ((VT*)apMobileObject)->f214() == 4) ||
            ((VT*)apMobileObject)->f214() == 9)
            frame.bexactpos = true;
    }
    else
    {
        if (((VT*)apMobileObject)->f2cc(&loccoord, (float)frame.m_iSearchRadius, !locationContext.boverride, true) &&
            !frame.bGoodPt)
            frame.bexactpos = true;
    }
    return frame.bexactpos;
}


class BGSSaveFormBuffer;
namespace fnv_006777b0 {

struct LocationDescriptor
{
    int GetLocType();
    void SetLocationType(int);
    void SetRadius(unsigned int);
    TESObjectREFR* GetLocationReference();
    TESObjectCELL* GetLocationCellReference();
    TESForm* GetLocationObject();  // 0x0067f430
    int GetObjectType();          // 0x0067f480
    int GetSearchRadius();
    void SetLocRef(TESObjectREFR*);
    void SetLocCell(TESObjectCELL*);
    void SetLocObject(TESForm*);
    void SetLocObjectType(int);
    void Copy(LocationDescriptor*, bool);
    bool Compare(LocationDescriptor*);
    void Save(int);
    void InitItem(TESForm*);
    bool IsLocationGeneric();
    bool GetIsValidLocation(TESForm*);
    bool IsRadiusNonZero();
    TESObjectREFR* ResolveLocationReference(MobileObject*);
    bool IsRefAtLocationTrigger(MobileObject*, TESObjectREFR*, bool*);
    unsigned short GetSaveSize();
    void SaveGame(BGSSaveFormBuffer*);
    void SaveGame();
    void LoadGame(BGSLoadFormBuffer*);
    void LoadGame();
    void InitLoadGame(BGSLoadFormBuffer*);
    void InitLoadGame();
    unsigned int GetRadius();
    void* __vecDelDtor(unsigned int);
    char m_ucLocationType;
    char _pad_1[3];
    unsigned int m_pLocationData;
    int eObjType;
};
typedef char _sizecheck_PackageLocation[sizeof(LocationDescriptor) == 12 ? 1 : -1];
struct FUN_006777b0_shell : public TESPackage
{
    void ComputePackageFlags(TESObjectREFR*);
};

int __fastcall _FNV_GetFormType(TESForm*);
TESForm* __fastcall _FNV_GetObjectReference(TESObjectREFR*);
struct BoundHolder
{
    int GetBoundingRadius();
};
// BGSTerrainManagerView: unit-local view (declares only what 0x006777b0 calls), not the shared BGSTerrainManager; renamed so no local type keeps the shared name
struct BGSTerrainManagerView
{
    bool FUN_00454b70();
};



struct TESPackageVt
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
    virtual const char* GetEditorID();
};
const char* __cdecl PrepareScriptMessage(const char*, bool);
int __cdecl sprintf(char*, const char*, ...);

// @fnv 0x006777b0
// pdb: TESPackage::CalculateProcedureType | Package.obj | retail, string-set bridge, high
// pdb params: apLinkedRef
// pdb locals: bflag, etype, ploc, message
void FUN_006777b0_shell::ComputePackageFlags(TESObjectREFR* apLinkedRef)
{
    switch (GetPackType())
    {
    case 5:
        ePROCEDURE_TYPE = 1;
        break;
    case 6:
        ePROCEDURE_TYPE = 0;
        break;
    case 0:
        if (!GetTarget())
        {
            if (pPackLoc && ((BGSTerrainManagerView*)pPackLoc)->FUN_00454b70())
                ePROCEDURE_TYPE = 1;
            else
                ePROCEDURE_TYPE = 0;
        }
        else
        {
            bool bHasResultObj = false;
            if (GetTarget() && (GetTarget()->GetReferenceTarget() || GetTarget()->GetTargetForm() ||
                                GetTarget()->GetTargetObjectType()))
            {
                int etype = GetTarget()->GetTargetKind();
                switch (etype)
                {
                case 0:
                    switch (fnv_006777b0::_FNV_GetFormType(_FNV_GetObjectReference(GetTarget()->GetReferenceTarget())))
                    {
                    case 0x2a:
                        ePROCEDURE_TYPE = 0x16;
                        return;
                        break;
                    case 0x15:
                    case 0x1b:
                    case 0x1c:
                    case 0x20:
                    case 0x21:
                    case 0x25:
                    case 0x26:
                    case 0x27:
                    case 0x2b:
                        bHasResultObj = true;
                    }
                    break;
                case 3:
                    if (apLinkedRef)
                    {
                        switch (fnv_006777b0::_FNV_GetFormType(_FNV_GetObjectReference(apLinkedRef)))
                        {
                        case 0x2a:
                            ePROCEDURE_TYPE = 0x16;
                            return;
                            break;
                        case 0x15:
                        case 0x1b:
                        case 0x1c:
                        case 0x20:
                        case 0x21:
                        case 0x25:
                        case 0x26:
                        case 0x27:
                        case 0x2b:
                            bHasResultObj = true;
                        }
                    }
                    break;
                case 1:
                    switch (fnv_006777b0::_FNV_GetFormType(GetTarget()->GetTargetForm()))
                    {
                    case 0x2a:
                        ePROCEDURE_TYPE = 0x16;
                        return;
                        break;
                    case 0x15:
                    case 0x1c:
                    case 0x20:
                    case 0x21:
                    case 0x25:
                    case 0x26:
                    case 0x27:
                    case 0x2b:
                        bHasResultObj = true;
                        break;
                    default:
                        ePROCEDURE_TYPE = 0x1a;
                        return;
                    }
                    break;
                case 2:
                    switch (GetTarget()->GetTargetObjectType())
                    {
                    case 0xe:
                        ePROCEDURE_TYPE = 0x16;
                        return;
                        break;
                    case 1:
                    case 6:
                    case 10:
                    case 11:
                    case 0xf:
                        bHasResultObj = true;
                        break;
                    default:
                        ePROCEDURE_TYPE = 0x1a;
                        return;
                    }
                }
                if (bHasResultObj)
                    ePROCEDURE_TYPE = 2;
                else
                    ePROCEDURE_TYPE = 3;
            }
        }
        break;
    case 3:
        ePROCEDURE_TYPE = 5;
        break;
    case 4:
        ePROCEDURE_TYPE = 4;
        break;
    case 1:
        if (GetTarget())
        {
            LocationDescriptor* ploc = reinterpret_cast<LocationDescriptor*>(TESPackage::GetPackageSecondLocation());
            if (ploc && (((BoundHolder*)ploc)->GetBoundingRadius() == 6 || ploc->GetLocationReference() ||
                         ploc->GetLocationObject() || ploc->GetObjectType()))
                ePROCEDURE_TYPE = 7;
            else
                ePROCEDURE_TYPE = 0x2d;
        }
        else
            ePROCEDURE_TYPE = 0xffffffff;
        break;
    case 15:
        ePROCEDURE_TYPE = 0xa;
        break;
    case 2: {
        bool bHasResultObj = false;
        if (GetTarget())
        {
            int etype = GetTarget()->GetTargetKind();
            switch (etype)
            {
            case 0:
                if (GetTarget()->GetReferenceTarget() && _FNV_GetObjectReference(GetTarget()->GetReferenceTarget()) &&
                    (fnv_006777b0::_FNV_GetFormType(_FNV_GetObjectReference(GetTarget()->GetReferenceTarget())) == 0x2a ||
                     fnv_006777b0::_FNV_GetFormType(_FNV_GetObjectReference(GetTarget()->GetReferenceTarget())) == 0x2b))
                    bHasResultObj = true;
                break;
            case 3:
                if (apLinkedRef && _FNV_GetObjectReference(apLinkedRef) &&
                    (fnv_006777b0::_FNV_GetFormType(_FNV_GetObjectReference(apLinkedRef)) == 0x2a ||
                     fnv_006777b0::_FNV_GetFormType(_FNV_GetObjectReference(apLinkedRef)) == 0x2b))
                    bHasResultObj = true;
                break;
            case 1:
                if ((GetTarget()->GetTargetForm() &&
                     fnv_006777b0::_FNV_GetFormType(GetTarget()->GetTargetForm()) == 0x2a) ||
                    fnv_006777b0::_FNV_GetFormType(GetTarget()->GetTargetForm()) == 0x2b)
                    bHasResultObj = true;
                break;
            case 2:
                if (GetTarget()->GetTargetObjectType() == 0xe ||
                    GetTarget()->GetTargetObjectType() == 0xf)
                    bHasResultObj = true;
            }
            if (bHasResultObj)
                ePROCEDURE_TYPE = 8;
            else
                ePROCEDURE_TYPE = 9;
        }
        else
            ePROCEDURE_TYPE = 0xffffffff;
    }
    break;
    case 18:
        ePROCEDURE_TYPE = 0xc;
        break;
    case 28:
        ePROCEDURE_TYPE = 0xa;
        break;
    case 20:
        ePROCEDURE_TYPE = 0xd;
        break;
    case 21:
        ePROCEDURE_TYPE = 0xb;
        break;
    case 23:
        ePROCEDURE_TYPE = 0x14;
        break;
    case 26:
        ePROCEDURE_TYPE = 0x15;
        break;
    case 27:
        ePROCEDURE_TYPE = 0x19;
        break;
    case 7:
        ePROCEDURE_TYPE = 0x1b;
        break;
    case 8:
        ePROCEDURE_TYPE = 0x1c;
        break;
    case 16:
        ePROCEDURE_TYPE = 0x2c;
        break;
    case 9:
        ePROCEDURE_TYPE = 0x1e;
        break;
    case 29:
        ePROCEDURE_TYPE = 0x1f;
        break;
    case 22:
        ePROCEDURE_TYPE = 0x13;
        break;
    case 10:
        ePROCEDURE_TYPE = 0x20;
        break;
    case 24:
        ePROCEDURE_TYPE = 0xf;
        break;
    case 30:
        ePROCEDURE_TYPE = 0x21;
        break;
    case 31:
        ePROCEDURE_TYPE = 0x24;
        break;
    case 12:
        ePROCEDURE_TYPE = 0x25;
        break;
    case 13:
        ePROCEDURE_TYPE = 0x26;
        break;
    case 32:
        ePROCEDURE_TYPE = 0x27;
        break;
    case 33:
        ePROCEDURE_TYPE = 0x28;
        break;
    case 14:
        ePROCEDURE_TYPE = 0x29;
        break;
    case 34:
        ePROCEDURE_TYPE = 0x2a;
        break;
    case 35:
        ePROCEDURE_TYPE = 0x2b;
        break;
    case 36:
        ePROCEDURE_TYPE = 0x2e;
        break;
    default:
        ePROCEDURE_TYPE = 0xffffffff;
    }
    if (ePROCEDURE_TYPE == 0xffffffff)
    {
        char message[260];
        sprintf(message, "Package '%s' is not a valid package because it is missing necessary Target Or Location Info.",
                PrepareScriptMessage(((TESPackageVt*)this)->GetEditorID(), false));
        ePROCEDURE_TYPE = 0;
        SetPackageType(6);
    }
}
}  // namespace fnv_006777b0

struct TESFormBase
{
    TESFormBase();
    virtual ~TESFormBase();
    int pad[13];
};
struct CondS
{
    CondS();
    ~CondS();
    int pad[3];
};
struct FUN_0067da40
{
    FUN_0067da40();
    ~FUN_0067da40();
    int pad[4];
};
struct SFTX
{
    void SetFormType(int);
};
struct FUN_006707c0 : public TESFormBase
{
    DurationData m_kSchedule;
    CondS m_kConditions;
    FUN_0067da40 OnBegin;
    FUN_0067da40 OnEnd;
    FUN_0067da40 OnChange;
    unsigned int m_uiRefCount;
    FUN_006707c0();
    virtual ~FUN_006707c0();
};
// @fnv 0x006707c0
// pdb: TESPackage::TESPackage | Package.obj | retail, call graph, high
FUN_006707c0::FUN_006707c0()
{
    ((SFTX*)this)->SetFormType(0x49);
    ((TESPackage*)this)->ResetFormData();
    m_uiRefCount = 0;
}

class ActiveEffect;
class AlchemyItem;
struct BGSEncounterZone;
struct BGSMusicType;
class BGSSaveFormBuffer;
class BGSTerrainManager;
class BSPortalGraph;
class EffectItem;
class FormRecordHeader;
class HWND__;
class MagicCaster;
class MagicItem;
class MagicProjectile;
class MagicTarget;
class NiColor;
class NiNode;
class SpellItem;
class TESBoundObject;
class TESClimate;
class TESFile;
struct TESImageSpace;
class TESObject;
struct TESWaterForm;
class hkpRigidBody;
namespace fnv_00676e40 {



struct CHUNK;
struct Crime;
struct TESFileGroup;
struct ImpactSwap;
struct MagicEffectCollection;


struct GlobalVariableForm;

struct TESTerrainLODManager;


struct PointerPairData;
struct blob8
{
    char b[8];
};
struct blob12
{
    char b[12];
};
struct FUN_00676e40_shell : public TESPackage
{
    bool FUN_00676e40(MobileObject*, int);
};


struct SettingFloat
{
    float* Float();
};

// Exe 0x00676e40: unit-local Interface view; declarations and layout are preserved.
struct PackageInterfaceView
{
    static void PrintDebugMessage(char* apText);
};

namespace std {
double abs(float afValue);
}

Actor* Interface_GetTargetREFR();
int _FNV_Finite(double adValue);
int sprintf(char* apBuffer, const char* apFormat, ...);
extern PlayerCharacter* g_thePlayer;
extern TESForm* DAT_011ca244;
extern TESForm* DAT_011ca248;
extern SettingFloat originalRuntimeFloatSetting804;

class FUN_00676e40_Package : public TESPackage
{
  public:
    float GetPackageLocationRadius(MobileObject* apMobileObject, bool abSecondLoc);
    bool IsActorInPackageRadius(MobileObject* apMobileObject, int aiExtraRadius);
};

// @fnv 0x00676e40
// pdb: TESPackage::IsActorAtRefTarget | Package.obj | retail, string-set bridge, high
// pdb params: apMobileObject, aiExtraRadius
// pdb locals: apActor, iRadius, ptargworld, ptargref, bsamespace, boverride, message, dist, pactorintcell, bGoodPt, bexactpos, pactorworld, targloc, ptargintcell, pact, fdist
bool FUN_00676e40_Package::IsActorInPackageRadius(MobileObject* apMobileObject, int aiExtraRadius)
{
    Actor* apActor;
    int m_iSearchRadius;
    TESWorldSpace* ptargworld;
    TESObjectREFR* ptargref;
    bool bsamespace;
    bool boverride;
    char message[300];
    TESObjectCELL* pactorintcell;
    bool bGoodPt;
    bool bexactpos;
    TESWorldSpace* pactorworld;

    if (!apMobileObject || !apMobileObject->GetPackageTargetRef())
        return false;

    apActor = 0;
    if (apMobileObject->IsActor())
        apActor = static_cast<Actor*>(apMobileObject);
    bexactpos = false;
    ptargref = apMobileObject->GetPackageTargetRef();
    NiPoint3 targloc = *reinterpret_cast<NiPoint3*>(static_cast<const TESObjectREFR*>(ptargref)->GetPos());
    TESObjectCELL* ptargintcell;
    if (ptargref->GetExtraRadioData())
        targloc = *reinterpret_cast<NiPoint3*>(ptargref->TESObjectREFR_GetLinkedDoorTeleportPosition());
    ptargworld = ptargref->GetParentWorldSpace();
    ptargintcell = ptargref->GetParentCell();
    if (ptargintcell && !ptargintcell->IsCellInterior())
        ptargintcell = 0;
    pactorworld = apMobileObject->GetParentWorldSpace();
    pactorintcell = apMobileObject->GetParentCell();
    if (pactorintcell && !pactorintcell->IsCellInterior())
        pactorintcell = 0;

    bsamespace = false;
    if (pactorintcell || ptargintcell)
    {
        if (pactorintcell == ptargintcell)
            bsamespace = true;
    }
    else
    {
        if (pactorworld == ptargworld)
            bsamespace = true;
    }
    if (!bsamespace)
        return false;

    m_iSearchRadius = (int)GetPackageLocationRadius(apMobileObject, false);
    bGoodPt = false;
    NiPoint3 dist = targloc - *reinterpret_cast<NiPoint3*>(static_cast<const MobileObject*>(apMobileObject)->GetPos());

    if (ptargref->TESObjectREFR_IsFurniture() && apMobileObject->GetCurrentProcess() &&
        reinterpret_cast<NiPoint3*>(apMobileObject->GetCurrentProcess()->GetFurnitureMarkerData()))
    {
        if (!apMobileObject->GetCurrentProcess()->FUN_0045cd60())
            targloc = *reinterpret_cast<NiPoint3*>(apMobileObject->GetCurrentProcess()->GetFurnitureMarkerData());
        m_iSearchRadius = 10;
        bexactpos = true;
    }
    else if (ptargref->GetBaseObject()->GetFormType() == 48)
    {
        m_iSearchRadius = 10;
        bexactpos = true;
    }
    else if (m_iSearchRadius <= 20 && ptargref->IsActor() && ptargref != reinterpret_cast<TESObjectREFR*>(g_thePlayer))
    {
        Actor* pact = static_cast<Actor*>(ptargref);
        if (pact->GetSitSleepState() == 9)
        {
            m_iSearchRadius = 90;
            bexactpos = true;
        }
        else if (apMobileObject->GetSitSleepState() == 4)
        {
            m_iSearchRadius = 200;
            bexactpos = true;
        }
        else if (m_iSearchRadius <= 20)
        {
            m_iSearchRadius = (int)ptargref->GetBoundingRadius() + 20;
        }
    }
    else if (ptargref->GetBaseObject() == DAT_011ca248 || ptargref->GetBaseObject() == DAT_011ca244)
    {
        m_iSearchRadius = 20;
        bexactpos = true;
    }

    m_iSearchRadius += aiExtraRadius;
    if (std::abs(dist.z) < *originalRuntimeFloatSetting804.Float())
        dist.z = 0.0f;

    boverride = false;
    if (apMobileObject->IsWithinDistance(&targloc, (float)m_iSearchRadius, !bexactpos, false) && !boverride)
        bGoodPt = true;

    if (ptargref && ptargref->TESObjectREFR_IsFurniture() && apMobileObject->GetCurrentProcess() &&
        reinterpret_cast<NiPoint3*>(apMobileObject->GetCurrentProcess()->GetFurnitureMarkerData()))
    {
        NiPoint3 dist = targloc - *reinterpret_cast<NiPoint3*>(static_cast<const MobileObject*>(apMobileObject)->GetPos());
        if ((dist.NiPoint3_XYLength() < 100.0 && apActor->GetSitSleepState() == 4) || apActor->GetSitSleepState() == 9)
            bGoodPt = true;
    }

    if (Interface_GetTargetREFR() == apActor)
    {
        float fdist = dist.NiPoint3_XYLength();
        if (_FNV_Finite(fdist))
        {
            sprintf(message, "radius %d distance %.02f", m_iSearchRadius, fdist);
            PackageInterfaceView::PrintDebugMessage(message);
        }
    }

    return bGoodPt;
}
}  // namespace fnv_00676e40

class BGSSaveFormBuffer;
class TESTopic;
namespace fnv_00671e10 {

struct LocationDescriptor
{
    int GetLocType();
    void SetLocationType(int);
    void SetRadius(unsigned int);
    TESObjectREFR* GetLocationReference();
    TESObjectCELL* GetLocationCellReference();
    TESForm* GetLocationObject();
    int GetSearchRadius();
    void SetLocRef(TESObjectREFR*);
    void SetLocCell(TESObjectCELL*);
    void SetLocObject(TESForm*);
    void SetLocObjectType(int);
    void Copy(LocationDescriptor*, bool);
    bool Compare(LocationDescriptor*);
    void Save(int);
    void InitItem(TESForm*);
    bool IsLocationGeneric();
    bool GetIsValidLocation(TESForm*);
    bool IsRadiusNonZero();
    TESObjectREFR* ResolveLocationReference(MobileObject*);
    bool IsRefAtLocationTrigger(MobileObject*, TESObjectREFR*, bool*);
    unsigned short GetSaveSize();
    void SaveGame(BGSSaveFormBuffer*);
    void SaveGame();
    void LoadGame(BGSLoadFormBuffer*);
    void LoadGame();
    void InitLoadGame(BGSLoadFormBuffer*);
    void InitLoadGame();
    unsigned int GetRadius();
    void* __vecDelDtor(unsigned int);
    char m_ucLocationType;
    char _pad_1[3];
    unsigned int m_pLocationData;
    int eObjType;
};
typedef char _sizecheck_PackageLocation[sizeof(LocationDescriptor) == 12 ? 1 : -1];
struct FUN_00671e10_shell : public TESPackage
{
    void TESPackage_SetPackageSecondLocation(LocationDescriptor*);
};

// LocationDescriptor constructor / deleting destructor (missing from the prelude struct)
struct FUN_0067f030 : LocationDescriptor
{
    FUN_0067f030();
};
struct FUN_00670b30 : LocationDescriptor
{
    ~FUN_00670b30();
};

// TESDialoguePackageData
struct FUN_0067b170 : TESPackageData
{
    FUN_0067b170();
    TESTopic* pTopic;
    unsigned int uiFlags;
    LocationDescriptor* pLoc;
    unsigned int data[4];
};
// TESEatPackageData
struct FUN_0067b950 : TESPackageData
{
    FUN_0067b950();
    LocationDescriptor* pLoc;
};

// TESAmbushPackageData
struct FUN_0067acf0 : TESPackageData
{
    FUN_0067acf0();
    LocationDescriptor* pLoc;
};
// TESFollowPackageData
struct FUN_0067bfd0 : TESPackageData
{
    FUN_0067bfd0();
    LocationDescriptor* pLoc;
    float fDistance;
};
// TESUseItemPackageData
struct FUN_0067c770 : TESPackageData
{
    FUN_0067c770();
    LocationDescriptor* pLoc;
};

struct FUN_00672d10_shell
{
    TESUseWeaponPackageData* GetOrCreateUseWeaponPackageData();
};

// Sets the package location data for the package type, creating the type-specific data and copying or clearing its location.
// @fnv 0x00671e10
// src: XBOX_PDB 0x00671e10
// pdb: TESPackage::SetPackageSecondLocation | Package.obj | retail, upstream name already matches, high
// pdb params: apPackLoc
// pdb locals: pdata
void FUN_00671e10_shell::TESPackage_SetPackageSecondLocation(LocationDescriptor* apPackLoc)
{
    if (GetPackType() == 0xf || GetPackType() == 0x1c)
    {
        FUN_0067b170* pdata = 0;
        if (!pPackData)
        {
            pdata = new FUN_0067b170;
            pPackData = (TESPatrolPackageData*)pdata;
        }
        else
            pdata = (FUN_0067b170*)pPackData;
        if (!apPackLoc)
        {
            delete (FUN_00670b30*)pdata->pLoc;
            pdata->pLoc = 0;
        }
        else
        {
            if (!pdata->pLoc)
                pdata->pLoc = new FUN_0067f030;
            pdata->pLoc->Copy(apPackLoc, false);
        }
    }
    else if (GetPackType() == 3)
    {
        FUN_0067b950* pdata = 0;
        if (!pPackData)
        {
            pdata = new FUN_0067b950;
            pPackData = (TESPatrolPackageData*)pdata;
        }
        else
            pdata = (FUN_0067b950*)pPackData;
        if (!apPackLoc)
        {
            delete (FUN_00670b30*)pdata->pLoc;
            pdata->pLoc = 0;
        }
        else
        {
            if (!pdata->pLoc)
                pdata->pLoc = new FUN_0067f030;
            pdata->pLoc->Copy(apPackLoc, false);
        }
    }
    else if (GetPackType() == 2)
    {
        TESEscortPackageData* pdata = 0;
        if (!pPackData)
        {
            pdata = new TESEscortPackageData;
            pPackData = (TESPatrolPackageData*)pdata;
        }
        else
            pdata = (TESEscortPackageData*)pPackData;
        if (!apPackLoc)
        {
            delete (FUN_00670b30*)pdata->pSearchLocation;
            pdata->pSearchLocation = 0;
        }
        else
        {
            if (!pdata->pSearchLocation)
                pdata->pSearchLocation = reinterpret_cast<::LocationDescriptor*>(new FUN_0067f030);
            reinterpret_cast<LocationDescriptor*>(pdata->pSearchLocation)->Copy(apPackLoc, false);
        }
    }
    else if (GetPackType() == 9)
    {
        FUN_0067acf0* pdata = 0;
        if (!pPackData)
        {
            pdata = new FUN_0067acf0;
            pPackData = (TESPatrolPackageData*)pdata;
        }
        else
            pdata = (FUN_0067acf0*)pPackData;
        if (!apPackLoc)
        {
            delete (FUN_00670b30*)pdata->pLoc;
            pdata->pLoc = 0;
        }
        else
        {
            if (!pdata->pLoc)
                pdata->pLoc = new FUN_0067f030;
            pdata->pLoc->Copy(apPackLoc, false);
        }
    }
    else if (GetPackType() == 1)
    {
        FUN_0067bfd0* pdata = 0;
        if (!pPackData)
        {
            pdata = new FUN_0067bfd0;
            pPackData = (TESPatrolPackageData*)pdata;
        }
        else
            pdata = (FUN_0067bfd0*)pPackData;
        if (!apPackLoc)
        {
            delete (FUN_00670b30*)pdata->pLoc;
            pdata->pLoc = 0;
        }
        else
        {
            if (!pdata->pLoc)
                pdata->pLoc = new FUN_0067f030;
            pdata->pLoc->Copy(apPackLoc, false);
        }
    }
    else if (GetPackType() == 8)
    {
        FUN_0067c770* pdata = 0;
        if (!pPackData)
        {
            pdata = new FUN_0067c770;
            pPackData = (TESPatrolPackageData*)pdata;
        }
        else
            pdata = (FUN_0067c770*)pPackData;
        if (!apPackLoc)
        {
            delete (FUN_00670b30*)pdata->pLoc;
            pdata->pLoc = 0;
        }
        else
        {
            if (!pdata->pLoc)
                pdata->pLoc = new FUN_0067f030;
            pdata->pLoc->Copy(apPackLoc, false);
        }
    }
    else if (GetPackType() == 0x10)
    {
        TESUseWeaponPackageData* pdata = ((FUN_00672d10_shell*)this)->GetOrCreateUseWeaponPackageData();
        if (apPackLoc)
        {
            if (!pdata->pTargetLocation)
                pdata->pTargetLocation = reinterpret_cast<::LocationDescriptor*>(new FUN_0067f030);
            reinterpret_cast<LocationDescriptor*>(pdata->pTargetLocation)->Copy(apPackLoc, false);
        }
        else
        {
            delete (FUN_00670b30*)pdata->pTargetLocation;
            pdata->pTargetLocation = 0;
        }
    }
}
}  // namespace fnv_00671e10

class FUN_00675980_shell : public TESPackage
{
  public:
    TESObjectREFR* TESPackage_GetGuardData();
};

// Returns the reference stored at offset 0x28 when the package type is 0xe, otherwise returns null.
// @fnv 0x00675980
// src: COMMUNITY 0x00675980
// pdb: TESPackage::GetGuardPackageData | Package.obj | debug, object-file gap fill, medium
TESObjectREFR* FUN_00675980_shell::TESPackage_GetGuardData()
{
    if (GetPackType() == (PTYPE)0xe)
        return (TESObjectREFR*)*(unsigned int*)((char*)this + 0x28);
    return 0;
}

// @fnv 0x0067a560
// src: COMMUNITY 0x0067a560
bool __fastcall TESPackage_GetAllowsSwim(int pObject)
{
    return (*(int*)(pObject + 0x1c) & 0x40000) ? true : false;
}

struct FUN_0067a5d0_shell
{
    int _0, _4, _8, _c, _10, _14, _18;
    unsigned int flags;  // +0x1c
};

struct FUN_0067a5d0_class
{
    int _0, _4, _8, _c, _10, _14, _18;
    unsigned int flags;  // +0x1c
    bool __thiscall TESPackage_GetAllowFalls();
};

// @fnv 0x0067a5d0
// src: COMMUNITY 0x0067a5d0
bool __thiscall FUN_0067a5d0_class::TESPackage_GetAllowFalls()
{
    return (flags & 0x80000) ? true : false;
}

// @fnv 0x0067a9d0
// src: COMMUNITY 0x0067a9d0
bool __fastcall TESPackage_GetFOEnableGreetCorpseBehavior(void* pObject)
{
    return (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pObject) + 0x22) & 8) ? true : false;
}

struct TESPackageShell : TESPackage
{
    const TESUseWeaponPackageData* __thiscall TESPackage_GetUseWeaponPackageData();
};

// Returns the package data cast to TESUseWeaponPackageData when the pack type is 0x10, otherwise returns null.
// @fnv 0x006758f0
// src: XBOX_PDB 0x006758f0
// pdb: TESPackage::GetUseWeaponPackageData | Package.obj | debug, upstream name already matches, high
const TESUseWeaponPackageData* __thiscall TESPackageShell::TESPackage_GetUseWeaponPackageData()
{
    if (GetPackType() == 0x10)
        return (const TESUseWeaponPackageData*)pPackData;
    return 0;
}

// 0x00679700 loads TESPackage flags at +0x1c; the shared header lacks this legacy two-argument loader.
struct PackageFlagLoadState : TESPackage
{
    void TESForm_LoadGame(unsigned int, unsigned int);
    void ApplyFormFlags(unsigned int, unsigned int);
};

// src: XBOX_PDB 0x00484c50
void PackageFlagLoadState::TESForm_LoadGame(unsigned int, unsigned int)
{}

// @fnv 0x00679700
// pdb: TESPackage::LoadGame | Package.obj | retail, vtable slot, high
// pdb locals: istartBufferPosition, iblockSize, clocationtarget, iblockHeader, pheader, pform, icurrentBufferPosition
void PackageFlagLoadState::ApplyFormFlags(unsigned int aiFlags, unsigned int aiCurrentFlags)
{
    TESForm_LoadGame(aiFlags, aiCurrentFlags);
    if (aiFlags & 0x80000000)
        PackData |= 0x8000;
    if (aiFlags & 0x40000000)
        PackData |= 0x10000;
}


// @fnv 0x0067a410
void TESPackage::SetFlag400000(bool enabled)
{
    enabled ? PackData |= 0x400000 : PackData &= ~0x400000;
}

struct FUN_0067a510_shell
{
    unsigned int _pad0;
    unsigned int _pad1;
    unsigned int _pad2;
    unsigned int _pad3;
    unsigned int _pad4;
    unsigned int _pad5;
    unsigned int _pad6;
    unsigned int m_flags;  // +0x1c
    void SetFlag20000(bool enabled);
};

// @fnv 0x0067a510
void FUN_0067a510_shell::SetFlag20000(bool enabled)
{
    enabled ? m_flags |= 0x20000 : m_flags &= ~0x20000;
}

struct FUN_0067a580_shell
{
    int mPad[7];
    int mFlags;  // +0x1c
    void SetFlag40000(bool enabled);
};

// @fnv 0x0067a580
void FUN_0067a580_shell::SetFlag40000(bool enabled)
{
    enabled ? mFlags |= 0x40000 : mFlags &= ~0x40000;
}

struct FUN_0067a5f0_shell
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    void SetFlag80000(bool enabled);
};

// @fnv 0x0067a5f0
void FUN_0067a5f0_shell::SetFlag80000(bool enabled)
{
    enabled ? m_1c |= 0x80000 : m_1c &= ~0x80000;
}

struct FUN_0067a640_shell
{
    int m_0000;
    int m_0004;
    int m_0008;
    int m_000c;
    int m_0010;
    int m_0014;
    int m_0018;
    int m_001c;
    void SetFlag200000(bool param_2);
};

// @fnv 0x0067a640
void FUN_0067a640_shell::SetFlag200000(bool abSet)
{
    abSet ? m_001c |= 0x200000 : m_001c &= ~0x200000;
}

struct FUN_0067a6b0_shell
{
    void SetFlag100000(bool flag);
};

// @fnv 0x0067a6b0
void FUN_0067a6b0_shell::SetFlag100000(bool abSet)
{
    abSet ? *(int*)((char*)this + 0x1c) |= 0x100000 : *(int*)((char*)this + 0x1c) &= ~0x100000;
}

struct FUN_0067a7e0_shell
{
    int m_uiStandInValue;
    int m_iValueAfterStandIn;
    int m_pAuxiliaryObject;
    int m_pad3;
    int m_pad4;
    int m_pad5;
    int m_pad6;
    int m_flags;  // +0x1c
    bool IsFlag28Clear();
};

// @fnv 0x0067a7e0
bool FUN_0067a7e0_shell::IsFlag28Clear()
{
    return (m_flags & 0x10000000) ? false : true;
}

struct FUN_0067a8f0_shell
{
    void SetFlag2(bool bFlag);
};

// Sets or clears bit 2 of the 16-bit field at offset 0x22 based on bFlag.
// @fnv 0x0067a8f0
void FUN_0067a8f0_shell::SetFlag2(bool abSet)
{
    abSet ? *(unsigned short*)((char*)this + 0x22) |= 2 : *(unsigned short*)((char*)this + 0x22) &= ~2;
}

struct FUN_0067a970_shell
{
    void SetFlag4(bool value);
};

// Sets or clears bit 4 of the 16-bit field at offset 0x22 based on the value argument.
// @fnv 0x0067a970
void FUN_0067a970_shell::SetFlag4(bool abSet)
{
    abSet ? *(unsigned short*)((char*)this + 0x22) |= 4 : *(unsigned short*)((char*)this + 0x22) &= ~4;
}

struct FUN_0067a9f0_shell
{
    void SetFlag8(bool bFlag);
};

// @fnv 0x0067a9f0
void FUN_0067a9f0_shell::SetFlag8(bool abSet)
{
    abSet ? ((unsigned short*)this)[0x11] |= 8 : ((unsigned short*)this)[0x11] &= ~8;
}

struct FUN_0067aa70_shell
{
    unsigned char m_00[0x22];
    unsigned short m_22;
    void TESPackage_SetFOEnableReactionToPlayerActions(bool show);
};

// Sets or clears bit 0x10 in m_22 according to show.
// @fnv 0x0067aa70
// src: COMMUNITY 0x0067aa70
void FUN_0067aa70_shell::TESPackage_SetFOEnableReactionToPlayerActions(bool show)
{
    show ? m_22 |= 0x10 : m_22 &= ~0x10;
}

struct FUN_0067ab70_shell
{
    unsigned char mPad0[0x22];
    unsigned short mFlags;
    void TESPackage_SetFOEnableAggroRadiusBehavior(bool flag);
};

// Sets or clears bit 0x40 in mFlags according to flag.
// @fnv 0x0067ab70
// src: COMMUNITY 0x0067ab70
void FUN_0067ab70_shell::TESPackage_SetFOEnableAggroRadiusBehavior(bool abSet)
{
    abSet ? mFlags |= 0x40 : mFlags &= ~0x40;
}

class BGSSaveFormBuffer;
namespace fnv_00671d30 {

struct LocationDescriptor
{
    int GetLocType();
    void SetLocationType(int);
    void SetRadius(unsigned int);
    TESObjectREFR* GetLocationReference();
    TESObjectCELL* GetLocationCellReference();
    TESForm* GetLocationObject();
    int GetSearchRadius();
    void SetLocRef(TESObjectREFR*);
    void SetLocCell(TESObjectCELL*);
    void SetLocObject(TESForm*);
    void SetLocObjectType(int);
    void Copy(LocationDescriptor*, bool);
    bool Compare(LocationDescriptor*);
    void Save(int);
    void InitItem(TESForm*);
    bool IsLocationGeneric();
    bool GetIsValidLocation(TESForm*);
    bool IsRadiusNonZero();
    TESObjectREFR* ResolveLocationReference(MobileObject*);
    bool IsRefAtLocationTrigger(MobileObject*, TESObjectREFR*, bool*);
    unsigned short GetSaveSize();
    void SaveGame(BGSSaveFormBuffer*);
    void SaveGame();
    void LoadGame(BGSLoadFormBuffer*);
    void LoadGame();
    void InitLoadGame(BGSLoadFormBuffer*);
    void InitLoadGame();
    unsigned int GetRadius();
    void* __vecDelDtor(unsigned int);
    char m_ucLocationType;
    char _pad_1[3];
    unsigned int m_pLocationData;
    int eObjType;
};
typedef char _sizecheck_PackageLocation[sizeof(LocationDescriptor) == 12 ? 1 : -1];

void* __cdecl operator new(unsigned int);

struct FUN_00670b30 : LocationDescriptor
{
    FUN_00670b30();
    ~FUN_00670b30();
};

// Copies apPackLoc into the package's location object at offset 0x2c, allocating it if null, or deletes and clears it when apPackLoc is null.
// @fnv 0x00671d30
// pdb: TESPackage::SetPackageLocation | Package.obj | retail, upstream name already matches, high
// pdb params: apPackLoc
} // namespace fnv_00671d30

// src: XBOX_PDB 0x00671d30
void TESPackage::SetPackageLocation(LocationDescriptor* apPackLoc)
{
    using namespace fnv_00671d30;
    if (apPackLoc)
    {
        if (!*(fnv_00671d30::LocationDescriptor**)((char*)this + 0x2c))
        {
            *(fnv_00671d30::LocationDescriptor**)((char*)this + 0x2c) = new fnv_00671d30::FUN_00670b30;
        }
        (*(fnv_00671d30::LocationDescriptor**)((char*)this + 0x2c))->Copy(reinterpret_cast<fnv_00671d30::LocationDescriptor*>(apPackLoc), false);
    }
    else
    {
        delete (fnv_00671d30::FUN_00670b30*)*(fnv_00671d30::LocationDescriptor**)((char*)this + 0x2c);
        *(fnv_00671d30::LocationDescriptor**)((char*)this + 0x2c) = 0;
    }
}



template <int N> struct EndianSizeTag
{
};
void __cdecl BSEndian(unsigned short*, EndianSizeTag<1>);
void __cdecl BSEndian(unsigned short*, EndianSizeTag<2>);
struct S
{
    void PACKAGE_DATA_Endian();
};
// @fnv 0x00670760
// src: XBOX_PDB 0x00670760
// pdb: PACKAGE_DATA::Endian | Package.obj | debug, upstream name already matches, high
void S::PACKAGE_DATA_Endian()
{
    BSEndian((unsigned short*)this, EndianSizeTag<1>());
    BSEndian((unsigned short*)((char*)this + 6), EndianSizeTag<2>());
    BSEndian((unsigned short*)((char*)this + 8), EndianSizeTag<2>());
}

struct FUN_006708b0
{
    ~FUN_006708b0();
};

void __cdecl operator delete(void*);

struct FUN_00670880_shell : FUN_006708b0
{
    void* FUN_00670880(unsigned int flags);
};

// Runs the destructor, then frees this with operator delete when flags has bit 0 set, and returns this.
// @fnv 0x00670880
// pdb: TESPackage::`scalar deleting destructor' | Package.obj | retail, vtable slot, high
void* FUN_00670880_shell::FUN_00670880(unsigned int flags)
{
    this->FUN_006708b0::~FUN_006708b0();
    if (flags & 1)
        operator delete(this);
    return this;
}

void _Deallocate(void*);
struct Holder
{
    void FUN_004797c0();
    void* DoNothing_00670b60(unsigned int flags);
};
// @fnv 0x00670b60
// src: GUESS 0x00670b60 (confidence: high)
// pdb: BGSIdleCollection::`scalar deleting destructor' | Package.obj | debug, call graph, medium
void* Holder::DoNothing_00670b60(unsigned int flags)
{
    FUN_004797c0();
    if (flags & 1)
        _Deallocate(this);
    return this;
}

namespace fnv_00675670 {
struct LocationDescriptor
{
    unsigned int __thiscall PackageLocation_GetRadius();
};
struct FUN_00675670_shell : TESPackage
{
    unsigned int __thiscall TESPackage_GetSecondLocationRadius();
};
// Calls FUN_00672dd0 to get an object and, if non-null, returns the result of its FUN_0067f1c0; otherwise returns 0.
// @fnv 0x00675670
// src: COMMUNITY 0x00675670
// pdb: TESPackage::GetSecondLocationRadius | Package.obj | debug, upstream name already matches, high
// pdb locals: pLoc
unsigned int __thiscall FUN_00675670_shell::TESPackage_GetSecondLocationRadius()
{
    LocationDescriptor* loc = reinterpret_cast<LocationDescriptor*>(GetPackageSecondLocation());
    if (loc)
        return loc->PackageLocation_GetRadius();
    else
        return 0;
}
}  // namespace fnv_00675670

struct PkgProxy
{
    int HasSecondLocation();
};
struct F5670
{
    unsigned int TESPackage_GetSecondLocationRadius();
};
// @fnv 0x006758a0
// src: COMMUNITY 0x006758a0
// pdb: TESPackage::GetSearchLocationRadius | Package.obj | retail, upstream name already matches, high
// pdb params: apActor
// pdb locals: ploc
unsigned int TESPackage::GetSearchLocationRadius(MobileObject* apActor)
{
    int loc = ((PkgProxy*)this)->HasSecondLocation();
    return loc == reinterpret_cast<int>(((Script*)this)->GetText()) ? ((TESPackage*)this)->FUN_00676280(apActor)
                                             : ((F5670*)this)->TESPackage_GetSecondLocationRadius();
}

struct FUN_00675950_host : public TESPackage
{
    TESPatrolPackageData* GetPatrolData();
};
// Returns the package's patrol data when the pack type is 1, otherwise returns null.
// @fnv 0x00675950
// pdb: TESPackage::GetFollowPackageData | Package.obj | debug, object-file gap fill, medium
TESPatrolPackageData* FUN_00675950_host::GetPatrolData()
{
    if (GetPackType() == 1)
        return reinterpret_cast<TESPatrolPackageData*>(pPackData);
    return 0;
}

struct StandIn006759b0
{
    TESPatrolPackageData* TESPackage_GetEscortPackageData();
};
// Returns the package's data pointer when GetPackType() is 2, otherwise returns 0.
// @fnv 0x006759b0
// src: XBOX_PDB 0x006759b0
// pdb: TESPackage::GetEscortPackageData | Package.obj | debug, upstream name already matches, high
TESPatrolPackageData* StandIn006759b0::TESPackage_GetEscortPackageData()
{
    if (((TESPackage*)this)->GetPackType() == 2)
        return reinterpret_cast<TESPatrolPackageData*>(((TESPackage*)this)->pPackData);
    return 0;
}


struct FUN_006784c0_shell
{
    int TESPackage_GetEscortFollowDistance();
};
// @fnv 0x006784c0
// src: COMMUNITY 0x006784c0
// pdb: TESPackage::GetEscortFollowDistance | Package.obj | debug, upstream name already matches, high
// pdb locals: pdata
int FUN_006784c0_shell::TESPackage_GetEscortFollowDistance()
{
    TESEscortPackageData* pdata;
    if (reinterpret_cast<TESPackage*>(this)->GetPackType() != 2)
        return 0x100;
    pdata = reinterpret_cast<TESEscortPackageData*>(reinterpret_cast<TESPackage*>(this)->pPackData);
    return pdata->iFollowPackRadius;
}

// Calls Revert(aiFlags), then clears bit 15 of unk1C if bit 31 is set and bit 16 if bit 30 is set.
// @fnv 0x00679760
// pdb: TESPackage::Revert | Package.obj | retail, vtable slot, high
// pdb params: aiFlags
void TESForm::RevertWithFlagClear(unsigned int aiFlags)
{
    TESForm::Revert(aiFlags);
    if (aiFlags & 0x80000000)
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x1C) &= 0xFFFF7FFF;
    if (aiFlags & 0x40000000)
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x1C) &= 0xFFFEFFFF;
}

struct Struct_067A4A0
{
    int _pad[7];
    unsigned int uiFlags;
    void TESPackage_SetAlwaysRun(bool);
};
// Sets or clears bit 0x2000 in uiFlags according to enabled.
// @fnv 0x0067a4a0
// src: XBOX_PDB 0x0067a4a0
void Struct_067A4A0::TESPackage_SetAlwaysRun(bool enabled)
{
    enabled ? uiFlags |= 0x2000 : uiFlags &= ~0x2000;
}

struct Fake067a790
{
    unsigned char _pad[0x1C];
    unsigned int uiFlags;
    void TESPackage_SetCombatAlert(bool);
};
// @fnv 0x0067a790
// src: XBOX_PDB 0x0067a790
void Fake067a790::TESPackage_SetCombatAlert(bool enabled)
{
    !enabled ? uiFlags |= 0x8000000 : uiFlags &= ~0x8000000;
}

namespace fnv_0067a800 {
struct S
{
    unsigned char pad[0x1C];
    unsigned int flags;
    void TESPackage_SetNoWarnAttackBehavior(bool);
};
// @fnv 0x0067a800
// src: COMMUNITY 0x0067a800
void S::TESPackage_SetNoWarnAttackBehavior(bool b)
{
    !b ? flags |= 0x10000000 : flags &= ~0x10000000;
}
}  // namespace fnv_0067a800

struct FUN_0067aaf0_Holder
{
    void TESPackage_SetFOEnableFriendlyFireComments(bool);
};
// Sets or clears bit 0x20 in the 16-bit flags field at offset 0x22 based on show.
// @fnv 0x0067aaf0
// src: COMMUNITY 0x0067aaf0
void FUN_0067aaf0_Holder::TESPackage_SetFOEnableFriendlyFireComments(bool show)
{
    show ? *(unsigned short*)((char*)this + 0x22) |= 0x20 : *(unsigned short*)((char*)this + 0x22) &= ~0x20;
}

struct FUN_0067abf0_shell
{
    void TESPackage_SetFOEnableIdleChatterBehavior(bool);
};
// Sets or clears bit 0x80 in the 16-bit flags field at offset 0x22 according to show.
// @fnv 0x0067abf0
// src: XBOX_PDB 0x0067abf0
void FUN_0067abf0_shell::TESPackage_SetFOEnableIdleChatterBehavior(bool show)
{
    show ? *(unsigned short*)((char*)this + 0x22) |= 0x80 : *(unsigned short*)((char*)this + 0x22) &= ~0x80;
}

extern int DAT_01068860;
struct FUN_0067acf0
{
    void* _0;
    int _4;
    void FUN_0067ad20();
    FUN_0067acf0();
};
// Calls FUN_0067ad20, then sets _0 to point at DAT_01068860 and _4 to 0.
// @fnv 0x0067acf0
FUN_0067acf0::FUN_0067acf0()
{
    FUN_0067ad20();
    _0 = &DAT_01068860;
    _4 = 0;
}

// Shared TESPackageData has no constructor declaration.
void __fastcall InitializePackageDataBase(TESPackageData*);
extern int DAT_01068938;
struct FUN_0067b950
{
    void* _0;
    int _4;
    FUN_0067b950();
};
// Calls the base constructor, stores the address of DAT_01068938 in _0 and sets _4 to 0.
// @fnv 0x0067b950
// pdb: TESEatPackageData::TESEatPackageData | PackageDataEat.obj | debug, object-file run extension, low
FUN_0067b950::FUN_0067b950()
{
    InitializePackageDataBase(reinterpret_cast<TESPackageData*>(this));
    _0 = (void*)&DAT_01068938;
    _4 = 0;
}


extern int DAT_01068960;
// @fnv 0x0067bbf0
// src: EXE 0x0067bbf0
TESEscortPackageData* TESEscortPackageData::TESEscortPackageData_0067bbf0()
{
    FUN_0067ad20();
    *reinterpret_cast<unsigned int*>(this) = reinterpret_cast<unsigned int>(&DAT_01068960);
    pSearchLocation = 0;
    iFollowPackRadius = 0xC8;
    return this;
}


extern int DAT_01068988;
struct S0067bfd0
{
    void FUN_0067ad20();
    S0067bfd0* SetVtableAndProcessState_0067bfd0();
};
// @fnv 0x0067bfd0
// src: GUESS 0x0067bfd0 (confidence: low)
// pdb: TESFollowPackageData::TESFollowPackageData | PackageDataFollow.obj | debug, object-file run extension, low
S0067bfd0* S0067bfd0::SetVtableAndProcessState_0067bfd0()
{
    FUN_0067ad20();
    *reinterpret_cast<unsigned int*>(this) = reinterpret_cast<unsigned int>(&DAT_01068988);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4) = 0;
    *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 8) = 0.0f;
    return this;
}

extern int DAT_01068a0c;
struct FUN_0067c770
{
    void* vtable;
    int field4;
    void FUN_0067ad20();
    FUN_0067c770();
};
// Calls FUN_0067ad20, sets the vtable to DAT_01068a0c and initializes field4 to 0.
// @fnv 0x0067c770
// pdb: TESPatrolPackageData::`scalar deleting destructor' | PackageDataPatrol.obj | retail, object-file run extension, low
// pdb note: debug build links it to TESUseItemPackageData::TESUseItemPackageData
// pdb params: this
FUN_0067c770::FUN_0067c770()
{
    FUN_0067ad20();
    vtable = &DAT_01068a0c;
    field4 = 0;
}

struct FUN_0085a290_t
{
    void __thiscall DeleteFormById(unsigned int);
    TESPackage* __thiscall TESSaveLoadGame_CreatePackage(unsigned int, unsigned char);
};
TESPackage* __cdecl CreatePackageStandIn(PTYPE);
struct Helper
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual void f49();
    virtual void f50();
    virtual void f51();
    virtual void f52();
    virtual void f53();
    virtual void f54();
    virtual void f55();
    virtual void f56();
    virtual void f57();
    virtual void f58();
    virtual void f59();
    virtual void f60();
    virtual void f61();
    virtual void f62();
    virtual void f63();
    virtual void f64();
    virtual void f65();
    virtual void f66();
    virtual void f67();
    virtual void f68();
    virtual void f69();
    virtual void f70();
    virtual void f71();
    virtual void f72();
    virtual void f73();
    virtual void f74(unsigned int, int);
};
// Calls DeleteFormById with a1, creates a package from a2, sets its field via f74(a1, 1), and returns the package.
// @fnv 0x0085a240
// src: XBOX_PDB 0x0085a240
// pdb: TESSaveLoadGame::CreatePackage | TESSaveLoadGame.obj | retail, upstream name already matches, high
// pdb params: aiFormID, cPackType
// pdb locals: ppack
TESPackage* __thiscall FUN_0085a290_t::TESSaveLoadGame_CreatePackage(unsigned int aiFormID, unsigned char cPackType)
{
    DeleteFormById(aiFormID);
    TESPackage* p = CreatePackageStandIn((PTYPE)cPackType);
    ((Helper*)p)->f74(aiFormID, 1);
    return p;
}

// 0x00672710 is a TESPackage query; keep its undeclared method as a file-local function.
// __fastcall with only self preserves the original ECX receiver and empty argument stack.
// @fnv 0x00672710
// pdb: TESPackage::GetDialogueSayToFlag | Package.obj | debug, object-file gap fill, medium
// pdb locals: bsayto, pdata
bool __fastcall PackageHasDialogueThirdFlag(TESPackage* self)
{
    bool bsayto = 0;
    TESDialoguePackageData* pdata;
    if (self->GetPackType() == 0xF || self->GetPackType() == 0x1C)
    {
        pdata = (TESDialoguePackageData*)self->pPackData;
        if (pdata)
            bsayto = pdata->bSayTo;
    }
    return bsayto;
}

struct Dummy0067a870
{
    unsigned char _pad[0x22];
    unsigned short flag;
    void SetFlag(bool show);
};
// Sets or clears bit 0 of flag according to show.
// @fnv 0x0067a870
void Dummy0067a870::SetFlag(bool show)
{
    show ? flag |= 1 : flag &= ~1;
}

namespace fnv_006708b0 {
struct DH
{
    bool TESDataHandler_GetClearingData();
};
extern DH* g_dataHandler;

extern BGSSaveLoadGame* g_BGSSaveLoadGame;
struct S_00970810
{
    void ProcessLists_NullOutActorsPackage(void*);
};
extern S_00970810 DAT_011e0e80;
struct Base5a
{
    virtual ~Base5a();
    char pad04[0x34];
};
struct Date
{
    ~Date();
    unsigned int a, b;
};

struct FUN_0067da80
{
    ~FUN_0067da80();
    unsigned int a[4];
};

struct FUN_006708b0 : Base5a
{
    Date m_kSchedule;
    PerkEntryConditionSet m_kConditions;
    unsigned int m_pCombatStyle;
    FUN_0067da80 OnBegin;
    FUN_0067da80 OnEnd;
    FUN_0067da80 OnChange;
    unsigned int m_uiRefCount;
    virtual ~FUN_006708b0();
};

// @fnv 0x006708b0
// pdb: TESPackage::~TESPackage | Package.obj | retail, call graph (shared callers), high
FUN_006708b0::~FUN_006708b0()
{
    if (!g_dataHandler->TESDataHandler_GetClearingData())
    {
        m_uiRefCount++;
        if (g_BGSSaveLoadGame->BGSSaveLoadGame_GetSaveGameLoading() || ((TESPackage*)this)->GetPackType() == 0x15 ||
            ((TESPackage*)this)->GetPackType() == 0x17)
            DAT_011e0e80.ProcessLists_NullOutActorsPackage(this);
        m_uiRefCount--;
    }
    ((TESPackage*)this)->SetTrespassEnabled(false);
    ((TESPackage*)this)->DestroyPackage();
}
}  // namespace fnv_006708b0

struct BGSEncounterZone;
struct BGSMusicType;
class BGSSaveFormBuffer;
class BGSTerrainManager;
class BSPortalGraph;
class FormRecordHeader;
class HWND__;
class NiColor;
class TESBoundObject;
class TESClimate;
class TESFile;
struct TESImageSpace;
class TESObject;
struct TESWaterForm;
class TESWorldSpace;
namespace fnv_00675a50 {
struct CHUNK;
struct TESFileGroup;
struct ImpactSwap;

struct LocationDescriptor;

struct GlobalVariableForm;

struct TESTerrainLODManager;
struct PointerPairData;
struct blob8
{
    char b[8];
};
struct blob12
{
    char b[12];
};

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 4027
typedef char _sizecheck_BaseFormComponent[sizeof(BaseFormComponent) == 4 ? 1 : -1];
#endif
#line 4028

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 4029
typedef char _sizecheck_TESFullName[sizeof(TESFullName) == 12 ? 1 : -1];
#endif
#line 4030

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 4031
typedef char _sizecheck_TESTexture[sizeof(TESTexture) == 12 ? 1 : -1];
#endif
#line 4032

struct VActor
{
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
    virtual TESWorldSpace* GetPackageWorld();
};
struct VLog
{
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
    virtual void* GetAssignedPackage();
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
    virtual void v10b();
    virtual void v10c();
    virtual void v10d();
    virtual void v10e();
    virtual void v10f();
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
    virtual void v11a();
    virtual void v11b();
    virtual void v11c();
    virtual void v11d();
    virtual void v11e();
    virtual void v11f();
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
    virtual void v12a();
    virtual void v12b();
    virtual void v12c();
    virtual void v12d();
    virtual void v12e();
    virtual void v12f();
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
    virtual void v13a();
    virtual void v13b();
    virtual void v13c();
    virtual void v13d();
    virtual void v13e();
    virtual void v13f();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual TESObjectREFR* GetRef();
};

struct BoundHolder
{
    int GetBoundingRadius();
};
struct LocationDescriptor
{
    TESObjectREFR* GetLocationReference();
    TESObjectCELL* GetLocationCellReference();
};
struct DoorH
{
    void* GetParentWorldSpace();
};


struct FUN_0056ad30_shell
{
    TESWorldSpace* TESObjectREFR_GetPackageStartLocationWorld();
};

// @fnv 0x00675a50
// pdb: TESPackage::GetLocationWorld | Package.obj | retail, call graph, high
// pdb params: apActor
// pdb locals: pretworld, ploc, pref
} // namespace fnv_00675a50

TESWorldSpace* TESPackage::GetPackageWorldSpace(MobileObject* apActor)
{
    using namespace fnv_00675a50;
    ::TESWorldSpace* pretworld = 0;
    fnv_00675a50::LocationDescriptor* ploc;
    ploc = ploc = (fnv_00675a50::LocationDescriptor*)((Script*)this)->GetText();
    if (ploc && ((fnv_00675a50::BoundHolder*)ploc)->GetBoundingRadius() != 2)
    {
        switch (((fnv_00675a50::BoundHolder*)ploc)->GetBoundingRadius())
        {
        case 1:
            if (ploc->GetLocationCellReference())
                pretworld = (::TESWorldSpace*)((fnv_00675a50::DoorH*)ploc->GetLocationCellReference())->GetParentWorldSpace();
            break;
        case 0:
            if (ploc->GetLocationReference())
                pretworld = reinterpret_cast<::TESWorldSpace*>(reinterpret_cast<::TESObjectREFR*>(ploc->GetLocationReference())->GetParentWorldSpace());
            else if (apActor)
                pretworld = reinterpret_cast<::TESWorldSpace*>(reinterpret_cast<::TESObjectREFR*>(apActor)->GetParentWorldSpace());
            break;
        case 6:
            if (apActor && apActor->GetLinkedRef())
                pretworld = reinterpret_cast<::TESWorldSpace*>(reinterpret_cast<::TESObjectREFR*>(apActor->GetLinkedRef())->GetParentWorldSpace());
            else if (apActor)
                pretworld = reinterpret_cast<::TESWorldSpace*>(reinterpret_cast<::TESObjectREFR*>(apActor)->GetParentWorldSpace());
            break;
        case 3:
            if (apActor)
                pretworld = ((fnv_00675a50::VActor*)apActor)->GetPackageWorld();
            break;
        case 4:
        case 5:
            if (apActor && ((TES*)apActor)->GetLogDate() &&
                ((fnv_00675a50::VLog*)((TES*)apActor)->GetLogDate())->GetAssignedPackage() == this)
            {
                TESObjectREFR* pref = ((fnv_00675a50::VLog*)((TES*)apActor)->GetLogDate())->GetRef();
                if (pref)
                    pretworld = reinterpret_cast<::TESWorldSpace*>(reinterpret_cast<::TESObjectREFR*>(pref)->GetParentWorldSpace());
                else
                    pretworld = reinterpret_cast<::TESWorldSpace*>(reinterpret_cast<::TESObjectREFR*>(apActor)->GetParentWorldSpace());
            }
            break;
        }
    }
    else if (apActor)
    {
        pretworld = ((fnv_00675a50::FUN_0056ad30_shell*)apActor)->TESObjectREFR_GetPackageStartLocationWorld();
        if (!pretworld)
        {
            ((MobileObject*)apActor)->ProcessAnimation();
            pretworld = reinterpret_cast<::TESWorldSpace*>(reinterpret_cast<::TESObjectREFR*>(apActor)->GetParentWorldSpace());
        }
    }
    return reinterpret_cast<::TESWorldSpace*>(pretworld);
}



class BGSSaveFormBuffer;
namespace fnv_00676140 {

struct LocationDescriptor
{
    int GetLocType();
    void SetLocationType(int);
    void SetRadius(unsigned int);
    TESObjectREFR* GetLocationReference();
    TESObjectCELL* GetLocationCellReference();
    TESForm* GetLocationObject();
    int GetSearchRadius();
    void SetLocRef(TESObjectREFR*);
    void SetLocCell(TESObjectCELL*);
    void SetLocObject(TESForm*);
    void SetLocObjectType(int);
    void Copy(LocationDescriptor*, bool);
    bool Compare(LocationDescriptor*);
    void Save(int);
    void InitItem(TESForm*);
    bool IsLocationGeneric();
    bool GetIsValidLocation(TESForm*);
    bool IsRadiusNonZero();
    TESObjectREFR* ResolveLocationReference(MobileObject*);
    bool IsRefAtLocationTrigger(MobileObject*, TESObjectREFR*, bool*);
    unsigned short GetSaveSize();
    void SaveGame(BGSSaveFormBuffer*);
    void SaveGame();
    void LoadGame(BGSLoadFormBuffer*);
    void LoadGame();
    void InitLoadGame(BGSLoadFormBuffer*);
    void InitLoadGame();
    unsigned int GetRadius();
    void* __vecDelDtor(unsigned int);
    char m_ucLocationType;
    char _pad_1[3];
    unsigned int m_pLocationData;
    int eObjType;
};
typedef char _sizecheck_PackageLocation[sizeof(LocationDescriptor) == 12 ? 1 : -1];

struct BoundHolder
{
    int GetBoundingRadius();
};
struct VProc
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
    virtual void* V27C();
    virtual void w160();
    virtual void w161();
    virtual void w162();
    virtual void w163();
    virtual void w164();
    virtual void w165();
    virtual void w166();
    virtual void w167();
    virtual void w168();
    virtual void w169();
    virtual void w170();
    virtual void w171();
    virtual void w172();
    virtual void w173();
    virtual void w174();
    virtual void w175();
    virtual void w176();
    virtual void w177();
    virtual void w178();
    virtual void w179();
    virtual void w180();
    virtual void w181();
    virtual void w182();
    virtual void w183();
    virtual void w184();
    virtual void w185();
    virtual void w186();
    virtual void w187();
    virtual void w188();
    virtual void w189();
    virtual void w190();
    virtual void w191();
    virtual void w192();
    virtual void w193();
    virtual void w194();
    virtual void w195();
    virtual void w196();
    virtual void w197();
    virtual void w198();
    virtual void w199();
    virtual void w200();
    virtual void w201();
    virtual void w202();
    virtual void w203();
    virtual void w204();
    virtual void w205();
    virtual void w206();
    virtual void w207();
    virtual void w208();
    virtual void w209();
    virtual void w210();
    virtual void w211();
    virtual void w212();
    virtual void w213();
    virtual void w214();
    virtual void w215();
    virtual void w216();
    virtual void w217();
    virtual void w218();
    virtual void w219();
    virtual void w220();
    virtual void w221();
    virtual void w222();
    virtual void w223();
    virtual void w224();
    virtual void w225();
    virtual void w226();
    virtual void w227();
    virtual void w228();
    virtual void w229();
    virtual void w230();
    virtual void w231();
    virtual void w232();
    virtual void w233();
    virtual void w234();
    virtual void w235();
    virtual void w236();
    virtual void w237();
    virtual void w238();
    virtual void w239();
    virtual void w240();
    virtual void w241();
    virtual void w242();
    virtual void w243();
    virtual void w244();
    virtual void w245();
    virtual void w246();
    virtual void w247();
    virtual void w248();
    virtual void w249();
    virtual void w250();
    virtual void w251();
    virtual void w252();
    virtual void w253();
    virtual void w254();
    virtual void w255();
    virtual void w256();
    virtual void w257();
    virtual void w258();
    virtual void w259();
    virtual void w260();
    virtual void w261();
    virtual void w262();
    virtual void w263();
    virtual void w264();
    virtual void w265();
    virtual void w266();
    virtual void w267();
    virtual void w268();
    virtual void w269();
    virtual void w270();
    virtual void w271();
    virtual void w272();
    virtual void w273();
    virtual void w274();
    virtual void w275();
    virtual void w276();
    virtual void w277();
    virtual void w278();
    virtual void w279();
    virtual void w280();
    virtual void w281();
    virtual void w282();
    virtual void w283();
    virtual void w284();
    virtual void w285();
    virtual void w286();
    virtual void w287();
    virtual void w288();
    virtual void w289();
    virtual void w290();
    virtual void w291();
    virtual void w292();
    virtual void w293();
    virtual void w294();
    virtual void w295();
    virtual void w296();
    virtual void w297();
    virtual void w298();
    virtual void w299();
    virtual void w300();
    virtual void w301();
    virtual void w302();
    virtual void w303();
    virtual void w304();
    virtual void w305();
    virtual void w306();
    virtual void w307();
    virtual void w308();
    virtual void w309();
    virtual void w310();
    virtual void w311();
    virtual void w312();
    virtual void w313();
    virtual void w314();
    virtual void w315();
    virtual void w316();
    virtual void w317();
    virtual void w318();
    virtual void w319();
    virtual void w320();
    virtual void w321();
    virtual void w322();
    virtual void w323();
    virtual void w324();
    virtual TESObjectREFR* V514();
};

// @fnv 0x00676140
// pdb: TESPackage::GetLocationReference | Package.obj | retail, call graph, high
// pdb params: apActor
// pdb locals: pRef, pLoc, pref
} // namespace fnv_00676140

// src: XBOX_PDB 0x00676140
TESObjectREFR* TESPackage::GetLocationReference_00676140(MobileObject* apActor)
{
    using namespace fnv_00676140;
    TESObjectREFR* pRef;
    fnv_00676140::LocationDescriptor* pLoc = (fnv_00676140::LocationDescriptor*)((Script*)this)->GetText();
    pRef = 0;
    if (pLoc && ((fnv_00676140::BoundHolder*)pLoc)->GetBoundingRadius() != 2)
    {
        switch (((fnv_00676140::BoundHolder*)pLoc)->GetBoundingRadius())
        {
            break;
        case 0:
            if (pLoc->GetLocationReference())
                pRef = pLoc->GetLocationReference();
            break;
        case 6:
            if (apActor && ((TESObjectREFR*)apActor)->GetLinkedRef())
                pRef = ((TESObjectREFR*)apActor)->GetLinkedRef();
            break;
        case 3:
            if (apActor)
                pRef = (TESObjectREFR*)apActor;
            break;
        case 4:
        case 5:
            if (apActor && ((TES*)apActor)->GetLogDate() &&
                ((fnv_00676140::VProc*)((TES*)apActor)->GetLogDate())->V27C() == (void*)this)
            {
                TESObjectREFR* pref = ((fnv_00676140::VProc*)((TES*)apActor)->GetLogDate())->V514();
                if (pref)
                    pRef = pref;
                else
                    pRef = (TESObjectREFR*)apActor;
            }
            break;
        }
    }
    else
    {
        if (apActor)
            pRef = (TESObjectREFR*)apActor;
    }
    return pRef;
}



namespace fnv_00674f30 {
struct DataHandler
{
    bool FormIDExists(unsigned int);
};
extern DataHandler* g_dataHandler;
struct FUN_00674f30_shell
{
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48(unsigned int);
    virtual void vfn_4c(unsigned int);
    unsigned int GetHavokWorldObjectCountInSceneGraph_0084e3a0();
    void TESPackage_SetWaiting(bool abVal);
};
// @fnv 0x00674f30
// src: XBOX_RETAIL_PDB 0x00674f30
// pdb: TESPackage::SetWaiting | Package.obj | retail, call graph (shared callers), high
// pdb params: abVal
void FUN_00674f30_shell::TESPackage_SetWaiting(bool abVal)
{
    if (abVal)
    {
        *(unsigned int*)((char*)this + 0x1c) |= 0x10000;
        if (!g_dataHandler->FormIDExists(GetHavokWorldObjectCountInSceneGraph_0084e3a0()))
            vfn_48(0x40000000);
    }
    else
    {
        *(unsigned int*)((char*)this + 0x1c) &= 0xfffeffff;
        if (!g_dataHandler->FormIDExists(GetHavokWorldObjectCountInSceneGraph_0084e3a0()))
            vfn_4c(0x40000000);
    }
}
}  // namespace fnv_00674f30

namespace fnv_0067a1b0 {

struct FUN_0067a380_shell
{
    bool TESPackage_GetSelectiveFalloutBehavior();
};
struct FUN_0067a3a0_shell
{
    void TESPackage_SetSelectiveFalloutBehavior(bool);
};
struct FUN_0067a850_shell
{
    bool TESPackage_GetFOEnableHellosToPlayer();
};
struct Dummy0067a870
{
    void SetFlag(bool);
};
struct FUN_0067a8d0_shell
{
    bool TESPackage_GetFOEnableRandomConversations();
};
struct FUN_0067a8f0_shell
{
    void SetFlag2(bool);
};
struct FUN_0067a950_shell
{
    bool TESPackage_GetFOEnableObserveCombatBehavior();
};
struct FUN_0067a970_shell
{
    void SetFlag4(bool);
};
struct Get0067a9d0_r1b0
{
    bool TESPackage_GetFOEnableGreetCorpseBehavior();
};
struct FUN_0067a9f0_shell
{
    void SetFlag8(bool);
};
struct FUN_0067aa50_shell
{
    bool TESPackage_GetFOEnableReactionToPlayerActions();
};
struct FUN_0067aa70_shell
{
    void TESPackage_SetFOEnableReactionToPlayerActions(bool);
};
struct FUN_0067aad0_shell
{
    bool TESPackage_GetFOEnableFriendlyFireComments();
};
struct FUN_0067aaf0_Holder
{
    void TESPackage_SetFOEnableFriendlyFireComments(bool);
};
struct FUN_0067ab50_shell
{
    bool HasFlag40();
};
struct FUN_0067ab70_shell
{
    void TESPackage_SetFOEnableAggroRadiusBehavior(bool);
};
struct Get0067abd0_r1b0
{
    bool IsPackageFlag80Set();
};
struct FUN_0067abf0_shell
{
    void TESPackage_SetFOEnableIdleChatterBehavior(bool);
};
struct FUN_0067ac50_shell
{
    bool TESPackage_GetFOEnableAvoidRadiationBehavior();
};
struct FUN_0067ac70_shell
{
    void SetFlag100(bool);
};
struct FUN_0067a460_shell
{
    bool TESPackage_GetDrawWeaponFlag();
};
struct FUN_0067a690_shell
{
    bool HasFlag100000();
};
struct FUN_0067a6b0_shell
{
    void SetFlag100000(bool);
};
struct FUN_00441b00_shell
{
    bool GetForceUnequipWeapon() const;
};
struct FUN_0067a640_shell
{
    void SetFlag200000(bool);
};
struct Struct_067A4A0
{
    void TESPackage_SetAlwaysRun(bool);
};
struct FUN_0067a4f0_shell
{
    bool TESPackage_GetAlwaysSneak();
};
struct FUN_0067a510_shell
{
    void SetFlag20000(bool);
};
struct Fake067a790
{
    void TESPackage_SetCombatAlert(bool);
};

struct FUN_0067a700_shell
{
    bool TESPackage_GetContinueDuringCombat();
};
struct FUN_0067a720_shell
{
    void SetFlag4000000(bool);
};
struct FUN_0067a5d0_class
{
    bool TESPackage_GetAllowFalls();
};
struct FUN_0067a5f0_shell
{
    void SetFlag80000(bool);
};
bool __fastcall TESPackage_GetAllowsSwim(int);
struct FUN_0067a580_shell
{
    void SetFlag40000(bool);
};
struct FUN_0067a7e0_shell
{
    bool IsFlag28Clear();
};
struct FUN_0067a800_shell
{
    void TESPackage_SetNoWarnAttackBehavior(bool);
};

// @fnv 0x0067a1b0
// pdb: TESPackage::CopyAllFlags | Package.obj | debug, upstream name already matches, high
// pdb params: apCopy
} // namespace fnv_0067a1b0

// src: XBOX_PDB 0x0067a1b0
void TESPackage::CopyAllFlags(TESPackage* apCopy)
{
    using namespace fnv_0067a1b0;
    ((fnv_0067a1b0::FUN_0067a3a0_shell*)this)->TESPackage_SetSelectiveFalloutBehavior(((fnv_0067a1b0::FUN_0067a380_shell*)apCopy)->TESPackage_GetSelectiveFalloutBehavior());
    ((fnv_0067a1b0::Dummy0067a870*)this)->SetFlag(((fnv_0067a1b0::FUN_0067a850_shell*)apCopy)->TESPackage_GetFOEnableHellosToPlayer());
    ((fnv_0067a1b0::FUN_0067a8f0_shell*)this)->SetFlag2(((fnv_0067a1b0::FUN_0067a8d0_shell*)apCopy)->TESPackage_GetFOEnableRandomConversations());
    ((fnv_0067a1b0::FUN_0067a970_shell*)this)->SetFlag4(((fnv_0067a1b0::FUN_0067a950_shell*)apCopy)->TESPackage_GetFOEnableObserveCombatBehavior());
    ((fnv_0067a1b0::FUN_0067a9f0_shell*)this)->SetFlag8(((fnv_0067a1b0::Get0067a9d0_r1b0*)apCopy)->TESPackage_GetFOEnableGreetCorpseBehavior());
    ((fnv_0067a1b0::FUN_0067aa70_shell*)this)->TESPackage_SetFOEnableReactionToPlayerActions(((fnv_0067a1b0::FUN_0067aa50_shell*)apCopy)->TESPackage_GetFOEnableReactionToPlayerActions());
    ((fnv_0067a1b0::FUN_0067aaf0_Holder*)this)->TESPackage_SetFOEnableFriendlyFireComments(((fnv_0067a1b0::FUN_0067aad0_shell*)apCopy)->TESPackage_GetFOEnableFriendlyFireComments());
    ((fnv_0067a1b0::FUN_0067ab70_shell*)this)->TESPackage_SetFOEnableAggroRadiusBehavior(((fnv_0067a1b0::FUN_0067ab50_shell*)apCopy)->HasFlag40());
    ((fnv_0067a1b0::FUN_0067abf0_shell*)this)->TESPackage_SetFOEnableIdleChatterBehavior(((fnv_0067a1b0::Get0067abd0_r1b0*)apCopy)->IsPackageFlag80Set());
    ((fnv_0067a1b0::FUN_0067ac70_shell*)this)->SetFlag100(((fnv_0067a1b0::FUN_0067ac50_shell*)apCopy)->TESPackage_GetFOEnableAvoidRadiationBehavior());
    ((TESPackage*)this)->SetDrawWeaponFlag(((fnv_0067a1b0::FUN_0067a460_shell*)apCopy)->TESPackage_GetDrawWeaponFlag());
    ((fnv_0067a1b0::FUN_0067a6b0_shell*)this)->SetFlag100000(((fnv_0067a1b0::FUN_0067a690_shell*)apCopy)->HasFlag100000());
    ((fnv_0067a1b0::FUN_0067a640_shell*)this)->SetFlag200000(((fnv_0067a1b0::FUN_00441b00_shell*)apCopy)->GetForceUnequipWeapon());
    ((fnv_0067a1b0::Struct_067A4A0*)this)->TESPackage_SetAlwaysRun(((TESPackage*)apCopy)->GetAlwaysRun());
    ((fnv_0067a1b0::FUN_0067a510_shell*)this)->SetFlag20000(((fnv_0067a1b0::FUN_0067a4f0_shell*)apCopy)->TESPackage_GetAlwaysSneak());
    ((fnv_0067a1b0::Fake067a790*)this)->TESPackage_SetCombatAlert(((TESPackage*)apCopy)->IsNotFlag8000000());
    ((BGSAcousticSpace*)this)->SetRegion((::TESRegion*)((TESTopicInfo*)apCopy)->GetParentQuest());
    ((fnv_0067a1b0::FUN_0067a720_shell*)this)->SetFlag4000000(((fnv_0067a1b0::FUN_0067a700_shell*)apCopy)->TESPackage_GetContinueDuringCombat());
    ((TESPackage*)this)->SetFlag400000(((TESPackage*)apCopy)->HasFlag400000());
    ((fnv_0067a1b0::FUN_0067a5f0_shell*)this)->SetFlag80000(((fnv_0067a1b0::FUN_0067a5d0_class*)apCopy)->TESPackage_GetAllowFalls());
    ((fnv_0067a1b0::FUN_0067a580_shell*)this)->SetFlag40000(fnv_0067a1b0::TESPackage_GetAllowsSwim((int)apCopy));
    ((fnv_0067a1b0::FUN_0067a800_shell*)this)->TESPackage_SetNoWarnAttackBehavior(((fnv_0067a1b0::FUN_0067a7e0_shell*)apCopy)->IsFlag28Clear());
}



struct ExtraFollower;
struct ShellH;
struct FUN_00422700_shell
{
    ExtraFollower* ExtraDataList_GetFollowerExtra();
};
struct XActor
{
    ShellH* GetExtra();
};
struct _ref_006815c0
{
    char** GetItem();
    char* GetNext();
};
extern XActor* g_thePlayer;
struct FUN_00962720_shell
{
    bool PlayerCharacter_IsPlayerFollower(char* apForm);
};
// Checks whether the player's extra follower list contains the given form pointer, walking the linked list and returning true on a match.
// @fnv 0x00962720
// src: XBOX_RETAIL_PDB 0x00962720
// pdb: PlayerCharacter::IsPlayerFollower | PlayerCharacter.obj | retail, call graph (shared callers), high
// pdb params: apActor
// pdb locals: pfollower, plist, pact
bool FUN_00962720_shell::PlayerCharacter_IsPlayerFollower(char* apForm)
{
    ExtraFollower* pkFollower = ((FUN_00422700_shell*)g_thePlayer->GetExtra())->ExtraDataList_GetFollowerExtra();
    if (pkFollower && *(char**)((char*)pkFollower + 0xc))
    {
        _ref_006815c0* pkNode = *(_ref_006815c0**)((char*)pkFollower + 0xc);
        while (pkNode && *pkNode->GetItem())
        {
            char* pkEntry = *pkNode->GetItem();
            if (pkEntry == apForm)
                return true;
            pkNode = (_ref_006815c0*)pkNode->GetNext();
        }
    }
    return false;
}

namespace fnv_006730a0 {
struct FUN_00670b60
{
    virtual void First();
    virtual void Second();
    virtual void Call(void* value);

    ~FUN_00670b60();
};

FUN_00670b60::~FUN_00670b60()
{}

void FUN_00670b60::First()
{}

void FUN_00670b60::Second()
{}

void FUN_00670b60::Call(void* value)
{
    (void)value;
}

struct FUN_00479790 : public FUN_00670b60
{
    int m_data[3];

    FUN_00479790();
};

FUN_00479790::FUN_00479790()
{}

struct FUN_006730a0_shell
{
    unsigned char m_auiShapeKeys[0x34];
    FUN_00670b60* m_object;

    void TESPackage_SetPackageIdles(void* apIdles);
};

// If value is non-null, lazily creates m_object and calls its Call method with value; otherwise deletes m_object and sets it to null.
// @fnv 0x006730a0
// src: XBOX_RETAIL_PDB 0x006730a0
// pdb: TESPackage::SetPackageIdles | Package.obj | retail, object-file run extension, high
// pdb params: apIdles
void FUN_006730a0_shell::TESPackage_SetPackageIdles(void* apIdles)
{
    if (apIdles)
    {
        if (!m_object)
            m_object = new FUN_00479790();

        m_object->Call(apIdles);
    }
    else
    {
        delete m_object;
        m_object = 0;
    }
}
}  // namespace fnv_006730a0

namespace fnv_00673200 {


// Eight-byte idle-copy temporary with its original constructor and destructor.
struct CondS
{
    unsigned int storage[2];
    CondS();
    ~CondS();
};

struct FUN_00680a70_shell
{
    void Copy(PerkEntryConditionSet*, PerkEntryConditionSet*);
};

struct FUN_00673200_shell
{
    unsigned char padding[0x40];
    FUN_00680a70_shell member;

    void TESPackage_SetPackageConditions(BGSIdleCollection*);
};

// If apIdles is non-null, passes it to CopyConditions with null; otherwise passes a default-constructed CondS and null.
// @fnv 0x00673200
// src: XBOX_RETAIL_PDB 0x00673200 (was COMMUNITY)
// pdb: TESPackage::SetPackageConditions | Package.obj | retail, object-file run extension, high
// pdb params: apPackCond
// pdb locals: temp
void FUN_00673200_shell::TESPackage_SetPackageConditions(BGSIdleCollection* apPackCond)
{
    if (apPackCond)
    {
        member.Copy(reinterpret_cast<PerkEntryConditionSet*>(apPackCond), 0);
    }
    else
    {
        CondS condition;
        member.Copy(reinterpret_cast<PerkEntryConditionSet*>(&condition), 0);
    }
}
}  // namespace fnv_00673200

namespace fnv_006738b0 {
void __fastcall BeginFormRecord(TESForm*);
void __fastcall FinishFormRecord(TESForm*);

class LocationDescriptor
{
  public:
    void Save(int);
};

class FUN_004799f0_shell
{
  public:
    void BGSIdleCollection_Save();
};

class FUN_006802f0_shell
{
  public:
    void PackageTarget_Save(int);
};

class FUN_0067fec0_shell
{
  public:
    void Save();
};

class FUN_0067dc80
{
  public:
    void Save(int);
};

class S
{
  public:
    void PACKAGE_DATA_Endian();
};


class PackedByteIntRecord
{
  public:
    char* Endian();
};



// BSSimpleListView: unit-local view (declares only what 0x006738b0 calls), not the shared BSSimpleList; renamed so no local type keeps the shared name
template <class T> class BSSimpleListView
{
};


// PACKAGE_PROCEDURE_TYPEView: unit-local view (declares only what 0x006738b0 calls), not the shared PACKAGE_PROCEDURE_TYPE; renamed so no local type keeps the shared name
class PACKAGE_PROCEDURE_TYPEView
{
  public:
    virtual void FUN_1()
    {}
    virtual void FUN_2()
    {}
    virtual void FUN_3()
    {}
    virtual void FUN_4()
    {}
};

bool __cdecl _FUN_00401500();
void __cdecl _FUN_00485990(unsigned int, void*, int);
void __cdecl _FUN_00485910(unsigned int, int);

struct FUN_006738b0_shell
{
    char pad[0x28];
    PACKAGE_PROCEDURE_TYPEView* m_eProcedureType;
    char pad2[0x58];

    void TESPackage_Save();
};

// Calls M, then saves the sub-objects at offsets 0x1C, 0x4C, 0x5C and 0x6C and the script, package, condition and topic data under their chunk tags.
// @fnv 0x006738b0
// src: XBOX_PDB 0x006738b0
// pdb: TESPackage::Save | Package.obj | retail, upstream name already matches, high
void FUN_006738b0_shell::TESPackage_Save()
{
    BeginFormRecord(reinterpret_cast<TESForm*>(this));

    if (_FUN_00401500())
        reinterpret_cast<S*>(reinterpret_cast<char*>(this) + 0x1C)->PACKAGE_DATA_Endian();

    _FUN_00485990(0x54444B50, reinterpret_cast<void*>(reinterpret_cast<char*>(this) + 0x1C), 0x0C);

    if (_FUN_00401500())
        reinterpret_cast<S*>(reinterpret_cast<char*>(this) + 0x1C)->PACKAGE_DATA_Endian();

    if (reinterpret_cast<Script*>(this)->GetText())
        reinterpret_cast<LocationDescriptor*>(reinterpret_cast<Script*>(this)->GetText())->Save(0x54444C50);

    if (reinterpret_cast<LocationDescriptor*>(reinterpret_cast<TESPackage*>(this)->GetPackageSecondLocation()))
        reinterpret_cast<LocationDescriptor*>(reinterpret_cast<TESPackage*>(this)->GetPackageSecondLocation())->Save(0x32444C50);

    if (reinterpret_cast<TESDataHandler*>(this)->GetEnchantmentItemList())
        reinterpret_cast<FUN_0067fec0_shell*>(reinterpret_cast<TESDataHandler*>(this)->GetEnchantmentItemList())
            ->Save();

    if (reinterpret_cast<TESPackage*>(this)->GetTarget())
        reinterpret_cast<FUN_006802f0_shell*>(reinterpret_cast<TESPackage*>(this)->GetTarget())
            ->PackageTarget_Save(0x54445450);

    if (reinterpret_cast<PackedByteIntRecord*>(this)->Endian())
        reinterpret_cast<TESConditionSave_package*>(reinterpret_cast<PackedByteIntRecord*>(this)->Endian())->Save();

    if (reinterpret_cast<TES*>(this)->GetPrevPath())
        reinterpret_cast<FUN_004799f0_shell*>(reinterpret_cast<TES*>(this)->GetPrevPath())->BGSIdleCollection_Save();

    if (reinterpret_cast<TESTopicInfo*>(this)->GetParentQuest())
        _FUN_00485910(0x4D414E43, reinterpret_cast<TESTopicInfo*>(this)->GetParentQuest()->GetFormID());

    if (m_eProcedureType)
        m_eProcedureType->FUN_4();

    reinterpret_cast<FUN_0067dc80*>(reinterpret_cast<char*>(this) + 0x4C)->Save(0x41424F50);
    reinterpret_cast<FUN_0067dc80*>(reinterpret_cast<char*>(this) + 0x5C)->Save(0x41454F50);
    reinterpret_cast<FUN_0067dc80*>(reinterpret_cast<char*>(this) + 0x6C)->Save(0x41434F50);

    FinishFormRecord(reinterpret_cast<TESForm*>(this));
}
}  // namespace fnv_006738b0

extern Setting g_011de4e8;

extern TESSaveLoadGame* DAT_011de45c;

struct FUN_0067f990_object
{
    unsigned short PackageLocation_GetSaveSize();
};

struct FUN_00680520_object
{
    unsigned short FUN_00680520();
};

struct HitSoundData
{
    unsigned int id;
    unsigned char padding[5];
};





TESForm* _ref_004839c0(unsigned int formID);

// Exe 0x00678fd0: unit-local Interface view; declarations and layout are preserved.
struct PackageInterfaceView
{
    static void __cdecl PrintDebugMessage(const char* format, ...);
};

extern char str_010685dc[];
extern char $SG7035[];
extern char $SG7038[];

struct FUN_00678fd0_shell
{
    unsigned char padding[0x2c];
    void* pObject2c;
    void* pObject30;

    unsigned short TESPackage_GetSaveSize();
};

// @fnv 0x00678fd0
// src: XBOX_PDB 0x00678fd0
// pdb: TESPackage::GetSaveSize | Package.obj | retail, upstream name already matches, high
// pdb locals: isize, itempStartSize, pheader, pform
unsigned short FUN_00678fd0_shell::TESPackage_GetSaveSize()
{
    unsigned short size = 0;
    {
        unsigned short start = size;

        if (DAT_011de45c->TESSaveLoadGame_UseSaveGameBlocks())
        {
            size += 4;
            size += 2;
        }

        size += 0x0c;
        size += 1;

        if (pObject2c)
        {
            size += reinterpret_cast<FUN_0067f990_object*>(pObject2c)->PackageLocation_GetSaveSize();
        }

        if (pObject30)
        {
            size += reinterpret_cast<FUN_00680520_object*>(pObject30)->FUN_00680520();
        }

        size += 4;

        if (*g_011de4e8.Bool())
        {
            HitSoundData* hitSound;
            {
                hitSound = reinterpret_cast<HitSoundData*>(DAT_011de45c->GetHitSound());
                if (hitSound)
                {
                    TESForm* form;
                    {
                        form = _ref_004839c0(hitSound->id);
                        PackageInterfaceView::PrintDebugMessage(
                            $SG7035, size - start, hitSound->id, form->GetName(),
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(hitSound) + 5), 0x1d51,
                            str_010685dc);
                    }
                }
                else
                {
                    PackageInterfaceView::PrintDebugMessage($SG7038, size - start, 0x1d51, str_010685dc);
                }
            }
        }
    }
    return size;
}

namespace fnv_00679b10 {



class DataHandler
{
  public:
    bool FormIDExists(unsigned int);
};

typedef DataHandler DH;
extern DH* g_dataHandler;

struct FUN_00679b10_shell
{
    unsigned char padding[0x1c];
    unsigned int flags;

    unsigned int _ref_0084e3a0();
    void TESPackage_Revert(BGSLoadFormBuffer* apLoadGameBuffer);
};

// @fnv 0x00679b10
// src: XBOX_PDB 0x00679b10
// pdb: TESPackage::Revert | Package.obj | retail, vtable slot, high
// pdb params: aiFlags
void FUN_00679b10_shell::TESPackage_Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!g_dataHandler->FormIDExists(_ref_0084e3a0()))
    {
        if (apLoadGameBuffer->GetOldChangeFlags(0x80000000).operator bool())
        {
            flags &= 0xffff7fff;
        }

        if (apLoadGameBuffer->GetOldChangeFlags(0x40000000).operator bool())
        {
            flags &= 0xfffeffff;
        }
    }
}
}  // namespace fnv_00679b10


struct PackageType15 : public TESPackage
{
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
    PackageType15();
};

struct PackageType18 : public TESPackage
{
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
    PackageType18(int, int, int);
};

struct PackageType21 : public TESPackage
{
    int unk80;
    int unk84;
    PackageType21();
};

struct PackageType22 : public TESPackage
{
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
    PackageType22(int, int, int);
};

struct PackageType23 : public TESPackage
{
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    PackageType23();
};

struct PackageType24 : public TESPackage
{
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
    PackageType24();
};

struct PackageType39 : public TESPackage
{
    int unk80;
    int unk84;
    int unk88;
    PackageType39();
};

struct PackageDefault : public TESPackage
{
    PackageDefault();
};

// Allocates a package object matching the given type via a switch, initializes it with the type, and returns it.
// @fnv 0x00670b90
// pdb: TESPackage::CreatePackage | Package.obj | retail, call graph (shared callers), high
// pdb params: aPackageType
// pdb locals: pretPack
TESPackage* CreatePackageByType(int aPackageType)
{
    TESPackage* package = 0;
    switch (aPackageType)
    {
    case 15:
    case 28:
        package = new PackageType15();
        break;
    case 18:
        package = new PackageType18(0, 0, 0);
        break;
    case 21:
        package = new PackageType21();
        break;
    case 22:
        package = new PackageType22(0, 0, 0);
        break;
    case 23:
        package = new PackageType23();
        break;
    case 24:
        package = new PackageType24();
        break;
    case -1:
    case 40:
        break;
    case 17:
        aPackageType = 0;
        break;
    case 9:
        aPackageType = 9;
        break;
    case 39:
        package = new PackageType39();
        break;
    default:
        package = new PackageDefault();
        break;
    }
    if (package)
        package->SetPackageType(aPackageType);
    return package;
}

struct FUN_006757e0_shell : TESPackage
{
    int TESPackage_GetPackageSearchLocation();
    int FUN_0055b980();
    int TESPackage_GetLocationCell(MobileObject* apActor);
    int TESPackage_GetSecondLocationCell(MobileObject* apActor);
    int TESPackage_GetSearchLocationCell(MobileObject* apActor);
};

// Calls FUN_00672f20 and FUN_0055b980; if equal, calls FUN_00675c20(actor), otherwise FUN_006751a0(actor), returning that result.
// @fnv 0x006757e0
// src: COMMUNITY 0x006757e0
// pdb: TESPackage::GetSearchLocationCell | Package.obj | retail, upstream name already matches, high
// pdb params: apActor
// pdb locals: ploc
int FUN_006757e0_shell::TESPackage_GetSearchLocationCell(MobileObject* apActor)
{
    int firstResult = TESPackage_GetPackageSearchLocation();
    return firstResult == FUN_0055b980() ? TESPackage_GetLocationCell(apActor) : TESPackage_GetSecondLocationCell(apActor);
}

struct PackValue12
{
    unsigned int first;
    unsigned int second;
    unsigned int third;
};
struct FUN_00675830_shell : TESPackage
{
    int TESPackage_GetPackageSearchLocation();
    int FUN_0055b980();
    PackValue12* TESPackage_GetLocationCoord(PackValue12* apActor, void* actor);
    PackValue12* TESPackage_GetSecondLocationCoord(PackValue12* apActor, void* actor);
    PackValue12* TESPackage_GetSearchLocationCoord(PackValue12* output, void* actor);
};
// @fnv 0x00675830
// src: COMMUNITY 0x00675830
// pdb: TESPackage::GetSearchLocationCoord | Package.obj | retail, upstream name already matches, high
// pdb params: apActor
// pdb locals: ploc
PackValue12* FUN_00675830_shell::TESPackage_GetSearchLocationCoord(PackValue12* output, void* actor)
{
    int packageType = TESPackage_GetPackageSearchLocation();
    PackValue12 successful;
    PackValue12 fallback;
    const PackValue12* sourceValue =
        packageType == FUN_0055b980() ? TESPackage_GetLocationCoord(&successful, actor) : TESPackage_GetSecondLocationCoord(&fallback, actor);
    *output = *sourceValue;
    return output;
}

struct TESWorldSpace;
struct Reference
{
    virtual void virtual_0();
    virtual void virtual_1();
    virtual void virtual_2();
    virtual void virtual_3();
    virtual void virtual_4();
    virtual void virtual_5();
    virtual void virtual_6();
    virtual void virtual_7();
    virtual void virtual_8();
    virtual void virtual_9();
    virtual void virtual_10();
    virtual void virtual_11();
    virtual void virtual_12();
    virtual void virtual_13();
    virtual void virtual_14();
    virtual void virtual_15();
    virtual void virtual_16();
    virtual void virtual_17();
    virtual void virtual_18();
    virtual void virtual_19();
    virtual void virtual_20();
    virtual void virtual_21();
    virtual void virtual_22();
    virtual void virtual_23();
    virtual void virtual_24();
    virtual void virtual_25();
    virtual void virtual_26();
    virtual void virtual_27();
    virtual void virtual_28();
    virtual void virtual_29();
    virtual void virtual_30();
    virtual void virtual_31();
    virtual void virtual_32();
    virtual void virtual_33();
    virtual void virtual_34();
    virtual void virtual_35();
    virtual void virtual_36();
    virtual void virtual_37();
    virtual void virtual_38();
    virtual void virtual_39();
    virtual void virtual_40();
    virtual void virtual_41();
    virtual void virtual_42();
    virtual void virtual_43();
    virtual void virtual_44();
    virtual void virtual_45();
    virtual void virtual_46();
    virtual void virtual_47();
    virtual void virtual_48();
    virtual void virtual_49();
    virtual void virtual_50();
    virtual void virtual_51();
    virtual void virtual_52();
    virtual void virtual_53();
    virtual void virtual_54();
    virtual void virtual_55();
    virtual void virtual_56();
    virtual void virtual_57();
    virtual void virtual_58();
    virtual void virtual_59();
    virtual void virtual_60();
    virtual void virtual_61();
    virtual void virtual_62();
    virtual void virtual_63();
    virtual void virtual_64();
    virtual void virtual_65();
    virtual void virtual_66();
    virtual void virtual_67();
    virtual void virtual_68();
    virtual void virtual_69();
    virtual void virtual_70();
    virtual void virtual_71();
    virtual void virtual_72();
    virtual void virtual_73();
    virtual void virtual_74();
    virtual void virtual_75();
    virtual void virtual_76();
    virtual void virtual_77();
    virtual void virtual_78();
    virtual void virtual_79();
    virtual void virtual_80();
    virtual void virtual_81();
    virtual void virtual_82();
    virtual void virtual_83();
    virtual void virtual_84();
    virtual void virtual_85();
    virtual void virtual_86();
    virtual void virtual_87();
    virtual void virtual_88();
    virtual void virtual_89();
    virtual void virtual_90();
    virtual void virtual_91();
    virtual void virtual_92();
    virtual void virtual_93();
    virtual void virtual_94();
    virtual void virtual_95();
    virtual void virtual_96();
    virtual void virtual_97();
    virtual void virtual_98();
    virtual void virtual_99();
    virtual void virtual_100();
    virtual void virtual_101();
    virtual void virtual_102();
    virtual void virtual_103();
    virtual void virtual_104();
    virtual void virtual_105();
    virtual void virtual_106();
    virtual void virtual_107();
    virtual void virtual_108();
    virtual void virtual_109();
    virtual void virtual_110();
    virtual void virtual_111();
    virtual void virtual_112();
    virtual void virtual_113();
    virtual void virtual_114();
    virtual void virtual_115();
    virtual void virtual_116();
    virtual void virtual_117();
    virtual void virtual_118();
    virtual void virtual_119();
    virtual void virtual_120();
    virtual void virtual_121();
    virtual void virtual_122();
    virtual void virtual_123();
    virtual void virtual_124();
    virtual const NiPoint3& GetPosition();
    virtual void virtual_126();
    virtual void virtual_127();
    virtual void virtual_128();
    virtual void virtual_129();
    virtual void virtual_130();
    virtual void virtual_131();
    virtual void virtual_132();
    virtual void virtual_133();
    virtual void virtual_134();
    virtual void virtual_135();
    virtual void virtual_136();
    virtual void virtual_137();
    virtual void virtual_138();
    virtual void virtual_139();
    virtual void virtual_140();
    virtual void virtual_141();
    virtual void virtual_142();
    virtual void virtual_143();
    virtual void virtual_144();
    virtual void virtual_145();
    virtual void virtual_146();
    virtual void virtual_147();
    virtual void virtual_148();
    virtual void virtual_149();
    virtual void virtual_150();
    virtual void virtual_151();
    virtual void virtual_152();
    virtual void virtual_153();
    virtual void virtual_154();
    virtual void virtual_155();
    virtual void virtual_156();
    virtual void virtual_157();
    virtual void virtual_158();
    virtual void virtual_159();
    virtual void virtual_160();
    virtual void virtual_161();
    virtual void virtual_162();
    virtual void virtual_163();
    virtual void virtual_164();
    virtual void virtual_165();
    virtual void virtual_166();
    virtual void virtual_167();
    virtual void virtual_168();
    virtual void virtual_169();
    virtual void virtual_170();
    virtual void virtual_171();
    virtual void virtual_172();
    virtual void virtual_173();
    virtual void virtual_174();
    virtual void virtual_175();
    virtual void virtual_176();
    virtual void virtual_177();
    virtual Reference* GetPackageTarget();
    TESWorldSpace* TESObjectREFR_GetWorldSpace();
    TESObjectCELL* FUN_008d6f30();
    float FUN_00571600();
};
struct PackageRadiusActor : Reference
{
};
struct Location
{
    bool LookupAndStore(PackageRadiusActor*, Reference*, bool&);
};

extern Setting g_011cde98;
struct Package
{
    TESWorldSpace* FUN_00675a50(PackageRadiusActor*);
    TESObjectCELL* TESPackage_GetLocationCell(PackageRadiusActor*);
    Location* FUN_0055b980();
    int FUN_00676280(PackageRadiusActor*);
    Reference* GetLocationReference_00676140(PackageRadiusActor*);
    NiPoint3 TESPackage_GetLocationCoord(PackageRadiusActor*);
    bool IsTargetWithinRadius(PackageRadiusActor*, int);
};
// @fnv 0x006773a0
// pdb: TESPackage::IsTargetAtLocation | Package.obj | retail, vtable slot, high
// pdb params: apActor, aiExtraRadius
// pdb locals: iRadius, ptargworld, ptargref, bsamespace, dist, btriggered, plocintcell, bGoodPt, plocworld, pLoc, ptargintcell, pRef
bool Package::IsTargetWithinRadius(PackageRadiusActor* apActor, int aiExtraRadius)
{
    if (!apActor || !apActor->GetPackageTarget())
        return false;
    Reference* target2 = apActor->GetPackageTarget();
    TESWorldSpace* targetWorld = target2->TESObjectREFR_GetWorldSpace();
    TESObjectCELL* targetCell = target2->FUN_008d6f30();
    if (targetCell && !targetCell->IsInterior())
        targetCell = 0;
    TESWorldSpace* world7 = FUN_00675a50(apActor);
    TESObjectCELL* kCell = TESPackage_GetLocationCell(apActor);
    if (kCell && !kCell->IsInterior())
        kCell = 0;
    bool same3 = false;
    if (kCell || targetCell)
    {
        if (kCell == targetCell)
            same3 = true;
    }
    else
    {
        if (world7 == targetWorld)
            same3 = true;
    }
    if (!same3)
        return false;
    Location* location4 = FUN_0055b980();
    bool answer8 = false;
    if (location4 && location4->LookupAndStore(apActor, target2, answer8))
        return answer8;
    int radius = FUN_00676280(apActor);
    if (radius == 0 && location4)
    {
        Reference* reference2 = GetLocationReference_00676140(apActor);
        if (reference2)
            radius = (int)reference2->FUN_00571600();
    }
    if (radius == 0 || radius < 0)
        radius = *g_011cde98.Setting_Int();
    radius += aiExtraRadius;
    bool result4 = false;
    NiPoint3 delta7 = TESPackage_GetLocationCoord(apActor) - target2->GetPosition();
    if ((int)delta7.NiPoint3_XYLength() <= radius)
        result4 = true;
    return result4;
}

class TESWorldSpace;
namespace fnv_00677570 {
struct CellStandIn
{
    bool IsInterior();
};
struct RefStandIn
{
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
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual NiPoint3* GetPos();
    CellStandIn* GetParentCell();
};
TESWorldSpace* __fastcall GetRefWorldSpace(RefStandIn*);

struct LocStandIn
{
    bool CheckInRange(::Actor* apPackOwner, RefStandIn* apRef, bool& abRefInsideTriggerOut);
};
struct RadiusSource
{
    float GetRadius();
};
struct IntSetting
{
    int* Int();
};
extern IntSetting g_011cde98;

struct FUN_00677570_shell : public TESPackage
{
    TESWorldSpace* GetActorWorldSpace(::Actor*);
    CellStandIn* GetActorCell(::Actor*);
    LocStandIn* GetLocation();
    int GetPackageRadius();
    RadiusSource* GetRadiusSource(::Actor*);
    NiPoint3 GetLocationPos(::Actor*);
    bool IsTargetInRange(::Actor* apActor, float aiRadius);
};

// @fnv 0x00677570
// pdb: TESPackage::IsTargetAtSecondLocation | Package.obj | retail, object-file run extension, high
// pdb params: apActor, aiRadius
// pdb locals: ptargworld, ptargref, bsamespace, dist, btriggered, plocintcell, bGoodPt, plocworld, pLoc, ptargintcell, iRadius, pRef
bool FUN_00677570_shell::IsTargetInRange(::Actor* apActor, float aiRadius)
{
    RefStandIn* target = reinterpret_cast<RefStandIn*>(apActor->GetPackageTargetRef());
    if (!apActor || !target)
        return false;
    TESWorldSpace* kTargetWorld = GetRefWorldSpace(target);
    CellStandIn* targetCell = target->GetParentCell();
    if (targetCell && !targetCell->IsInterior())
        targetCell = 0;
    TESWorldSpace* actorWorld8 = GetActorWorldSpace(apActor);
    CellStandIn* actorCell3 = GetActorCell(apActor);
    if (actorCell3 && !actorCell3->IsInterior())
        actorCell3 = 0;
    bool sameSpace = false;
    if (actorCell3 || targetCell)
    {
        if (actorCell3 == targetCell)
            sameSpace = true;
    }
    else if (actorWorld8 == kTargetWorld)
    {
        sameSpace = true;
    }
    if (!sameSpace)
        return false;
    LocStandIn* location4 = GetLocation();
    bool inRange2 = false;
    if (location4 && location4->CheckInRange(apActor, target, inRange2))
        return inRange2;
    if (aiRadius < 0.0)
    {
        int packRadius2 = GetPackageRadius();
        int unusedRadius5;
        if (!packRadius2)
            unusedRadius5 = GetPackageRadius();
        if (!packRadius2 && location4)
        {
            RadiusSource* source = GetRadiusSource(apActor);
            if (source)
                packRadius2 = (int)source->GetRadius();
        }
        if (!packRadius2 || packRadius2 < 0)
            packRadius2 = *g_011cde98.Int();
        aiRadius = (float)packRadius2;
    }
    bool result4 = false;
    NiPoint3 delta9 = GetLocationPos(apActor) - *target->GetPos();
    if (aiRadius >= (int)delta9.Length())
        result4 = true;
    return result4;
}
}  // namespace fnv_00677570

// FUN_0067b170 : thiscall; calls the base initialiser, stores the class
// vtable pointer, sets a float and several zero-initialised members, returns this.

extern float DAT_01016410;
extern int DAT_010688ac;

struct FUN_0067b170_cls
{
    void* m_pVTable;
    float m_fValue04;
    int m_iValue08;
    int m_iValue0c;
    unsigned char m_bValue10;
    unsigned char m_bValue11;
    unsigned char pad12[2];
    float m_fValue14;
    unsigned char m_bValue18;
    unsigned char pad19[3];
    int m_iValue1c;

    void FUN_0067ad20();
    FUN_0067b170_cls* UpdateState_0067b170();
};

// Calls FUN_0067ad20, sets the vtable and m_fValue04 from globals, and zeroes the remaining fields before returning this.
// @fnv 0x0067b170
// src: GUESS 0x0067b170 (confidence: low)
// pdb: TESDialoguePackageData::TESDialoguePackageData | PackageDataDialogue.obj | debug, object-file gap fill, medium
FUN_0067b170_cls* FUN_0067b170_cls::UpdateState_0067b170()
{
    FUN_0067ad20();
    m_pVTable = (void*)&DAT_010688ac;
    m_fValue04 = DAT_01016410;
    m_iValue08 = 0;
    m_iValue0c = 0;
    m_bValue10 = 0;
    m_bValue11 = 0;
    m_bValue18 = 0;
    m_iValue1c = 0;
    m_fValue14 = 0.0f;
    return this;
}

void* __cdecl operator new(unsigned int);
struct FUN_0067f030
{
    int kind;
    int object;
    int radius;
    FUN_0067f030();
};

struct FUN_0067b170
{
    int vtable;
    float value;
    int mode;
    int object;
    int state;
    float radius;
    int flags;
    int count;
    FUN_0067b170();
};
struct FUN_0067bfd0
{
    int vtable;
    int value;
    int flags;
    FUN_0067bfd0();
};
struct FUN_0067caa0
{
    int vtable;
    int value;
    int object;
    int kind;
    int flags;
    int count;
    int state;
    int amount;
    int limit;
    FUN_0067caa0();
};
struct FUN_0067c3f0_Class
{
    int vtable;
    int value;
    FUN_0067c3f0_Class();
};
struct PackageDataDeletion
{
    virtual ~PackageDataDeletion();
};
struct PackageResetOps
{
    void SetPackageTarget(void*);
    void TESPackage_SetPackageSecondLocation(void*);
    void SetPackageLocation(void*);
    void* FUN_0055b980();
    void* FUN_00671d10();
    void* FUN_00672dd0();
    void SetDrawWeaponFlag(bool);
    void SandboxSetAllowEating(bool);
    void SandboxSetAllowSleeping(bool);
    void SandboxSetAllowConversation(bool);
    void SandboxSetAllowIdleMarkers(bool);
    void SandboxSetAllowFurniture(bool);
    void SetFlag20(bool);
    void SandboxSetLocationIsLinkedRef(bool);
};
struct TargetResetOps
{
    int FUN_00519b00();
    void FUN_006800b0(int);
};
// @fnv 0x00670fc0
// pdb: TESPackage::SetPackType | Package.obj | debug, call graph, medium
// pdb params: aeType
// pdb locals: ploc
void TESPackage::SetPackageType(int newType)
{
    if (newType == 17)
        newType = 0;
    if (newType != (signed char)type)
    {
        if (pPackData)
            delete reinterpret_cast<PackageDataDeletion*>(pPackData);
        pPackData = 0;
        switch (newType)
        {
        case 4:
        case 5:
        case 6:
        case 13:
            reinterpret_cast<PackageResetOps*>(this)->SetPackageTarget(0);
            break;
        case 12:
            reinterpret_cast<PackageResetOps*>(this)->SetPackageTarget(0);
            reinterpret_cast<PackageResetOps*>(this)->TESPackage_SetPackageSecondLocation(0);
            break;
        case 0:
        case 1:
        case 2:
        case 8:
        case 9:
        case 10:
        case 11:
        case 14:
        case 16:
            reinterpret_cast<PackageResetOps*>(this)->TESPackage_SetPackageSecondLocation(0);
            break;
        case 7:
            reinterpret_cast<PackageResetOps*>(this)->SetPackageLocation(0);
            break;
        }
        switch (newType)
        {
        case 9:
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_0055b980())
                pPackLoc = reinterpret_cast<LocationData*>(new FUN_0067f030);
            pPackData = reinterpret_cast<TESPatrolPackageData*>(new FUN_0067acf0);
            break;
        case 2:
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_00671d10())
                pPackTarg = reinterpret_cast<TargetData*>(new PackageTargetRecord);
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_0055b980())
                pPackLoc = reinterpret_cast<LocationData*>(new FUN_0067f030);
            pPackData = reinterpret_cast<TESPatrolPackageData*>(new TESEscortPackageData);
            break;
        case 15:
        case 28:
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_00671d10())
                pPackTarg = reinterpret_cast<TargetData*>(new PackageTargetRecord);
            pPackData = reinterpret_cast<TESPatrolPackageData*>(new FUN_0067b170);
            break;
        case 1:
            pPackData = reinterpret_cast<TESPatrolPackageData*>(new FUN_0067bfd0);
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_00671d10())
                pPackTarg = reinterpret_cast<TargetData*>(new PackageTargetRecord);
            break;
        case 0:
        case 7:
        case 14:
        case 17:
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_00671d10())
                pPackTarg = reinterpret_cast<TargetData*>(new PackageTargetRecord);
            break;
        case 8:
            pPackData = reinterpret_cast<TESPatrolPackageData*>(new FUN_0067c770);
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_0055b980())
                pPackLoc = reinterpret_cast<LocationData*>(new FUN_0067f030);
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_00671d10())
                pPackTarg = reinterpret_cast<TargetData*>(new PackageTargetRecord);
            break;
        case 16:
            reinterpret_cast<PackageResetOps*>(this)->SetDrawWeaponFlag(true);
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_00671d10())
                pPackTarg = reinterpret_cast<TargetData*>(new PackageTargetRecord);
            pPackData = reinterpret_cast<TESPatrolPackageData*>(new FUN_0067caa0);
            break;
        case 13:
            pPackData = reinterpret_cast<TESPatrolPackageData*>(new FUN_0067c3f0_Class);
            break;
        case 3:
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_00671d10())
                pPackTarg = reinterpret_cast<TargetData*>(new PackageTargetRecord);
            if (!reinterpret_cast<TargetResetOps*>(pPackTarg)->FUN_00519b00())
                reinterpret_cast<TargetResetOps*>(pPackTarg)->FUN_006800b0(2);
            pPackData = reinterpret_cast<TESPatrolPackageData*>(new FUN_0067b950);
        case 4:
        case 5:
        case 6:
        case 12:
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_0055b980())
                pPackLoc = reinterpret_cast<LocationData*>(new FUN_0067f030);
            break;
        }
        *reinterpret_cast<unsigned short*>(&specificFlags) = 0;
        switch (newType)
        {
        case 12:
            reinterpret_cast<PackageResetOps*>(this)->SandboxSetAllowEating(true);
            reinterpret_cast<PackageResetOps*>(this)->SandboxSetAllowSleeping(true);
            reinterpret_cast<PackageResetOps*>(this)->SandboxSetAllowConversation(true);
            reinterpret_cast<PackageResetOps*>(this)->SandboxSetAllowIdleMarkers(true);
            reinterpret_cast<PackageResetOps*>(this)->SandboxSetAllowFurniture(true);
            reinterpret_cast<PackageResetOps*>(this)->SetFlag20(true);
            reinterpret_cast<PackageResetOps*>(this)->SandboxSetLocationIsLinkedRef(false);
        }
        type = (char)newType;
        switch (newType)
        {
        case 9:
            if (!reinterpret_cast<PackageResetOps*>(this)->FUN_00672dd0())
            {
                FUN_0067f030* location = new FUN_0067f030;
                reinterpret_cast<PackageResetOps*>(this)->TESPackage_SetPackageSecondLocation(location);
                delete reinterpret_cast<FUN_00670b30*>(location);
            }
        }
    }
}

struct PackageAccessor
{
    int FUN_0055b980();
    int FUN_00671d10();
    int TESPackage_GetPackageSchedule();
    int FUN_00441110();
    int FUN_0087eaa0();
    int FUN_005f36f0();
    int FUN_006733e0();
    int NiAVObject_GetParent();
};
struct CopyItem
{
    unsigned int unk00, unk04, unk08, unk0c;
    void Copy(CopyItem*);
};
struct PackageCopy : TESPackage
{
    void TESForm_CopyAllComponents(TESPackage*);
    void SetPackageLocation(int);
    void SetPackageTarget(int);
    void FUN_00673180(int);
    void FUN_0050f9a0(int);
    void TESPackage_SetPackageConditions(int);
    void TESPackage_SetPackageIdles(int);
    void FUN_00673400(int);
    void SetPackageType(::PTYPE);
    void CopyFromPackage(TESForm*);
};
// Copies package data from another TESPackage into this one, including accessor values, fields, data, items and flags.
// @fnv 0x00673290
// pdb: TESPackage::Copy | Package.obj | retail, vtable slot, high
// pdb params: apCopy
// pdb locals: pcopy
void PackageCopy::CopyFromPackage(TESForm* apCopy)
{
    TESPackage* p = dynamic_cast<TESPackage*>(apCopy);
    if (!p)
        return;
    TESForm_CopyAllComponents(p);
    SetPackageLocation(((PackageAccessor*)p)->FUN_0055b980());
    SetPackageTarget(((PackageAccessor*)p)->FUN_00671d10());
    FUN_00673180(((PackageAccessor*)p)->TESPackage_GetPackageSchedule());
    FUN_0050f9a0(((PackageAccessor*)p)->FUN_00441110());
    behaviorFlags = p->behaviorFlags;
    TESPackage_SetPackageConditions(((PackageAccessor*)p)->FUN_0087eaa0());
    TESPackage_SetPackageIdles(((PackageAccessor*)p)->FUN_005f36f0());
    FUN_00673400(((PackageAccessor*)p)->FUN_006733e0());
    SetPackageType(static_cast<::PTYPE>(p->GetPackType()));
    *reinterpret_cast<unsigned short*>(&specificFlags) = *reinterpret_cast<unsigned short*>(&p->specificFlags);
    if (pPackData)
        pPackData->Copy(reinterpret_cast<TESPatrolPackageData*>(p->pPackData));
    reinterpret_cast<CopyItem*>(&OnBegin)->Copy(reinterpret_cast<CopyItem*>(&((PackageCopy*)apCopy)->OnBegin));
    reinterpret_cast<CopyItem*>(&OnEnd)->Copy(reinterpret_cast<CopyItem*>(&((PackageCopy*)apCopy)->OnEnd));
    reinterpret_cast<CopyItem*>(&OnChange)->Copy(reinterpret_cast<CopyItem*>(&((PackageCopy*)apCopy)->OnChange));
    ePROCEDURE_TYPE = ((PackageAccessor*)p)->NiAVObject_GetParent();
}

extern "C" void* _alloca(size_t);
void* ourMemset(void*, int, unsigned int);
struct PkgFile
{
    unsigned char FUN_00472660();
    int TESFile_GetTESChunk();
    unsigned int GetField25C();
    bool FUN_00401680();
    void FUN_00472890(void*, unsigned int);
    bool FUN_004726f0();
    void ReadChunkInt(unsigned int*);
};
struct PkgGeneral
{
    unsigned int flags;
    char type;
    char unk05;
    short unk06;
    int unk08;
    void PACKAGE_DATA_Endian();
};
struct PkgLocationRecord
{
    int type, id, radius;
    void PACK_LOC_FILE_Endian();
};
struct PkgDialogueRecord
{
    int unk00, unk04, unk08, unk0c, unk10, unk14;
    void PACK_DIALOGUE_DATA_Endian();
};
struct PkgFindRecord
{
    int value;
    void QuestPerkEntryData_Endian();
};
struct PkgEscortRecord
{
    int value;
    void QuestPerkEntryData_Endian();
};
struct PkgWanderRecord2
{
    int unk00, unk04, unk08, unk0c, unk10;
    void PACK_USE_WEAPON_DATA_PKW2_Endian();
};
struct PkgWanderRecord3
{
    int unk00, unk04, unk08, unk0c, unk10, unk14;
    void PACK_USE_WEAPON_DATA_PKW2_Endian();
};
struct PkgPatrolRecord
{
    unsigned short value;
    void FUN_00483710();
};
struct PkgTargetRecord
{
    int type, id, count, unk0c;
    void OBJ_WEAP_VATS_SPECIAL_Endian();
};
struct PkgScheduleRecord
{
    int time, duration;
    void PACK_SCHED_DATA_Endian();
};
struct PkgLocation
{
    int type, id, radius;
    PkgLocation(const PkgLocationRecord&);
    ~PkgLocation();
};
struct PkgTarget
{
    int type, id, count, unk0c;
    PkgTarget(const PkgTargetRecord&);
    ~PkgTarget();
};
struct PkgSchedule
{
    int time, duration;
    PkgSchedule(const PkgScheduleRecord&);
    ~PkgSchedule();
};
struct PkgData
{
    virtual ~PkgData();
    int unk04;
};
struct PkgDialogue : PkgData
{
    int unk08, unk0c, unk10, unk14, unk18, unk1c;
    PkgDialogue(PkgDialogueRecord);
};
struct PkgFind : PkgData
{
    int unk08;
    PkgFind(PkgFindRecord);
};
struct PkgEscort : PkgData
{
    int unk08;
    PkgEscort(const PkgEscortRecord&);
};
struct PkgWander : PkgData
{
    int unk08, unk0c, unk10, unk14, unk18, unk1c, unk20;
    PkgWander(PkgWanderRecord2);
    PkgWander(PkgWanderRecord3);
};
struct PkgPatrol : PkgData
{
    PkgPatrol(unsigned short);
};
struct PkgLocationData
{
    int unk00, unk04, unk08;
    PkgLocation* location;
};
struct PkgTravelData
{
    int unk00;
    PkgTarget* target;
    PkgLocation* location;
};
struct PkgIdle
{
    int unk00, unk04, unk08, unk0c;
    PkgIdle();
    void FUN_00479c40(PkgFile*);
};
struct PkgConditions
{
    void FUN_00680960(PkgFile*);
};
struct PkgEvent
{
    int unk00, unk04, unk08, unk0c;
    void FUN_0067dd20(PkgFile*);
};
struct PkgLoad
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
    virtual void LoadBounds(PkgFile*);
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
    virtual void SetEditorID(const char*);
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    PkgGeneral general;
    PkgData* data;
    int unk2c, unk30;
    PkgIdle* idle;
    int unk38, unk3c, unk40, unk44, unk48;
    PkgEvent onBegin, onEnd, onChange;
    void CallWithThis(PkgFile*);
    void SetPackageType(int);
    void SetPackageLocation(const PkgLocation&);
    int FUN_0041ca90();
    void TESPackage_SetPackageSecondLocation(const PkgLocation&);
    void FUN_00673180(const PkgSchedule&);
    void SetPackageTarget(const PkgTarget&);
    void FUN_00673400(unsigned int);
    PkgConditions* FUN_0087eaa0();
    bool LoadFromFile(PkgFile*);
};
// @fnv 0x00673a40
// pdb: TESPackage::Load | Package.obj | retail, vtable slot, high
// pdb params: apFile
// pdb locals: formid, pMessage, PData, packLocation, PLData, PEData, useWeaponData, patrolData, loc, pddata, PTData, PSData, packSchedule, packTarget, itempint
bool PkgLoad::LoadFromFile(PkgFile* apFile)
{
    unsigned char type = apFile->FUN_00472660();
    if (type != 0x49)
        return false;
    CallWithThis(apFile);
    do
    {
        switch (apFile->TESFile_GetTESChunk())
        {
        case 0x44494445: {
            char* editor = (char*)_alloca(apFile->GetField25C());
            apFile->FUN_00472890(editor, 512);
            SetEditorID(editor);
            break;
        }
        case 0x444e424f:
            LoadBounds(apFile);
            break;
        case 0x54444b50: {
            PkgGeneral record;
            ourMemset(&record, 0, 12);
            apFile->FUN_00472890(&record, 12);
            if (apFile->FUN_00401680())
                record.PACKAGE_DATA_Endian();
            SetPackageType(record.type);
            general = record;
            break;
        }
        case 0x54444c50: {
            PkgLocationRecord locationRecord2;
            ourMemset(&locationRecord2, 0, 12);
            apFile->FUN_00472890(&locationRecord2, 12);
            if (apFile->FUN_00401680())
                locationRecord2.PACK_LOC_FILE_Endian();
            PkgLocation location2(locationRecord2);
            SetPackageLocation(location2);
            break;
        }
        case 0x44444b50: {
            PkgDialogueRecord record;
            ourMemset(&record, 0, 24);
            apFile->FUN_00472890(&record, 24);
            if (apFile->FUN_00401680())
                record.PACK_DIALOGUE_DATA_Endian();
            delete data;
            data = 0;
            data = new PkgDialogue(record);
            break;
        }
        case 0x44464b50: {
            PkgFindRecord record;
            ourMemset(&record, 0, 4);
            apFile->FUN_00472890(&record, 4);
            if (apFile->FUN_00401680())
                record.QuestPerkEntryData_Endian();
            delete data;
            data = 0;
            data = new PkgFind(record);
            break;
        }
        case 0x32454b50: {
            PkgEscortRecord record;
            ourMemset(&record, 0, 4);
            apFile->FUN_00472890(&record, 4);
            if (apFile->FUN_00401680())
                record.QuestPerkEntryData_Endian();
            delete data;
            data = 0;
            data = new PkgEscort(record);
            break;
        }
        case 0x32574b50: {
            PkgWanderRecord2 record;
            ourMemset(&record, 0, 20);
            apFile->FUN_00472890(&record, 20);
            if (apFile->FUN_00401680())
                record.PACK_USE_WEAPON_DATA_PKW2_Endian();
            delete data;
            data = new PkgWander(record);
            break;
        }
        case 0x33574b50: {
            PkgWanderRecord3 record;
            ourMemset(&record, 0, 24);
            apFile->FUN_00472890(&record, 24);
            if (apFile->FUN_00401680())
                record.PACK_USE_WEAPON_DATA_PKW2_Endian();
            delete data;
            data = new PkgWander(record);
            break;
        }
        case 0x54504b50: {
            PkgPatrolRecord record;
            ourMemset(&record, 0, 2);
            apFile->FUN_00472890(&record, 2);
            if (apFile->FUN_00401680())
                record.FUN_00483710();
            delete data;
            data = new PkgPatrol(record.value);
            break;
        }
        case 0x32444c50: {
            PkgLocationRecord record;
            ourMemset(&record, 0, 12);
            apFile->FUN_00472890(&record, 12);
            if (apFile->FUN_00401680())
                record.PACK_LOC_FILE_Endian();
            switch (FUN_0041ca90())
            {
            case 15:
            case 28: {
                PkgLocationData* other = (PkgLocationData*)data;
                other->location = new PkgLocation(record);
                break;
            }
            case 16: {
                PkgTravelData* other = (PkgTravelData*)data;
                other->location = new PkgLocation(record);
                break;
            }
            default:
                PkgLocation location(record);
                TESPackage_SetPackageSecondLocation(location);
                break;
            }
            break;
        }
        case 0x32445450: {
            PkgTargetRecord record;
            ourMemset(&record, 0, 16);
            apFile->FUN_00472890(&record, 16);
            if (apFile->FUN_00401680())
                record.OBJ_WEAP_VATS_SPECIAL_Endian();
            switch (FUN_0041ca90())
            {
            case 16: {
                PkgTravelData* other = (PkgTravelData*)data;
                delete other->target;
                other->target = new PkgTarget(record);
                break;
            }
            }
            break;
        }
        case 0x54445350: {
            PkgScheduleRecord scheduleRecord;
            ourMemset(&scheduleRecord, 0, 8);
            apFile->FUN_00472890(&scheduleRecord, 8);
            if (apFile->FUN_00401680())
                scheduleRecord.PACK_SCHED_DATA_Endian();
            PkgSchedule aSchedule(scheduleRecord);
            FUN_00673180(aSchedule);
            break;
        }
        case 0x54445450: {
            PkgTargetRecord record;
            ourMemset(&record, 0, 16);
            apFile->FUN_00472890(&record, 16);
            if (apFile->FUN_00401680())
                record.OBJ_WEAP_VATS_SPECIAL_Endian();
            PkgTarget target(record);
            SetPackageTarget(target);
            break;
        }
        case 0x4d414e43: {
            unsigned int combat = 0;
            apFile->ReadChunkInt(&combat);
            FUN_00673400(combat);
            break;
        }
        case 0x41445443:
            FUN_0087eaa0()->FUN_00680960(apFile);
            break;
        case 0x414c4449:
        case 0x424c4449:
        case 0x434c4449:
        case 0x464c4449:
        case 0x4e4c4449:
        case 0x544c4449:
            if (!idle)
                idle = new PkgIdle;
            idle->FUN_00479c40(apFile);
            break;
        case 0x41424f50:
            apFile->FUN_004726f0();
            onBegin.FUN_0067dd20(apFile);
            break;
        case 0x41454f50:
            apFile->FUN_004726f0();
            onEnd.FUN_0067dd20(apFile);
            break;
        case 0x41434f50:
            apFile->FUN_004726f0();
            onChange.FUN_0067dd20(apFile);
            break;
        }
    } while (apFile->FUN_004726f0());
    return true;
}

struct World74;
struct Package74;
struct Ref74;
struct Process74
{
    virtual void virtual_0();
    virtual void virtual_1();
    virtual void virtual_2();
    virtual void virtual_3();
    virtual void virtual_4();
    virtual void virtual_5();
    virtual void virtual_6();
    virtual void virtual_7();
    virtual void virtual_8();
    virtual void virtual_9();
    virtual void virtual_10();
    virtual void virtual_11();
    virtual void virtual_12();
    virtual void virtual_13();
    virtual void virtual_14();
    virtual void virtual_15();
    virtual void virtual_16();
    virtual void virtual_17();
    virtual void virtual_18();
    virtual void virtual_19();
    virtual void virtual_20();
    virtual void virtual_21();
    virtual void virtual_22();
    virtual void virtual_23();
    virtual void virtual_24();
    virtual void virtual_25();
    virtual void virtual_26();
    virtual void virtual_27();
    virtual void virtual_28();
    virtual void virtual_29();
    virtual void virtual_30();
    virtual void virtual_31();
    virtual void virtual_32();
    virtual void virtual_33();
    virtual void virtual_34();
    virtual void virtual_35();
    virtual void virtual_36();
    virtual void virtual_37();
    virtual void virtual_38();
    virtual void virtual_39();
    virtual void virtual_40();
    virtual void virtual_41();
    virtual void virtual_42();
    virtual void virtual_43();
    virtual void virtual_44();
    virtual void virtual_45();
    virtual void virtual_46();
    virtual void virtual_47();
    virtual void virtual_48();
    virtual void virtual_49();
    virtual void virtual_50();
    virtual void virtual_51();
    virtual void virtual_52();
    virtual void virtual_53();
    virtual void virtual_54();
    virtual void virtual_55();
    virtual void virtual_56();
    virtual void virtual_57();
    virtual void virtual_58();
    virtual void virtual_59();
    virtual void virtual_60();
    virtual void virtual_61();
    virtual void virtual_62();
    virtual void virtual_63();
    virtual void virtual_64();
    virtual void virtual_65();
    virtual void virtual_66();
    virtual void virtual_67();
    virtual void virtual_68();
    virtual void virtual_69();
    virtual void virtual_70();
    virtual void virtual_71();
    virtual void virtual_72();
    virtual void virtual_73();
    virtual void virtual_74();
    virtual void virtual_75();
    virtual void virtual_76();
    virtual void virtual_77();
    virtual void virtual_78();
    virtual void virtual_79();
    virtual void virtual_80();
    virtual void virtual_81();
    virtual void virtual_82();
    virtual void virtual_83();
    virtual void virtual_84();
    virtual void virtual_85();
    virtual void virtual_86();
    virtual void virtual_87();
    virtual void virtual_88();
    virtual void virtual_89();
    virtual void virtual_90();
    virtual void virtual_91();
    virtual void virtual_92();
    virtual void virtual_93();
    virtual void virtual_94();
    virtual void virtual_95();
    virtual void virtual_96();
    virtual void virtual_97();
    virtual void virtual_98();
    virtual void virtual_99();
    virtual void virtual_100();
    virtual void virtual_101();
    virtual void virtual_102();
    virtual void virtual_103();
    virtual void virtual_104();
    virtual void virtual_105();
    virtual void virtual_106();
    virtual void virtual_107();
    virtual void virtual_108();
    virtual void virtual_109();
    virtual void virtual_110();
    virtual void virtual_111();
    virtual void virtual_112();
    virtual void virtual_113();
    virtual void virtual_114();
    virtual void virtual_115();
    virtual void virtual_116();
    virtual void virtual_117();
    virtual void virtual_118();
    virtual void virtual_119();
    virtual void virtual_120();
    virtual void virtual_121();
    virtual void virtual_122();
    virtual void virtual_123();
    virtual void virtual_124();
    virtual void virtual_125();
    virtual void virtual_126();
    virtual void virtual_127();
    virtual void virtual_128();
    virtual void virtual_129();
    virtual void virtual_130();
    virtual void virtual_131();
    virtual void virtual_132();
    virtual void virtual_133();
    virtual void virtual_134();
    virtual void virtual_135();
    virtual void virtual_136();
    virtual void virtual_137();
    virtual void virtual_138();
    virtual void virtual_139();
    virtual void virtual_140();
    virtual void virtual_141();
    virtual void virtual_142();
    virtual void virtual_143();
    virtual void virtual_144();
    virtual void virtual_145();
    virtual void virtual_146();
    virtual void virtual_147();
    virtual void virtual_148();
    virtual void virtual_149();
    virtual void virtual_150();
    virtual void virtual_151();
    virtual void virtual_152();
    virtual void virtual_153();
    virtual void virtual_154();
    virtual void virtual_155();
    virtual void virtual_156();
    virtual void virtual_157();
    virtual void virtual_158();
    virtual Package74* m_kProcessData();
    virtual void virtual_160();
    virtual void virtual_161();
    virtual void virtual_162();
    virtual void virtual_163();
    virtual void virtual_164();
    virtual void virtual_165();
    virtual void virtual_166();
    virtual void virtual_167();
    virtual void virtual_168();
    virtual void virtual_169();
    virtual void virtual_170();
    virtual void virtual_171();
    virtual void virtual_172();
    virtual void virtual_173();
    virtual void virtual_174();
    virtual void virtual_175();
    virtual void virtual_176();
    virtual void virtual_177();
    virtual void virtual_178();
    virtual void virtual_179();
    virtual void virtual_180();
    virtual void virtual_181();
    virtual void virtual_182();
    virtual void virtual_183();
    virtual void virtual_184();
    virtual void virtual_185();
    virtual void virtual_186();
    virtual void virtual_187();
    virtual void virtual_188();
    virtual void virtual_189();
    virtual void virtual_190();
    virtual void virtual_191();
    virtual void virtual_192();
    virtual void virtual_193();
    virtual void virtual_194();
    virtual void virtual_195();
    virtual void virtual_196();
    virtual void virtual_197();
    virtual void virtual_198();
    virtual void virtual_199();
    virtual void virtual_200();
    virtual void virtual_201();
    virtual void virtual_202();
    virtual void virtual_203();
    virtual void virtual_204();
    virtual void virtual_205();
    virtual void virtual_206();
    virtual void virtual_207();
    virtual void virtual_208();
    virtual void virtual_209();
    virtual void virtual_210();
    virtual void virtual_211();
    virtual void virtual_212();
    virtual void virtual_213();
    virtual void virtual_214();
    virtual void virtual_215();
    virtual void virtual_216();
    virtual void virtual_217();
    virtual void virtual_218();
    virtual void virtual_219();
    virtual void virtual_220();
    virtual void virtual_221();
    virtual void virtual_222();
    virtual void virtual_223();
    virtual void virtual_224();
    virtual void virtual_225();
    virtual void virtual_226();
    virtual void virtual_227();
    virtual void virtual_228();
    virtual void virtual_229();
    virtual void virtual_230();
    virtual void virtual_231();
    virtual void virtual_232();
    virtual void virtual_233();
    virtual void virtual_234();
    virtual void virtual_235();
    virtual void virtual_236();
    virtual void virtual_237();
    virtual void virtual_238();
    virtual void virtual_239();
    virtual void virtual_240();
    virtual void virtual_241();
    virtual void virtual_242();
    virtual void virtual_243();
    virtual void virtual_244();
    virtual void virtual_245();
    virtual void virtual_246();
    virtual void virtual_247();
    virtual void virtual_248();
    virtual void virtual_249();
    virtual void virtual_250();
    virtual void virtual_251();
    virtual void virtual_252();
    virtual void virtual_253();
    virtual void virtual_254();
    virtual void virtual_255();
    virtual void virtual_256();
    virtual void virtual_257();
    virtual void virtual_258();
    virtual void virtual_259();
    virtual void virtual_260();
    virtual void virtual_261();
    virtual void virtual_262();
    virtual void virtual_263();
    virtual void virtual_264();
    virtual void virtual_265();
    virtual void virtual_266();
    virtual void virtual_267();
    virtual void virtual_268();
    virtual void virtual_269();
    virtual void virtual_270();
    virtual void virtual_271();
    virtual void virtual_272();
    virtual void virtual_273();
    virtual void virtual_274();
    virtual void virtual_275();
    virtual void virtual_276();
    virtual void virtual_277();
    virtual void virtual_278();
    virtual void virtual_279();
    virtual void virtual_280();
    virtual void virtual_281();
    virtual void virtual_282();
    virtual void virtual_283();
    virtual void virtual_284();
    virtual void virtual_285();
    virtual void virtual_286();
    virtual void virtual_287();
    virtual void virtual_288();
    virtual void virtual_289();
    virtual void virtual_290();
    virtual void virtual_291();
    virtual void virtual_292();
    virtual void virtual_293();
    virtual void virtual_294();
    virtual void virtual_295();
    virtual void virtual_296();
    virtual void virtual_297();
    virtual void virtual_298();
    virtual void virtual_299();
    virtual void virtual_300();
    virtual void virtual_301();
    virtual void virtual_302();
    virtual void virtual_303();
    virtual void virtual_304();
    virtual void virtual_305();
    virtual void virtual_306();
    virtual void virtual_307();
    virtual void virtual_308();
    virtual void virtual_309();
    virtual void virtual_310();
    virtual void virtual_311();
    virtual void virtual_312();
    virtual void virtual_313();
    virtual void virtual_314();
    virtual void virtual_315();
    virtual void virtual_316();
    virtual void virtual_317();
    virtual void virtual_318();
    virtual void virtual_319();
    virtual void virtual_320();
    virtual void virtual_321();
    virtual void virtual_322();
    virtual void virtual_323();
    virtual void virtual_324();
    virtual void virtual_325();
    virtual void virtual_326();
    virtual Ref74* CurrentTarget();
};
struct Ref74
{
    virtual void virtual_0();
    virtual void virtual_1();
    virtual void virtual_2();
    virtual void virtual_3();
    virtual void virtual_4();
    virtual void virtual_5();
    virtual void virtual_6();
    virtual void virtual_7();
    virtual void virtual_8();
    virtual void virtual_9();
    virtual void virtual_10();
    virtual void virtual_11();
    virtual void virtual_12();
    virtual void virtual_13();
    virtual void virtual_14();
    virtual void virtual_15();
    virtual void virtual_16();
    virtual void virtual_17();
    virtual void virtual_18();
    virtual void virtual_19();
    virtual void virtual_20();
    virtual void virtual_21();
    virtual void virtual_22();
    virtual void virtual_23();
    virtual void virtual_24();
    virtual void virtual_25();
    virtual void virtual_26();
    virtual void virtual_27();
    virtual void virtual_28();
    virtual void virtual_29();
    virtual void virtual_30();
    virtual void virtual_31();
    virtual void virtual_32();
    virtual void virtual_33();
    virtual void virtual_34();
    virtual void virtual_35();
    virtual void virtual_36();
    virtual void virtual_37();
    virtual void virtual_38();
    virtual void virtual_39();
    virtual void virtual_40();
    virtual void virtual_41();
    virtual void virtual_42();
    virtual void virtual_43();
    virtual void virtual_44();
    virtual void virtual_45();
    virtual void virtual_46();
    virtual void virtual_47();
    virtual void virtual_48();
    virtual void virtual_49();
    virtual void virtual_50();
    virtual void virtual_51();
    virtual void virtual_52();
    virtual void virtual_53();
    virtual void virtual_54();
    virtual void virtual_55();
    virtual void virtual_56();
    virtual void virtual_57();
    virtual void virtual_58();
    virtual void virtual_59();
    virtual void virtual_60();
    virtual void virtual_61();
    virtual void virtual_62();
    virtual void virtual_63();
    virtual void virtual_64();
    virtual void virtual_65();
    virtual void virtual_66();
    virtual void virtual_67();
    virtual void virtual_68();
    virtual void virtual_69();
    virtual void virtual_70();
    virtual void virtual_71();
    virtual void virtual_72();
    virtual void virtual_73();
    virtual void virtual_74();
    virtual void virtual_75();
    virtual void virtual_76();
    virtual void virtual_77();
    virtual void virtual_78();
    virtual void virtual_79();
    virtual void virtual_80();
    virtual void virtual_81();
    virtual void virtual_82();
    virtual void virtual_83();
    virtual void virtual_84();
    virtual void virtual_85();
    virtual void virtual_86();
    virtual void virtual_87();
    virtual void virtual_88();
    virtual void virtual_89();
    virtual void virtual_90();
    virtual void virtual_91();
    virtual void virtual_92();
    virtual void virtual_93();
    virtual void virtual_94();
    virtual void virtual_95();
    virtual void virtual_96();
    virtual void virtual_97();
    virtual void virtual_98();
    virtual void virtual_99();
    virtual void virtual_100();
    virtual void virtual_101();
    virtual void virtual_102();
    virtual void virtual_103();
    virtual void virtual_104();
    virtual void virtual_105();
    virtual void virtual_106();
    virtual void virtual_107();
    virtual void virtual_108();
    virtual void virtual_109();
    virtual void virtual_110();
    virtual void virtual_111();
    virtual void virtual_112();
    virtual void virtual_113();
    virtual void virtual_114();
    virtual void virtual_115();
    virtual void virtual_116();
    virtual void virtual_117();
    virtual void virtual_118();
    virtual void virtual_119();
    virtual void virtual_120();
    virtual void virtual_121();
    virtual void virtual_122();
    virtual void virtual_123();
    virtual void virtual_124();
    virtual void virtual_125();
    virtual void virtual_126();
    virtual void virtual_127();
    virtual void virtual_128();
    virtual void virtual_129();
    virtual void virtual_130();
    virtual void virtual_131();
    virtual void virtual_132();
    virtual void virtual_133();
    virtual void virtual_134();
    virtual void virtual_135();
    virtual void virtual_136();
    virtual void virtual_137();
    virtual void virtual_138();
    virtual void virtual_139();
    virtual void virtual_140();
    virtual void virtual_141();
    virtual void virtual_142();
    virtual void virtual_143();
    virtual void virtual_144();
    virtual void virtual_145();
    virtual void virtual_146();
    virtual void virtual_147();
    virtual void virtual_148();
    virtual void virtual_149();
    virtual void virtual_150();
    virtual void virtual_151();
    virtual void virtual_152();
    virtual void virtual_153();
    virtual void virtual_154();
    virtual void virtual_155();
    virtual void virtual_156();
    virtual void virtual_157();
    virtual void virtual_158();
    virtual void virtual_159();
    virtual void virtual_160();
    virtual void virtual_161();
    virtual void virtual_162();
    virtual void virtual_163();
    virtual void virtual_164();
    virtual World74* ParentWorld();
    Ref74* GetLinkedRef();
    Process74* GetProcess();
    World74* TESObjectREFR_GetPackageStartLocationWorld();
};
World74* __fastcall TESObjectREFR_GetWorldSpace(Ref74*);

struct Other74
{
    World74* FUN_0054ddd0();
};
struct Location74
{
    unsigned int PackageLocation_GetLocType();
    Other74* FUN_0067f3e0();
    Ref74* FUN_0067f390();
};
struct Package74
{
    Location74* FUN_00672dd0();
    int FUN_0041ca90();
    World74* TESPackage_GetSecondLocationWorld(Ref74* apActor);
};
struct PlayerPackage74 : Package74
{
    unsigned int unk00;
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
    Ref74* target;
};
// @fnv 0x00674fd0
// src: XBOX_PDB 0x00674fd0
// pdb: TESPackage::GetSecondLocationWorld | Package.obj | retail, upstream name already matches, high
// pdb params: apActor
// pdb locals: pretworld, ploc, pref, ppack
World74* Package74::TESPackage_GetSecondLocationWorld(Ref74* apActor)
{
    World74* world = 0;
    Location74* loc3 = FUN_00672dd0();
    if (loc3 && loc3->PackageLocation_GetLocType() != 2)
    {
        switch (loc3->PackageLocation_GetLocType())
        {
        case 1:
            if (loc3->FUN_0067f3e0())
                world = loc3->FUN_0067f3e0()->FUN_0054ddd0();
            break;
        case 0:
            if (loc3->FUN_0067f390())
                world = TESObjectREFR_GetWorldSpace(loc3->FUN_0067f390());
            break;
        case 6:
            if (apActor && apActor->GetLinkedRef())
                world = TESObjectREFR_GetWorldSpace(apActor->GetLinkedRef());
            break;
        case 3:
            if (apActor)
                world = apActor->ParentWorld();
            break;
        case 4:
        case 5:
            if (apActor && apActor->GetProcess() && apActor->GetProcess()->m_kProcessData() == this)
            {
                Ref74* target = apActor->GetProcess()->CurrentTarget();
                if (target)
                    world = TESObjectREFR_GetWorldSpace(target);
                else
                    world = TESObjectREFR_GetWorldSpace(apActor);
            }
            else if (apActor == reinterpret_cast<Ref74*>(g_thePlayer) && FUN_0041ca90() == 28)
            {
                PlayerPackage74* playerPackage = static_cast<PlayerPackage74*>(this);
                if (playerPackage->target)
                    world = TESObjectREFR_GetWorldSpace(playerPackage->target);
            }
            break;
        }
    }
    else if (apActor)
        world = apActor->TESObjectREFR_GetPackageStartLocationWorld();
    return world;
}


extern const NiPoint3 NiPoint3_ZERO;
struct PHost;
struct Proc;
struct Ref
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
    virtual NiPoint3 Center();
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
    virtual const NiPoint3& Position();
    Ref* GetLinkedRef();
    Proc* FUN_008d8520();
    const NiPoint3& Actor_GetStartLocationOrPosition();
};
struct Proc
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
    virtual PHost* Package();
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
    virtual Ref* Target();
};
struct Cell
{
    Ref* TESObjectCELL_GetFirstRefr();
    bool IsInterior();
    int FUN_00544c30();
    int FUN_00544c60();
};
struct Loc
{
    unsigned int PackageLocation_GetLocType();
    Cell* FUN_0067f3e0();
    Ref* FUN_0067f390();
};
struct PHost
{
    Loc* FUN_00672dd0();
    int GetPackType();
    NiPoint3 TESPackage_GetSecondLocationCoord(Ref* apActor);
};
struct Special : PHost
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
    Ref* target;
};
extern Ref* _g_thePlayer;

// @fnv 0x00675360
// src: COMMUNITY 0x00675360
// pdb: TESPackage::GetSecondLocationCoord | Package.obj | retail, upstream name already matches, high
// pdb params: apActor
// pdb locals: pLoc, locPt, pcell, pref, ppack
NiPoint3 PHost::TESPackage_GetSecondLocationCoord(Ref* apActor)
{
    Loc* location = FUN_00672dd0();
    NiPoint3 position = NiPoint3_ZERO;
    if (location && location->PackageLocation_GetLocType() != 2)
    {
        switch (location->PackageLocation_GetLocType())
        {
        case 1: {
            Cell* cell = location->FUN_0067f3e0();
            if (cell)
            {
                Ref* reference = cell->TESObjectCELL_GetFirstRefr();
                if (reference)
                    position = reference->Position();
                else if (!cell->IsInterior())
                {
                    position.x = float(location->FUN_0067f3e0()->FUN_00544c30() << 12);
                    position.y = float(location->FUN_0067f3e0()->FUN_00544c60() << 12);
                    position.z = 0;
                }
            }
            break;
        }
        case 0:
            if (location->FUN_0067f390())
                position = location->FUN_0067f390()->Position();
            break;
        case 6:
            if (apActor && apActor->GetLinkedRef())
                position = apActor->GetLinkedRef()->Position();
            break;
        case 3:
            if (apActor)
                position = apActor->Center();
            break;
        case 4:
        case 5:
            if (apActor && apActor->FUN_008d8520() && apActor->FUN_008d8520()->Package() == this)
            {
                Ref* target = apActor->FUN_008d8520()->Target();
                if (target)
                    position = target->Position();
                else
                    position = apActor->Position();
            }
            else if (apActor == _g_thePlayer && GetPackType() == 28)
            {
                Special* special = (Special*)this;
                if (special->target)
                    position = special->target->Position();
            }
            break;
        }
    }
    else if (apActor)
        position = apActor->Actor_GetStartLocationOrPosition();
    return position;
}

struct PkgProcStub
{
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
    virtual TESPackage* GetCurrentPackage();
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
    virtual TESObjectREFR* GetTargetRef();
};
struct PkgActorStub : public TESObjectREFR
{
    PkgProcStub* GetCurrentProcess();
};
struct PkgLocStub
{
    int GetLocType();
    TESObjectREFR* GetLocRef();
};
struct PkgLocShell : public TESPackage
{
    PkgLocStub* FUN_00672dd0();
    TESObjectREFR* TESPackage_GetSecondLocationRef(PkgActorStub* apActor);
};

// @fnv 0x006756a0
// src: COMMUNITY 0x006756a0
// pdb: TESPackage::GetSecondLocationReference | Package.obj | retail, call graph (shared callers), high
// pdb params: apActor
// pdb locals: pRef, pLoc, pref
TESObjectREFR* PkgLocShell::TESPackage_GetSecondLocationRef(PkgActorStub* apActor)
{
    PkgLocStub* loc = FUN_00672dd0();
    TESObjectREFR* result = 0;
    if (loc && loc->GetLocType() != 2)
    {
        switch (loc->GetLocType())
        {
            break;
        case 0:
            if (loc->GetLocRef())
                result = loc->GetLocRef();
            break;
        case 6:
            if (apActor && apActor->GetLinkedRef())
                result = apActor->GetLinkedRef();
            break;
        case 3:
            if (apActor)
                result = apActor;
            break;
        case 4:
        case 5:
            if (apActor && apActor->GetCurrentProcess() && apActor->GetCurrentProcess()->GetCurrentPackage() == this)
            {
                TESObjectREFR* target = apActor->GetCurrentProcess()->GetTargetRef();
                if (target)
                    result = target;
                else
                    result = apActor;
            }
            break;
        }
    }
    else if (apActor)
    {
        result = apActor;
    }
    return result;
}

// Prior C++ reconstruction credited to another contributor, 2026-10-23; unverified when retrieved.
struct P070Process;
struct P070Base
{
    int FUN_00401170();
};
struct P070Ref
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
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
    virtual void slot42();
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
    virtual bool IsActor();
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
    virtual NiPoint3* GetPosition();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual int GetState();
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
    virtual bool IsReady();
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
    virtual bool IsNear(NiPoint3*, float, bool, int);
    TESWorldSpace* TESObjectREFR_GetWorldSpace();
    TESObjectCELL* FUN_008d6f30();
    bool TESObjectREFR_IsFurniture();
    P070Process* FUN_008d8520();
    P070Base* BGSSaveFormBuffer_GetForm();
    float FUN_00571600();
};
struct P070Process
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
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
    virtual void slot42();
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
    virtual void slot64();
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
    virtual void slot216();
    virtual void slot217();
    virtual void slot218();
    virtual void slot219();
    virtual void slot220();
    virtual void slot221();
    virtual void slot222();
    virtual void slot223();
    virtual void slot224();
    virtual void slot225();
    virtual void slot226();
    virtual void slot227();
    virtual void slot228();
    virtual void slot229();
    virtual void slot230();
    virtual void slot231();
    virtual void slot232();
    virtual void slot233();
    virtual void slot234();
    virtual void slot235();
    virtual void slot236();
    virtual void slot237();
    virtual void slot238();
    virtual void slot239();
    virtual void slot240();
    virtual void slot241();
    virtual void slot242();
    virtual void slot243();
    virtual void slot244();
    virtual void slot245();
    virtual void slot246();
    virtual void slot247();
    virtual void slot248();
    virtual void slot249();
    virtual void slot250();
    virtual void slot251();
    virtual void slot252();
    virtual void slot253();
    virtual void slot254();
    virtual void slot255();
    virtual void slot256();
    virtual void slot257();
    virtual void slot258();
    virtual void slot259();
    virtual void slot260();
    virtual void slot261();
    virtual void slot262();
    virtual void slot263();
    virtual void slot264();
    virtual void slot265();
    virtual void slot266();
    virtual void slot267();
    virtual void slot268();
    virtual void slot269();
    virtual void slot270();
    virtual void slot271();
    virtual void slot272();
    virtual void slot273();
    virtual void slot274();
    virtual void slot275();
    virtual void slot276();
    virtual void slot277();
    virtual void slot278();
    virtual void slot279();
    virtual void slot280();
    virtual void slot281();
    virtual void slot282();
    virtual void slot283();
    virtual void slot284();
    virtual void slot285();
    virtual void slot286();
    virtual void slot287();
    virtual void slot288();
    virtual void slot289();
    virtual void slot290();
    virtual void slot291();
    virtual void slot292();
    virtual void slot293();
    virtual void slot294();
    virtual void slot295();
    virtual void slot296();
    virtual void slot297();
    virtual void slot298();
    virtual void slot299();
    virtual void slot300();
    virtual void slot301();
    virtual void slot302();
    virtual void slot303();
    virtual void slot304();
    virtual void slot305();
    virtual P070Ref* GetTarget();
    virtual void slot307();
    virtual void slot308();
    virtual NiPoint3* GetLocation();
    int FUN_0045cd60();
};
struct P070Location
{
    int PackageLocation_GetLocType();
    bool LookupAndStore(P070Ref*, P070Ref*, bool&);
};
struct P070Package
{
    P070Location* FUN_00672dd0();
    TESWorldSpace* TESPackage_GetSecondLocationWorld(P070Ref*);
    TESObjectCELL* TESPackage_GetSecondLocationCell(P070Ref*);
    int TESPackage_GetSecondLocationRadius();
    NiPoint3 TESPackage_GetSecondLocationCoord(P070Ref*);
    P070Ref* TESPackage_GetSecondLocationRef(P070Ref*);
    int FUN_0041ca90();
    bool IsWithinPackageLocation(P070Ref*, P070Ref*, bool, float, bool);
};
extern P070Base* DAT_011ca248;
extern P070Base* DAT_011ca244;
namespace std {
float abs(float);
}
// @fnv 0x00676390
// pdb: TESPackage::IsActorAtSecondLocation | Package.obj | retail, vtable slot, high
// pdb params: apMobileObject, apPackageowner, bignoredistance, afOtherRadius, bInfurniture
// pdb locals: apActor, iRadius, bsamespace, boverride, pRef, pactorintcell, btriggered, plocintcell, bGoodPt, plocworld, pLoc, loccoord, pactorworld, bexactpos, pact, ffudge, dist
bool P070Package::IsWithinPackageLocation(P070Ref* apMobileObject, P070Ref* apPackageowner, bool bignoredistance, float afOtherRadius,
                                          bool bInfurniture)
{
    if (!apMobileObject)
        return false;
    P070Ref* sevenA = 0;
    if (apMobileObject->IsActor())
        sevenA = apMobileObject;
    P070Location* loc3 = FUN_00672dd0();
    if (!loc3)
        return true;
    if (loc3 && loc3->PackageLocation_GetLocType() == 3 && !apPackageowner->IsReady())
        return true;
    TESWorldSpace* aWorld = TESPackage_GetSecondLocationWorld(apPackageowner);
    TESObjectCELL* pCell9 = TESPackage_GetSecondLocationCell(apPackageowner);
    if (pCell9 && !pCell9->IsInterior())
        pCell9 = 0;
    TESWorldSpace* targetWorld5 = apMobileObject->TESObjectREFR_GetWorldSpace();
    TESObjectCELL* objectCell4 = apMobileObject->FUN_008d6f30();
    if (objectCell4 && !objectCell4->IsInterior())
        objectCell4 = 0;
    bool aSame = false;
    if (objectCell4 || pCell9)
    {
        if (objectCell4 == pCell9)
        {
            aSame = true;
            if (loc3 && loc3->PackageLocation_GetLocType() == 1)
                return true;
        }
    }
    else if (targetWorld5 == aWorld)
        aSame = true;
    if (!aSame)
        return false;
    bool locationResult3 = false;
    if (loc3 && loc3->LookupAndStore(apPackageowner, apMobileObject, locationResult3))
        return locationResult3;
    int radius2 = TESPackage_GetSecondLocationRadius();
    if (radius2 > 0)
        bInfurniture = false;
    if (bignoredistance)
        radius2 = 0;
    else if (afOtherRadius != -1.0)
        radius2 = (int)afOtherRadius;
    bool exact2 = false;
    NiPoint3 position = TESPackage_GetSecondLocationCoord(apPackageowner);
    P070Ref* target8 = 0;
    P070Ref* targetActor;
    float extra6;
    if (loc3)
        target8 = TESPackage_GetSecondLocationRef(apPackageowner);
    if (radius2 == 0 && loc3)
    {
        if (target8)
        {
            if (target8->TESObjectREFR_IsFurniture() && apMobileObject->FUN_008d8520() && apMobileObject->FUN_008d8520()->GetLocation())
            {
                if (!apPackageowner->FUN_008d8520()->FUN_0045cd60())
                    position = *apPackageowner->FUN_008d8520()->GetLocation();
                radius2 = 20;
                exact2 = true;
            }
            else if (target8->BGSSaveFormBuffer_GetForm() == DAT_011ca248 || target8->BGSSaveFormBuffer_GetForm() == DAT_011ca244)
            {
                radius2 = 20;
                exact2 = true;
            }
            else if (target8->IsActor())
            {
                targetActor = target8;
                if (targetActor->GetState() == 9)
                {
                    radius2 = 90;
                    exact2 = true;
                }
                else
                    radius2 = (int)target8->FUN_00571600() + 20;
            }
            else
            {
                extra6 = 20.0f;
                switch (target8->BGSSaveFormBuffer_GetForm()->FUN_00401170())
                {
                case 21:
                case 27:
                case 32:
                case 33:
                    extra6 = 0.0f;
                }
                radius2 = (int)target8->FUN_00571600() + (int)extra6;
                if (radius2 < 0)
                    radius2 = 0;
            }
        }
        else if (loc3->PackageLocation_GetLocType() == 3)
        {
            exact2 = true;
            radius2 = 10;
        }
    }
    if (radius2 == 0)
        radius2 = *g_011cde98.Setting_Int();
    bool result3 = false;
    if (FUN_0041ca90() == 5 && objectCell4)
    {
        if (std::abs(apMobileObject->GetPosition()->z - TESPackage_GetSecondLocationCoord(apPackageowner).z) > 100.0)
            return false;
    }
    bool excluded = false;
    if (bInfurniture && target8 && target8->TESObjectREFR_IsFurniture() && apMobileObject->FUN_008d8520() &&
        apMobileObject->FUN_008d8520()->GetLocation())
    {
        NiPoint3 direction = position - *apMobileObject->GetPosition();
        if (sevenA && (sevenA->GetState() == 4 || sevenA->GetState() == 9))
        {
            if (sevenA->FUN_008d8520()->GetTarget() == target8)
                result3 = true;
        }
    }
    else
    {
        if (apMobileObject->IsNear(&position, (float)radius2, !exact2, 1) && !excluded)
            result3 = true;
    }
    return result3;
}

struct PickPackage
{
    int GetPackType();
};

struct PickForm;

struct PickSource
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
    virtual bool IsUsable();
};

struct PickForm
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
    virtual bool IsDead(bool);
    bool TESObjectREFR_GetIsOfType(PickSource* source);
    bool IsDeleted() const;
    PickPackage* GetCurrentPackage();
    bool HasPickTarget(PickForm* target);
};

struct PickContext
{
    PickSource* source;
    PickForm* caller;
    bool checkPackage;
};

extern PickForm* g_pickedForm;

// @fnv 0x006784f0
// pdb: TESPackage::EvaluateEscortReference | Package.obj | debug, object-file gap fill, medium
// pdb params: apRef, aiEnumData
// pdb locals: pRequester, bSkipExistingFollowers, pObject, pboundObject, pcontext, pasActor, ppack
bool IsValidPickTarget(PickForm* form, PickContext* pContext)
{
    if (!pContext)
        return false;
    PickContext* ctx5 = pContext;
    PickSource* source7 = ctx5->source;
    PickForm* caller2 = ctx5->caller;
    bool checkPackage = ctx5->checkPackage;
    if (!source7->IsUsable())
        return false;
    PickSource* src_2 = source7;
    if (form->TESObjectREFR_GetIsOfType(src_2) && !form->IsDeleted())
    {
        if (form->IsActor())
        {
            PickForm* actor = form;
            if (actor == caller2)
                return false;
            if (actor->IsDead(true))
                return false;
            if (checkPackage)
            {
                PickPackage* pkg3 = actor->GetCurrentPackage();
                if (pkg3 && pkg3->GetPackType() == 1)
                    return false;
                if (caller2->HasPickTarget(actor))
                    return false;
            }
        }
        g_pickedForm = form;
        return true;
    }
    return false;
}

struct Location679120
{
    void SaveTargetReference();
};
struct Target679120
{
    void SaveLoad();
};
struct Record679120
{
    unsigned int id;
    unsigned char type;
    unsigned char sizeLow;
    unsigned char sizeByte1;
    unsigned char sizeByte2;
    unsigned char sizeByte3;
};
extern char str_010153a0[];
extern char str_0101536c[];
extern char str_01015318[];
void __cdecl ProgramFlow(const char*, ...);
void __cdecl FNV_Warning(const char*, ...);
struct Package679120 : TESPackage
{
    void TESForm_SaveGameDataOLD(void*, int);
    void SavePackage();
};
// Writes the package's flags, location and target presence to the save stream, then back-patches the BLOCK length when saving.
// @fnv 0x00679120
// pdb: TESPackage::SaveGame | Package.obj | retail, string-set bridge, high
// pdb locals: itempStartPosition, iblockSize, pblockSize, clocationtarget, iblockHeader, icurrentBufferPosition, pheader, pform, istartBufferPosition
void Package679120::SavePackage()
{
    unsigned short blockLength = 0;
    unsigned int start = 0;
    unsigned int blockStart = DAT_011de45c->FUN_00825c00();
    if (*g_011de4e8.Bool())
        blockStart = DAT_011de45c->FUN_00825c00();
    if (DAT_011de45c->TESSaveLoadGame_UseSaveGameBlocks())
    {
        unsigned int tag = 0x424c4f4b;
        DAT_011de45c->TESSaveLoadGame_SaveGameDataOLD(&tag, 4);
        start = DAT_011de45c->FUN_00825c00();
        DAT_011de45c->TESSaveLoadGame_SaveGameDataOLD(&blockLength, 2);
    }
    DAT_011de45c->TESSaveLoadGame_SaveGameDataOLD(&PackData, 12);
    unsigned char presence = 0;
    if (pPackLoc)
        presence |= 1;
    if (pPackTarg)
        presence |= 2;
    TESForm_SaveGameDataOLD(&presence, 1);
    if (pPackLoc)
        ((Location679120*)pPackLoc)->SaveTargetReference();
    if (pPackTarg)
        ((Target679120*)pPackTarg)->SaveLoad();
    DAT_011de45c->TESSaveLoadGame_SaveGameDataOLD(&ePROCEDURE_TYPE, 4);
    if (*g_011de4e8.Bool())
    {
        unsigned int end = DAT_011de45c->FUN_00825c00();
        Record679120* record = (Record679120*)DAT_011de45c->GetHitSound();
        if (record)
        {
            TESForm* form = _ref_004839c0(record->id);
            ProgramFlow(str_010153a0, end - blockStart, record->id, form->GetName(), *(unsigned int*)&record->sizeLow,
                         0x1d6e, str_010685dc);
        }
        else
        {
            ProgramFlow(str_0101536c, end - blockStart, 0x1d6e, str_010685dc);
        }
    }
    if (DAT_011de45c->TESSaveLoadGame_UseSaveGameBlocks())
    {
        unsigned int begin = DAT_011de45c->FUN_00825c00();
        unsigned int end = start;
        if (begin > end + 0xffff)
            FNV_Warning(str_01015318, str_010685dc, 0x1d6e);
        *(unsigned short*)start = (unsigned short)(begin - end);
    }
}

struct FUN_006797c0_arg
{
    void FUN_00865e50(void* p, unsigned int n, int z);
};

struct FUN_006797c0_sub
{
    void PackageLocation_SaveGame(FUN_006797c0_arg* apSaveGameBuffer);
    void SaveToBuffer(FUN_006797c0_arg* apSaveGameBuffer);
};

struct FUN_006797c0_vt
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(FUN_006797c0_arg* a);
};

struct FUN_006797c0_shell : public TESPackage
{
    void TESPackage_SaveGame(FUN_006797c0_arg* apSaveGameBuffer);
};

// @fnv 0x006797c0
// src: XBOX_PDB 0x006797c0
// pdb: TESPackage::SaveGame | Package.obj | retail, vtable slot, high
// pdb locals: itempStartPosition, iblockSize, pblockSize, clocationtarget, iblockHeader, icurrentBufferPosition, pheader, pform, istartBufferPosition
void FUN_006797c0_shell::TESPackage_SaveGame(FUN_006797c0_arg* apSaveGameBuffer)
{
    if (!g_dataHandler->FormIDExists(_ref_0084e3a0(this)))
    {
        return;
    }
    {
        apSaveGameBuffer->FUN_00865e50(&PackData, 12, 0);
        unsigned char bits = 0;
        if (pPackLoc != 0)
        {
            bits |= 1;
        }
        if (pPackTarg != 0)
        {
            bits |= 2;
        }
        if (pPackData != 0)
        {
            bits |= 4;
        }
        apSaveGameBuffer->FUN_00865e50(&bits, 1, 0);
        if (pPackLoc != 0)
        {
            ((FUN_006797c0_sub*)pPackLoc)->PackageLocation_SaveGame(apSaveGameBuffer);
        }
        if (pPackTarg != 0)
        {
            ((FUN_006797c0_sub*)pPackTarg)->SaveToBuffer(apSaveGameBuffer);
        }
        if (pPackData != 0)
        {
            ((FUN_006797c0_vt*)pPackData)->v5(apSaveGameBuffer);
        }
        apSaveGameBuffer->FUN_00865e50(&ePROCEDURE_TYPE, 4, 0);
    }
}

struct PackageDataA6798c0
{
    PackageDataA6798c0();
    void Load(BGSLoadFormBuffer* apLoadGameBuffer);
    int unk00;
    int unk04;
    int unk08;
};

struct PackageDataB6798c0
{
    PackageDataB6798c0();
    void Load(BGSLoadFormBuffer* apLoadGameBuffer);
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};

struct PackageData6798c0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void LoadGame(BGSLoadFormBuffer* buf);
};

struct Package6798c0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned int flags;
    int unk20;
    int unk24;
    PackageData6798c0* data;
    PackageDataA6798c0* dataA;
    PackageDataB6798c0* dataB;

    unsigned int GetFormID();
    void LoadPackage(BGSLoadFormBuffer* apLoadGameBuffer);
};

// @fnv 0x006798c0
// pdb: TESPackage::LoadGame | Package.obj | retail, vtable slot, high
// pdb locals: istartBufferPosition, iblockSize, clocationtarget, iblockHeader, pheader, pform, icurrentBufferPosition
void Package6798c0::LoadPackage(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!g_dataHandler->FormIDExists(GetFormID()))
    {
        if (apLoadGameBuffer->GetChangeFlags().operator()(0x80000000))
            flags |= 0x8000;
        if (apLoadGameBuffer->GetChangeFlags().operator()(0x40000000))
            flags |= 0x10000;
    }
    else
    {
        apLoadGameBuffer->LoadData(&flags, 0xc);
        unsigned char loadFlags = 0;
        apLoadGameBuffer->LoadData(&loadFlags, 1);
        if (loadFlags & 1)
        {
            dataA = new PackageDataA6798c0;
            dataA->Load(apLoadGameBuffer);
        }
        if (loadFlags & 2)
        {
            dataB = new PackageDataB6798c0;
            dataB->Load(apLoadGameBuffer);
        }
        if (loadFlags & 4)
            data->LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadData(&unk18, 4);
    }
}

struct ConsumableTraits
{
    bool HasTargetEffect();
    bool HasTouchEffect();
    bool HasSelfEffect();
};
struct ConsumableForm
{
    unsigned int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20;
    ConsumableTraits traits;
};
// Returns true when the form's type code maps to the given object type, with extra checks for armor, clothing, weapons and consumables.
// @fnv 0x00679e00
// pdb: TESPackage::FormMatchesPackageObjectType | Package.obj | retail, call graph (shared callers), high
// pdb params: apForm, aeType
// pdb locals: bretval, ppotion, pingr, pweap, pspell
bool __cdecl MatchesObjectType(TESForm* apForm, int aeType)
{
    bool matches = false;
    if (apForm && aeType)
    {
        switch (((TESForm*)apForm)->GetFormType())
        {
        case 21:
            if (aeType == 1)
                matches = true;
            break;
        case 25:
            if (aeType == 3)
                matches = true;
            break;
        case 27:
            if (aeType == 5)
                matches = true;
            break;
        case 28:
            if (aeType == 6)
                matches = true;
            break;
        case 30:
            if (aeType == 8)
                matches = true;
            break;
        case 31:
        case 50:
        case 103:
            if (aeType == 9)
                matches = true;
            break;
        case 38:
            if (aeType == 10)
                matches = true;
            break;
        case 39:
            if (aeType == 11)
                matches = true;
            break;
        case 42:
            if (aeType == 14 || aeType == 28)
                matches = true;
            break;
        case 43:
            if (aeType == 15 || aeType == 28)
                matches = true;
            break;
        case 46:
            if (aeType == 16)
                matches = true;
            break;
        case 47:
            if (aeType == 17)
                matches = true;
            else if (aeType == 18)
            {
                DummyForm3C* armor = (DummyForm3C*)apForm;
                if (armor->sub.v1())
                    matches = true;
            }
            break;
        case 29:
            if (aeType == 7)
                matches = true;
            else if (aeType == 18)
            {
                DummyForm3C* clothing = (DummyForm3C*)apForm;
                if (clothing->sub.v1())
                    matches = true;
            }
            break;
        case 26:
            switch (aeType)
            {
            case 4:
            case 20:
                matches = true;
                break;
            }
            break;
        case 108:
        case 115:
        case 116:
            if (aeType == 9)
                matches = true;
            break;
        case 24:
            switch (aeType)
            {
            case 2:
            case 19:
            case 20:
                matches = true;
                break;
            }
            break;
        case 40:
            switch (aeType)
            {
            case 12:
            case 19:
            case 20:
                matches = true;
                break;
            case 22:
            case 23: {
                TESObjectWEAP* weapon = (TESObjectWEAP*)apForm;
                if (weapon)
                {
                    if ((TESObjectWEAP_IsMeleeWeapon(weapon) && aeType == 22) || (weapon->IsRangedWeapon() && aeType == 23))
                        matches = true;
                }
                break;
            }
            }
            break;
        case 41:
            switch (aeType)
            {
            case 13:
            case 19:
            case 20:
                matches = true;
                break;
            }
            break;
        case 20:
            switch (aeType)
            {
            case 24:
                matches = true;
                break;
            case 25:
            case 26:
            case 27: {
                ConsumableForm* consumable = (ConsumableForm*)apForm;
                if (consumable)
                {
                    switch (aeType)
                    {
                    case 25:
                        if (consumable->traits.HasTargetEffect())
                            matches = true;
                        break;
                    case 26:
                        if (consumable->traits.HasTouchEffect())
                            matches = true;
                        break;
                    case 27:
                        if (consumable->traits.HasSelfEffect())
                            matches = true;
                        break;
                    }
                }
                break;
            }
            }
            break;
        }
    }
    return matches;
}

struct A90Mgr
{
    bool __thiscall FUN_00469860(void* p);
};
extern A90Mgr* DAT_011c3f2c;
struct A90Sub1
{
    void __thiscall PackageLocation_InitLoadGame(int apLoadGameBuffer);
};
struct A90Sub2
{
    void __thiscall FUN_00680830(int apLoadGameBuffer);
};
class A90Virt
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c(int a);
};
struct A90Cls
{
    char pad[0x28];
    A90Virt* m_28;
    A90Sub1* m_2c;
    A90Sub2* m_30;
    void* __thiscall GetHavokWorldObjectCountInSceneGraph_0084e3a0();
    void __thiscall DispatchToSubobjects(int apLoadGameBuffer);
};
// If the manager check on FUN_0084e3a0() passes, forwards a to m_2c, m_30 and m_28 via their respective methods.
// @fnv 0x00679a90
// pdb: TESPackage::InitLoadGame | Package.obj | retail, vtable slot, high
void A90Cls::DispatchToSubobjects(int apLoadGameBuffer)
{
    if (!DAT_011c3f2c->FUN_00469860(GetHavokWorldObjectCountInSceneGraph_0084e3a0()))
        return;
    if (m_2c)
        m_2c->PackageLocation_InitLoadGame(apLoadGameBuffer);
    if (m_30)
        m_30->FUN_00680830(apLoadGameBuffer);
    if (m_28)
        m_28->v1c(apLoadGameBuffer);
}

// 0x00672dd0 returns LocationDescriptor; 0x00678ca0 is its GetLocType accessor.
struct FUN_00672f20_cls
{
    int FUN_0041ca90();
    void* FUN_0055b980();
    fnv_006777b0::LocationDescriptor* FUN_00672dd0();
    void* TESPackage_GetPackageSearchLocation();
};
// @fnv 0x00672f20
// src: COMMUNITY 0x00672f20
// pdb: TESPackage::GetPackageSearchLocation | Package.obj | retail, upstream name already matches, high
// pdb locals: psecLoc
void* FUN_00672f20_cls::TESPackage_GetPackageSearchLocation()
{
    fnv_006777b0::LocationDescriptor* pkSchedule;
    switch (FUN_0041ca90())
    {
    case 0:
    case 12:
    case 17:
    case 28:
        return FUN_0055b980();
        break;
    case 2:
    case 3:
    case 8:
    case 16:
        pkSchedule = FUN_00672dd0();
        if (pkSchedule && pkSchedule->GetLocType() == 7)
            return FUN_0055b980();
        else
            return FUN_00672dd0();
    }
    return 0;
}

namespace fnv_006787e0 {


struct Form
{
    int FUN_00401170();
};

struct Package;
struct Extra
{
    Package* ExtraDataList_GetPackageExtra();
};
struct Slots16
{
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
};
struct Slots32 : Slots16
{
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
};
struct Slots48 : Slots32
{
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
};
struct Slots64 : Slots48
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
};
struct Obj : Slots64
{
    virtual bool isRef();
    virtual void e0();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void e7();
    virtual void e8();
    virtual void e9();
    virtual void e10();
    virtual void e11();
    virtual void e12();
    virtual void e13();
    virtual void e14();
    virtual void e15();
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void g0();
    virtual void g1();
    virtual void g2();
    virtual void g3();
    virtual void g4();
    virtual void g5();
    virtual void g6();
    virtual void g7();
    virtual void g8();
    virtual void g9();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual NiPoint3 getVec();
    virtual void i0();
    virtual void i1();
    virtual void i2();
    virtual void i3();
    virtual void i4();
    virtual NiPoint3* getPos();
    virtual void j0();
    virtual void j1();
    virtual void j2();
    virtual void j3();
    virtual void j4();
    virtual void j5();
    virtual void j6();
    virtual void j7();
    virtual void j8();
    virtual void j9();
    virtual void j10();
    virtual void j11();
    virtual void j12();
    virtual void j13();
    virtual void j14();
    virtual void j15();
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void k8();
    virtual void k9();
    virtual void k10();
    virtual void k11();
    virtual void k12();
    virtual void k13();
    virtual void k14();
    virtual void k15();
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual void l11();
    virtual void l12();
    virtual void l13();
    virtual void l14();
    virtual void l15();
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual Obj* getObj();
    virtual void n0();
    virtual void n1();
    virtual void n2();
    virtual void n3();
    virtual void n4();
    virtual void n5();
    virtual void n6();
    virtual void n7();
    virtual void n8();
    virtual void n9();
    virtual void n10();
    virtual void n11();
    virtual void n12();
    virtual void n13();
    virtual void n14();
    virtual void n15();
    virtual void o0();
    virtual void o1();
    virtual void o2();
    virtual void o3();
    virtual void o4();
    virtual void o5();
    virtual void o6();
    virtual void o7();
    virtual void o8();
    virtual void o9();
    virtual void o10();
    virtual void o11();
    virtual void o12();
    virtual void o13();
    virtual void o14();
    virtual void o15();
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual float getHeight();
    bool TESObjectREFR_IsFurniture();
    Form* BGSSaveFormBuffer_GetForm();
    Extra* BSFile_GetDevice();
    float FUN_00571600();
    float Actor_GetEyeLevel();
};

#ifdef __clang__   // clang: one name, one language linkage; this declaration takes the earlier one's
extern "C++" char DAT_011ca248 __asm__("_DAT_011ca248");
#else
extern "C" char DAT_011ca248;
#endif
#ifdef __clang__   // clang: one name, one language linkage; this declaration takes the earlier one's
extern "C++" char DAT_011ca244 __asm__("_DAT_011ca244");
#else
extern "C" char DAT_011ca244;
#endif
extern "C" char DAT_011cde98;
struct Package
{
    char pad[24];
    int type;
    void* FUN_00672dd0();
    void* FUN_0055b980();
    int FUN_0041ca90();
    Data* FUN_00671d10();
    float GetPackageResult(Obj*, bool);
};
// Computes an integer result from the target object's type, reference status and position, falling back to a setting value, and returns it as a float.
// @fnv 0x006787e0
// pdb: TESPackage::GetPackageRadiusActorToRefTarget | Package.obj | retail, call graph, high
// pdb params: apMobileObject, abSecondLoc
// pdb locals: iRadius, apActor, ptargref, ploc, pedipack, freach, fitemz, factz
float Package::GetPackageResult(Obj* apMobileObject, bool abSecondLoc)
{
    int result = 0;
    void* ref = abSecondLoc ? FUN_00672dd0() : FUN_0055b980();
    Obj* unused = 0;
    if (apMobileObject->isRef())
        unused = apMobileObject;
    Obj* target = apMobileObject->getObj();
    if (target)
    {
        if (target->TESObjectREFR_IsFurniture())
            result = 10;
        else if (target->BGSSaveFormBuffer_GetForm() == *(Form**)&DAT_011ca248 || target->BGSSaveFormBuffer_GetForm() == *(Form**)&DAT_011ca244)
            result = 20;
        else
        {
            Package* pPackage = unused->BSFile_GetDevice()->ExtraDataList_GetPackageExtra();
            if (FUN_0041ca90() == 28 && pPackage && pPackage->FUN_00671d10())
                result = pPackage->FUN_00671d10()->Radius();
            else if (FUN_00671d10() && type != 26)
                result = FUN_00671d10()->Radius();
            if (!result && !target->isRef())
            {
                result = (int)target->FUN_00571600();
                switch (target->BGSSaveFormBuffer_GetForm()->FUN_00401170())
                {
                case 21:
                case 27:
                case 32:
                case 33:
                    break;
                default:
                    if (unused)
                    {
                        float top = unused->getHeight();
                        result += (int)top;
                        float height = unused->Actor_GetEyeLevel() + unused->getPos()->z - top;
                        float z = target->getPos()->z;
                        if (height > z)
                        {
                            if (height - z < apMobileObject->getVec().z / 2.0)
                                result += (int)(apMobileObject->getVec().z / 2.0);
                        }
                    }
                }
            }
        }
    }
    if (!result)
        result = *((Setting*)&DAT_011cde98)->Setting_Int();
    return (float)result;
}
}  // namespace fnv_006787e0

class xPt3
{
  public:
    float x, y, z;
    xPt3();
};
extern xPt3 xZero;
class xRefP
{
  public:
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
    virtual xPt3 GetPosV();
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
    virtual const xPt3& GetPos();
    xRefP* GetLinkedRef();
    class xProc* GetProcess();
    struct xExtraL* GetExtra();
    void ResetLoc();
    const xPt3* GetStartPos();
};
class xProc
{
  public:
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
    virtual class xPkg* GetAssignedPackage();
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
    virtual xRefP* GetTarget();
};
struct xExtraL
{
    void* GetWorldLoc();
};
struct xCell
{
    xRefP* GetRefX();
    bool IsInterior();
    int GetX();
    int GetY();
};
struct xLoc
{
    int GetType();
    xCell* GetContainingCell();
    xRefP* GetRef();
};
void xWarning(const char* fmt, ...);

class xPkg
{
  public:
    xLoc* GetLocation();
    xPt3 TESPackage_GetLocationCoord(xRefP* apActor);
};

// Computes and returns the target position for a package based on its location type, falling back to the actor's position or start position when needed.
// @fnv 0x00675de0
// src: COMMUNITY 0x00675de0
// pdb: TESPackage::GetLocationCoord | Package.obj | retail, string-set bridge, high
// pdb params: apActor
// pdb locals: pLoc, locPt, pcell, pref
xPt3 xPkg::TESPackage_GetLocationCoord(xRefP* apActor)
{
    xLoc* qsSDDgz = GetLocation();
    xPt3 qfTOqo = xZero;
    if (qsSDDgz && qsSDDgz->GetType() != 2)
    {
        switch (qsSDDgz->GetType())
        {
        case 1: {
            xCell* qxQHW = qsSDDgz->GetContainingCell();
            if (qxQHW)
            {
                xRefP* qAhbO = qxQHW->GetRefX();
                if (qAhbO)
                    qfTOqo = qAhbO->GetPos();
                else if (!qxQHW->IsInterior())
                {
                    qfTOqo.x = (float)(qsSDDgz->GetContainingCell()->GetX() << 12);
                    qfTOqo.y = (float)(qsSDDgz->GetContainingCell()->GetY() << 12);
                    qfTOqo.z = 0.0f;
                }
            }
        }
        break;
        case 0:
            if (qsSDDgz->GetRef())
                qfTOqo = qsSDDgz->GetRef()->GetPos();
            else if (apActor)
            {
                xWarning("AI: %s is assigned a reference location that doesnt exist for a package\n",
                         apActor->GetName());
                qfTOqo = apActor->GetPosV();
            }
            break;
        case 6:
            if (apActor && apActor->GetLinkedRef())
                qfTOqo = apActor->GetLinkedRef()->GetPos();
            else if (apActor)
            {
                xWarning("AI: %s is assigned a linked reference and has none for a package\n", apActor->GetName());
                qfTOqo = apActor->GetPosV();
            }
            break;
        case 3:
            if (apActor)
                qfTOqo = apActor->GetPosV();
            break;
        case 4:
        case 5:
            if (apActor && apActor->GetProcess() && apActor->GetProcess()->GetAssignedPackage() == this)
            {
                xRefP* qJDuOZ = apActor->GetProcess()->GetTarget();
                if (qJDuOZ)
                    qfTOqo = qJDuOZ->GetPos();
                else
                    qfTOqo = apActor->GetPos();
            }
            break;
        }
    }
    else
    {
        if (apActor && !apActor->GetExtra()->GetWorldLoc())
            apActor->ResetLoc();
        if (apActor)
            qfTOqo = *apActor->GetStartPos();
    }
    return qfTOqo;
}

namespace fnv_006780e0 {

class V
{
  public:
    virtual void f000();
    virtual void f001();
    virtual void f002();
    virtual void f003();
    virtual void f004();
    virtual void f005();
    virtual void f006();
    virtual void f007();
    virtual void f008();
    virtual void f009();
    virtual void f00a();
    virtual void f00b();
    virtual void f00c();
    virtual void f00d();
    virtual void f00e();
    virtual void f00f();
    virtual void f010();
    virtual void f011();
    virtual void f012();
    virtual void f013();
    virtual void f014();
    virtual void f015();
    virtual void f016();
    virtual void f017();
    virtual void f018();
    virtual void f019();
    virtual void f01a();
    virtual void f01b();
    virtual void f01c();
    virtual void f01d();
    virtual void f01e();
    virtual void f01f();
    virtual void f020();
    virtual void f021();
    virtual void f022();
    virtual void f023();
    virtual void f024();
    virtual void f025();
    virtual void f026();
    virtual void f027();
    virtual void f028();
    virtual void f029();
    virtual void f02a();
    virtual void f02b();
    virtual void f02c();
    virtual void f02d();
    virtual void f02e();
    virtual void f02f();
    virtual void f030();
    virtual void f031();
    virtual void f032();
    virtual void f033();
    virtual void f034();
    virtual void f035();
    virtual void f036();
    virtual void f037();
    virtual void f038();
    virtual bool f039();
    virtual void f03a();
    virtual void f03b();
    virtual void f03c();
    virtual void f03d();
    virtual void f03e();
    virtual void f03f();
    virtual bool f040();
    virtual void f041();
    virtual void f042();
    virtual void f043();
    virtual void f044();
    virtual void f045();
    virtual void f046();
    virtual void f047();
    virtual void f048();
    virtual void f049();
    virtual void f04a();
    virtual void f04b();
    virtual void f04c();
    virtual void f04d();
    virtual void f04e();
    virtual void f04f();
    virtual void f050();
    virtual void f051();
    virtual void f052();
    virtual void f053();
    virtual void f054();
    virtual void f055();
    virtual void f056();
    virtual void f057();
    virtual void f058();
    virtual void f059();
    virtual void f05a();
    virtual void f05b();
    virtual void f05c();
    virtual void f05d();
    virtual void f05e();
    virtual void f05f();
    virtual void f060();
    virtual void f061();
    virtual void f062();
    virtual void f063();
    virtual void f064();
    virtual void f065();
    virtual void f066();
    virtual void f067();
    virtual void f068();
    virtual void f069();
    virtual void f06a();
    virtual void f06b();
    virtual void f06c();
    virtual void f06d();
    virtual void f06e();
    virtual void f06f();
    virtual void f070();
    virtual void f071();
    virtual void f072();
    virtual void f073();
    virtual void f074();
    virtual void f075();
    virtual void f076();
    virtual void f077();
    virtual void f078();
    virtual void f079();
    virtual void f07a();
    virtual void f07b();
    virtual void f07c();
    virtual unsigned int f07d();
    virtual void f07e();
    virtual void f07f();
    virtual void f080();
    virtual void f081();
    virtual void f082();
    virtual void f083();
    virtual void f084();
    virtual void f085();
    virtual void f086();
    virtual void f087();
    virtual void f088();
    virtual void f089();
    virtual void f08a();
    virtual void f08b();
    virtual void f08c();
    virtual void f08d();
    virtual void f08e();
    virtual void f08f();
    virtual void f090();
    virtual void f091();
    virtual void f092();
    virtual void f093();
    virtual void f094();
    virtual void f095();
    virtual void f096();
    virtual void f097();
    virtual void f098();
    virtual void f099();
    virtual void f09a();
    virtual void f09b();
    virtual void f09c();
    virtual void f09d();
    virtual void f09e();
    virtual void f09f();
    virtual void f0a0();
    virtual void f0a1();
    virtual unsigned int f0a2(V*, int);
    virtual void f0a3();
    virtual void f0a4();
    virtual void f0a5();
    virtual void f0a6();
    virtual void f0a7();
    virtual void f0a8();
    virtual void f0a9();
    virtual void f0aa();
    virtual void f0ab();
    virtual void f0ac();
    virtual void f0ad();
    virtual void f0ae();
    virtual void f0af();
    virtual void f0b0();
    virtual void f0b1();
    virtual void f0b2();
    virtual void f0b3();
    virtual void f0b4();
    virtual void f0b5();
    virtual void f0b6();
    virtual void f0b7();
    virtual void f0b8();
    virtual void f0b9();
    virtual void f0ba();
    virtual void f0bb();
    virtual void f0bc();
    virtual void f0bd();
    virtual void f0be();
    virtual void f0bf();
    virtual void f0c0();
    virtual void f0c1();
    virtual void f0c2();
    virtual void f0c3();
    virtual void f0c4();
    virtual void f0c5();
    virtual void f0c6();
    virtual void f0c7();
    virtual void f0c8();
    virtual void f0c9();
    virtual void f0ca();
    virtual void f0cb();
    virtual void f0cc();
    virtual void f0cd();
    virtual void f0ce();
    virtual void f0cf();
    virtual void f0d0();
    virtual void f0d1();
    virtual void f0d2();
    virtual void f0d3();
    virtual void f0d4();
    virtual void f0d5();
    virtual void f0d6();
    virtual void f0d7();
    virtual void f0d8();
    virtual void f0d9();
    virtual void f0da();
    virtual void f0db();
    virtual void f0dc();
    virtual void f0dd();
    virtual void f0de();
    virtual void f0df();
    virtual void f0e0();
    virtual void f0e1();
    virtual void f0e2();
    virtual void f0e3();
    virtual void f0e4();
    virtual void f0e5();
    virtual void f0e6();
    virtual void f0e7();
    virtual void f0e8();
    virtual void f0e9();
    virtual void f0ea();
    virtual void f0eb();
    virtual void f0ec();
    virtual void f0ed();
    virtual void f0ee();
    virtual void f0ef();
    virtual void f0f0();
    virtual void f0f1();
    virtual void f0f2();
    virtual void f0f3();
    virtual void f0f4();
    virtual void f0f5();
    virtual void f0f6();
    virtual void f0f7();
    virtual void f0f8();
    virtual void f0f9();
    virtual void f0fa();
    virtual void f0fb();
    virtual void f0fc();
    virtual void f0fd();
    virtual void f0fe();
    virtual void f0ff();
    virtual void f100();
    virtual void f101();
    virtual void f102();
    virtual void f103();
    virtual void f104();
    virtual void f105();
    virtual void f106();
    virtual void f107();
    virtual void f108();
    virtual void f109();
    virtual void f10a();
    virtual void f10b();
    virtual void f10c();
    virtual void f10d();
    virtual void f10e();
    virtual void f10f();
    virtual void f110();
    virtual void f111();
    virtual void f112();
    virtual void f113();
    virtual void f114();
    virtual void f115();
    virtual void f116();
    virtual void f117();
    virtual void f118();
    virtual void f119();
    virtual void f11a();
    virtual void f11b();
    virtual void f11c();
    virtual void f11d();
    virtual void f11e();
    virtual void f11f();
    virtual void f120();
    virtual void f121();
    virtual void f122();
    virtual void f123();
    virtual void f124();
    virtual void f125();
    virtual void f126();
    virtual void f127();
    virtual void f128();
    virtual void f129();
    virtual void f12a();
    virtual void f12b();
    virtual void f12c();
    virtual void f12d();
    virtual void f12e();
    virtual void f12f();
    virtual void f130();
    virtual void f131();
    virtual void f132();
    virtual void f133();
    virtual void f134();
    virtual void f135();
    virtual void f136();
    virtual void f137();
    virtual void f138();
    virtual void f139();
    virtual void f13a();
    virtual void f13b();
    virtual void f13c();
    virtual void f13d();
    virtual void f13e();
    virtual void f13f();
    virtual void f140();
    virtual void f141();
    virtual void f142();
    virtual void f143();
    virtual void f144();
    virtual void f145();
    virtual void f146();
    virtual void f147();
    virtual void f148();
    virtual void f149();
    virtual void f14a();
    virtual unsigned int f14b();
    bool FUN_00440d80();
    V* BSFile_GetDevice();
    V* ExtraDataList_GetReferencePointer();
    V* TESObjectREFR_GetLinkedRef();
    bool PlayerCharacter_IsPlayerFollower(V*);
    int PlayerCharacter_GetNumberOfFollowers();
    V* GetAcousticSpace();
    int Actor_AddFollower(V*);
};
// Accessors absent from the shared Data declaration; both use only ECX.
int __fastcall GetPackageTargetKind(Data*);
V* __fastcall GetPackageTargetObject(Data*);
struct Pkg_006780e0_Ctx
{
    V* found;
    V* ref;
    bool opt;
};

class Handler
{
  public:
    V* FUN_0046f280(int, int, float, int, float, void (*apfnEnumFunc)(), Pkg_006780e0_Ctx*);
};
class MessageSetting
{
  public:
    int FUN_00403df0();
};
class NumberSingleton
{
  public:
    int* Setting_Int();
};
class TESPackageExt : public TESPackage
{
  public:
    V* __thiscall TESPackage_GetEscortTargetForPackage(V* apActor, bool abSkipExistingFollowers);
    bool __thiscall FUN_00674d40();
};
#ifdef __clang__   // clang: one name, one language linkage; this declaration takes the earlier one's
extern "C++" V* _g_thePlayer __asm__("__g_thePlayer");
#else
extern "C" V* _g_thePlayer;
#endif
extern "C" V* DAT_011d6580;
extern "C" Setting originalRuntimeFloatSetting1307;
#ifdef __clang__   // clang: one name, one language linkage; this declaration takes the earlier one's
extern "C++" Handler* g_dataHandler __asm__("_g_dataHandler");
#else
extern "C" Handler* g_dataHandler;
#endif
extern "C" NumberSingleton DAT_011cdad0;
extern "C" MessageSetting g_011d3d54;
extern "C" void __cdecl IsValidPickTarget();
extern "C" void __cdecl QueueUIMessage(int, int, int, int, float, int);
extern "C" float DAT_010162c0;
// @fnv 0x006780e0
// src: XBOX_PDB 0x006780e0
// pdb: TESPackage::GetEscortTargetForPackage | Package.obj | retail, upstream name already matches, high
// pdb params: apActor, abSkipExistingFollowers
// pdb locals: pTarget, etargetObjectType, etype, pobject, escortContext, pact
V* TESPackageExt::TESPackage_GetEscortTargetForPackage(V* apActor, bool abSkipExistingFollowers)
{
    if (!reinterpret_cast<Data*>(((Script*)this)->FUN_00671d10()))
        return 0;
    int ref = GetPackageTargetKind(((Script*)this)->FUN_00671d10());
    V* secondary7 = 0;
    V* targType2 = 0;
    if (secondary7 == 0)
    {
        switch (ref)
        {
        case 0: {
            secondary7 = reinterpret_cast<V*>(((Script*)this)->FUN_00671d10()->Target());
            if (secondary7)
            {
                if (secondary7->FUN_00440d80() && secondary7->BSFile_GetDevice())
                    secondary7 = secondary7->BSFile_GetDevice()->ExtraDataList_GetReferencePointer();
            }
            break;
        }
        case 3: {
            secondary7 = apActor->TESObjectREFR_GetLinkedRef();
            if (secondary7)
            {
                if (secondary7->FUN_00440d80() && secondary7->BSFile_GetDevice())
                    secondary7 = secondary7->BSFile_GetDevice()->ExtraDataList_GetReferencePointer();
            }
            break;
        }
        case 1: {
            Pkg_006780e0_Ctx ctx;
            ctx.ref = apActor;
            ctx.opt = abSkipExistingFollowers;
            V* acoustic_ = 0;
            if (reinterpret_cast<V*>(((Script*)this)->FUN_00671d10()->Resolve()))
            {
                if (reinterpret_cast<V*>(((Script*)this)->FUN_00671d10()->Resolve())->f039())
                {
                    acoustic_ = reinterpret_cast<V*>(((Script*)this)->FUN_00671d10()->Resolve());
                    ctx.found = acoustic_;
                }
            }
            if (_g_thePlayer && acoustic_ == _g_thePlayer->GetAcousticSpace())
            {
                secondary7 = _g_thePlayer;
            }
            else
            {
                g_dataHandler->FUN_0046f280(((BSOcclusionPlane*)apActor)->GetCullResult(), (int)apActor->f07d(),
                                            *originalRuntimeFloatSetting1307.Setting_Float_00403e20(), (int)apActor->f07d(),
                                            *originalRuntimeFloatSetting1307.Setting_Float_00403e20(), &IsValidPickTarget, &ctx);
                secondary7 = DAT_011d6580;
                DAT_011d6580 = 0;
            }
            break;
        }
        case 2: {
            Pkg_006780e0_Ctx ctx3;
            ctx3.ref = apActor;
            ctx3.opt = abSkipExistingFollowers;
            targType2 = GetPackageTargetObject(((Script*)this)->FUN_00671d10());
            g_dataHandler->FUN_0046f280(((BSOcclusionPlane*)apActor)->GetCullResult(), (int)apActor->f07d(),
                                        *originalRuntimeFloatSetting1307.Setting_Float_00403e20(), (int)apActor->f07d(),
                                        *originalRuntimeFloatSetting1307.Setting_Float_00403e20(), &IsValidPickTarget, &ctx3);
            secondary7 = DAT_011d6580;
            DAT_011d6580 = 0;
            break;
        }
        }
    }
    if (secondary7 && secondary7->f040() && !FUN_00674d40())
    {
        V* saved3 = secondary7;
        if (GetPackType() == (PTYPE)1 || GetPackType() == (PTYPE)7)
        {
            if (secondary7 == _g_thePlayer &&
                reinterpret_cast<V*>(((BSShaderNoLightingProperty*)apActor)->GetBaseTexture())->f14b() != (unsigned int)_g_thePlayer &&
                !_g_thePlayer->PlayerCharacter_IsPlayerFollower(apActor) &&
                _g_thePlayer->PlayerCharacter_GetNumberOfFollowers() > *DAT_011cdad0.Setting_Int())
            {
                reinterpret_cast<V*>(((BSShaderNoLightingProperty*)apActor)->GetBaseTexture())->f0a2(apActor, -1);
                QueueUIMessage(g_011d3d54.FUN_00403df0(), 0, 0, 0, DAT_010162c0, 0);
            }
            else
                saved3->Actor_AddFollower(apActor);
        }
        else if (GetPackType() == (PTYPE)2)
        {
            if (saved3 != _g_thePlayer)
                apActor->Actor_AddFollower(saved3);
        }
    }
    return secondary7;
}
}  // namespace fnv_006780e0

namespace fnv_009ecbe0 {
void Warning_005b5e40(const char* fmt, ...);
struct FormX
{
    virtual void v0();
};
struct NamedX
{
    virtual void v000(), v004(), v008(), v00c(), v010(), v014(), v018(), v01c(), v020(), v024(), v028(), v02c(), v030(),
        v034(), v038(), v03c();
    virtual void v040(), v044(), v048(), v04c(), v050(), v054(), v058(), v05c(), v060(), v064(), v068(), v06c(), v070(),
        v074(), v078(), v07c();
    virtual void v080(), v084(), v088(), v08c(), v090(), v094(), v098(), v09c(), v0a0(), v0a4(), v0a8(), v0ac(), v0b0(),
        v0b4(), v0b8(), v0bc();
    virtual void v0c0(), v0c4(), v0c8(), v0cc(), v0d0(), v0d4(), v0d8(), v0dc(), v0e0(), v0e4(), v0e8(), v0ec(), v0f0(),
        v0f4(), v0f8(), v0fc();
    virtual void v100(), v104(), v108(), v10c(), v110(), v114(), v118(), v11c(), v120(), v124(), v128(), v12c();
    virtual const char* GetName();
};
NamedX* TESForm_GetFormByNumericID(unsigned int auiFormId);
struct ChangeRecX
{
    unsigned int auiFormId;
    char c4, c5, c6, c7, c8;
    unsigned char ucVersion;
};
struct ListX
{
    int ProcessLists_GetCrimeByIndex(int iType, unsigned short usID);
};
extern ListX DAT_011e0e80;
struct PackX
{
    void TESPackage_LoadGame();
    void TESForm_LoadGameDataOLD(void* pvData, unsigned int uiSize);
    void AlarmPackage_LoadGame();
};
extern TESSaveLoadGame* DAT_011de45c;
// Reads a save block header, looks up each listed type and ID, and reports whether the consumed size differs from the block size.
// @fnv 0x009ecbe0
// src: XBOX_PDB 0x009ecbe0
// pdb: AlarmPackage::LoadGame | AlarmPackage.obj | retail, string-set bridge, high
// pdb locals: icount, istartBufferPosition, iblockSize, i, iblockHeader, pheader, pform, ccrimeType, pcrime, icrimeIndex, icurrentBufferPosition
void PackX::AlarmPackage_LoadGame()
{
    int i_f;
    unsigned short usBlockSize_yfuyr;
    unsigned int uiBlockStart_u;
    unsigned short usCount_qu;
    TESPackage_LoadGame();
    usBlockSize_yfuyr = 0;
    uiBlockStart_u = 0;
    if (DAT_011de45c->TESSaveLoadGame_UseSaveGameBlocks())
    {
        int iHeader;
        DAT_011de45c->TESSaveLoadGame_LoadGameDataOLD(&iHeader, 4);
        if (iHeader != 'BLOK')
        {
            ChangeRecX* pkRec = static_cast<ChangeRecX*>(DAT_011de45c->BGSProjectile_GetExplosion());
            if (pkRec)
            {
                NamedX* pkForm = TESForm_GetFormByNumericID(pkRec->auiFormId);
                Warning_005b5e40(
                    "SAVELOAD: (LoadGame Buffer error) Block Header is incorrect in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X",
                    "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout\\Ai\\AlarmPackage.cpp", 0x216, pkRec->auiFormId,
                    pkForm->GetName(), pkRec->ucVersion, *(unsigned int*)&pkRec->c5);
            }
            else
            {
                Warning_005b5e40(
                    "SAVELOAD: (LoadGame Buffer error) Block Header is incorrect in file %s on line %i.  Current version is %i",
                    "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout\\Ai\\AlarmPackage.cpp", 0x216,
                    DAT_011de45c->FUN_008df040());
            }
        }
        uiBlockStart_u = DAT_011de45c->FUN_00825c00();
        DAT_011de45c->TESSaveLoadGame_LoadGameDataOLD(&usBlockSize_yfuyr, 2);
    }
    TESForm_LoadGameDataOLD(&usCount_qu, 2);
    for (i_f = 0; i_f < usCount_qu; i_f++)
    {
        signed char cType;
        DAT_011de45c->TESSaveLoadGame_LoadGameDataOLD(&cType, 1);
        unsigned short usID;
        DAT_011de45c->TESSaveLoadGame_LoadGameDataOLD(&usID, 2);
        int iResult = DAT_011e0e80.ProcessLists_GetCrimeByIndex(cType, usID);
    }
    if (DAT_011de45c->TESSaveLoadGame_UseSaveGameBlocks())
    {
        unsigned int uiBlockEnd_etwkfv = DAT_011de45c->FUN_00825c00();
        ChangeRecX* pkRec_z = static_cast<ChangeRecX*>(DAT_011de45c->BGSProjectile_GetExplosion());
        if (pkRec_z)
        {
            NamedX* pkForm2 = TESForm_GetFormByNumericID(pkRec_z->auiFormId);
            if (uiBlockEnd_etwkfv > usBlockSize_yfuyr + uiBlockStart_u)
                Warning_005b5e40(
                    "SAVELOAD: LoadGame Buffer overrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X",
                    uiBlockEnd_etwkfv - (usBlockSize_yfuyr + uiBlockStart_u),
                    "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout\\Ai\\AlarmPackage.cpp", 0x22a, pkRec_z->auiFormId,
                    pkForm2->GetName(), pkRec_z->ucVersion, *(unsigned int*)&pkRec_z->c5);
            else if (uiBlockEnd_etwkfv < usBlockSize_yfuyr + uiBlockStart_u)
                Warning_005b5e40(
                    "SAVELOAD: LoadGame Buffer underrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X",
                    (usBlockSize_yfuyr + uiBlockStart_u) - uiBlockEnd_etwkfv,
                    "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout\\Ai\\AlarmPackage.cpp", 0x22a, pkRec_z->auiFormId,
                    pkForm2->GetName(), pkRec_z->ucVersion, *(unsigned int*)&pkRec_z->c5);
        }
        else
        {
            if (uiBlockEnd_etwkfv > usBlockSize_yfuyr + uiBlockStart_u)
                Warning_005b5e40(
                    "SAVELOAD: LoadGame Buffer overrun of %i bytes in file %s on line %i.  Current version is %i",
                    uiBlockEnd_etwkfv - (usBlockSize_yfuyr + uiBlockStart_u),
                    "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout\\Ai\\AlarmPackage.cpp", 0x22a,
                    DAT_011de45c->FUN_008df040());
            else if (uiBlockEnd_etwkfv < usBlockSize_yfuyr + uiBlockStart_u)
                Warning_005b5e40(
                    "SAVELOAD: LoadGame Buffer underrun of %i bytes in file %s on line %i.  Current version is %i",
                    (usBlockSize_yfuyr + uiBlockStart_u) - uiBlockEnd_etwkfv,
                    "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout\\Ai\\AlarmPackage.cpp", 0x22a,
                    DAT_011de45c->FUN_008df040());
        }
    }
}
}  // namespace fnv_009ecbe0

namespace fnv_00675c20 {
struct Cell;
struct PHost;
struct Proc;
struct Ref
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
    virtual Cell* ParentCell();
    Ref* GetLinkedRef();
    Proc* FUN_008d8520();
    Cell* FUN_008d6f30();
    Cell* TESObjectREFR_GetPackageStartLocationInteriorCell();
    void FUN_009316c0();
};
struct Proc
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
    virtual PHost* Package();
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
    virtual Ref* Target();
};
struct Cell
{
    Ref* TESObjectCELL_GetFirstRefr();
    bool IsInterior();
    int FUN_00544c30();
    int FUN_00544c60();
};
struct Loc
{
    unsigned int PackageLocation_GetLocType();
    Cell* FUN_0067f3e0();
    Ref* FUN_0067f390();
};
struct PHost
{
    Loc* FUN_0055b980();
    Cell* TESPackage_GetLocationCell(Ref* apActor);
};

// Selects a cell using the location descriptor and actor; absent locations or type 2 use actor-based lookups.
// @fnv 0x00675c20
// src: XBOX_PDB 0x00675c20
// pdb: TESPackage::GetLocationCell | Package.obj | retail, upstream name already matches, high
// pdb params: apActor
// pdb locals: pRetCell, pLoc, pref
Cell* PHost::TESPackage_GetLocationCell(Ref* apActor)
{
    Cell* cell = 0;
    Loc* location = FUN_0055b980();
    location = (Loc*)location;
    if (location && location->PackageLocation_GetLocType() != 2)
    {
        switch (location->PackageLocation_GetLocType())
        {
        case 1:
            cell = location->FUN_0067f3e0();
            break;
        case 0:
            if (location->FUN_0067f390())
                cell = location->FUN_0067f390()->FUN_008d6f30();
            else if (apActor)
                cell = apActor->FUN_008d6f30();
            break;
        case 6:
            if (apActor && apActor->GetLinkedRef())
                cell = apActor->GetLinkedRef()->FUN_008d6f30();
            else if (apActor)
                cell = apActor->FUN_008d6f30();
            break;
        case 3:
            if (apActor)
                cell = apActor->ParentCell();
            break;
        case 4:
        case 5:
            if (apActor && apActor->FUN_008d8520() && apActor->FUN_008d8520()->Package() == this)
            {
                Ref* target = apActor->FUN_008d8520()->Target();
                if (target)
                    cell = target->FUN_008d6f30();
                else
                    cell = apActor->FUN_008d6f30();
            }
            break;
        }
    }
    else if (apActor)
    {
        cell = apActor->TESObjectREFR_GetPackageStartLocationInteriorCell();
        if (!cell)
        {
            apActor->FUN_009316c0();
            cell = apActor->FUN_008d6f30();
        }
    }
    return cell;
}
}  // namespace fnv_00675c20

namespace fnv_00679340 {
static const char packageSourcePath[] = "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\Package.cpp";
struct UnalignedFlags679
{
    unsigned char byte0, byte1, byte2, byte3;
};
struct SaveRecord679
{
    unsigned int formID;
    unsigned char recordType;
    UnalignedFlags679 flags;
    unsigned char version;
};
class Form679
{
  public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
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
    virtual void slot42();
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
    virtual void slot64();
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
    virtual const char* GetDebugName();
};
extern TESSaveLoadGame* g_TESSaveLoadGame;
Form679* __cdecl TESForm_GetFormByNumericID(unsigned int);
void __cdecl FNV_Warning(const char*, ...);
void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);
class FUN_0067f030
{
  public:
    unsigned int type;
    unsigned int value;
    float radius;
    FUN_0067f030();
    void PackageLocation_LoadGame();
};
class FUN_0067ff70
{
  public:
    unsigned int type;
    unsigned int target;
    unsigned int count;
    unsigned int unknown;
    FUN_0067ff70();
    void FUN_00680640();
};
class Package679
{
  public:
    unsigned int form00, form04, form08, form0c, form10, form14;
    unsigned int flags18;
    unsigned int packageFlags;
    unsigned char packageType;
    unsigned char typeFlags;
    unsigned short behavior;
    unsigned int schedule;
    unsigned int packageData;
    FUN_0067f030* location;
    FUN_0067ff70* target;
    void TESForm_LoadGameDataOLD(void*, unsigned int);
    void TESPackage_LoadGame();
};
// @fnv 0x00679340
// src: XBOX_PDB 0x00679340
// pdb: TESPackage::LoadGame | Package.obj | retail, string-set bridge, high
// pdb locals: istartBufferPosition, iblockSize, clocationtarget, iblockHeader, pheader, pform, icurrentBufferPosition
void Package679::TESPackage_LoadGame()
{
    unsigned char flags;
    unsigned short blockSize = 0;
    {
        unsigned int blockStart = 0;
        if (g_TESSaveLoadGame->TESSaveLoadGame_UseSaveGameBlocks())
        {
            unsigned int marker;
            g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(&marker, 4);
            if (marker != 0x424c4f4b)
            {
                SaveRecord679* record = static_cast<SaveRecord679*>(g_TESSaveLoadGame->BGSProjectile_GetExplosion());
                if (record)
                {
                    Form679* form = TESForm_GetFormByNumericID(record->formID);
                    FNV_Warning(
                        "SAVELOAD: (LoadGame Buffer error) Block Header is incorrect in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X",
                        packageSourcePath, 7540, record->formID, form->GetDebugName(), record->version,
                        *reinterpret_cast<unsigned int*>(&record->flags));
                }
                else
                {
                    FNV_Warning(
                        "SAVELOAD: (LoadGame Buffer error) Block Header is incorrect in file %s on line %i.  Current version is %i",
                        packageSourcePath, 7540, g_TESSaveLoadGame->FUN_008df040());
                }
            }
            blockStart = g_TESSaveLoadGame->FUN_00825c00();
            g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(&blockSize, 2);
        }
        g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(&packageFlags, 12);
        TESForm_LoadGameDataOLD(&flags, 1);
        if (flags & 1)
        {
            location = new FUN_0067f030;
            location->PackageLocation_LoadGame();
        }
        if (flags & 2)
        {
            target = new FUN_0067ff70;
            target->FUN_00680640();
        }
        g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(&flags18, 4);
        if (g_TESSaveLoadGame->TESSaveLoadGame_UseSaveGameBlocks())
        {
            unsigned int end = g_TESSaveLoadGame->FUN_00825c00();
            SaveRecord679* record2 = static_cast<SaveRecord679*>(g_TESSaveLoadGame->BGSProjectile_GetExplosion());
            if (record2)
            {
                Form679* form2 = TESForm_GetFormByNumericID(record2->formID);
                if (end > blockStart + blockSize)
                    FNV_Warning(
                        "SAVELOAD: LoadGame Buffer overrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X",
                        end - (blockStart + blockSize), packageSourcePath, 7563, record2->formID, form2->GetDebugName(),
                        record2->version, *reinterpret_cast<unsigned int*>(&record2->flags));
                else if (end < blockStart + blockSize)
                    FNV_Warning(
                        "SAVELOAD: LoadGame Buffer underrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X",
                        blockStart + blockSize - end, packageSourcePath, 7563, record2->formID, form2->GetDebugName(),
                        record2->version, *reinterpret_cast<unsigned int*>(&record2->flags));
            }
            else
            {
                if (end > blockStart + blockSize)
                    FNV_Warning(
                        "SAVELOAD: LoadGame Buffer overrun of %i bytes in file %s on line %i.  Current version is %i",
                        end - (blockStart + blockSize), packageSourcePath, 7563, g_TESSaveLoadGame->FUN_008df040());
                else if (end < blockStart + blockSize)
                    FNV_Warning(
                        "SAVELOAD: LoadGame Buffer underrun of %i bytes in file %s on line %i.  Current version is %i",
                        blockStart + blockSize - end, packageSourcePath, 7563, g_TESSaveLoadGame->FUN_008df040());
            }
        }
    }
}
}  // namespace fnv_00679340

class DataHandler
{
  public:
    bool FormIDExists(unsigned int);
};

class DH : public DataHandler
{
};

unsigned int __fastcall _ref_0084e3a0(void*);

struct FUN_00674e70_Virtuals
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
    virtual void f18(unsigned int)
    {}
    virtual void f19(unsigned int)
    {}
};

struct FUN_00674e70_Shell : public TESPackage
{
    void TESPackage_SetNeverRun(TESObjectREFR* pref, bool abVal);
};

// When the target reference matches pref, sets or clears flag 0x8000 and calls a virtual method if the data-handler check fails.
// @fnv 0x00674e70
// src: XBOX_PDB 0x00674e70
// pdb: TESPackage::SetNeverRun | Package.obj | retail, upstream name already matches, high
// pdb params: pref, abVal
void FUN_00674e70_Shell::TESPackage_SetNeverRun(TESObjectREFR* pref, bool abVal)
{
    if (GetTarget() && GetTarget()->GetReferenceTarget() == pref)
    {
        if (abVal)
        {
            PackData |= 0x8000;
            if (!g_dataHandler->FormIDExists(_ref_0084e3a0(this)))
            {
                ((FUN_00674e70_Virtuals*)this)->f18(0x80000000);
            }
        }
        else
        {
            PackData &= 0xffff7fff;
            if (!g_dataHandler->FormIDExists(_ref_0084e3a0(this)))
            {
                ((FUN_00674e70_Virtuals*)this)->f19(0x80000000);
            }
        }
    }
}


struct PackageComparisonNode
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Differs(PackageComparisonNode*);
};
struct LocationDescriptor
{
    bool PackageLocation_Compare(LocationDescriptor*);
};
struct PackageTargetComparison
{
    bool FUN_00680220(PackageTargetComparison*);
};
struct PackageListComparison
{
    bool EvaluateValue_0067fe10(PackageListComparison*);
};
struct PackageSpellComparison
{
    bool FUN_00680b70(PackageSpellComparison*);
};
struct PackageQuestComparison
{
    virtual void Slot0();
    virtual void Slot1();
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
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual bool Differs(PackageQuestComparison*);
};
class PackagePatrolComparison
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Differs(PackagePatrolComparison*);
};
struct PackageEventComparison
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    bool Compare(const void*);
};
struct PackageComparison : TESPackage
{
    bool TESForm_CompareAllComponents(TESPackage*);
    unsigned int FUN_00441110();
    PackageComparisonNode* FUN_005f36f0();
    LocationDescriptor* FUN_0055b980();
    LocationDescriptor* FUN_00672dd0();
    PackageTargetComparison* FUN_00671d10();
    PackageListComparison* TESPackage_GetPackageSchedule();
    PackageSpellComparison* FUN_0087eaa0();
    PackageQuestComparison* FUN_006733e0();
    bool TESPackage_Compare(TESForm* apCompare);
};
// Returns true when form is not a TESPackage or when checked package values or comparison objects differ.
// @fnv 0x00673420
// src: XBOX_PDB 0x00673420
// pdb: TESPackage::Compare | Package.obj | retail, upstream name already matches, high
// pdb params: apCompare
// pdb locals: pcomp
bool PackageComparison::TESPackage_Compare(TESForm* apCompare)
{
    PackageComparison* other = static_cast<PackageComparison*>(dynamic_cast<TESPackage*>(apCompare));
    if (!other)
        return true;
    if (TESForm_CompareAllComponents(other))
        return true;
    if (GetPackType() != other->GetPackType())
        return true;
    if (FUN_00441110() != other->FUN_00441110())
        return true;
    if (behaviorFlags != other->behaviorFlags)
        return true;
    if (*reinterpret_cast<unsigned short*>(&specificFlags) != *reinterpret_cast<unsigned short*>(&other->specificFlags))
        return true;
    if (FUN_005f36f0())
    {
        if (FUN_005f36f0()->Differs(other->FUN_005f36f0()))
            return true;
    }
    else if (other->FUN_005f36f0())
    {
        return true;
    }
    if (FUN_0055b980())
    {
        if (FUN_0055b980()->PackageLocation_Compare(other->FUN_0055b980()))
            return true;
    }
    else if (other->FUN_0055b980())
    {
        return true;
    }
    if (FUN_00672dd0())
    {
        if (FUN_00672dd0()->PackageLocation_Compare(other->FUN_00672dd0()))
            return true;
    }
    else if (other->FUN_00672dd0())
    {
        return true;
    }
    if (FUN_00671d10())
    {
        if (FUN_00671d10()->FUN_00680220(other->FUN_00671d10()))
            return true;
    }
    else if (other->FUN_00671d10())
    {
        return true;
    }
    if (TESPackage_GetPackageSchedule())
    {
        if (TESPackage_GetPackageSchedule()->EvaluateValue_0067fe10(other->TESPackage_GetPackageSchedule()))
            return true;
    }
    else if (other->TESPackage_GetPackageSchedule())
    {
        return true;
    }
    if (FUN_0087eaa0())
    {
        if (FUN_0087eaa0()->FUN_00680b70(other->FUN_0087eaa0()))
            return true;
    }
    else if (other->FUN_0087eaa0())
    {
        return true;
    }
    if (FUN_006733e0())
    {
        if (FUN_006733e0()->Differs(other->FUN_006733e0()))
            return true;
    }
    else if (other->FUN_006733e0())
    {
        return true;
    }
    if (pPackData && other->pPackData)
    {
        if (reinterpret_cast<PackagePatrolComparison*>(pPackData)->Differs(
                reinterpret_cast<PackagePatrolComparison*>(other->pPackData)))
            return true;
    }
    else if (pPackData || other->pPackData)
    {
        return true;
    }
    if (reinterpret_cast<PackageEventComparison*>(&OnBegin)->Compare(&other->OnBegin))
        return true;
    if (reinterpret_cast<PackageEventComparison*>(&OnEnd)->Compare(&other->OnEnd))
        return true;
    if (reinterpret_cast<PackageEventComparison*>(&OnChange)->Compare(&other->OnChange))
        return true;
    return false;
}
