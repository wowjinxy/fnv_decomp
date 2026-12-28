// Native receivers for the PC CELL constructor (0x005415b0) and loader
// (0x005422d0). This is the first record pass; attached scene state is
// populated later by the cell streaming/attachment path.
#include <cfloat>
#include <cmath>
#include <cstring>
#include <memory>
#include <vector>
#include "BGSAcousticSpace.h"
#include "BGSEncounterZone.h"
#include "BGSLightingTemplate.h"
#include "BGSMusicType.h"
#include "BGSSaveLoadGame.h"
#include "ExtraCellAcousticSpace.h"
#include "ExtraCellWaterType.h"
#include "ExtraEncounterZone.h"
#include "ExtraOwnership.h"
#include "NavMeshCollection.h"
#include "TESClimate.h"
#include "TESGlobal.h"
#include "TESImageSpace.h"
#include "TESObjectLAND.h"
#include "TESRegion.h"
#include "TESRegionList.h"
#include "TESSaveLoadGame.h"
#include "TESWaterForm.h"
#include "fnv_native_tes_cell_record.h"
#include "fnv_native_tes_world_form_deps.h"

extern TESDataHandler* g_dataHandler;
extern BGSSaveLoadGame* g_BGSSaveLoadGame;
extern TESSaveLoadGame* g_TESSaveLoadGame;
extern TESWaterForm* DAT_011ca53c;
namespace FnvCellScene {
// Loaded scene/process work belongs to the streaming path, not the file reader.
void ReferenceAdded(TESObjectCELL&, TESObjectREFR&, bool onTop);
void ReferenceRemoved(TESObjectCELL&, TESObjectREFR&);
}
void TESObjectCELL_ClearOptimizationDataForCell(TESObjectCELL*);
TESObjectCELL* DAT_011ca080 = nullptr;
TESObjectCELL* DAT_011c7a60 = nullptr;
void Warning(const char*, ...);

namespace {
namespace CellRecord = FnvTES::CellRecord;
static_assert(sizeof(ExteriorCellData) == CellRecord::ExteriorBytes, "XCLC uses fixed-width fields");
static_assert(sizeof(InteriorCellData) == CellRecord::LightingStorageBytes, "XCLL uses fixed-width fields");

struct ScopedCellLoadChanges
{
    explicit ScopedCellLoadChanges(BGSSaveLoadGame* save)
        : save(save), previous(save && save->SetThreadAllowChanges(false)) {}
    ~ScopedCellLoadChanges()
    {
        if (save)
            save->SetThreadAllowChanges(previous);
    }
    BGSSaveLoadGame* save;
    const bool previous;
};

struct ScopedCellReferences
{
    explicit ScopedCellReferences(TESObjectCELL& cell) : cell(cell) { cell.CellRefLockEnter(); }
    ~ScopedCellReferences() { cell.CellRefLockLeave(); }
    TESObjectCELL& cell;
};

template<class T>
T* ResolveCellForm(unsigned id, TESFile* file, const TESObjectCELL& cell, const char* kind)
{
    if (!id)
        return nullptr;
    TESForm::RemapFormIDForFile(id, file);
    auto* form = dynamic_cast<T*>(TESForm::GetFormByID(id));
    if (!form)
        Warning("MASTERFILE: Unable to find %s (%08X) on cell %s (%08X).",
                kind, id, cell.GetName(), cell.GetFormID());
    return form;
}

bool ReadCellFlags(TESFile& file, unsigned char& flags)
{
    unsigned char bytes[4];
    const auto size = file.GetChunkSize();
    return size <= sizeof bytes && file.GetChunkData(bytes, 0) &&
        CellRecord::DecodeFlags(bytes, size, file.IsEndianConversionRequired(), flags);
}
}

#include "fnv_cell_scene.h"
#include "BSMultiBoundAABB.h"
#include "BSMultiBoundNode.h"
#include "BSPortalGraph.h"

