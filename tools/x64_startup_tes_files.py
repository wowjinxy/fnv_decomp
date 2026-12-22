"""Use native file, form and object storage in the master/plugin path."""

from hashlib import sha256
import re
import x64_startup_defaults as defaults
from x64_startup_objects import drop_functions


def use_native_object_list(source):
    return re.sub(r'(?ms)^class TESFormList\s*\{.*?^\};',
                  '#include "fnv_native_tes_object_list.h"', source, count=1)


def port_world_constructor(source):
    start = source.index('struct FUN_0044fb20\n{')
    end = source.index('\nstruct Save451', start)
    source = source[:start] + '#include "fnv_native_tes_world.inl"\n' + source[end:]
    source = source.replace('extern TESStub* g_TES;', 'extern TES* g_TES;')
    for name in ('bhkWorld_SetAddBipedWhenKeyframed', 'MessageHandler_SetWarningQueueing',
                 'General_bCheckPurgedTextureList_Set'):
        source = source.replace(f'extern void __cdecl {name}(unsigned int);', '')
    return source


def port_world_startup(source):
    start = source.index('class Sky86B\n{')
    end = source.index('// @fnv 0x0086d4c0', start)
    source = source[:start] + source[end:]
    start = source.index('struct WorldInit\n{')
    end = source.index('void CreateTrees(bool);', start)
    source = source[:start] + source[end:]
    start = source.index('    DAT_011dea20 = SkyInit::GetInstance();')
    end = source.index('    worldInstance->Start();', start) + len('    worldInstance->Start();')
    source = source[:start] + r'''
    auto* sky = Sky::GetInstance();
    FnvStartup::InitializeWorldSky(sky);
    auto* landGroup = FnvStartup::LandLodRoot();
    auto* landChild = landGroup ? landGroup->GetChildAt(0) : nullptr;
    auto* land = landChild ? landChild->IsSceneNode() : nullptr;
    ::ProgramFlow();
    ::g_TES = new TES("DATA\\", FnvStartup::ObjectLodRoot(), land, sky, FnvStartup::WaterLodRoot());
    memory5.Leave();
    ::g_TES->InitializeWater();''' + source[end:]
    start = source.index('struct ScenePart\n{')
    end = source.index('void __cdecl ProgramFlow();', start)
    source = source[:start] + source[end:]
    source = source.replace('    if (!found3)\n    {\n        TESFile* _fallback = ::g_dataHandler->GetListFile("Fallout.esm");',
                            '    if (!found3)\n    {\n        TESFile* _fallback = ::g_dataHandler->GetListFile("FalloutNV.esm");')
    for old, new in (
            ('LoadTerrain', 'PreloadAddonNodes'), ('LoadLandscape', 'PreloadDefaultModels'),
            ('Extra', 'PreloadPlaceableWaterNoiseTextures'), ('Finish', 'PreloadForms')):
        source = source.replace(f'worldInstance->{old}()', f'::g_TES->{new}()')
    source = source.replace('                FnvStartup::SetWorldSpace(_DAT_011dea10,',
                            '                FnvStartup::SetWorldSpace(::g_TES,')
    source = source.replace('FnvStartup::CellTestRunning(_DAT_011dea10)', 'FnvStartup::CellTestRunning(::g_TES)')
    source = source.replace('extern Receiver86* _DAT_011dea10;', 'extern TES* g_TES;')
    source = source.replace('                if (((Receiver86*)_DAT_011dea10)->FUN_008d8520())\n'
                            '                {\n'
                            '                    ((Receiver86*)_DAT_011dea10)->FUN_008d8520()->Sky_Destroy();\n'
                            '                }', '                if (::g_TES) FnvStartup::DestroyWorldSky(::g_TES->pSky);')
    source = source.replace('                tesToDelete37 = (Receiver86*)_DAT_011dea10;\n'
                            '                tesDeleteTarget23 = tesToDelete37;\n'
                            '                tesDeleteTarget23 ? tesDeleteTarget23->FUN_0086bee0(1) : 0;',
                            '                delete ::g_TES;\n                ::g_TES = nullptr;')
    # Keep the LOD grouping node's special culling behavior and its real
    # native child hierarchy. None of these children needs an x86 view.
    start = source.index('    DAT_011dea14 = (InputObject*)new FUN_00bc2980();')
    end = source.index('    DAT_011dea18 = new NiNode(0);', start)
    source = source[:start] + '''
    DAT_011dea14 = new BSClearZNode;
    DAT_011dea14->SetName(str_01082c80);
    p->AddObjectAt(2, DAT_011dea14);

    const auto addLodNode = [](NiNode* parent, const char* name) {
        auto* node = new NiNode(0);
        node->NiAVObject_SetAlwaysDraw(true);
        node->SetBit(true, 0x2000);
        node->SetName(name);
        parent->AttachChildInAvailableSlot(static_cast<NiAVObject*>(node), true);
        return node;
    };
    addLodNode(DAT_011dea14, str_01082c78);
    DAT_011ad808 = *DAT_011dedc8.Setting_Float_00403e20();
    auto* distantRefs = addLodNode(DAT_011dea14, str_01082c68);
    DAT_011dea1c = addLodNode(DAT_011dea14, str_01082c5c);
    auto* trees = addLodNode(distantRefs, str_01082c50);
    DistantLODShaderProperty_SetLODTreeParent(trees);
    ::BGSTerrainManager_SetTreeNode(trees);

''' + source[end:]
    source = source.replace('InputObject* DAT_011dea14 = nullptr;', 'NiNode* DAT_011dea14 = nullptr;', 1)
    return '#include "fnv_startup_world.h"\n#include "fnv_native_clear_z_node.h"\n' + source + '''
NiNode* FnvStartup::ObjectLodRoot() noexcept { return fnv_0086d590::DAT_011dea18; }
NiNode* FnvStartup::LandLodRoot() noexcept { return fnv_0086d590::DAT_011dea14; }
NiNode* FnvStartup::WaterLodRoot() noexcept { return fnv_0086d590::DAT_011dea1c; }
void FnvStartup::ResetMainLodRoots() noexcept
{
    fnv_0086d590::DAT_011dea14 = nullptr;
    fnv_0086d590::DAT_011dea18 = nullptr;
    fnv_0086d590::DAT_011dea1c = nullptr;
}
'''


