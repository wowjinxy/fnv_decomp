#pragma once
#include "NiAlphaAccumulator.h"
#include "NiGeometry.h"
#include "NiRenderer.h"
#include "NiTListItem.h"

// AA0E60 / A9B790 only borrow the visible array's first two fields.
class NiVisibleArray
{
public:
    NiGeometry** items;
    unsigned count;
};

static_assert(offsetof(NiVisibleArray, count) == 4);
static_assert(sizeof(NiAccumulator) == 0x0c && offsetof(NiAccumulator, m_pkCamera) == 8);
static_assert(sizeof(NiBackToFrontAccumulator) == 0x30);
static_assert(offsetof(NiBackToFrontAccumulator, m_kItems) == 0x0c);
static_assert(offsetof(NiBackToFrontAccumulator::ItemList, m_kItemCount) == 8);
static_assert(offsetof(NiBackToFrontAccumulator, m_kItemsToSortAndRender) == 0x18);
static_assert(offsetof(NiBackToFrontAccumulator, m_ppkItems) == 0x24);
static_assert(offsetof(NiBackToFrontAccumulator, m_iCurrItem) == 0x2c);
static_assert(sizeof(NiTListItem<NiGeometry*>) == 12);
static_assert(sizeof(NiAlphaAccumulator) == 0x34 && offsetof(NiAlphaAccumulator, m_bInterfaceSort) == 0x32);