// The loaded CELL (00544ce0) owns the root and all marker bindings. Keep
// the base owning references alive until the per-cell collections are gone.
class NativeCellSceneRoot : public FnvCellScene::Tree
{
public:
    FnvCellScene::Markers<TESObjectREFR, BSMultiBoundNode> markers;
    std::vector<TESObjectREFR*> scripted, activating;
};

NiNode* TESObjectCELL::Get3D_00545cb0()
{
    return loadedData ? loadedData->root.m_pObject : nullptr;
}

TESObjectCELL::TESObjectCELL() : waterHeight(FLT_MAX)
{
    SetFormType(static_cast<ENUM_FORM_ID>(0x39));
    SetInitializationState(true);
    waterNoiseTexture.Init();
}

TESObjectCELL::~TESObjectCELL()
{
    FnvCellScene::ReleaseGraph(portalGraph);
    auto* world = GetParentWorldSpace();
    if (world && (!g_dataHandler || !g_dataHandler->bClearingData))
        world->RemoveCellFromMap(this);
    delete loadedData;
    loadedData = nullptr;
    SetLand(nullptr);
    SetNavMeshArray(nullptr);
    ClearData();
    TESObjectCELL_ClearOptimizationDataForCell(this);
}

void TESObjectCELL::ClearData()
{
    extraData.RemoveNonPersistentCellData();
    delete exteriorData;
    exteriorData = nullptr;
    delete interiorData;
    interiorData = nullptr;
    pendingReferences = {};
    hasOwnershipRank = false;
    lightingTemplate = nullptr;
    lightingTemplateId = 0;
    lightingInheritance = 0;
}

void TESObjectCELL::CreateCellData()
{
    auto interior = IsCellInterior() ? std::make_unique<InteriorCellData>() : nullptr;
    auto exterior = !IsCellInterior() ? std::make_unique<ExteriorCellData>() : nullptr;
    delete interiorData;
    delete exteriorData;
    interiorData = interior.release();
    exteriorData = exterior.release();
}

ExteriorCellData* TESObjectCELL::GetExteriorData() { return IsCellInterior() ? nullptr : exteriorData; }
InteriorCellData* TESObjectCELL::GetInteriorData() { return IsCellInterior() ? interiorData : nullptr; }
void* TESObjectCELL::GetExteriorData_005445d0() { return GetExteriorData(); }
void* TESObjectCELL::GetInteriorData_00544600() { return GetInteriorData(); }
unsigned char TESObjectCELL::GetField24() { return cCellFlags; }
bool TESObjectCELL::GetHasTempData() { return (cCellFlags & 0x10) != 0; }
bool TESObjectCELL::HasWater() const { return (cCellFlags & 2) != 0; }
ExtraDataList* TESObjectCELL::GetExtraDataList() { return &extraData; }

void TESObjectCELL::TESObjectCELL_SetInterior(bool interior)
{
    if (interior != IsCellInterior())
    {
        pParentWorldSpace = nullptr;
        iTempDataOffset = 0;
    }
    if (interior)
        cCellFlags |= 1;
    else
        cCellFlags &= static_cast<unsigned char>(~1u);
}

void TESObjectCELL::SetWaterHeight(float height)
{
    const auto* world = GetParentWorldSpace();
    waterHeight = world && std::fabs(world->fDefaultWaterHeight - height) <= 0.001f ? FLT_MAX : height;
}
bool TESObjectCELL::IsWaterHeightExplicit() const noexcept { return waterHeight != FLT_MAX; }

void TESObjectCELL::SetTempPublic(bool set)
{
    if (set)
        cCellFlags |= 0x40;
    else
        cCellFlags &= static_cast<unsigned char>(~0x40u);
    MarkAsModified(2); // PC virtual slot 18.
}

void TESObjectCELL::SetLightingTemplate(void* value) { lightingTemplate = static_cast<BGSLightingTemplate*>(value); }
void TESObjectCELL::SetLightingTemplate_00558b60(BGSLightingTemplate* value) { lightingTemplate = value; }
CellLightingTemplate* TESObjectCELL::GetLightingTemplate() { return reinterpret_cast<CellLightingTemplate*>(lightingTemplate); }
bool TESObjectCELL::GetLightingTemplateInheritanceFlag(unsigned mask) { return (lightingInheritance & mask) != 0; }

