"""Restore native CELL construction and record loading in the x64 tree."""

import re
from x64_startup_objects import drop_functions
from x64_startup_tasks import replace_region


def port_tes_cell(source, path):
    if path == 'src/staging/blk_00560000_od.cpp':
        # 00567d90 returns the result of the typed CELL lookup at 00546c20.
        # Complete the canonical struct at this staged caller only: an
        # incomplete class tag otherwise emits a different MSVC symbol.
        declaration = 'struct BGSEncounterZone;\n// The +0x40 cell and GetParentWorldSpace'
        if source.count(declaration) != 1:
            raise ValueError('Unexpected encounter-zone declaration at 00567d90')
        return source.replace(declaration, '#include "../../include/BGSEncounterZone.h"\n'
                              '// The +0x40 cell and GetParentWorldSpace', 1)
    if path in ('src/fallout_shared/tesform.cpp', 'src/fallout_shared/tesobjectrefr.cpp',
                'src/staging/blk_00580000_od.cpp'):
        source = re.sub(r'(?m)^(?:extern "C" )?(?:bool|void|unsigned char) __cdecl TESObjectCELL_IsFormTypeCellChild\([^;]*\);',
                        'bool __cdecl TESObjectCELL_IsFormTypeCellChild(unsigned char);', source)
        if path == 'src/fallout_shared/tesform.cpp':
            source = replace_region(source, 'struct S00551440\n{', 'struct FUN_00576d30_shell : public TESForm')
    if path == 'include/BSNiNode.h':
        return source.replace('    virtual ~BSNiNode();', '    BSNiNode() : NiNode(0) {}\n    virtual ~BSNiNode();')
    if path == 'include/BSMultiBound.h':
        return source.replace('unsigned char QPointWithin(int);', 'bool QPointWithin(const NiPoint3&);').replace(
            'BSMultiBoundShape* GetShape() const;', 'BSMultiBoundShape* GetShape() const { return spShape.m_pObject; }')
    if path == 'src/fallout_shared/bgsprimitive_ob1_variant.cpp':
        return drop_functions(source, r'(?m)^inline BSMultiBoundShape\* BSMultiBound::GetShape\(\) const\s*\{')
    if path.endswith('/niconsolepersistentsrctexturerendererdata_od_variant_ob1_variant.cpp'):
        return source.replace('unsigned char BSMultiBound::QPointWithin(int aPoint)',
                              'bool BSMultiBound::QPointWithin(const NiPoint3& aPoint)').replace(
            'spShape->BSMultiBoundSphere_QPointWithin((NiPoint3*)aPoint)',
            'spShape->BSMultiBoundSphere_QPointWithin(const_cast<NiPoint3*>(&aPoint))').replace(
            '    spShape->RegisterStreamables(arStream);',
            '    if (spShape.m_pObject) spShape->RegisterStreamables(arStream);')
    if path == 'include/BSMultiBoundNode.h':
        source = replace_region(source, '    virtual void vf65();', '    void SetMultiBound(')
        return source.replace('    BSMultiBound* spMultiBound;', '    NiPointer<BSMultiBound> spMultiBound;').replace(
            '    void SetMultiBound(', '''    virtual BSMultiBoundRoom* IsRoom() const;
    virtual bool QPointWithin(const NiPoint3&);
    virtual int CheckBound(BSMultiBound*);
    virtual int CheckBound(const NiBound&);
    void SetMultiBound(''').replace('class BSOcclusionPlane;', 'class BSOcclusionPlane;\nclass BSMultiBoundRoom;')
    if path == 'include/BSMultiBoundRoom.h':
        return source.replace('public:', 'public:\n    BSMultiBoundRoom* IsRoom() const override { return const_cast<BSMultiBoundRoom*>(this); }')
    if path == 'include/ExtraRoom.h':
        return source.replace('BSRoomNode', 'BSMultiBoundRoom').replace('public:', 'public:\n    ExtraRoom();')
    if path == 'include/ExtraRoomRefData.h':
        return source.replace('class RoomRefData;', '''#include "BSSimpleList.h"
class TESObjectREFR;
struct RoomRefData
{
    int unk00 = 0, unk04 = 0;
    BSSimpleList<TESObjectREFR*> kLinkedRooms;
    unsigned char bIsMaster = 0;
};''')
    if path == 'src/fallout_shared/extradatalist_ctx_variant.cpp':
        source = replace_region(source, 'struct RoomRefData\n{', 'struct CollisionData\n{')
        return source.replace('#include "../../include/BSMultiBoundNode.h"', '#include "../../include/BSMultiBoundRoom.h"')
    if path == 'include/ExtraDataList.h':
        source = source.replace('BSRoomNode', 'BSMultiBoundRoom').replace('BSMultiBoundNode', 'BSMultiBound')
    if path == 'include/ExtraMultiBound.h':
        return source.replace('BSMultiBoundNode', 'BSMultiBound').replace('public:', 'public:\n    ExtraMultiBound() : BSExtraData(0x61) {}')
    if path == 'include/ExtraActivateRefChildren.h':
        return source.replace('#include "SL.h"', '#include "BSSimpleList.h"\nclass TESObjectREFR;').replace(
            '    SL ChildList;', '    BSSimpleList<TESObjectREFR*> ChildList;')
    if path == 'include/TESWorldSpace.h':
        return source.replace('    void* pOverlappedMultiboundMap;',
                              '    class NativeMarkerIndex* pOverlappedMultiboundMap = nullptr;').replace(
            '    void ClearMultiBoundRefs();', '    void ClearMultiBoundRefs();\n    void AddMultiBoundRef(TESObjectREFR*);')
    if path == 'include/BSPortalGraph.h':
        return source.replace('#include "NiRefObject.h"', '#include "NiNode.h"').replace(
            '    NiTPointerList<BSOcclusionPlane*>& GetOccluderList();',
            '''    NiPointer<NiNode> portalRoot;
    NiTPointerList<BSOcclusionPlane*>& GetOccluderList();''')
    if path == 'src/staging/blk_00440000_od.cpp':
        return source.replace('reinterpret_cast<TESTexture*>(formData + 0x34)->GetTextureResourceName()',
                              'waterNoiseTexture.GetTextureResourceName()')
    if path == 'include/TESObjectCELL.h':
        source = source.replace('return formData[0xA8 + static_cast<unsigned>(field)];',
                                'return attachmentState[static_cast<unsigned>(field)];')
        source = source.replace('return *reinterpret_cast<float*>(formData + 0xA4);', 'return loadedFade;')
        source = source.replace('#include "ExtraDataList.h"', '''#include "ExtraDataList.h"
#include "BSSimpleList.h"
#include "InteriorData.h"
#include "RecursiveSpinLock.h"
#include "TESTexture.h"''')
        source = source.replace('class ExteriorCellData;', '''class ExteriorCellData
{
public:
    int x = 0;
    int y = 0;
    unsigned int cellFlags = 0;
};''').replace('class InteriorCellData;', '''struct InteriorCellData : InteriorData
{
    // The older reconstruction called fog clip distance clipDist.
    float ClipDistance() const noexcept { return m_fFogClipDistance; }
};''')
        source = source.replace('class TESWaterForm;', 'struct TESWaterForm;')
        source = source.replace('    ImpactSwap* GetImpactSwap();', '    NativeWorldImpactSwap* GetImpactSwap();')
        source = source.replace('class NavMeshCollection;', '''class NavMeshCollection;
class NativeWorldImpactSwap;
class NiRefObject;
class NativeCellSceneRoot;''')
        start = source.index('    // CELL\'s first byte')
        end = source.index('    bool IsCellInterior()', start)
        return source[:start] + '''    unsigned char cCellFlags = 0, cCellGameFlags = 0, cCellState = 0;
    ExtraDataList extraData;
    // Disk geometry/lighting is selected by cCellFlags, never a pointer cast.
    ExteriorCellData* exteriorData = nullptr;
    InteriorCellData* interiorData = nullptr;
    TESObjectLAND* land = nullptr;
    float waterHeight;
    unsigned char cWaterState = 0;
    TESTexture waterNoiseTexture;
    NavMeshCollection* navMeshes = nullptr;
    BSSimpleList<TESObjectREFR*> references;
    BSSimpleList<TESObjectREFR*> audioMarkers;
    RecursiveSpinLock referenceLock;
    BSPortalGraph* portalGraph = nullptr;
    TESWorldSpace* pParentWorldSpace = nullptr;
    unsigned int iTempDataOffset = 0;
    NativeCellSceneRoot* loadedData = nullptr;
    float loadedFade = 0.0f;
    unsigned char attachmentState[8]{};
    unsigned int runtimeFlags = 0;
    unsigned int loadedReferenceCount = 0;
    unsigned short queuedReferenceCount = 0;
    short queuedDistantCount = 0;
    BGSLightingTemplate* lightingTemplate = nullptr;
    unsigned int lightingInheritance = 0x9f;
    unsigned int lightingTemplateId = 0;
    struct RecordReferences
    {
        unsigned int owner, global, music, acousticSpace, climate, imageSpace, water, encounterZone;
    } pendingReferences{};
    int ownershipRank = 0;
    bool hasOwnershipRank = false;

    TESObjectCELL();
    ~TESObjectCELL() override;
    void ClearData() override;
    bool LoadForm(TESFile*) override;
    void InitItem() override;
    char* GetName() const override;
    bool SetEditorID_AtRuntime(const char*) override;
    bool LoadCellExtra(TESFile&);
    bool LoadTempDataFromFile(TESFile*);
    void ResolveCellRecordReferences();
    NiNode* Load3D();
    void InitHavok();
    void CreateLoadedData();
    void SetWaterHeight(float);
    float GetStoredWaterHeight() const noexcept { return waterHeight; }
    bool IsWaterHeightExplicit() const noexcept;

''' + source[end:]
    if path in {'src/fallout_shared/tesobjectcell_packet.h',
                'src/fallout_shared/tesobjectcell_rtti_variant_decl_variant.cpp',
                'src/fallout_shared/tesobjectcell.cpp'}:
        source = re.sub(r'(?ms)^(?:struct InteriorCellData|class ExteriorCellData)\n\{.*?^\};\n', '', source)
        source = source.replace('->clipDist', '->ClipDistance()')
    if path == 'src/fallout_shared/tesobjectcell_ctx_variant.cpp':
        # Only matched routine here is 00544ce0, now on the real receiver.
        return source[:source.index('class Cell_Sub;')]
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        # 00545cf0 and the two lookups use the same owning scene record.
        source = replace_region(source, 'extern void* __cdecl Object_DispatchCommandFour(unsigned int);',
                                'struct CellInput\n{')
        source = replace_region(source, 'namespace fnv_00545a30 {', 'struct G7d1\n{')
        source = replace_region(source, 'namespace fnv_005468f0 {', 'struct TESGlobal;')
        source = replace_region(source, 'struct Mat9S\n{', 'struct FUN_00440640\n{')
        source = replace_region(source, 'namespace fnv_00545960 {', 'union SETTING_VALUE;')
        source = source.replace('extern int DAT_011ca08c;', 'int DAT_011ca08c = 0;')
        source = source.replace('    return (BSPortalGraph*)(const char*)*(CellStringView<char>*)((char*)this + 0xd4);',
                                '    return portalGraph;')
        source = drop_functions(source, r'(?m)^(?:ExtraDataList\* TESObjectCELL::GetExtraDataList|'
                                r'void\* TESObjectCELL::Get(?:ExteriorData_005445d0|InteriorData_00544600)|'
                                r'CellLightingTemplate\* TESObjectCELL::GetLightingTemplate|ImpactSwap\* TESObjectCELL::GetImpactSwap|'
                                r'TESWaterForm\* TESObjectCELL::Actor_GetRadiationLevel|'
                                r'BGSEncounterZone\* TESObjectCELL::FindEncounterZone|'
                                r'TESForm\* TESObjectCELL::GetOwner|NiNode\* TESObjectCELL::Get3D_00545cb0|'
                                r'bool TESObjectCELL::(?:GetHasTempData|GetLightingTemplateInheritanceFlag|IsPointInCell)|'
                                r'unsigned char TESObjectCELL::GetField24|'
                                r'BSSimpleList<BGSPerkEntry\*>\* TESObjectCELL::GetRefList_009604f0|'
                                r'void TESObjectCELL::(?:CreateCellData|ClearData|CellRefLockEnter|AddReference_0|'
                                r'SetLightingTemplate_00558b60|SetTempPublic))\([^;{}]*\)(?: const)?\s*\{')
        source = source.replace('extern SaveGameRecordWriter* g_TESSaveLoadGame;',
                                'extern SaveGameRecordWriter* g_CellSaveGameRecordWriter;')
        source = replace_region(source, 'namespace fnv_00550340 {', 'namespace fnv_00558ba0 {')
        source = replace_region(source, 'namespace fnv_00550500 {', 'namespace fnv_00552970 {')
        source = replace_region(source, 'struct TESFile_Helper\n{', 'struct _FakeNiAVObject',
                                'unsigned int kGroupFormType = 0x50555247u;\n\n')
        source = source.replace('((TESFile_Helper*)apFile)->NextForm_00472150(true)', 'apFile->NextForm(true)')
        source = replace_region(source, 'struct Obj5548\n{', 'namespace fnv_00555c20 {')
        source = source.replace('*((bool*)((char*)this + 0x61a)) = abNewbool;', 'bSaveLoad = abNewbool;')
        source = source.replace('reinterpret_cast<TESRecordHeader*>(reinterpret_cast<char*>(this) + 0x240)',
                                'reinterpret_cast<TESRecordHeader*>(&m_currentform)')
        source = source.replace('((FileH*)apFile)->GetFormID()', 'apFile->GetFormID()')
        start = source.index('extern SaveGameRecordWriter* g_CellSaveGameRecordWriter;')
        end = source.index('\n}  // namespace', start)
        source = source[:start] + source[start:end].replace('g_TESSaveLoadGame', 'g_CellSaveGameRecordWriter') + source[end:]
        return source + '\n#include "fnv_native_tes_cell.inl"\n#include "fnv_native_tes_deferred.inl"\n'
    if path == 'src/fallout_shared/tesworldspace.cpp':
        source = replace_region(source, 'namespace fnv_00587870 {', 'struct WorldSpaceCellMoveMethods')
        source = replace_region(source, 'namespace fnv_005878d0 {', 'struct Pos65\n{')
        source = drop_functions(source, r'(?m)^void TESWorldSpace::ClearMultiBoundRefs\(\)\s*\{')
        source = replace_region(source, 'struct WorldSpaceObjectMethods : TESWorldSpace', 'namespace fnv_00588150 {')
        return source.replace('(formData[0] & 1)', '(cCellFlags & 1)')
    if path == 'src/fallout_shared/sky/sky.cpp':
        return source.replace('formData[0x24 - sizeof(TESForm) - sizeof(TESFullName)] & 0x80',
                              'cCellFlags & 0x80')
    if path == 'include/TESObjectREFR.h':
        return source.replace('    TESObjectCELL* GetParentCell();', '''    void InitializeComponent() override;
    bool LoadForm(TESFile*) override;
    bool SetEditorID_AtRuntime(const char*) override;
    TESObjectCELL* GetParentCell();
    TESObjectCELL* GetSaveParentCell() override;''')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        source = source.replace('            cell->TESWorldSpace_AddMultiBoundRef(this);',
                                '            FnvIndexMarkerFromInit(this);')
        source = 'static void FnvIndexMarkerFromInit(void*);\n' + source
        source = drop_functions(source, r'(?m)^(?:bool FUN_005653d0_shell::TESObjectREFR_GetRefPersists_005653d0|'
                                r'TESWorldSpace\* FUN_00575d70_shell::TESObjectREFR_GetWorldSpace)\(\)\s*\{')
        return source + '\n#include "fnv_native_tes_reference_cell.inl"\n#include "fnv_native_tes_reference_load.inl"\n'
    if path == 'src/fallout_shared/tesobjectrefr_ctx2_variant.cpp':
        source = drop_functions(source, r'(?m)^bool RefLoad::TESObjectREFR_Load\([^;{}]*\)\s*\{')
        return source + '\n#include "fnv_native_tes_reference_factory.inl"\n'
    if path == 'include/Actor.h':
        return source.replace('    virtual ~Actor();', '    explicit Actor(bool addToProcesses);\n    Actor();\n    virtual ~Actor();')
    if path == 'include/Creature.h':
        return source.replace('    bool bRagDoll;', '    explicit Creature(bool addToProcesses);\n    bool bRagDoll;')
    if path == 'include/BeamProjectile.h':
        return source.replace('    virtual ~BeamProjectile();', '''    explicit BeamProjectile(bool addToProcesses);
    virtual ~BeamProjectile();''')
    if path == 'include/FlameProjectile.h':
        return source.replace('    FlameProjectile();', '''    FlameProjectile();
    explicit FlameProjectile(bool addToProcesses);
    float fFlameAge;
    float fFlameAlpha;''')
    if path == 'src/fallout/ai/actor.cpp':
        start = source.index('struct FUN_00575dc0_refr\n')
        end = source.index('\nextern Actor* g_thePlayer;', start)
        return source[:start] + source[end:] + '''
Actor::Actor() : Actor(false) {}
Actor::Actor(bool addToProcesses) { ConstructorInitialize(addToProcesses); }
'''
    if path == 'src/fallout/ai/character.cpp':
        source = drop_functions(source, r'(?m)^FUN_008d1f40_t::FUN_008d1f40_t\([^;{}]*\)[^;{]*\{')
        return source + '''
Character::Character(bool addToProcesses) : Actor(addToProcesses), pBiped(nullptr),
    fArmorRating(-1.0f), fArmorThreshold(-1.0f), bTrespassing(false), bGuard(false),
    layoutPadding1C2(0), fequippedweight(-1.0f)
{
    TESForm::SetFormType(static_cast<ENUM_FORM_ID>(0x3b));
    bAttackOnNextTheft = bIgnoreCrime = false;
    iThiefCrimeStamp = iMinorCrimes = iMajorCrimes = 0;
}
'''
    if path == 'src/fallout/ai/creature.cpp':
        source = drop_functions(source, r'(?m)^FUN_008d4500::FUN_008d4500\([^;{}]*\)[^;{]*\{')
        return source + '''
Creature::Creature(bool addToProcesses) : Actor(addToProcesses), bRagDoll(false),
    _pdbpad_1b5{}, fArmorRating(-1.0f), fArmorThreshold(-1.0f)
{
    TESForm::SetFormType(static_cast<ENUM_FORM_ID>(0x3c));
    iMinorCrimes = iMajorCrimes = 0;
}
'''
    if path == 'src/fallout/ai/mobileobject.cpp':
        source = drop_functions(source, r'(?m)^void\* __fastcall MobileObject_ctor\([^;{}]*\)\s*\{')
        return source + '''
MobileObject::MobileObject()
    : pCurrentProcess(nullptr), pTalkingActivator(nullptr), pDialogueItemTarget(nullptr),
      fUpdateTargetTimer(0.0f), fSayToFailVoiceTimer(0.0f), bSpeakingDone(true),
      bTalkingToPlayer(false), bIgnoreChangeAnimationCall(false), bSoundFileDone(true),
      bVoiceFileDone(true), bTalkingActivator(false), bInTempChangeList(false),
      bDoNotRunSayToCallBack(false), cSoundCallBackSet(-1), bSoundCallBackSuccess(false),
      bUseEmotion(true), bRunsInLow(false)
{}
'''
    if path == 'src/fallout/ai/combat/projectile.cpp':
        source = source.replace('reinterpret_cast<TESObjectREFR_LoadProxy*>(this)->Load(apFile)', 'TESObjectREFR::LoadForm(apFile)')
        start = source.index('Projectile::Projectile(bool)')
        end = source.index('\n}', start)
        body = source[start:end]
        for old, new in {'floatE4 = DAT_01016970': 'floatE4 = FLT_MAX', 'float14C = DAT_01022958': 'float14C = 10000.0f',
                         'wordF8 = 0': 'pSourceWeapon = nullptr', 'wordFC = 0': 'WeaponHitData = nullptr',
                         'word100 = 0': 'm_pMagicTarget = nullptr', 'word140 = 0': 'pProjectileTarget = nullptr',
                         'word144 = 0': 'pRockItLauncherEntry = nullptr'}.items():
            body = body.replace(old, new)
        return '#include <cfloat>\n' + source[:start] + body + source[end:]
    if path == 'src/fallout/ai/combat/missileprojectile.cpp':
        start = source.index('MissileProjectile::MissileProjectile(unsigned char a)')
        end = source.index('\n}', start) + 2
        return source[:start] + '''MissileProjectile::MissileProjectile(unsigned char add)
    : Projectile(add != 0), uiImpactResult(0), bWaitingToInitialize3D(false), fUnk158(0.0f), fUnk15C(0.0f)
{
    TESForm::SetFormType(static_cast<ENUM_FORM_ID>(0x3d));
}''' + source[end:]
    if path == 'src/fallout/ai/combat/grenadeprojectile.cpp':
        return source.replace('    SetFormType(0x3e);', '    TESForm::SetFormType(static_cast<ENUM_FORM_ID>(0x3e));', 1)
    if path == 'src/staging/blk_00960000_od.cpp':
        return source + '''
#include "BeamProjectile.h"
BeamProjectile::BeamProjectile(bool addToProcesses) : Projectile(addToProcesses)
{
    TESForm::SetFormType(static_cast<ENUM_FORM_ID>(0x3f));
}
'''
    if path == 'src/staging/blk_009a0000_od.cpp':
        source = drop_functions(source, r'(?m)^FUN_009b3160::FUN_009b3160\([^;{}]*\)[^;{]*\{')
        return source + '''
#include "FlameProjectile.h"
FlameProjectile::FlameProjectile() : FlameProjectile(false) {}
FlameProjectile::FlameProjectile(bool addToProcesses) : Projectile(addToProcesses), fFlameAge(0), fFlameAlpha(0)
{
    TESForm::SetFormType(static_cast<ENUM_FORM_ID>(0x40));
}
'''
    if path == 'src/fallout_shared/tesobjectcell_rtti_variant.cpp':
        start = source.index('void TESObjectCELL::AddReference(RefX* apRef, bool abOnTop)')
        end = source.index('\nclass ReferenceList', start)
        source = source[:start] + '''void TESObjectCELL::AddReference(RefX* ref, bool onTop)
{
    AddReference(static_cast<TESObjectREFR*>(ref), onTop);
}
''' + source[end:]
        fields = {'unsigned short': {0x84: 'queuedReferenceCount'},
                  'short': {0x86: 'queuedDistantCount'},
                  'void**': {0xa0: 'loadedData'},
                  'CellLoadedData**': {0xa0: 'loadedData'}}
        for kind, offsets in fields.items():
            for offset, member in offsets.items():
                suffix = '' if kind.endswith('**') else '*'
                pattern = rf'\(\*reinterpret_cast<{re.escape(kind + suffix)}>\(formData \+ 0x{offset:02X}\)\)'
                replacement = (f'reinterpret_cast<CellLoadedData*>({member})'
                               if kind == 'CellLoadedData**' else member)
                source = re.sub(pattern, replacement, source, flags=re.IGNORECASE)
        return source.replace('(*reinterpret_cast<ExtraDataList*>(formData + 0x04))', 'extraData')
    if path == 'src/fallout_shared/region system/tesregionpointlist.cpp':
        return drop_functions(source, r'(?m)^TESRegionList\* TESObjectCELL::GetRegionList\([^;{}]*\)\s*\{')
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        source = '#include <vector>\n' + source
        begin = source.index('                unsigned int size = file->GetChunkSize();',
                             source.index('bool TESDataHandler::ConstructObject(TESFile* file,'))
        end = source.index('                chunk = 0;', begin)
        source = source[:begin] + '''                const auto size = file->GetChunkSize();
                if (size % sizeof(unsigned))
                    return false;
                std::vector<unsigned> ids(size / sizeof(unsigned));
                if (size && !file->GetChunkData(ids.data(), 0))
                    return false;
                for (auto id : ids)
                {
                    if (file->IsEndianConversionRequired())
                        id = _byteswap_ulong(id);
                    auto* master = file->GetMasterFile((id >> 24) + 1);
                    const auto index = master ? master->GetFileCompileIndex() : file->GetFileCompileIndex();
                    TESFile::SetTempIDOwnerForForm((id & 0xffffffu) | (unsigned(index) << 24), file);
                }
''' + source[end:]
        start = source.index('void TESObjectCELL::SetLand(TESObjectLAND* apLand)')
        end = source.index('\n}', start)
        source = source[:start] + '''void TESObjectCELL::SetLand(TESObjectLAND* apLand)
{
    if (land != apLand)
    {
        delete land;
        land = apLand;
    }''' + source[end:]
        source = source.replace('    bool bret = BGSSaveLoadGame_GetThreadAllowChanges(this);',
                                '    bool bret = GetThreadAllowChanges();')
        begin = source.index('struct TLS_004623f0\n')
        end = source.index('\n// Calls FUN_00462480', begin)
        source = source[:begin] + 'namespace { thread_local unsigned saveLoadThreadFlags = 0; }\n' + source[end:]
        source = source.replace('g_tls_004623f0.val', 'saveLoadThreadFlags')
        source = source.replace('if (g_BGSSaveLoadGame->BGSSaveLoadGame_GetLoadingMovedRefs())',
                                'if (g_BGSSaveLoadGame && g_BGSSaveLoadGame->GetLoadingMovedRefs())')
        source = source.replace('        if (!LoadForm(pRef, file))',
                                '        if (!pRef)\n            return false;\n        if (!LoadForm(pRef, file))')
        source = source.replace('                            TESObjectCELL* actualCell =\n'
                                '                                DAT_011c3f30->GetParentWorldSpace()->GetCellByWorldPosition(*static_cast<const TESObjectREFR*>(pRef)->GetPos());',
                                '                            auto* world = DAT_011c3f30->GetParentWorldSpace();\n'
                                '                            auto* position = static_cast<const TESObjectREFR*>(pRef)->GetPos();\n'
                                '                            auto* actualCell = world && position ? world->GetCellByWorldPosition(*position) : nullptr;')
        source += '''
namespace FnvReferences {
bool CanTreatPluginReferenceAsPersistent()
{
    return !g_dataHandler || (!g_dataHandler->bSaveLoad && !g_dataHandler->bClearingData);
}
bool IsReadingMasterReferences() { return g_dataHandler && g_dataHandler->bSaveLoad; }
bool IsReconstructingPlacedForms() { return g_BGSSaveLoadGame && g_BGSSaveLoadGame->GetReconstructingForms(); }
}

// 0x004121b0 uses the same per-thread word as SetThreadAllowChanges.
bool BGSSaveLoadGame::GetThreadAllowChanges() { return (saveLoadThreadFlags & 1) == 0; }
bool BGSSaveLoadGame::GetLoadingMovedRefs() { return (saveLoadThreadFlags & 2) != 0; }
bool BGSSaveLoadGame::BGSSaveLoadGame_GetLoadingMovedRefs() { return GetLoadingMovedRefs(); }
void BGSSaveLoadGame::SetLoadingMovedRefs(bool enabled)
{
    if (enabled)
        saveLoadThreadFlags |= 2;
    else
        saveLoadThreadFlags &= ~2u;
}
void BGSSaveLoadGame::SetLoadingMovedRefs_00849c00(bool enabled) { SetLoadingMovedRefs(enabled); }
bool BGSSaveLoadGame::GetReconstructingForms() { return (saveLoadThreadFlags & 4) != 0; }
void BGSSaveLoadGame::SetReconstructingForms(bool enabled)
{
    if (enabled)
        saveLoadThreadFlags |= 4;
    else
        saveLoadThreadFlags &= ~4u;
}
'''
        return source.replace('        LoadForm(cell, file);\n        if (bSaveLoadGame)',
                              '        if (!LoadForm(cell, file))\n'
                              '        {\n            if (created)\n                delete cell;\n'
                              '            return false;\n        }\n        if (bSaveLoadGame)')
    if path == 'src/fallout/misc/saveload/bgssaveloadgame_decls.h':
        return replace_region(source, '// The shared map', '#endif', '#include "bgssaveloadreferencesmap_decls.h"\n')
    if path == 'src/fallout/misc/saveload/bgssaveloadgame.cpp':
        # 00848ca0 and its callers in RevertAllChanges and LoadGame set bit 1.
        # GridArrayLoad calls 00453500 instead, which sets bit 4.
        source = source.replace('SetDeferInitForms(', 'SetSaveGameLoading(')
        source = replace_region(source, 'struct ST_00849cc0\n{', '// Removes the actor')
        source = replace_region(source, '// @fnv 0x00849ce0', '// @fnv 0x0084a6d0', '''
#include "fnv_deferred_save.h"
template<>
bool NiTMapBase<NiTPointerAllocator<unsigned>, unsigned, unsigned>::GetAt(unsigned id, unsigned& value) const
{
    return FnvTES::LookupSaveID(*this, id, value);
}

// PC 0042ce10 checks bit 1 of the save manager's global flags.
bool BGSSaveLoadGame::GetSaveGameLoading() { return (iGlobalFlags & 2u) != 0; }
bool BGSSaveLoadGame::BGSSaveLoadGame_GetSaveGameLoading() { return GetSaveGameLoading(); }
bool BGSSaveLoadGame::GetDeferInitForms() { return (iGlobalFlags & 0x10u) != 0; }
void BGSSaveLoadGame::SetDeferInitForms(bool value)
{
    iGlobalFlags = FnvTES::WithDeferredInit(iGlobalFlags, value);
}

// 00849cc0 / 00849ce0. MovedReferencesMap contains ID pairs, not pointers.
bool BGSSaveLoadGame::ContainsReference(unsigned id)
{
    unsigned value = 0;
    return pReferencesMap && pReferencesMap->MovedReferencesMap.GetAt(id, value);
}

''')
        begin = source.index('struct TLSData_00849c00\n')
        end = source.index('// @fnv 0x00849c80', begin)
        return source[:begin] + source[end:]
    if path == 'src/staging/blk_00460000_od.cpp':
        return drop_functions(source, r'(?m)^unsigned char S69570::BGSSaveLoadGame_GetLoadingMovedRefs\(\)\s*\{')
    if path == 'include/BaseExtraList.h':
        return source.replace('    BSExtraData* pHead;', '    BSExtraData* pHead = nullptr;').replace(
            '    unsigned char iFlags[21];', '    unsigned char iFlags[21]{};').replace(
            '    unsigned char layoutPadding1D;', '    unsigned char layoutPadding1D = 0;').replace(
            '    unsigned short layoutPadding1E;', '    unsigned short layoutPadding1E = 0;')
    if path == 'include/ExtraDataList.h':
        return source.replace('    void CallExtraDataListMethod35(TESObjectCELL* cell);', '''    void SetPersistentCell(TESObjectCELL* cell);
    void CallExtraDataListMethod35(TESObjectCELL* cell) { SetPersistentCell(cell); }''').replace(
            '    ~ExtraDataList();', '''    ~ExtraDataList();
    void* vf00(unsigned int flags) override;
    void SetCellEditorID(const char* id);
    char* GetCellEditorID() const;
    TESRegionList* GetCellRegions() const;
    void SetCellRegions(TESRegionList*);
    NativeWorldImpactSwap* GetCellImpactSwap() const;
    NativeWorldImpactSwap& CreateCellImpactSwap();''').replace(
            'class ImpactSwap;', 'class ImpactSwap;\nclass NativeWorldImpactSwap;').replace(
            'class RegionPoint;', 'class RegionPoint;\nclass TESRegionList;')
    if path == 'include/ExtraRank.h':
        return source.replace('    bool Compare(', '    explicit ExtraRank(int rank) : BSExtraData(0x23), m_iRank(rank) {}\n    bool Compare(')
    if path == 'src/fallout_shared/extradatalist.cpp':
        start = source.index('extern FUN_004121b0_shell* g_BGSSaveLoadGame;')
        end = source.index('\nclass FUN_0041c660_cls', start)
        source = source[:start] + source[start:end].replace('g_BGSSaveLoadGame', 'g_LegacyRemoveCellExtraSaveGame') + source[end:]
        return source + '\n#include "fnv_native_tes_extra_list.inl"\n'
    if path == 'src/fallout_shared/extradataobjects.cpp':
        source = source.replace('ExtraGlobal::ExtraGlobal(TESGlobal* aGlobal) : BSExtraData(0x21)',
                                'ExtraGlobal::ExtraGlobal(TESGlobal* aGlobal) : BSExtraData(0x22)')
        return source + '\n#include "fnv_native_tes_extra_objects.inl"\n'
    if path == 'src/fallout_shared/extradatacell.cpp':
        return source + '\n#include "fnv_native_tes_extra_cell_types.inl"\n'
    if path == 'include/TESSaveLoadGame.h':
        return source.replace('    bool GetLoading();', '''    bool GetLoading();
    unsigned GetCreatedExteriorCellFormID(unsigned worldID, int x, int y);''')
    if path == 'src/fallout_shared/tessaveloadgame.cpp':
        source = replace_region(source, 'struct Cmd61\n{', 'extern "C" __declspec(dllimport) long __stdcall InterlockedCompareExchange', '''
#include "fnv_deferred_save.h"
#include "BSSimpleList.h"
class ExteriorCellReferenceData
{
public:
    unsigned id;
    int x, y;
};
static_assert(sizeof(ExteriorCellReferenceData) == 12, "Saved exterior cell ID and coordinates");
unsigned TESSaveLoadGame::GetCreatedExteriorCellFormID(unsigned worldID, int x, int y)
{
    BSSimpleList<ExteriorCellReferenceData*>* entries = nullptr;
    if (!m_pCreatedExteriorCells || !FnvTES::LookupSaveID(*m_pCreatedExteriorCells, worldID, entries))
        return 0;
    return FnvTES::TakeCreatedCell(entries, x, y);
}

''')
        return source + '''
// Retail PC folds the legacy GetLoading branch at 0x0047c850 to false.
// Changed references are restored by BGSSaveLoadGame in this build.
bool TESSaveLoadGame::GetLoading() { return false; }
'''
    if path == 'src/staging/blk_00540000_od.cpp':
        source = replace_region(source, 'bool __cdecl TESObjectCELL_IsFormTypeCellChild(unsigned char type)',
                                'extern int DAT_011f9fc8;', '''#include "fnv_cell_groups.h"
bool __cdecl TESObjectCELL_IsFormTypeCellChild(unsigned char type)
{
    return FnvTES::CellGroups::ChildType(type);
}

''')
        source = replace_region(source, '__declspec(thread) char g_tls_00551680', 'struct FUN_00556850_Class', '''
// PC 00551680 and 005516a0 share the same TLS byte.
namespace { thread_local bool loadingTempData = false; }
char __cdecl TESObjectCELL_GetLoadingTempData() { return loadingTempData; }
void __cdecl TESObjectCELL_SetLoadingTempData(bool value) { loadingTempData = value; }

''')
        source = source.replace('extern int DAT_011ca080;', 'extern TESObjectCELL* DAT_011ca080;')
        source = source.replace('extern int DAT_011c7a60;', 'extern TESObjectCELL* DAT_011c7a60;')
        source = source.replace('TESObjectCELL_ClearOptimizationDataForCell(int apCell)',
                                'TESObjectCELL_ClearOptimizationDataForCell(TESObjectCELL* apCell)')
        source = source.replace('int __cdecl TESObjectCELL_GetLastWaterCell()', 'TESObjectCELL* __cdecl TESObjectCELL_GetLastWaterCell()')
        source = source.replace('void __cdecl TESObjectCELL_SetLastWaterCell(int', 'void __cdecl TESObjectCELL_SetLastWaterCell(TESObjectCELL*')
        source = source.replace('void TESObjectCELL_SetLastWaterCell(int', 'void TESObjectCELL_SetLastWaterCell(TESObjectCELL*')
        return source
    return source
