#include "TESWaterListener.h"
extern TESDataHandler* g_dataHandler;
int FloatToInt(float);
namespace FnvStartup { void SetWorldSpace(void*, TESWorldSpace*); }

static_assert(offsetof(TES, iCurrentGridX) == 0x24 && offsetof(TES, iCurrentGridY) == 0x28);
static_assert(offsetof(TES, iCurrentQueuedX) == 0x2c && offsetof(TES, iCurrentQueuedY) == 0x30);
static_assert(offsetof(TES, pWorldSpace) == 0x88);

// @fnv 0x004515a0
void TES::TES_InitGridCells(const NiPoint3* position, bool full)
{
    const bool loading = g_TESSaveLoadGame->GetLoading();
    if ((!g_dataHandler || GetInteriorCell() || g_dataHandler->GetSaveLoad()) && !loading)
        return;
    const int oldX = iCurrentGridX, oldY = iCurrentGridY;
    if (!GetParentWorldSpace())
        FnvStartup::SetWorldSpace(this, g_dataHandler->GetTESWorldSpaceList()->m_item);

    // 00406D90 rounds before the arithmetic shift; a cast truncates instead.
    iCurrentGridX = position ? FloatToInt(position->x) >> 12 : oldX;
    iCurrentGridY = position ? FloatToInt(position->y) >> 12 : oldY;
    iCurrentQueuedX = iCurrentGridX;
    iCurrentQueuedY = iCurrentGridY;
    ReloadGridCells(position, full);
    TESWaterListener::RefreshExteriorWaterHeights();
}