def port_world_offset_header(source):
    start = source.index('    class CellOffsetMap\n')
    end = source.index('    void InitializeData_00583070();', start)
    source = (source[:start] + '''    struct CellOffsetData
    {
        struct Point { float x, y; };
        unsigned int* offsets = nullptr;
        Point minimum, maximum;
        unsigned int offset = 0;
        unsigned int count = 0;
        CellOffsetData();
        ~CellOffsetData();
        CellOffsetData(const CellOffsetData&) = delete;
        CellOffsetData& operator=(const CellOffsetData&) = delete;
    };

    CellOffsetData* CreateOffsetData(TESFile*);
    CellOffsetData* GetOffsetData(TESFile*);
    int GetIndexForCellCoord(TESFile*, int, int);
    void AdjustCellOffsets(TESFile*, unsigned int delta);

    class CellOffsetMap
    {
    public:
        CellOffsetMap();
        ~CellOffsetMap();
        CellOffsetMap(const CellOffsetMap&) = delete;
        CellOffsetMap& operator=(const CellOffsetMap&) = delete;
        CellOffsetData* Find(TESFile*);
        CellOffsetData* GetOrCreate(TESFile*);
        void Clear();

    private:
        struct Entry;
        Entry* head;
    };

''' + source[end:]).replace('    void* CreateOffsetData(TESFile*);\n', '')
    source = source.replace('class TESImageSpace;', 'class TESImageSpace;\nstruct BGSMusicType;\nclass NativeWorldImpactSwap;')
    source = source.replace('class TESObjectREFR;', 'class TESObjectREFR;\nclass NativeWorldReferenceIndex;')
    source = re.sub(r'(?ms)^    ReferenceMap FixedPersistentRefMap;.*?^    SL MobilePersistentRefList;[^\n]*',
                    '    NativeWorldReferenceIndex* persistentRefs = nullptr;', source, count=1)
    source = source.replace('    void ClearPersistentRefData();', '''    void ClearPersistentRefData();
    void InitializePersistentRefData();
    void DestroyPersistentRefData();''')
    source = re.sub(r'(?ms)^    union\n    \{\n        NiTPointerMap<unsigned int, TESObjectREFR\*>\* cellMap;.*?^    \};',
                    '    NiTPointerMap<unsigned int, TESObjectCELL*>* cellMap;', source, count=1)
    source = source.replace('    TESImageSpace* pImpactSwap; // src: XBOX_RETAIL_PDB +0x48 (old: data)',
                            '    NativeWorldImpactSwap* pImpactSwap = nullptr;')
    source = source.replace('    virtual ~TESWorldSpace();', '''    ~TESWorldSpace() override;
    void InitializeComponent() override;
    void ClearData() override;
    void InitItem() override;
    bool LoadForm(TESFile*) override;
    bool Unk_09(void*) override;
    bool Unk_1F(void*) override;
    bool SetEditorID_AtRuntime(const char*) override;

    void ResolveLoadedFormReferences();
    bool LoadPartial(TESFile*);
    bool FindInFileFast(TESFile*);''')
    return source.replace('    unsigned int pEncounterZone; // src: XBOX_RETAIL_PDB +0xd0 (old: fieldD0)', '''    // File-relative FormIDs remain data until the world is initialized.
    struct RecordReferences
    {
        unsigned climate, imageSpace, encounterZone, water, lodWater, music, parent;
    } pendingReferences{};
    TESImageSpace* pImageSpace;
    BGSMusicType* pMusicType;
    BGSEncounterZone* pEncounterZone;''').replace(
        '    void* pImageSpace; // src: XBOX_RETAIL_PDB +0x44 (old: imageSpace)', '    TESImageSpace* pImageSpace;').replace(
        '    TESImageSpace* pImageSpace;\n    BGSMusicType* pMusicType;', '    BGSMusicType* pMusicType;')