bool TESObjectCELL::SetEditorID_AtRuntime(const char* id)
{
    if (id && *id)
        extraData.SetCellEditorID(id);
    return true;
}
char* TESObjectCELL::GetName() const
{
    if (auto* editorId = extraData.GetCellEditorID())
        return editorId;
    // Default text from the PC sDefaultCellName setting; the localized
    // string setting collection will supply overrides when it is wired.
    static char wilderness[] = "Wilderness";
    static char empty[] = "";
    return IsCellInterior() ? (m_kName.pString ? m_kName.pString : empty) : wilderness;
}
char* TESObjectCELL::TESObjectCELL_GetCellName() { return m_kName.pString ? m_kName.pString : const_cast<char*>(""); }

TESObjectLAND* TESObjectCELL::GetLandscape()
{
    if (IsCellInterior() || IsCellPersistent())
        return nullptr;
    if (!land)
    {
        AutoMemContext context(static_cast<MEM_CONTEXT>(0x1b), true, __FILE__, __LINE__);
        auto result = std::make_unique<TESObjectLAND>();
        result->SetCell(this);
        land = result.release();
    }
    return land;
}
NavMeshCollection* TESObjectCELL::GetNavMeshArray() { return navMeshes; }
void TESObjectCELL::SetNavMeshArray(NavMeshCollection* meshes)
{
    if (navMeshes != meshes)
    {
        delete navMeshes;
        navMeshes = meshes;
    }
}

void TESObjectCELL::CellRefLockEnter() { referenceLock.Lock(kTESObjectCELLCellRefLockEnter); }
void TESObjectCELL::CellRefLockLeave() { referenceLock.Unlock(); }

bool TESObjectCELL::IsPointInCell(const NiPoint3& point)
{
    if (IsCellInterior() || !(point.x >= -2147483648.0f && point.x < 2147483648.0f &&
                             point.y >= -2147483648.0f && point.y < 2147483648.0f))
        return false;
    return (static_cast<int>(point.x) >> 12) == GetCellGridX() &&
           (static_cast<int>(point.y) >> 12) == GetCellGridY();
}

void TESObjectCELL::AddReference(TESObjectREFR* ref, bool onTop) // 0x00548230
{
    if (!ref || !ref->GetObjectReference())
        return;
    const bool persistent = IsCellPersistent();
    auto* previous = persistent ? ref->GetExtraData()->GetPersistentCell() : ref->GetParentCell();
    if (previous && previous != this)
        previous->RemoveReference(ref);
    {
        const ScopedCellReferences guard(*this);
        if (references.IsInList(ref))
            return;
        references.AddHead(ref);
        if (ref->GetVisibleDistant() && !static_cast<const TESForm&>(*ref).GetDisabled())
            ++queuedReferenceCount;
        if (persistent)
            ref->GetExtraData()->SetPersistentCell(this);
        else
            ref->SetParentCell(this);
    }
    if (persistent)
    {
        if (auto* world = GetParentWorldSpace())
            world->AddToPersistentRefData(ref);
        if (!g_dataHandler || !g_dataHandler->bSaveLoad)
            SetAltered(true);
    }
    else if (loadedData || cCellState >= 5 || !g_dataHandler || !g_dataHandler->bSaveLoad)
        FnvCellScene::ReferenceAdded(*this, *ref, onTop);
}

