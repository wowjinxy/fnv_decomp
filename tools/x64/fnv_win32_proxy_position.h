#pragma once
#include <cstddef>

namespace FnvCharacter {
// 00CAC910: return the borrowed translation in the phantom's transform.
struct ProxyPosition {
    struct Phantom {
        unsigned char prefix[0x18];
        unsigned char* transform;
    };
    unsigned char prefix[0x30];
    Phantom* phantom;
    Phantom* shapePhantom() const;
    const char* linearVelocity() const;
    const void* get() const;
};
static_assert(offsetof(ProxyPosition, phantom) == 0x30);
static_assert(offsetof(ProxyPosition::Phantom, transform) == 0x18);

// 00C89720 forwards the original receiver to slot 37.
void __fastcall markRead(void* controller);
}
