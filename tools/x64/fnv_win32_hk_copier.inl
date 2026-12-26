#include "fnv_win32_hk_copier.h"
#include "hkMemoryRouter.h"
#include "hkStreamWriter.h"
#include <cstring>

// @fnv 0x00e03120
FUN_00e04920_cls::FUN_00e04920_cls(const StructureLayoutRules& from, const StructureLayoutRules& to, int options)
    : input(from), output(to), flags(options), m_flag14(input.m_bLittleEndian != output.m_bLittleEndian)
{
}

// @fnv 0x00e03160
FUN_00e04920_cls::~FUN_00e04920_cls() = default;

// @fnv 0x00e049d0
void FUN_00e04920_cls::operator delete(void* object) noexcept {
    unsigned short size;
    std::memcpy(&size, static_cast<char*>(object) + offsetof(hkReferencedObject, m_memSizeAndFlags), sizeof(size));
    hkMemoryRouter::getInstance().heap().blockFree(object, size);
}

int FUN_00e04920_cls::compatible(const void* a, const void* b) {
    return hkObjectCopier_areMembersCompatible(a, b);
}

// @fnv 0x00e03360: tell (+20) and write (+10), not a reader. The PC
// reserves a full pad on the router stack even for an aligned stream.
static void objectCopierPadUp(hkStreamWriter* writer, int pad) {
    const int position = writer->tell();
    auto& stack = hkMemoryRouter::getInstance().stack();
    auto* bytes = static_cast<char*>(stack.m_next.val());
    stack.m_next = bytes + ((pad + 127) & ~127);
    std::memset(bytes, 0, pad);
    const int used = position & (pad - 1);
    if (used)
        writer->write(bytes, pad - used);
    hkMemoryRouter::getInstance().stack().m_next = bytes;
}