void TESObjectCELL::RemoveReference(TESObjectREFR* ref) // 0x0054ca90
{
    if (!ref)
        return;
    {
        const ScopedCellReferences guard(*this);
        if (!references.IsInList(ref))
            return;
        references.Remove(ref);
        if (queuedReferenceCount && ref->GetVisibleDistant())
            --queuedReferenceCount;
    }
    const bool loading = g_dataHandler && g_dataHandler->bSaveLoad;
    if (!loading && !ref->GetExtraData()->HasExtraData(0x74))
    {
        auto* zone = FindEncounterZone();
        ref->GetExtraData()->SetEncounterZone(zone ? zone : BGSEncounterZone::ms_pDefaultEncounterZone);
    }
    if (loadedData || cCellState >= 5)
        FnvCellScene::ReferenceRemoved(*this, *ref);
    if (IsCellPersistent())
    {
        if (ref->GetExtraData()->GetPersistentCell() == this)
            ref->GetExtraData()->SetPersistentCell(nullptr);
        if (auto* world = GetParentWorldSpace())
            world->RemoveFromPersistentRefData(ref);
    }
    else if (ref->GetParentCell() == this)
    {
        ref->SetParentCell(nullptr);
        if (!ref->IsTemporary() && !ref->GetReferencePersistence() && (!g_dataHandler || !g_dataHandler->bClearingData))
            SetAltered(true);
    }
}

void TESObjectCELL::AddReference_0(TESObjectREFR* ref)
{
    // 0x00548740 (the bare link path) deliberately bypasses queuing and
    // the world's spatial index. Do not route it through full attachment.
    if (!ref || !ref->GetObjectReference())
        return;
    const bool persistent = IsCellPersistent();
    if (!persistent)
        if (auto* previous = ref->GetParentCell())
            if (previous != this)
                previous->RemoveReference(ref);
    const ScopedCellReferences guard(*this);
    if (references.IsInList(ref))
        return;
    references.AddHead(ref);
    if (persistent)
        ref->GetExtraData()->SetPersistentCell(this);
    else
        ref->SetParentCell(this);
    if ((!g_dataHandler || !g_dataHandler->bSaveLoad) &&
        (persistent || (!ref->IsTemporary() && !ref->GetReferencePersistence())))
        SetAltered(true);
}

BSSimpleList<BGSPerkEntry*>* TESObjectCELL::GetRefList_009604f0()
{
    // Unported callers still use the matcher's opaque pointer-node view.
    return reinterpret_cast<BSSimpleList<BGSPerkEntry*>*>(&references);
}

TESRegionList* TESObjectCELL::GetRegionList(bool create)
{
    if (IsCellInterior())
        return nullptr;
    auto* regions = extraData.GetCellRegions();
    if (!regions && create)
    {
        auto owned = std::make_unique<TESRegionList>(0);
        regions = owned.get();
        extraData.SetCellRegions(owned.release());
    }
    return regions;
}
BGSAcousticSpace* TESObjectCELL::GetAcousticSpace()
{
    auto* extra = dynamic_cast<ExtraCellAcousticSpace*>(extraData.GetExtraData(0x81));
    return extra ? extra->pSpace : nullptr;
}
BGSEncounterZone* TESObjectCELL::FindEncounterZone() const
{
    auto* extra = dynamic_cast<ExtraEncounterZone*>(static_cast<const BaseExtraList&>(extraData).GetExtraData(0x74));
    if (extra && extra->pZone)
        return extra->pZone;
    return !IsCellInterior() && pParentWorldSpace ? pParentWorldSpace->pEncounterZone : nullptr;
}
TESForm* TESObjectCELL::GetOwner()
{
    auto* extra = dynamic_cast<ExtraOwnership*>(extraData.GetExtraData(0x21));
    if (extra && extra->pOwner)
        return static_cast<TESForm*>(extra->pOwner);
    auto* zone = FindEncounterZone();
    return zone && zone != BGSEncounterZone::ms_pDefaultEncounterZone ? zone->Data.m_pOwnerForm : nullptr;
}
NativeWorldImpactSwap* TESObjectCELL::GetImpactSwap()
{
    return IsCellInterior() ? extraData.GetCellImpactSwap() : nullptr;
}
TESWaterForm* TESObjectCELL::GetAssociatedWaterForm()
{
    auto* extra = dynamic_cast<ExtraCellWaterType*>(extraData.GetExtraData(3));
    auto* water = extra ? extra->pWater : nullptr;
    if (!water)
        water = GetParentWorldSpace() ? TESWorldSpace_GetWaterType(GetParentWorldSpace()) : DAT_011ca53c;
    if (water && (iFormFlags & 8) && water->pRemappedWaterForm)
        water = water->pRemappedWaterForm;
    return water;
}
TESWaterForm* TESObjectCELL::Actor_GetRadiationLevel() { return GetAssociatedWaterForm(); }

