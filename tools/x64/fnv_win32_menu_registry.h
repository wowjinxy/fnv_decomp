#pragma once

class Tile;

// PC 00A09030 returns a borrowed root tile, not its owning Menu.
Tile* __cdecl Tile_GetMenuByClass(int id);

namespace FnvMenuRoots {
    void Reserve();
    void Set(int id, Tile* tile);
}