def port_world_offsets(source):
    source = drop_functions(source, r'(?m)^(?:void\* TESWorldSpace::CreateOffsetData|'
                            r'FormIDData\* WorldSpaceFileLookupMethods::TESWorldSpace_GetOffsetData|'
                            r'int WorldSpaceFileMethods::TESWorldSpace_GetIndexForCellCoord|'
                            r'void WorldSpaceOffsetMethods::TESWorldSpace_AdjustCellOffsets|'
                            r'bool TESWorldSpace::AddCell|'
                            r'void TESWorldSpace::(?:FreeOffsetData|InitializeData_00583070|ClearWorldSpaceReferences|'
                            r'ClearCellMap|ClearData_00583180|RemoveCellFromMap))'
                            r'\([^;{}]*\)\s*\{')
    source = drop_functions(source, r'(?m)^(?:void TESWorldSpace::(?:AddToPersistentRefData|RemoveFromPersistentRefData|'
                            r'AddCellReferences)|TESObjectCELL\* TESWorldSpace::(?:GetOrCreateCell|GetCellFromWorldCoord))'
                            r'\([^;{}]*\)\s*\{')
    source = drop_functions(source, r'(?m)^bool TESWorldSpace::TESFile_GetTempIDCanLoadFromFile\([^;{}]*\)\s*\{')
    source = source.replace('extern NiTPointerMap<unsigned int, TESObjectREFR*>* DAT_011c40b0;\n', '')
    source += '''
bool TESWorldSpace::TESFile_GetTempIDCanLoadFromFile(unsigned id, TESFile* file)
{
    return TESFile::GetTempIDCanLoadFromFile(id, file);
}
'''
    source = re.sub(r'(?ms)^struct FUN_0058efd0\n\{.*?^\};\n', '', source, count=1)
    source = ('#include "fnv_native_tes_world_form_deps.h"\n#include "../../include/TESWaterForm.h"\n'
              '#include <algorithm>\n#include <cfloat>\n' + source)
    source = source.replace('pCellNavMeshInfoMap = new NiTPointerMap<unsigned int, TESObjectREFR*>',
                            'cellMap = new NiTPointerMap<unsigned int, TESObjectCELL*>')
    source = source.replace('cellMap = new NiTPointerMap<unsigned int, TESObjectREFR*>',
                            'cellMap = new NiTPointerMap<unsigned int, TESObjectCELL*>')
    source = source.replace('TESObjectREFR* cell = 0;\n    if (cellMap->GetAt', 'TESObjectCELL* cell = nullptr;\n    if (cellMap->GetAt')
    source = source.replace('return (TESObjectCELL*)cell;', 'return cell;', 1)
    source = source.replace('TESObjectREFR* pCell;\n    int iKey', 'TESObjectCELL* pCell;\n    int iKey')
    source = source.replace('return (TESObjectCELL*)pCell;', 'return pCell;', 1)
    source = source.replace('position = reinterpret_cast<MapX*>(cellMap)->GetFirstPos();',
                            'position = cellMap->GetFirstPos();')
    source = source.replace('void* value3 = 0;\n            unsigned int key;\n'
                            '            reinterpret_cast<MapX*>(cellMap)->GetNext(position, key, value3);',
                            'TESObjectCELL* value3 = nullptr;\n            unsigned int key;\n'
                            '            cellMap->GetNext(position, key, value3);')
    source = source.replace('static_cast<FUN_00588560_entry*>(value3)->f76()', 'value3->GetName()')
    source = source.replace('        unsigned int value = 0;\n        unsigned int key;\n'
                            '        source->cellMap->GetNext(position, key, reinterpret_cast<TESObjectREFR*&>(value));\n'
                            '        cellMap->SetAt(key, reinterpret_cast<TESObjectREFR*>(value));',
                            '        TESObjectCELL* value = nullptr;\n        unsigned int key;\n'
                            '        source->cellMap->GetNext(position, key, value);\n'
                            '        cellMap->SetAt(key, value);')
    source = re.sub(r'(?m)^    (?:\w+\* (?:__thiscall )?TESWorldSpace_GetOffsetData|'
                    r'int TESWorldSpace_GetIndexForCellCoord)\([^;{}]*\);\n', '', source)
    source = source.replace('FixedPersistentRefMap(0x25), ', '').replace('OffsetDataMap(0x25)', 'OffsetDataMap()')
    source = source.replace('    InitializeData_00583070();\n}',
                            '    InitializeData_00583070();\n    InitializePersistentRefData();\n}', 1)
    source = source.replace('worldspace_cell_map::_DAT_01015f5c', '-FLT_MAX')
    source = source.replace('TESWorldSpace_GetOffsetData(', 'GetOffsetData(')
    source = source.replace('TESWorldSpace_GetIndexForCellCoord(', 'GetIndexForCellCoord(')
    source = source.replace('FormIDData* pdata = GetOffsetData(apFile);', 'auto* pdata = GetOffsetData(apFile);')
    source = source.replace('Offsets* offsets = GetOffsetData(apFile);', 'auto* offsets = GetOffsetData(apFile);')
    source = source.replace('CellOffsetData* file = GetOffsetData(data);', 'auto* file = GetOffsetData(data);')
    source = source.replace('pdata->formID', 'pdata->offset').replace('offsets->base', 'offsets->offset')
    source = source.replace('file->baseOffset', 'file->offset')
    for old, new in {'minX': 'minimum.x', 'minY': 'minimum.y', 'maxX': 'maximum.x', 'maxY': 'maximum.y'}.items():
        source = source.replace(f'file->{old}', f'file->{new}')
    source = source.replace('if (file)\n        {\n            int minX', 'if (file && file->offsets)\n        {\n            int minX')
    source = source.replace('if (index != -1)\n',
                            'if (index >= 0 && static_cast<unsigned>(index) < offsets->count)\n', 1)
    start = source.index('bool WorldSpaceEditorLookupMethods::TESWorldSpace_GetExtCellDataFromFileByEditorID')
    end = source.index('\n}  // namespace', start)
    search = source[start:end].replace('if (index != -1)', 'if (index >= 0 && static_cast<unsigned>(index) < file->count)')
    source = source[:start] + search + source[end:]
    source = re.sub(r'(?:WorldCellOffsetRecord|BoundsOffsetData)\* data = reinterpret_cast<\w+\*>\(CreateOffsetData\(apFile\)\);',
                    'auto* data = CreateOffsetData(apFile);', source)
    source = source.replace('data = reinterpret_cast<WorldCellOffsetRecord*>(CreateOffsetData(apFile));',
                            'data = CreateOffsetData(apFile);')
    source = source.replace('WorldCellOffsetRecord* data;', 'CellOffsetData* data;')
    for member, value in [('minimum', 'minimum'), ('maximum', 'maximum'),
                          ('minimum', 'value'), ('maximum', 'value')]:
        source = source.replace(f'data->{member} = {value};', f'data->{member} = {{{value}.x, {value}.y}};')
    start = source.index('        case 0x5453464f: {', source.index('bool WorldSpaceLoadMethods::TESWorldSpace_Load'))
    end = source.index('        case 0x4e5a4558:', start)
    source = source[:start] + '''        case 0x5453464f: { // OFST: one 32-bit file offset per cell.
            const auto size = apFile->GetChunkSize();
            if (size % sizeof(unsigned int))
                return false;
            if (!size)
                break;
            const auto count = size / sizeof(unsigned int);
            auto* data = CreateOffsetData(apFile);
            auto* offsets = new unsigned int[count];
            if (!apFile->GetChunkData(offsets, 0))
            {
                delete[] offsets;
                return false;
            }
            if (apFile->IsEndianConversionRequired())
                for (unsigned i = 0; i < count; ++i)
                    BSEndian_00401080(&offsets[i], EndianFlag583().value);
            delete[] data->offsets;
            data->offsets = offsets;
            data->count = count;
            break;
        }
''' + source[end:]
    source = source.replace('if (!apFile->GetNextChunk())', 'if (!apFile->NextChunk())')
    source = source.replace('bool WorldSpaceLoadMethods::TESWorldSpace_Load(TESFile* apFile)',
                            'bool TESWorldSpace::LoadForm(TESFile* apFile)')
    source = source.replace('bool WorldSpaceBoundsMethods::TESWorldSpace_LoadPartial(TESFile* apFile)',
                            'bool TESWorldSpace::LoadPartial(TESFile* apFile)')
    source = source.replace('bool WorldSpaceFileMethods::IsFileFormIDMatching(TESFile* apFile)',
                            'bool TESWorldSpace::FindInFileFast(TESFile* apFile)')
    source = source.replace('if (_ref_00472660(apFile) == DAT_0118730c)', 'if (apFile->GetTESForm() == 0x41)')
    source = source.replace('if (apFile->GetFormID() == _ref_0084e3a0(this))',
                            'if (apFile->GetFormID() == GetFormID())')
    source = source.replace('    FUN_00484ab0(0);', '    SetInitializationState(false);')
    source = source.replace('if (FUN_00484e40())', 'if (IsReservedFormID(GetFormID()))')
    for old, new in {'pEncounterZone = value': 'pendingReferences.encounterZone = value',
                     'TESWorldSpace_SetClimate(value)': 'pendingReferences.climate = value',
                     'FUN_008d8040(value)': 'pendingReferences.imageSpace = value',
                     'FUN_004febb0(value)': 'pendingReferences.water = value',
                     'FUN_00442a80(value)': 'pendingReferences.lodWater = value',
                     'SetAssociatedActorValue(value)': 'pendingReferences.music = value',
                     'SetParent(reinterpret_cast<TESWorldSpace*>(value))': 'pendingReferences.parent = value'}.items():
        source = source.replace(old, new)
    source = source.replace('    pendingReferences.encounterZone = value;\n}', '''    // Legacy editor action passes a FormID, not a pointer.
    pendingReferences.encounterZone = value;
    pEncounterZone = nullptr;
    SetInitializationState(false);
}''', 1)
    source = source.replace('pImageSpace = source->GetImageSpace();',
                            'pImageSpace = source->pImageSpace;')
    source = source.replace('    SetWater(source->GetWater());\n    SetLODWater(source->GetLODWater());',
                            '    pWorldWater = TESWorldSpace_GetWaterType(source);\n    pLODWater = source->GetLODWaterType();')
    source = source.replace('    SetMusic(source->GetMusic());\n', '')
    source = source.replace('if (*(TESWorldSpace**)((char*)apWorldSpace + 0x74))\n'
                            '        return (TESWaterForm*)*(TESWorldSpace**)((char*)apWorldSpace + 0x74);',
                            'if (apWorldSpace->pWorldWater)\n        return apWorldSpace->pWorldWater;')
    source = source.replace('if (!GetParentUseFlag(static_cast<PARENT_USE_FLAG>(3)) && TESWorldSpace_GetWaterType())\n'
                            '    {\n        formID = TESWorldSpace_GetWaterType()->GetFormID();',
                            'if (!GetParentUseFlag(PU_WATER) && ::TESWorldSpace_GetWaterType(this))\n'
                            '    {\n        formID = ::TESWorldSpace_GetWaterType(this)->GetFormID();')
    source = source.replace('pEncounterZone = source->pEncounterZone;',
                            'pEncounterZone = source->pEncounterZone;\n'
                            '    pMusicType = source->pMusicType;\n'
                            '    pendingReferences = source->pendingReferences;')
    source = re.sub(
        r'(?ms)^    if \(reinterpret_cast<FUN_0058efd0\*&>\(source->pImpactSwap\)\).*?^    \}', '''    delete pImpactSwap;
    pImpactSwap = source->pImpactSwap ? new NativeWorldImpactSwap(*source->pImpactSwap) : nullptr;''', source, count=1)
    source = re.sub(r'(?ms)^    else if \(reinterpret_cast<FUN_0058efd0\*&>\(pImpactSwap\)\).*?^    \}\n',
                    '', source, count=1)
    source = source.replace('    if (reinterpret_cast<::SaveForm*>(pImpactSwap))\n'
                            '        reinterpret_cast<::SaveForm*>(pImpactSwap)->ImpactSwap_Save();',
                            '    if (pImpactSwap)\n        pImpactSwap->Save();')
    source = source.replace('    delete reinterpret_cast<WorldLandMap*>(pPersistentCell);\n    pPersistentCell = 0;', '''    auto* persistentCell = pPersistentCell;
    pPersistentCell = nullptr;
    if (persistentCell && persistentCell->GetParentWorldSpace() == this)
        persistentCell->SetWorldSpace(nullptr);
    delete persistentCell;
    DestroyPersistentRefData();''')
    start = source.index('bool TESWorldSpace::LoadForm')
    end = source.index('\n}  // namespace', start)
    load = source[start:end]
    # These support operations still need their native providers. Keep the
    # actual calls here; don't substitute a successful no-op for a record.
    load = load.replace('FUN_0048e3d0(this, apFile);', 'LoadWorldTextureChunk(static_cast<TESTexture*>(this), apFile);')
    load = load.replace('ReadFullName(this, apFile);', 'TESFullName::LoadFullNameChunk(this, apFile);')
    load = load.replace('BSMIN(', '(std::min)(').replace('BSMAX_00404010(', '(std::max)(')
    load = load.replace('B006815c0 value;', 'CellOffsetData::Point value{};')
    load = load.replace('WorldDefaultHeightChunk value;', 'CellOffsetData::Point value{};')
    load = load.replace('value.TwoValues_Endian();', 'SwapWorldRecordWords(&value, 2);')
    load = load.replace('BSEndian_00401080(&value.x, EndianFlag583().value);\n'
                        '                BSEndian_00401080(&value.y, EndianFlag583().value);',
                        'SwapWorldRecordWords(&value, 2);')
    load = load.replace('BSEndian_00401080(&offsets[i], EndianFlag583().value);',
                        'offsets[i] = _byteswap_ulong(offsets[i]);')
    load = load.replace('apFile->GetChunkData(&(*reinterpret_cast<MapData583*>(WorldMapData)), 16);',
                        'apFile->GetChunkData(WorldMapData, 16);')
    load = load.replace('(*reinterpret_cast<MapData583*>(WorldMapData)).SwapIntegerAndShortByteOrder();',
                        'SwapWorldMapRecord(WorldMapData);')
    load = load.replace('apFile->GetChunkData(&(*reinterpret_cast<Extra583*>(WorldMapData + 16)), 12);',
                        'apFile->GetChunkData(WorldMapData + 16, 12);')
    load = load.replace('(*reinterpret_cast<Extra583*>(WorldMapData + 16)).TESRegionSound_Endian();',
                        'SwapWorldRecordWords(WorldMapData + 16, 3);')
    load = load.replace('            if (!reinterpret_cast<FUN_0058efd0*&>(pImpactSwap))\n'
                        '                reinterpret_cast<FUN_0058efd0*&>(pImpactSwap) = new FUN_0058efd0;\n'
                        '            reinterpret_cast<FUN_0058efd0*&>(pImpactSwap)->FUN_0058f180(apFile);',
                        '            if (!pImpactSwap)\n                pImpactSwap = new NativeWorldImpactSwap;\n'
                        '            if (!pImpactSwap->Load(*apFile))\n                return false;')
    load = load.replace('            char* editorID = (char*)_alloca(apFile->GetChunkSize());\n'
                        '            apFile->GetChunkData(editorID, 0x200);\n'
                        '            SetEditorID_AtRuntime(editorID);',
                        '            std::vector<char> editorID(size_t(apFile->GetChunkSize()) + 1, 0);\n'
                        '            if (!apFile->GetChunkData(editorID.data(), 0))\n                return false;\n'
                        '            SetEditorID_AtRuntime(editorID.data());')
    for texture in ('CanopyShadowTexture', 'WaterNoiseTexture'):
        load = load.replace(
            '            unsigned int size = apFile->GetChunkSize();\n'
            '            if (size)\n            {\n'
            '                char* text = (char*)_alloca(size);\n'
            '                apFile->GetChunkData(text, size);\n'
            f'                (*reinterpret_cast<TESFullName*>(&{texture})).SetFullName(text);\n            }}',
            '            if (apFile->GetChunkSize())\n'
            f'                LoadWorldTextureChunk(&{texture}, apFile);')
    # Keep the private record-only types in scope for this definition while
    # giving it the real TESWorldSpace receiver/vtable slot.
    source = (source[:start] + '}  // namespace fnv_00583560\n' + load.replace(
        '\n{\n', '\n{\n    using namespace fnv_00583560;\n', 1)
        + source[end + len('\n}  // namespace fnv_00583560'):])
    start = source.index('bool TESWorldSpace::LoadPartial')
    end = source.index('\nstruct SaveForm', start)
    partial = source[start:end].replace('apFile->TESFile_GetTESChunk()', 'apFile->GetChunkID()')
    partial = partial.replace('apFile->FUN_00472890(', 'apFile->GetChunkData(')
    for name in ('minimum', 'maximum'):
        partial = partial.replace(f'::BoundsPoint {name};', f'CellOffsetData::Point {name}{{}};')
        partial = partial.replace(f'BSEndian(&{name}.x, EndianSizeTag<4>());\n'
                                  f'                BSEndian(&{name}.y, EndianSizeTag<4>());',
                                  f'SwapWorldRecordWords(&{name}, 2);')
    partial = partial.replace('BSMIN(', '(std::min)(').replace('BSMAX_00404010(', '(std::max)(')
    source = source[:start] + partial + source[end:]
    source = source.replace('return (reinterpret_cast<const unsigned char*>(this)[0x24] & 1) ? true : false;',
                            'return (formData[0] & 1) != 0;')
    source = drop_functions(source, r'(?m)^char\* TESWorldSpace::GetName\(\) const\s*\{')
    return source + ('\n#include "fnv_native_tes_world_cell_map.inl"\n'
                     '#include "fnv_native_tes_world_offsets.inl"\n')


