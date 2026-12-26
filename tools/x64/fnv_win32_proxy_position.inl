#include "fnv_win32_proxy_position.h"
#include "hkRotation.h"
#include <cstring>

// PC 00FBD560 copies all 16 zero bytes from 010C7160 here before use.
alignas(16) __m128 DAT_01267e30 = {};

namespace FnvCharacter {
// Project only the fields actually read by 00C6E300. The full controller
// has multiple bases; the listener address is not a valid receiver here.
struct PositionFields {
    struct Holder {
        unsigned char prefix[8];
        unsigned char* body;
    };
    unsigned char prefix[8];
    ProxyPosition* proxy;
    unsigned char beforeOffset[0x570 - 0xc];
    hkVector4 offset;
    unsigned char beforeHolder[0x594 - 0x580];
    Holder* holder;
};
static_assert(offsetof(PositionFields, proxy) == 8);
static_assert(offsetof(PositionFields, offset) == 0x570);
static_assert(offsetof(PositionFields, holder) == 0x594);
static_assert(offsetof(PositionFields::Holder, body) == 8);

void PositionView::writePosition(void* out)
{
    auto* fields = reinterpret_cast<PositionFields*>(this);
    auto* body = fields->holder ? fields->holder->body : nullptr;
    hkVector4 rotated;
    rotated.hkVector4_setRotatedDir(reinterpret_cast<const hkRotation*>(body + 0xb0), &fields->offset);
    const void* src = &DAT_01267e30;
    if (auto* proxy = fields->proxy) {
        markRead(this);
        src = proxy->get();
        markRead(this);
    }
    __m128 point;
    std::memcpy(&point, src, sizeof(point));
    const __m128 result = _mm_sub_ps(point, rotated.v);
    std::memcpy(out, &result, sizeof(result));
}
}
