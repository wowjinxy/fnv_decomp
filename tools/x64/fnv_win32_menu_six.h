#pragma once
class Tile;

// 007A8AB0 and 007ABDB0 are shared by the quantity and sleep/wait
// menu tables. Only the six slots, not the parent types, are shared.
namespace FnvMenuSix {
    inline void Assign(Tile* (&slots)[6], int index, Tile* tile)
    {
        if (index >= 0 && index < 6)
            slots[index] = tile;
    }
    inline bool Complete(Tile* const (&slots)[6])
    {
        for (auto* tile : slots)
            if (!tile)
                return false;
        return true;
    }
}