bool TESObjectCELL::LoadCellExtra(TESFile& file)
{
    auto& refs = pendingReferences;
    switch (file.GetChunkID())
    {
    case 0x4e574f58: return file.GetChunkData(&refs.owner);          // XOWN
    case 0x424c4758: return file.GetChunkData(&refs.global);         // XGLB
    case 0x4f4d4358: return file.GetChunkData(&refs.music);          // XCMO
    case 0x53414358: return file.GetChunkData(&refs.acousticSpace);  // XCAS
    case 0x4d434358: return file.GetChunkData(&refs.climate);        // XCCM
    case 0x4d494358: return file.GetChunkData(&refs.imageSpace);     // XCIM
    case 0x54574358: return file.GetChunkData(&refs.water);          // XCWT
    case 0x4e5a4558: return file.GetChunkData(&refs.encounterZone);  // XEZN
    case 0x4b4e5258:                                               // XRNK
        hasOwnershipRank = true;
        return file.GetChunkData(&ownershipRank);
    case 0x524c4358: {                                             // XCLR
        const auto size = file.GetChunkSize();
        if (size % sizeof(unsigned))
            return false;
        std::vector<unsigned> ids(size / sizeof(unsigned));
        if (size && !file.GetChunkData(ids.data(), 0))
            return false;
        auto regions = std::make_unique<TESRegionList>(0);
        for (unsigned id : ids)
        {
            if (file.IsEndianConversionRequired())
                id = _byteswap_ulong(id);
            if (auto* region = ResolveCellForm<TESRegion>(id, &file, *this, "region"))
                regions->AddRegion(region);
        }
        extraData.SetCellRegions(regions.release());
        return true;
    }
    default:
        return false;
    }
}

bool TESObjectCELL::LoadForm(TESFile* file)
{
    if (!file || file->GetTESForm() != 0x39)
        return false;
    const unsigned sourceOffset = file->IsMasterFile() ? file->GetOffset() : 0;
    LoadRecordHeader(file);
    if (file->IsCurrentFormCompressed() && !file->GetDecompressedBuffer())
        return false;
    bool sawFlags = false;
    for (unsigned chunk = file->GetChunkID(); chunk; chunk = file->GetChunkID())
    {
        switch (chunk)
        {
        case 0x44494445: {                                         // EDID
            const auto size = file->GetChunkSize();
            std::vector<char> text(size_t(size) + 1, 0);
            if (!file->GetChunkData(text.data(), 0) || !SetEditorID_AtRuntime(text.data()))
                return false;
            break;
        }
        case 0x444e424f: readOBNDSubRecord(file); break;             // OBND
        case 0x4c4c5546: TESFullName::LoadFullNameChunk(this, file); break; // FULL
        case 0x574c4358: {                                         // XCLW
            float height = 0;
            if (!file->GetChunkData(&height))
                return false;
            waterHeight = height;
            break;
        }
        case 0x4d414e58:                                           // XNAM
            if (file->GetChunkSize())
                LoadWorldTextureChunk(&waterNoiseTexture, file);
            break;
        case 0x504d544c:                                           // LTMP
            if (!file->GetChunkData(&lightingTemplateId))
                return false;
            break;
        case 0x4d414e4c:                                           // LNAM
            if (!file->GetChunkData(&lightingInheritance))
                return false;
            break;
        case 0x41544144: {                                         // DATA
            unsigned char flags = 0;
            if (!ReadCellFlags(*file, flags))
                return false;
            TESObjectCELL_SetInterior((flags & 1) != 0);
            if (!(flags & 1))
                flags |= 2;
            if ((flags & 0x81) == 0x81)
                waterHeight = FLT_MAX;
            if (!g_dataHandler || !g_dataHandler->bSaveLoadGame)
                flags &= static_cast<unsigned char>(~0x40u);
            cCellFlags = flags;
            CreateCellData();
            if (interiorData && sourceOffset)
                interiorData->m_uiTrailingValue = sourceOffset;
            sawFlags = true;
            break;
        }
        case 0x434c4358: {                                         // XCLC
            if (auto* data = GetExteriorData())
            {
                unsigned char bytes[CellRecord::ExteriorBytes];
                const auto size = file->GetChunkSize();
                if (size > sizeof bytes || !file->GetChunkData(bytes, 0) ||
                    !CellRecord::DecodeExterior(bytes, size, file->IsEndianConversionRequired(), data->x, data->y, data->cellFlags))
                    return false;
            }
            break;
        }
        case 0x4c4c4358: {                                         // XCLL
            if (auto* data = GetInteriorData())
            {
                unsigned char bytes[CellRecord::LightingStorageBytes];
                const auto size = file->GetChunkSize();
                if (size > sizeof bytes || !file->GetChunkData(bytes, 0) ||
                    !CellRecord::DecodeLighting(bytes, size, file->IsEndianConversionRequired(), static_cast<InteriorData*>(data)))
                    return false;
            }
            break;
        }
        case 0x46504d49:                                           // IMPF
        case 0x53504d49:                                           // IMPS
            if (!extraData.CreateCellImpactSwap().Load(*file))
                return false;
            break;
        case 0x4e574f58: case 0x424c4758: case 0x4f4d4358: case 0x53414358:
        case 0x4d434358: case 0x4d494358: case 0x54574358: case 0x4e5a4558:
        case 0x4b4e5258: case 0x524c4358:
            if (!LoadCellExtra(*file))
                return false;
            break;
        }
        if (!file->NextChunk())
            break;
    }
    SetInitializationState(false);
    return sawFlags;
}