def _bind_form_record_version(source):
    # PC 0048563e calls the existing no-argument int provider at 00470bb0.
    # Only this scoped, owned FormRecordHeader write is approved. In
    # particular, TESFile::WriteForm still has a stale x64 member offset.
    start = 'namespace fnv_004855a0 {\n'
    end = '}  // namespace fnv_004855a0\n'
    decl = 'int __cdecl return15();'
    site = '    pForm->m_usFormVersion = return15();\n'
    if (source.count(start) != 1 or source.count(end) != 1 or
            source.count('\n\n' + start) != 1 or
            len(re.findall(r'\breturn15\s*\(', source)) != 2):
        raise ValueError('Unexpected TESForm record-version getter scope')
    before, _, rest = source.partition(start)
    # This is the reviewed native-stage prefix, not the raw VC9 TU. Pin
    # its whole lexical context: a new enclosing namespace, C linkage
    # block, macro, or preprocessor branch must not capture this prototype.
    if sha256(before.encode('latin1')).hexdigest() != (
            '5ca9cedd6e2657a16cc7d63959af115f80929818b879da704192b67ac7941ec4'):
        raise ValueError('Unexpected TESForm record-version enclosing scope')
    body, _, after = rest.partition(end)
    scope = start + body + end
    # Pin the entire archived typed owner, allocation, early exit, and AX
    # destination, not just a shared PC/name or another return-15 leaf.
    if (sha256(scope.encode('latin1')).hexdigest() !=
            '018c9d04f04f5bd2c02b6ac59b86faf5242d85707f6559e8c318dbbcab3a1f43' or
            scope.count('\n' + decl + '\n') != 1 or scope.count(site) != 1):
        raise ValueError('Unexpected TESForm record-version caller body')
    scope = scope.replace('\n' + decl + '\n', '\n\n', 1)
    scope = scope.replace(site, site.replace('= return15()', '= ::return15()'), 1)
    return before[:-1] + decl + '\n' + scope + after


