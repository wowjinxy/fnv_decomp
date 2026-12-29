// The PC calls the same +0x0C read for form IDs and grid dimensions.
// These receivers are GridCellArray, not TESForm.
#include "BGSTerrainManager.h"

static_assert(offsetof(TES, pGridCellA) == 0x08);
static_assert(offsetof(TES, pInteriorCell) == 0x34);
static_assert(offsetof(TES, pInteriorBuffer) == 0x38);
static_assert(offsetof(TES, pExteriorBuffer) == 0x3c);
static_assert(offsetof(TES, pWorldSpace) == 0x88);
static_assert(offsetof(TES, listLastLoadedExteriors) == 0x8c);
static_assert(offsetof(TES, bFadeWhenLoading) == 0xb4);
static_assert(offsetof(TESObjectCELL, referenceLock) == 0x80);
static_assert(offsetof(TESObjectCELL, cCellState) == 0x26);

// @fnv 0x00557090
bool TESObjectCELL::IsRefListLocked()
{
    // 5570B0 tests the owner word, not recursion or ownership by this thread.
    return referenceLock.m_uiOwningThreadID != 0;
}

// @fnv 0x00453940
void TES::DetachGridCells()
{
    if (!g_dataHandler)
        return;
    pGridCellA->DetachAllCells();
    BSShaderManager_SetProjectedShadowMaskTexture(nullptr);
    GridCellArray_SetRecreateCanopyShadowMaskTexture(1);
}

// @fnv 0x00454d50
unsigned TES::FreeInteriorBuffer(bool bufferedOnly)
{
    unsigned freed = 0;
    for (unsigned i = 0; i < g_011c3e38.GetUInt(); ++i)
    {
        auto* cell = pInteriorBuffer[i];
        if (!cell || (bufferedOnly && cell == GetInteriorCell()) || cell->IsRefListLocked())
            continue;
        g_dataHandler->UnloadCell(cell);
        pInteriorBuffer[i] = nullptr;
        ++freed;
    }
    return freed;
}

// @fnv 0x00455200
unsigned TES::FreeExteriorBuffer(bool bufferedOnly, TESWorldSpace* world)
{
    unsigned freed = 0;
    for (unsigned i = 0; i < g_011c3c90.GetUInt(); ++i)
    {
        auto* cell = pExteriorBuffer[i];
        if (!cell || (bufferedOnly && IsCellBuffered(cell, true)) || cell->IsRefListLocked())
            continue;
        if (world && cell->GetParentWorldSpace() != world)
            continue;
        g_dataHandler->UnloadCell(cell);
        pExteriorBuffer[i] = nullptr;
        ++freed;
    }
    if (!pExteriorBuffer[0] && GetParentWorldSpace() && GetParentWorldSpace()->GetWorldTerrainManager())
        GetParentWorldSpace()->GetWorldTerrainManager()->UnloadAll_006fce00();
    return freed;
}

// @fnv 0x004539a0
void TES::TES_ClearAllCells(int bufferedOnly, int keepInterior)
{
    listLastLoadedExteriors.RemoveAll();
    if (!bufferedOnly || GetInteriorCell())
        DetachGridCells();
    // 453A70 reads the audio singleton. Its following nonvirtual hook,
    // 483710, immediately returns without reading the receiver.
    (void)BSAudio_QInstance();
    FreeExteriorBuffer(bufferedOnly != 0, nullptr);
    if (GetInteriorCell() && !bufferedOnly && !ContainsCell(GetInteriorCell()))
        g_dataHandler->UnloadCell(GetInteriorCell());
    FreeInteriorBuffer(bufferedOnly != 0);
    if (!bufferedOnly && !keepInterior)
        pInteriorCell = nullptr;
    bFadeWhenLoading = true;
}

// @fnv 0x00455330
void TES::RemoveCellFromInteriorBuffer(TESObjectCELL* cell)
{
    unsigned i = 0;
    for (; i < g_011c3e38.GetUInt(); ++i)
    {
        if (pInteriorBuffer[i] == cell)
        {
            g_dataHandler->UnloadCell(cell);
            pInteriorBuffer[i] = nullptr;
            break;
        }
    }
    for (; i < g_011c3e38.GetUInt() - 1; ++i)
        pInteriorBuffer[i] = pInteriorBuffer[i + 1];
    pInteriorBuffer[g_011c3e38.GetUInt() - 1] = nullptr;
    bUpdateGridString = true;
}
