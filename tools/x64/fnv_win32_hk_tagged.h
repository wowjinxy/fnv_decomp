#pragma once
#include <cstring>

// Only the PC slots backed by hkMemoryRouter::easyAlloc, never native compatibility strings.
namespace FnvHkTagged {
static_assert(sizeof(unsigned) == 4 && sizeof(void*) == 4, "Win32 tagged string slot");
inline unsigned bits(const void* slot) {
    unsigned value;
    std::memcpy(&value, slot, sizeof(value));
    return value;
}
inline const char* read(const void* slot) {
    return reinterpret_cast<const char*>(bits(slot) & ~1u);
}
inline void store(void* slot, unsigned value) {
    std::memcpy(slot, &value, sizeof(value));
}
void assign(void* slot, const char* text, int length = -1);
inline void construct(void* slot, const char* text = nullptr, int length = -1) {
    store(slot, 0);
    if (text)
        assign(slot, text, length);
}
inline void release(void* slot) {
    assign(slot, nullptr);
}
}
