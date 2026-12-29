#include "BGSTerrainManager.h"
#include "PlayerCharacter.h"
#include "fnv_startup_state.h"
extern PlayerCharacter* _g_thePlayer;
extern IOManager* DAT_01202d98;
extern ProcessLists g_processLists;
namespace TerrainLOD { void TESTerrainLODManager_UpdateGrass(NiPoint3, NiPoint3, float); }
namespace FnvStartup { void FadeGridToBlack(float); }

// PC 011C3ED0, distinct from the script recursion guard next to it.
static bool gridReloading;
static_assert(offsetof(TES, pObjLandRoot) == 0x10);

// @fnv 0x004512c0
void TES::ReloadGridCells(const NiPoint3* position, bool full)
{
    if (!::g_dataHandler || GetInteriorCell() || gridReloading)
        return;
    gridReloading = true;
    if (full)
    {
        pGridCellA->DetachAllCells();
        GridCellArray_SetRecreateCanopyShadowMaskTexture(1);
        BSShaderManager_SetProjectedShadowMaskTexture(nullptr);
        pWorldSpace->GetWorldTerrainManager()->UnloadAll_006fce00();
        // 451342 pushes the update mask before the +1F4 position query.
        auto* view = static_cast<const TESObjectREFR*>(::_g_thePlayer)->GetPos();
        pWorldSpace->GetWorldTerrainManager()->Update_006fca90(*view, 15);
        pGridCellA->SetGridPosition(iCurrentGridX, iCurrentGridY);
        FreeExteriorBuffer(false, nullptr);
        SetTESActive(false);
        InitModelsToLoad(0);
        GridArrayLoad();
        DAT_01202d98->LoadQueuedPriority(4);
        NiPoint3 point(position->x, position->y, 0.f);
        GetLandHeightAt(*position, point.z);
        TallGrassShaderProperty_SetUseBackgroundLoading(0);
        TerrainLOD::TESTerrainLODManager_UpdateGrass(point, NiPoint3(0.f, 1.f, 0.f), 1.f);
        TallGrassShaderProperty_SetUseBackgroundLoading(1);
        if (!IsTraveling())
            FnvStartup::FadeGridToBlack(*::FnvGame::Float16.Setting_Float_00403e20());
        ProcessItemNodes();
        g_processLists.PlaceActorsinBedsOrChairs();
        g_processLists.UpdateHighProcess();
    }
    else
    {
        pGridCellA->SetGridPosition(iCurrentGridX, iCurrentGridY);
        InitModelsToLoad(1);
        GridArrayLoad();
    }
    RunScripts();
    NiUpdateData update(0.f, false, false);
    pObjLandRoot->NiAVObject::Update(update);
    SetTESActive(false);
    ::g_dataHandler->CloseAllTES();
    gridReloading = false;
}
