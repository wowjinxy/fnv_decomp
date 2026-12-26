#include "fnv_win32_hk_search.h"
#include <cstring>

// @fnv 0x00d10ea0
const void* __stdcall sweepLowerBoundRaw(const void* begin, const void* end, unsigned short key) {
    const auto* first = static_cast<const unsigned char*>(begin);
    const auto* last = static_cast<const unsigned char*>(end);
    const auto read = [](const unsigned char* p) {
        unsigned short word;
        std::memcpy(&word, p, sizeof word);
        return word;
    };
    // last is the penultimate entry, not a hard bound. For an empty axis
    // it precedes first; the final scan stops at the upper sentinel.
    while (last - first > 64) {
        const auto* mid = first + ((last - first) / 8) * 4;
        if (read(mid) < key) first = mid;
        else last = mid;
    }
    while (read(first) < key) first += 4;
    return first;
}
