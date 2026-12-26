#pragma once
#include <cstddef>

namespace FnvCharacter {
// View of the full PC controller, not the embedded state machine.
struct FallStateView {
    unsigned char prefix[0x4e8];
    float step;
    unsigned char beforeHeight[0x544 - 0x4ec];
    float startHeight;
    float elapsed;

    float fallTime() const;
    void updateFalling();
};
static_assert(offsetof(FallStateView, step) == 0x4e8);
static_assert(offsetof(FallStateView, startHeight) == 0x544);
static_assert(offsetof(FallStateView, elapsed) == 0x548);
}
