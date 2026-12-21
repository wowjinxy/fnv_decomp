#include "CombatLocationInfo.h"
#include <cassert>

int main()
{
    // Pack the four consecutive PC bytes into bits 0..3 for comparison.
    const unsigned char expected[] = {
        15, 15, 15, 2, 7, 15, 15, 14, 6, 14, 14, 14, 8, 14, 14, 13, 14, 14, 14, 14, 14, 14
    };
    static_assert(sizeof(expected) == sizeof(g_combatLocationInfo) / sizeof(CombatLocationInfo));
    for (unsigned i = 0; i < sizeof(expected); ++i) {
        const auto& entry = g_combatLocationInfo[i];
        int flags = static_cast<int>(entry.bSkipSearch) | (entry.bMeasure << 1) |
                    (entry.bUseCoveredMove << 2) | (entry.bUseMovementAvoidance << 3);
        assert(flags == expected[i]);
        float radius = i == 0 || i == 15 ? 64.0f : i == 1 || i == 13 || i >= 17 ? 128.0f : 10.0f;
        assert(entry.fRadius == radius);
    }
}
