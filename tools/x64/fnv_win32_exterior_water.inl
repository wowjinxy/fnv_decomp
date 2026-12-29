#include "TESWaterListener.h"
#include <cfloat>

static_assert(offsetof(TES, iPlaceableWaterCount) == 0xb8);
static_assert(offsetof(TESWaterListener, enabled) == 8);
static_assert(offsetof(TESWaterListener, levels) == 0x20 && offsetof(TESWaterListener, maximum) == 0x24);
static_assert(offsetof(TESWaterListener, dimension) == 0x28);
static_assert(offsetof(TESWaterListener, originX) == 0x2c && offsetof(TESWaterListener, originY) == 0x30);

// @fnv 0x0062f460
void TESWaterListener::RefreshExteriorWaterHeights()
{
    auto* listener = GetExteriorListener();
    listener->maximum = -FLT_MAX;
    const int side = static_cast<int>(listener->dimension);
    for (int x = 0; x < side; ++x)
        for (int y = 0; y < side; ++y)
        {
            auto* cell = ::g_TES->GetGridCell_00457050(x, y)->pCell;
            const float height = cell && cell->HasWater() ? cell->GetWaterHeight() : -FLT_MAX;
            listener->SetWaterHeight(height, x, y);
            if (listener->maximum < height)
                listener->maximum = height;
        }
    if (auto* cell = ::g_TES->GetGridCell_00457050(0, 0)->pCell)
    {
        listener->originX = cell->GetCellGridX();
        listener->originY = cell->GetCellGridY();
    }
    // 00937090 stores one byte. This path never enables a listener.
    if (!::g_TES->iPlaceableWaterCount && listener->maximum == -FLT_MAX)
        listener->enabled = false;
}
