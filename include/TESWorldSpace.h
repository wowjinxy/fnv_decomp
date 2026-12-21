#pragma once

#include "TESForm.h"
#include "TESFullName.h"
#include "TESTexture.h"
#include "NiPoint3.h"
#include "SL.h"
#include "StrMem.h"

class TESObjectREFR;
class TESObjectCELL;
class BGSEncounterZone;
class BGSTerrainManager;
class PointerPairData;
class WorldSpaceTarget;
class Actor;
class BSPortalGraph;
class TESClimate;
class TESWaterForm;
class TESImageSpace;
template <class T, unsigned int N> class BSSimpleArray;

// Both names call the inherited virtual at primary vtable slot 76.
#define GetStingerBlockFileNameHighPriority GetName

// pdb: class TESWorldSpace, size 0xec, bases: TESForm, TESFullName, TESTexture, 29 members
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    enum PARENT_USE_FLAG  // values: Xbox PDB TESWorldSpace::PARENT_USE_FLAG
    {
        PU_LAND = 0,
        PU_LOD = 1,
        PU_MAP = 2,
        PU_WATER = 3,
        PU_CLIMATE = 4,
        PU_IMAGESPACE = 5,
        PU_COUNT = 6
    };

    TESWorldSpace();
    virtual ~TESWorldSpace();
    virtual void vf78();
    virtual void vf79();

    void EnumReferencesCloseToPoint(const NiPoint3&, float, const NiPoint3&, float,
                             bool (__cdecl*)(TESObjectREFR*, long), long);
    bool HasCell(TESObjectCELL*);
    TESObjectCELL* GetCellAtGridPosition(int, int);
    TESObjectCELL* GetCellByWorldPosition(const NiPoint3&);
    int GetCellAtGridCoord(int aiX, int aiY);
    TESObjectCELL* GetInteriorCell();
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags);
    TESImageSpace* GetUsableImageSpace();
    TESWorldSpace* GetParentWorld(int);
    PointerPairData* GetWorldSpaceData();
    WorldSpaceTarget* FUN_00825c00();
    static int __cdecl BuildCellKey(short, short);
    static int GetKeyForWorldCoord(const NiPoint3& point);
    TESObjectCELL* GetCellFromKey(unsigned int);
    TESObjectCELL* LookupCellByEditorID(const char* editorID);
    void AdjustMapMarkerCoord(NiPoint3&, bool);
    BGSEncounterZone* FindEncounterZone() const;
    BGSTerrainManager* GetWorldTerrainManager();
    bool GetSmallWorld();
    void* GetFieldD0();
    virtual char* GetName() const;
    int getFormType();
    bool CombatProcedureBeInCover_GetBehindCover();
    int NiAVObject_GetParent();
    bool CombatManager_GetWanttoHelpGroup(Actor*, Actor*);
    void CombatManager_AddSpectatorForCombatGroup(Actor*, Actor*);
    BSPortalGraph* TESPackage_GetOnChangeIdle();
    void BuildTeleportDoorList(BSSimpleArray<TESObjectREFR*, 1024>&);
    float GetFloatAt0xC8();
    bool SetDateTimeText(const char*);
    bool GetParentUseFlag(PARENT_USE_FLAG);
    void AddPersistentReference(TESObjectREFR*);
    TESObjectCELL* CreatePersistentCell();
    void SetHasRegions(bool);
    void SetFlagBit0(bool);
    void* CreateOffsetData(TESFile*);
    static bool TESFile_GetTempIDCanLoadFromFile(unsigned int, TESFile*);
    void ClearWorldSpaceReferences();
    void SetWaterLODHeight(float);
    void SetDefaultLandHeight(float);
    void Projectile_SetPower(float);
    bool IsFlag4C20Set();
    void SetParent(TESWorldSpace*);
    void SetFieldD0(unsigned int);

    class ObjectPointer
    {
    public:
        ObjectPointer(int);
        ~ObjectPointer();
        void* node;
    };

    class BoundsPoint
    {
    public:
        BoundsPoint();
        float x;
        float y;
    };

    class CellList
    {
    public:
        CellList();
        ~CellList();
        unsigned int unk00;
    };

    class ReferenceMap
    {
    public:
        ReferenceMap(unsigned int);
        ~ReferenceMap();
        unsigned int unk00;
        unsigned int unk04;
        unsigned int unk08;
        unsigned int unk0C;
    };

    class CellOffsetMap
    {
    public:
        CellOffsetMap(int);
        ~CellOffsetMap();
        unsigned int unk00;
        unsigned int unk04;
        unsigned int unk08;
        unsigned int unk0C;
    };

    void InitializeData_00583070();
    void ClearData_00583180();
    void ClearCellMap();
    void FreeOffsetData();
    void ClearPersistentRefData();
    void ClearMultiBoundRefs();
    void RemovePersistentRef(TESObjectREFR*);
    bool AddCell(TESObjectCELL*);
    void RemoveFromPersistentRefData(TESObjectREFR*);
    TESObjectCELL* GetOrCreateCell();
    TESClimate* GetClimate();
    TESWaterForm* GetLODWaterType();
    const char* GetWorldMapTextureName();
    const char* GetWaterNoiseTextureName();
    PointerPairData* GetWorldMapData();
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3&);
    void RemoveCellFromMap(TESObjectCELL*);
    void AddCellReferences(TESObjectCELL*);
    void GetCurrentCellMarkerDataRefs(TESObjectREFR*);
    void AddToPersistentRefData(TESObjectREFR*);

    union
    {
        NiTPointerMap<unsigned int, TESObjectREFR*>* cellMap;
        NiTPointerMap<unsigned int, TESObjectREFR*>* pCellNavMeshInfoMap;
    };
    TESObjectCELL* pPersistentCell; // src: XBOX_RETAIL_PDB +0x34 (old: m_pCell)
    CellList TerrainLODManager; // src: XBOX_RETAIL_PDB +0x38 (old: m_kFirstTreeComponent)
    union
    {
        BGSTerrainManager* terrain;
        void* m_pThirdTreePointer;
    };
    TESClimate* pClimate; // src: XBOX_RETAIL_PDB +0x40 (old: climate)
    TESImageSpace* pImageSpace; // PC +0x44, distinct from the impact swap at +0x48
    TESImageSpace* pImpactSwap; // src: XBOX_RETAIL_PDB +0x48 (old: data)
    unsigned char cFlags; // src: XBOX_RETAIL_PDB +0x4c (old: flags4C)
    unsigned char unk4D;
    unsigned short sParentUseFlags; // src: XBOX_RETAIL_PDB +0x4e (old: field4E)
    ReferenceMap FixedPersistentRefMap; // src: XBOX_RETAIL_PDB +0x50 (old: m_kSecondTreeComponent)
    SL MobilePersistentRefList; // src: XBOX_RETAIL_PDB +0x60 (old: m_kThirdTreeComponent)
    void* pOverlappedMultiboundMap; // src: XBOX_RETAIL_PDB +0x68 (old: m_pFourthTreePointer)
    ObjectPointer spPortalGraph; // src: XBOX_RETAIL_PDB +0x6c (old: m_kFourthTreeComponent)
    TESWorldSpace* pParentWorld; // src: XBOX_RETAIL_PDB +0x70 (old: parent)
    TESWaterForm* pWorldWater; // src: XBOX_RETAIL_PDB +0x74 (old: water)
    TESWaterForm* pLODWater; // src: XBOX_RETAIL_PDB +0x78 (old: lodWater)
    float fLODWaterHeight; // src: XBOX_RETAIL_PDB +0x7c (old: field7c)
    unsigned char WorldMapData[0x20]; // src: XBOX_RETAIL_PDB +0x80 (old: unk80)
    BoundsPoint MinimumCoords; // src: XBOX_RETAIL_PDB +0xa0 (old: m_kFirstPoint)
    BoundsPoint MaximumCoords; // src: XBOX_RETAIL_PDB +0xa8 (old: m_kEndPoint)
    CellOffsetMap OffsetDataMap;
    StrMem cEditorID; // src: XBOX_RETAIL_PDB +0xc0 (old: mapName)
    float fDefaultLandHeight; // src: XBOX_RETAIL_PDB +0xc8 (old: fC8)
    float fDefaultWaterHeight; // src: XBOX_RETAIL_PDB +0xcc (old: fCC)
    unsigned int pEncounterZone; // src: XBOX_RETAIL_PDB +0xd0 (old: fieldD0)
    TESTexture CanopyShadowTexture;
    TESTexture WaterNoiseTexture; // src: XBOX_RETAIL_PDB +0xe0 (old: m_kLeafShadowTexture)
};
