#pragma once

#include <cstddef>
#include "fnv_native_tile_lookup.h"
#include "NiTPointerList_Tile___.h"

namespace FnvTile {
static_assert(sizeof(NiTPointerList_Tile___) == 12 && offsetof(NiTPointerList_Tile___, m_pkHead) == 0);
static_assert(offsetof(NiTPointerList_Tile___, m_pkTail) == 4 && offsetof(NiTPointerList_Tile___, m_kItemCount) == 8);
static_assert(sizeof(NiTListItem_Tile___) == 12 && offsetof(NiTListItem_Tile___, tile) == 8);

// 0057CBE0 returns the element by reference after saving its successor.
// Positions are non-null on entry; the loop can then erase the old link.
inline Tile*& NextTile(NiTListItem_Tile___*& position)
{
    auto* current = position;
    position = current->next;
    return current->tile;
}

Tile* RemoveChild(NiTPointerList_Tile___& list, Tile* tile);
}