def port_tes_files(source, path):
    source = defaults.record_bodies(source, path)
    if path == 'src/fallout_shared/testopic.cpp':
        return defaults.topics(source)
    if path == 'src/staging/blk_00460000_od.cpp':
        source = source.replace('DAT_011c54c8->InsertOrUpdate(editorID2, form5);',
                                'TESForm::RegisterEditorID(editorID2, reinterpret_cast<TESForm*>(form5));')
    if path == 'include/TES.h':
        return source.replace('    virtual void vf00();', '''
    TES(const char* directory, NiNode* root, NiNode* land, Sky* sky, NiNode* water);
    ~TES();
    virtual bool GetMapNameForLocation(BSStringT<char>* name, NiPoint3 position, TESWorldSpace* world);
    bool IsTraveling();
    void PreloadAddonNodes();
    void PreloadDefaultModels();
    void PreloadForms();''').replace('class TESWorldSpace;', 'class TESWorldSpace;\ntemplate<class T> class BSStringT;')
    if path == 'include/BSTempNodeManager.h':
        return source.replace('    virtual ~BSTempNodeManager();', '''    BSTempNodeManager();
    ~BSTempNodeManager() override;
    const NiRTTI* GetRTTI() const override;
    void UpdateDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateSelectedDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateRigidDownwardPass(NiUpdateData&, unsigned) override;
    void RemoveExpired(float time);

private:
    float lastUpdate;

public:''')
    if path == 'include/BSTempNode.h':
        return source.replace('    BSTempNode(float afTime);',
                              '    BSTempNode(float afTime);\n    const NiRTTI* GetRTTI() const override;')
    if path == 'src/fallout/ai/playercharacter.cpp':
        return port_world_constructor(source)
    if path == 'src/fallout_shared/tes.cpp':
        return source + '\n#include "fnv_native_tes_world_scene.inl"\n'
    if path == 'src/staging/blk_00440000_od.cpp':
        return (source.replace('extern int DAT_01202e08;', 'using NativeVisibilityCallback = void(*)(void*, bool);\n'
                               'NativeVisibilityCallback DAT_01202e08 = nullptr;')
                .replace('BSRangeNode_SetVisibilityChangedCB(int a)',
                         'BSRangeNode_SetVisibilityChangedCB(NativeVisibilityCallback a)'))
    if path == 'src/gamebryo2.2/corelibs/nimain/nitpointerlistbase.inl':
        # Route unsigned-int allocator clients to the shared pointer-node
        # pool; the old generic body has a separate x86-only free list.
        return drop_functions(source, r'(?m)^template<class T> void NiTPointerAllocator<T>::Deallocate\([^;{}]*\)\s*\{')
    if path == 'src/staging/blk_00c40000_od_ob1_variant.cpp':
        return drop_functions(source, r'(?m)^template <> inline void NiTPointerAllocator<unsigned int>::Deallocate\([^;{}]*\)\s*\{')
    if path == 'src/staging/blk_00b60000_o2.cpp':
        return drop_functions(source, r'(?m)^template <class T> inline void NiTPointerAllocator<T>::Deallocate\([^;{}]*\)\s*\{')
    if path == 'src/fallout/misc/main.cpp':
        return port_world_startup(source)
    if path in {'src/fallout_shared/tesdatahandler_forms.h', 'src/fallout_shared/tesobject_decls.h'}:
        return use_native_object_list(source)
    if path == 'include/TESObject.h':
        return source.replace('    TESObject();', '''
private:
    TESFormList* m_parentList;
    TESObject* m_previousObject;
    TESObject* m_nextObject;

public:
    TESObject();''')
    if path == 'include/TESBoundObject.h':
        # These bytes were a stand-in for the missing TESObject links.
        return source.replace('    unsigned char unk18[0xC];\n', '')
    if path == 'src/fallout_shared/modelloader.cpp':
        # This check refers to the removed x86 placeholder member itself.
        return re.sub(r'(?m)^.*offsetof\(TESBoundObject, unk18\).*;\n', '', source)
    if path == 'src/fallout_shared/tesobject.cpp':
        source = drop_functions(source, r'(?m)^TESObject\* (?:TESFormList::InsertObjectAfter|'
                                r'__fastcall TESObject_TESObject)\([^;{}]*\)\s*\{')
        source = source.replace('lpNew = InsertObjectAfter(m_pSecondObject, lpNew);\n    return lpNew;',
                                'return AddToObjectList(lpNew);')
        return source + '\n#include "fnv_native_tes_object_list.inl"\n'
    if path == 'src/fallout_shared/region system/tesregiondatamanager.cpp':
        return (source.replace('RegionDataManager_StandIn::GetRegionObjectsData',
                               'TESRegionDataManager::GetRegionDataBlock')
                .replace('MyMgr::GetGrassData', 'TESRegionDataManager::GetRegionDataGrass')
                + '\nTESRegion* TESRegionDataManager::GetLastLoadedRegion() { return m_pLastLoadedRegion; }\n')
    if path == 'src/fallout_shared/niformarray.cpp':
        source = drop_functions(source, r'(?m)^void NiFormArray::SetFormAtIndex\([^;{}]*\)\s*\{')
        return source + '\n#include "fnv_native_form_array.inl"\n'
    if path == 'src/fallout_shared/bgscamerapath.cpp':
        return (source.replace('self->NiTLargePrimitiveArray<TESForm*>::~NiTLargePrimitiveArray();',
                               'self->NiFormArray::~NiFormArray();')
                .replace('GetTextureResourcePath()', 'CameraPathManager::GetTextureResourcePath()')
                .replace('((CameraFileFormType*)apFile)->GetTESForm()', 'apFile->GetTESForm()')
                .replace('((NiTLargeArray<TESTopicInfo*, NiTMallocInterface<TESTopicInfo*> >*)removalInfo.paths)',
                         'removalInfo.paths'))
    if path == 'src/CameraPathManager.h':
        return source.replace('    void CreateDefaultPath();', '''
    CameraPathManager();
    NiFormArray* GetPathArray();
    void AddCameraPath(BGSCameraPath*);
    void CreateDefaultPath();''')
    if path in {'src/fallout_shared/tesdatahandler_defaults.h', 'src/fallout_shared/bgscamerapath.h'}:
        # The original units' model-only stand-ins shared the static address.
        return re.sub(r'(?ms)^class CameraPathManager\s*\{.*?^\};',
                      '#include "../CameraPathManager.h"', source, count=1)
    if path == 'src/bgscamerapathmanager.cpp':
        source = drop_functions(source, r'(?m)^void CameraPathManager::DestroyCameraPaths\(\)\s*\{')
        return ('#define FNV64_NITARRAY_INLINE_BODIES\n' + source
                + '\n#include "fnv_native_camera_path_manager.inl"\n')
    if path == 'include/TESRegionList.h':
        return source.replace('    bool AddRegion(TESRegion* apRegion);',
                              '    bool AddRegion(TESRegion* apRegion);\n    void Clear();\n\n'
                              'private:\n    bool m_ownsRegions;')
    if path == 'src/fallout_shared/region system/tesregionlist.cpp':
        source = drop_functions(source, r'(?m)^bool TESRegionList::AddRegion\([^;{}]*\)\s*\{')
        return source + '\n#include "fnv_native_tes_region_list.inl"\n'
    if path == 'src/fallout_shared/tesform.cpp':
        source = _bind_form_record_version(source)
        source = drop_functions(source, r'(?m)^int __cdecl FindFormEnumIndex\([^;{}]*\)\s*\{')
        source = drop_functions(source, r'(?m)^TESForm\* TESForm_GetFormByNumericID\([^;{}]*\)\s*\{')
        source = drop_functions(source, r'(?m)^void FUN_00485c10_shell::TESForm_SetFormID\([^;{}]*\)\s*\{')
        source = source.replace('    void TESForm_SetFormID(unsigned int aiID, bool abUpdateFile);', '')
        source = drop_functions(source, r'(?m)^(?:FUN_00483630_holder::~FUN_00483630_holder\(\)|'
                                r'FUN_00483370::FUN_00483370\(\)|'
                                r'void FUN_00483c70_shell::TESForm_RemoveFromDataStructures\(\))\s*\{')
        source = drop_functions(source, r'(?m)^template <>\s+NiTMapBase<NiTPointerAllocator<unsigned int>, '
                                r'unsigned int, TESForm\*>::NiTMapBase\([^;{}]*\)\s*\{')
        source = source.replace('    _NiFreeAlias(m_ppkHashTable);', '    FnvMemory::Free(m_ppkHashTable);', 1)
        source = source.replace('void S00485110::CallWithThis(TESFile* apFile)',
                                'void TESForm::LoadRecordHeader(TESFile* apFile)')
        source = source.replace('    apFile->LoadForm(reinterpret_cast<TESForm*>(this));',
                                '    apFile->LoadForm(this);')
        source = '#include "fnv_native_allocator.h"\n' + source
        return source + ('\n#include "fnv_native_tes_form_types.inl"\n'
                         '#include "fnv_native_tes_editor_map.inl"\n')
    if path == 'include/TESForm.h':
        return source.replace('    static TESForm* LookupFormByEditorID(const char* apSearchID);',
                              '    static TESForm* LookupFormByEditorID(const char* apSearchID);\n'
                              '    static void RegisterEditorID(const char* editorID, TESForm* form);')
    if path == 'include/TESObjectCELL.h':
        return (source.replace('    unsigned char formData[0xBC];', '''    // CELL's first byte and its exterior/interior parent slot have distinct roles.
    unsigned char formData[0x9C];
    union
    {
        TESWorldSpace* pParentWorldSpace;
        unsigned int iTempDataOffset;
    };
    unsigned char remainingFormData[0x1C];''')
                .replace('    void SetTempDataOffset_0054de80(int value);',
                         '    void SetTempDataOffset(unsigned int value);\n'
                         '    unsigned int GetTempDataOffset() const;'))
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        source = drop_functions(source, r'(?m)^(?:TESWorldSpace\* TESObjectCELL::GetParentWorldSpace|'
                                r'void TESObjectCELL::SetWorldSpace|'
                                r'void\* __fastcall TESObjectCELL_GetTempDataOffset|'
                                r'void TESObjectCELL::SetTempDataOffset_0054de80)\([^;{}]*\)\s*\{')
        source = source.replace('namespace cellfn {\nvoid* __fastcall TESObjectCELL_GetTempDataOffset(TESObjectCELL*);\n}', '')
        source = source.replace('cellfn::TESObjectCELL_GetTempDataOffset((TESObjectCELL*)this)',
                                'static_cast<TESObjectCELL*>(this)->GetTempDataOffset()')
        source = source.replace('((FUN_00464df0_shell*)pfile)->GetMasterList_00464df0()->FUN_008256d0()',
                                'pfile->GetMasterList_00464df0()->IsEmpty()')
        source = source.replace('class TESWaterForm;', 'struct TESWaterForm;')
        return source + '\n#include "fnv_native_tes_cell_offset.inl"\n'
    if path == 'include/TESWorldSpace.h':
        return port_world_offset_header(source)
    if path == 'src/fallout_shared/tesworldspace.cpp':
        return port_world_offsets(source)
    if path == 'src/fallout_shared/tesworldspace_rtti2_variant.cpp':
        return ('#include "fnv_native_tes_world_form_deps.h"\n' + source.replace(
            '((WorldImageSpaceComparison*)pImpactSwap)->ImpactSwap_Compare(other->pImpactSwap)',
            'pImpactSwap->Differs(*other->pImpactSwap)'))
    if path == 'src/fallout_shared/tesworldspace_rtti_variant_decl_variant.cpp':
        return (source.replace('TESForm* form2 = 0;', 'TESObjectCELL* form2 = nullptr;')
                .replace('reinterpret_cast<TESObjectREFR*&>(form2)', 'form2'))
    if path == 'src/gamebryo2.2/corelibs/nimain/nitmapbase.inl':
        # The two matcher units both include this address. Its native owner
        # is TESFile, where the file-header fields already live.
        return drop_functions(source, r'(?m)^void TESFile::SetCompileIndex\([^;{}]*\)\s*\{')
    if path == 'src/bscore/bssimplelist.cpp':
        # These lists share the retail pointer-list specializations. Emit
        # each typed body once rather than calling a list with another T.
        return source.replace('template class BSSimpleList<InventoryStackRecord*>;', '''
#include <windows.h>
class TESFileGroup;
class TESFile;
class TESRegion;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class ImageSpaceModifierInstance;
class LeveledActorEntry;
class ExteriorCellReferenceData;
class FactionRankPresentation;
template class BSSimpleList<FactionRankPresentation*>;
class EffectSetting;
template class BSSimpleList<EffectSetting*>;
template<class T> void RemoveSourceItem(BSSimpleList<T>* head, const T& item)
{
    if (!item)
        return;
    if (head->m_item == item)
    {
        head->RemoveHead();
        return;
    }
    for (auto* node = head; node->m_pkNext; node = node->m_pkNext)
        if (node->m_pkNext->m_item == item)
        {
            auto* dead = node->m_pkNext;
            node->m_pkNext = dead->m_pkNext;
            dead->m_pkNext = nullptr;
            delete dead;
            return;
        }
}
template<> void BSSimpleList<TESFile*>::Remove(TESFile* const& item) { RemoveSourceItem(this, item); }
template<> void BSSimpleList<TESWorldSpace*>::Remove(TESWorldSpace* const& item) { RemoveSourceItem(this, item); }
template<> void BSSimpleList<ExteriorCellReferenceData*>::Remove(ExteriorCellReferenceData* const& item)
{ RemoveSourceItem(this, item); }
template class BSSimpleList<InventoryStackRecord*>;
template class BSSimpleList<ExteriorCellReferenceData*>;
template class BSSimpleList<TESFile*>;
// The char* default constructor and destructor already belong to native content.
template<> BSSimpleList<char*>::~BSSimpleList();
template void BSSimpleList<char*>::AddHead(char*&);
template void BSSimpleList<char*>::AddTail(char*&);
template char*& BSSimpleList<char*>::GetItem();
template BSSimpleList<char*>* BSSimpleList<char*>::GetNext();
template bool BSSimpleList<char*>::IsEmpty();
template void BSSimpleList<char*>::RemoveAll();
template void BSSimpleList<char*>::RemoveHead();
template class BSSimpleList<_ULARGE_INTEGER*>;
template class BSSimpleList<TESFileGroup*>;
template class BSSimpleList<TESRegion*>;
template class BSSimpleList<TESObjectCELL*>;
template class BSSimpleList<TESObjectREFR*>;
template class BSSimpleList<TESWorldSpace*>;
template class BSSimpleList<ImageSpaceModifierInstance*>;
template class BSSimpleList<LeveledActorEntry*>;
''' + defaults.list_implementations())
    if path == 'include/TESFile.h':
        return source.replace('BSSimpleList<TESFile*>* GetMasterList_00464df0();',
                              'BSSimpleList<char*>* GetMasterList_00464df0();')
    if path == 'include/TESDataHandler.h':
        return (defaults.list_header(source).replace('class TESObjectList;\n', '')
                .replace('TESObjectList* pObjectList;', 'TESFormList* pObjectList;')
                .replace('    void CloseAllTES();',
                         '    void CloseAllTES();\n    bool BuildFileList(const char* directory);'))
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        source = defaults.handler(source)
        # Use the typed grow operation instead of the matched array view.
        source = source.replace(
            '(*reinterpret_cast<NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*> >*>(arrayInteriorCells)).SetAt((*reinterpret_cast<NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*> >*>(arrayInteriorCells)).GetSize(), ',
            'arrayInteriorCells->Add(')
        source = source.replace(
            '(*reinterpret_cast<NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*> >*>(arrayAddonNodes)).',
            'arrayAddonNodes->')
        source = source.replace('arrayAddonNodes->SetAt(', 'arrayAddonNodes->SetAtGrow(')
        source = source.replace('reinterpret_cast<TESFormList*>(pObjectList)', 'pObjectList')
        source = source.replace('TESFormInitFlag::GetFormByID(', 'TESForm::GetFormByID(')
        source = source.replace('return reinterpret_cast<BSSimpleList<TESFile*>*>(listFiles);',
                                'return listFiles;')
        source = source.replace('(*reinterpret_cast<BSSimpleList<TESWorldSpace*>*>(listWorldSpaces)).AddTail(world);',
                                'listWorldSpaces->AddTail(world);')
        source = source.replace('pList = (BSSimpleList<Script*>*)((TESFormList*)pList)->GetFirst();',
                                'pList = pList->GetNext();')
        source = drop_functions(source, r'(?m)^(?:bool|const char\*) TESFile::(?:OpenTES|GetPath)\([^;{}]*\)\s*\{')
        source = source.replace('BSSimpleList<TESFile*>* TESFile::GetMasterList_00464df0()',
                                'BSSimpleList<char*>* TESFile::GetMasterList_00464df0()')
        source = source.replace('return reinterpret_cast<BSSimpleList<TESFile*>*>(reinterpret_cast<char*>(this) + 0x3ec);',
                                'return &listMasters;')
        source = source.replace('return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x3e0);',
                                'return fileHeaderInfo.m_uiFileRecordTotal;')
        source = source.replace('return reinterpret_cast<WIN32_FIND_DATAA*>(reinterpret_cast<char*>(this) + 0x29C);',
                                'return &m_FileInfo;')
        source = source.replace('return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x428);',
                                'return bCached;')
        start = source.index('void TESDataHandler::CloseAllTES()')
        end = source.index('\n}', start)
        source = source[:start] + source[start:end].replace('FUN_00471130(pfile);', 'pfile->CloseTESFile();') + source[end:]
        # The existing list storage and the typed view have identical pointer
        # members. Use the typed list API instead of calling int-slot helpers.
        source = source.replace('if (!BSstricmp(pname, file->GetName()))',
                                'if (_stricmp(pname, file->GetName()) == 0)')
        form_start = source.index('bool TESDataHandler::ConstructObject(TESFile* file,')
        form_end = source.index('\n// @fnv', form_start)
        construct_object = source[form_start:form_end]
        construct_object = (construct_object.replace('GetTESFileForm(file)', 'file->GetTESForm()')
                            .replace('FUN_00484b40(file->GetFormID())',
                                     'TESForm::IsReservedFormID(file->GetFormID())')
                            .replace('TESFormInitFlag::GetFormByID(file->GetFormID())',
                                     'TESForm::GetFormByID(file->GetFormID())')
                            .replace('file->GetRecordHeader()', 'file->GetFormData()')
                            .replace('TESRecordHeader* record = file->GetFormData();',
                                     'FormRecordHeader* record = file->GetFormData();')
                            .replace('record->type', 'record->form'))
        construct_object = construct_object.replace('else if (ucGameSettingsLoadState = (1 && m_eReferenceTypeInfo != 3))',
                                                    'else if (ucGameSettingsLoadState == 1 && m_eReferenceTypeInfo != 3)')
        construct_object = construct_object.replace(
            '            LoadForm(world, file);\n            listWorldSpaces->AddTail(world);',
            '            if (!LoadForm(world, file))\n            {\n                delete world;\n                return false;\n            }\n'
            '            listWorldSpaces->AddTail(world);')
        construct_object = construct_object.replace(
            '            LoadForm(pOldForm, file);\n            DAT_011c3f34 = static_cast<TESWorldSpace*>(pOldForm);',
            '            if (!LoadForm(pOldForm, file))\n                return false;\n'
            '            DAT_011c3f34 = static_cast<TESWorldSpace*>(pOldForm);')
        source = source[:form_start] + construct_object + source[form_end:]
        start = source.index('bool TESDataHandler::CompileFiles(bool abDownloadedContentOnly)')
        end = source.index('\n// @fnv', start)
        compile_files = source[start:end]
        # Do not use the x86-only field view for the live file table.
        for old, new in {
                'm_pActiveFile': 'pActiveFile', 'b619': 'bSaveLoadGame', 'b61a': 'bSaveLoad',
                'b618': 'bMasterSave', 'compiledFiles': 'pFileIndex', 'uiCompiledCount': 'iNumCompile',
                'u208': 'iNextID', 'm_pBoundObjectList': 'pObjectList'}.items():
            compile_files = compile_files.replace(f'((LC3_DH*)this)->{old}', new)
        compile_files = compile_files.replace('((LC3_DH*)this)->arr1dc.GetSize()',
                                              'arrayInteriorCells->GetSize()')
        compile_files = compile_files.replace('    LC3_Node* pWorldList;\n', '')
        compile_files = compile_files.replace(
            '    pWorldList = (LC3_Node*)GetTESWorldSpaceList();\n'
            '    while (pWorldList)\n    {\n'
            '        TESForm* pworld = (TESForm*)*pWorldList->_ref_006815c0();\n'
            '        pWorldList = (LC3_Node*)pWorldList->GetFirst();\n    }\n', '')
        compile_files = compile_files.replace(
            '    pWorldList = (LC3_Node*)GetTESWorldSpaceList();\n'
            '    while (pWorldList)\n    {\n'
            '        TESForm* pworldspace = (TESForm*)*pWorldList->_ref_006815c0();\n'
            '        if (pworldspace)\n            pworldspace->InitItem();\n'
            '        pWorldList = (LC3_Node*)pWorldList->GetFirst();\n    }',
            '    for (auto* world = GetTESWorldSpaceList(); world && world->m_item; world = world->m_pkNext)\n'
            '        world->m_item->InitItem();')
        region_start = compile_files.index('    preglist = (LC3_RegionList*)GetRegionList();')
        region_end = compile_files.index('    if (g_TES->GetActiveCell())', region_start)
        compile_files = compile_files[:region_start] + '''
    for (auto* region = static_cast<BSSimpleList<TESRegion*>*>(GetRegionList());
         region && region->m_item; region = region->m_pkNext)
        region->m_item->InitItem();
''' + compile_files[region_end:]
        compile_files = compile_files.replace('(TESForm*)*((LC3_DH*)this)->arr1dc.GetAt(j)',
                                              'static_cast<TESForm*>(arrayInteriorCells->m_pBase[j])')
        compile_files = compile_files.replace('FUN_00471400(pActiveFile);',
                                              'pActiveFile->ReadTESInfo();')
        compile_files = compile_files.replace('FUN_00471400(pfile);', 'pfile->ReadTESInfo();')
        compile_files = compile_files.replace('((EffectSettingCollection*)E)->InitializeCollection(true);',
                                              'E->SetChecked(true);')
        compile_files = compile_files.replace('((EffectSettingCollection*)pfile)->InitializeCollection(false);',
                                              'pfile->SetChecked(false);')
        compile_files = compile_files.replace(
            '!((LC3_Node*)pFileIndex[pDeckList]->GetMasterList_00464df0())->_ref_008256d0()',
            '!pFileIndex[pDeckList]->GetMasterList_00464df0()->IsEmpty()')
        compile_files = compile_files.replace('LC3_Node* pheadpartList;', 'BSSimpleList<TESFile*>* pheadpartList;')
        compile_files = compile_files.replace('LC3_Node* plastList;', 'BSSimpleList<TESFile*>* plastList;')
        compile_files = compile_files.replace('pheadpartList = (LC3_Node*)GetFileList();',
                                              'pheadpartList = GetFileList();')
        compile_files = compile_files.replace('*pheadpartList->_ref_006815c0()', 'pheadpartList->GetItem()')
        compile_files = compile_files.replace('(LC3_Node*)pheadpartList->GetFirst()', 'pheadpartList->GetNext()')
        compile_files = compile_files.replace('plastList->_ref_00905330(pheadpartList->_ref_006815c0());',
                                              'plastList->Remove(pheadpartList->GetItem());')
        compile_files = compile_files.replace('(LC3_Node*)plastList->GetFirst()', 'plastList->GetNext()')
        compile_files = compile_files.replace('pheadpartList->_ref_0063f7b0();', 'pheadpartList->RemoveHead();')
        for expression in ('pFileIndex[iNumCompile] = pfile;', 'pFileIndex[iNumCompile] = pActiveFile;'):
            indent = ' ' * (12 if expression.endswith(' = pfile;') else 8)
            restore_warnings = (indent + '    MessageHandler_IncDisableWarningCount(false);\n'
                                if expression.endswith(' = pfile;') else '')
            compile_files = compile_files.replace(indent + expression,
                indent + 'if (iNumCompile >= sizeof pFileIndex / sizeof pFileIndex[0])\n'
                + indent + '{\n'
                + restore_warnings
                + indent + '    bSaveLoad = false;\n'
                + indent + '    return false;\n'
                + indent + '}\n' + indent + expression)
        return (source[:start] + compile_files + source[end:] +
                '\nTESFormList* TESDataHandler::GetObjectList() { return pObjectList; }\n'
                '#include "fnv_native_tes_data_handler.inl"\n'
                '#include "fnv_native_tes_file_list.inl"\n'
                '#include "fnv_native_tes_record_load.inl"\n').replace(
                    '#include "../../include/NiTMallocInterface.h"',
                    '#define FNV64_NITARRAY_INLINE_BODIES\n#include "../../include/NiTMallocInterface.h"', 1)
    if path == 'src/fallout_shared/tesleveledlist.cpp':
        return drop_functions(source, r'(?m)^bool TESFile::NextChunk\(\)\s*\{')
    if path == 'src/fallout/misc/saveload/bgsreconstructformsinallfilesmap.cpp':
        return (source.replace('unsigned int __cdecl TESFile_GetFileForTempID(unsigned int);\n', '')
                .replace('(TESFile*)TESFile_GetFileForTempID(aiFormID)', 'TESFile::GetTempIDOwnerFile(aiFormID)'))
    if path != 'src/fallout_shared/tesfile.cpp':
        return source
    source = drop_functions(source, r'(?m)^(?:bool|int|void|unsigned int|TESFile\*|const char\*) '
                            r'TESFile::(?:ReadTESInfo\(\)|ClearMasterLists\(\)|TESRewind\(bool getform\)|'
                            r'GenIndexTable\(void\*[^;{}]*\)|GetFileByIndex\([^;{}]*\)|'
                            r'GetIndex(?:Count|Name)\([^;{}]*\)|IsCurrentFormCompressed\(\)|'
                            r'ReadFormHeader\(\)|ResetCurrentForm\(\)|HasNextForm\(\)|FindForm\(TESForm\* apForm\)|'
                            r'NextForm_00472150\([^;{}]*\)|IsGroupOpen\(\)|SetOffset\([^;{}]*\)|'
                            r'SetOffsetChunk\([^;{}]*\)|ReadChunkHeader\(\)|LoadForm\(TESForm\* apForm\)|'
                            r'GetChunkData\([^;{}]*\)|DecompressCurrentForm\(\))\s*\{')
    source = drop_functions(source, r'(?m)^int __fastcall TESFileGetFormType\([^;{}]*\)\s*\{')
    source = drop_functions(source, r'(?m)^(?:void TESFile::ClearTempIDOwner|'
                            r'void __cdecl RegisterTempFileID|unsigned int __cdecl TESFile_GetFileForTempID)\([^;{}]*\)\s*\{')
    source = source.replace('int __cdecl FindFormEnumIndex(unsigned int);',
                            'int __cdecl FindFormEnumIndex(unsigned int);\n'
                            'int __fastcall TESFileGetFormType(TESFile*);')
    source = source.replace('m_uiBufferAllocSize = DAT_01186740;', 'm_uiBufferAllocSize = 10240;')
    source = source.replace('fileHeaderInfo.m_fRecordValue = DAT_01019dd4;',
                            'fileHeaderInfo.m_fRecordValue = 1.34f;')
    source = source.replace('FUN_00471400(this) != 0', 'ReadTESInfo() != 0')
    source = source.replace('if (!::FUN_00471130(this))', 'if (!CloseTESFile())')
    source = source.replace('TESFile::TESFile(const char* ppath, const char* pfilename, NiFile::OpenMode accessmode)\n{',
                            '''TESFile::TESFile(const char* ppath, const char* pfilename, NiFile::OpenMode accessmode)
    : pFormUserDataBitArray{}, pFormVersionBitArray{}, pFormIDBitArray{},
      m_Filename{}, m_Path{}, m_saveform{}, bHasGroups{}, bCaching{}, bDLC{}
{''')
    source = source.replace('memset(&m_currentform, 0, 0x18);', 'm_currentform = {};', 1)
    source = source.replace('memset(&m_FileInfo, 0, 0x140);', 'm_FileInfo = {};', 1)
    source = source.replace('memset(&DeletedFormTime, 0, 8);', 'DeletedFormTime = {};', 1)
    source = source.replace('memset(&fileHeaderInfo.m_fRecordValue, 0, 0xC);', 'fileHeaderInfo = {};', 1)
    # The retail warning target is empty. Use its existing provider.
    source = 'int __cdecl Warning_005b5e40();\n' + source
    source = source.replace('_FNV_Warning("MASTERFILE: File \'%s\' is not a valid TES file.", pfilename);',
                            'Warning_005b5e40();')
    source = source.replace('_FNV_Warning("MASTERFILE: Could not close file \'%s\'.", pfilename);',
                            'Warning_005b5e40();')
    source = source.replace('(BSSimpleList<char*>*)::GetMasterList_00464df0(this);',
                            '&listMasters;')
    start = source.index('    BSSimpleList<char*>* pMaster =', source.index('TESFile::~TESFile()\n'))
    end = source.index('    m_pMasterPtrs = 0;', start)
    source = source[:start] + '''    ClearMasterLists();
    delete[] m_pBuffer;
    delete[] m_pMasterPtrs;
''' + source[end:]
    # A read-only scan has no open output groups and no locked plugin to
    # replace. Keep the legacy edits separate; don't call its x86 receivers.
    start = source.index('bool TESFile::CloseTESFile()\n')
    end = source.index('\n// @fnv 0x00471820', start)
    source = source[:start] + '''bool TESFile::CloseTESFile()
{
    if (!bCloseFileOverride && g_dataHandler && !g_dataHandler->bClearingData)
        return true;
    if (m_pLockedFile || m_grouplist.m_item)
    {
        m_lastError = TES_RETURN_CODE_TES_ERROR_FILE_OPEN;
        return false;
    }
    delete m_pFile;
    m_pFile = nullptr;
    ClearDecompressedFormBuffer();
    return true;
}
''' + source[end:]
    return source + ('\n#include "fnv_native_tes_metadata.inl"\n#include "fnv_native_tes_chunks.inl"\n'
                     '#include "fnv_native_tes_temp_owners.inl"\n')
