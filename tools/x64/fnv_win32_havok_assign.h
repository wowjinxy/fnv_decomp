#pragma once

#include <cstddef>
#include <cstring>

namespace FnvHavok {
// @fnv 0x004b4db0
// bhkVector4 assignment: ECX destination, one stack argument, EAX destination.
// The target may be float-aligned only. Each source lane is fetched AFTER
// the preceding store, just as in the four 00458700 / 004586D0 pairs.
__declspec(noinline) inline void* __fastcall assignVector(void* dst, void*, const void* src)
{
    auto* output = static_cast<unsigned char*>(dst);
    auto* input = static_cast<const unsigned char*>(src);
    for (unsigned int offset = 0; offset < 16; offset += sizeof(float)) {
        float lane;
        std::memcpy(&lane, input + offset, sizeof(lane));
        std::memcpy(output + offset, &lane, sizeof(lane));
    }
    return dst;
}
}