void TESObjectCELL::ResolveCellRecordReferences()
{
    auto* file = GetFile(-1);
    auto& refs = pendingReferences;
    extraData.SetOwnership(ResolveCellForm<TESForm>(refs.owner, file, *this, "owner"));
    extraData.SetGlobal(ResolveCellForm<TESGlobal>(refs.global, file, *this, "ownership global"));
    if (hasOwnershipRank)
        extraData.SetRank(ownershipRank);
    extraData.SetMusicType(ResolveCellForm<BGSMusicType>(refs.music, file, *this, "music"));
    extraData.SetAcousticSpace(ResolveCellForm<BGSAcousticSpace>(refs.acousticSpace, file, *this, "acoustic space"));
    extraData.SetClimate(ResolveCellForm<TESClimate>(refs.climate, file, *this, "climate"));
    extraData.SetImageSpace(ResolveCellForm<TESImageSpace>(refs.imageSpace, file, *this, "image space"));
    extraData.SetWaterType(ResolveCellForm<TESWaterForm>(refs.water, file, *this, "water"));
    extraData.SetEncounterZone(ResolveCellForm<BGSEncounterZone>(refs.encounterZone, file, *this, "encounter zone"));
    lightingTemplate = ResolveCellForm<BGSLightingTemplate>(lightingTemplateId, file, *this, "lighting template");
    if (auto* swap = extraData.GetCellImpactSwap())
        swap->Resolve(*this);
    if (!IsCellInterior())
        waterNoiseTexture.FullNameComponent.Set(nullptr, 0);
    SetInitializationState(true);
}

void TESObjectCELL::InitItem()
{
    if (!(iFormFlags & 8))
        ResolveCellRecordReferences();

    auto* changes = g_BGSSaveLoadGame;
    const ScopedCellLoadChanges restoreChanges(changes);
    for (auto* node = &references; node; node = node->m_pkNext)
    {
        auto* ref = node->m_item;
        if (!ref || (ref->iFormFlags & 8))
            continue;
        ref->InitItem();
        // The old save format is disabled in the retail PC executable
        // (TESSaveLoadGame::GetLoading always returns false).
        if (changes)
            changes->LoadForm(ref);
    }
}
