#include "fnv_win32_hk_tagged.h"

// @fnv 0x00cb0b10
void FnvHkTagged::assign(void* slot, const char* text, int length) {
    const unsigned old = bits(slot);
    if (reinterpret_cast<const char*>(old & ~1u) == text)
        return;
    if (old & 1u)
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), reinterpret_cast<void*>(old - 1u));
    if (!text) {
        store(slot, 0);
        return;
    }
    void* copy = length == -1 ? strDup(text) : fnv_00cb0ad0::strNdup(text, length);
    store(slot, reinterpret_cast<unsigned>(copy) + 1u);
}
