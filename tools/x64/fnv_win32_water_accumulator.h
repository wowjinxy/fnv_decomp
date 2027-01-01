#pragma once

#include "BSShaderAccumulator.h"
namespace FnvStartup {
BSShaderAccumulator* DrawWorldAccumulator() noexcept;
}

namespace WaterDraw {
static_assert(offsetof(BSShaderAccumulator, bCellHasWater) == 0x166);
static_assert(offsetof(BSShaderAccumulator, bUnderWater) == 0x167);
static_assert(offsetof(BSShaderAccumulator, iCurrentWaterHeight) == 0x168);

// 004E2100 / 004E2120 / 004E2140. The height is converted by the caller
// before fetching the current accumulator (004E1DDB).
inline void SetCellHasWater(bool value) { FnvStartup::DrawWorldAccumulator()->bCellHasWater = value; }
inline void SetUnderWater(bool value) { FnvStartup::DrawWorldAccumulator()->bUnderWater = value; }
inline void SetHeight(int height) { FnvStartup::DrawWorldAccumulator()->iCurrentWaterHeight = height; }
}
