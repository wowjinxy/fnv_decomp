#pragma once
#include <cstring>

namespace FnvCapsuleTriangle {
// 00D3AB60 / 00D3AB90 write only 18 bytes into either dispatcher view.
// Retain the actual function pointer types until copying the object bytes.
template<class Factory, class Penetration, class Closest, class Cast>
inline void fill(void* target, Factory create, Penetration penetration, Closest closest,
                 Cast cast, bool flipped) {
    static_assert(sizeof(create) == 4 && sizeof(penetration) == 4 &&
                  sizeof(closest) == 4 && sizeof(cast) == 4);
    auto* slot = static_cast<unsigned char*>(target);
    std::memcpy(slot, &create, 4);
    std::memcpy(slot + 4, &penetration, 4);
    std::memcpy(slot + 8, &closest, 4);
    std::memcpy(slot + 12, &cast, 4);
    slot[16] = flipped;
    slot[17] = 0;
}
}
