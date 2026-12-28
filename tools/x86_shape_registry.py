"""Win32 DDFCD0 registry format. Do not cast native std::function entries to PC pairs."""
from x86_display_convex import RAW
from x86_doors import block
from x86_shape_builder import STAGING, DEBUG

HEADER = '#include "fnv_win32_shape_registry.h"\n#include <new>\n#include <cstring>\n'

CREATE = '''
// @fnv 0x00ddfcd0
S_00ddfcd0_RefObj* hkpUserShapeDisplayBuildercreate() {
    const unsigned short size = sizeof(S_00ddfcd0_Obj);
    auto* storage = static_cast<char*>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    std::memcpy(storage + 4, &size, sizeof(size));
    return ::new (storage) S_00ddfcd0_Obj;
}

'''

REGISTER = '''
// @fnv 0x00ddfbc0
void hkOwnerDDFB::AddPairIfKeyAbsent(void* object, void* key) {
    for (int i = 0; i < pairs.m_iElementCount; ++i)
        if (pairs.m_data[i].key == key)
            return;
    auto& heap = hkMemoryRouter::getInstance().heap();
    if (pairs.m_iElementCount == pairs.getCapacity())
        hkArrayUtil::_reserveMore(heap, &pairs, sizeof(hkPairDDFB));
    ::new (pairs.m_data + pairs.m_iElementCount) hkPairDDFB{object, key};
    ++pairs.m_iElementCount;
}

'''

RELEASE = '''
S_00ddfcd0_Obj::~S_00ddfcd0_Obj() {
    auto& heap = hkMemoryRouter::getInstance().heap();
    pairs.m_iElementCount = 0;
    if (!(pairs.m_iCapacityState & 0x80000000u))
        heap.bufFree(pairs.m_data, pairs.getCapacity() * sizeof(hkPairDDFB));
    pairs.m_data = nullptr;
    pairs.m_iCapacityState = int(0x80000000u);
}

void S_00ddfcd0_Obj::operator delete(void* p) noexcept {
    unsigned short size;
    std::memcpy(&size, static_cast<char*>(p) + 4, sizeof(size));
    hkMemoryRouter::getInstance().heap().blockFree(p, size);
}

struct FUN_00de10e0_cls {
    FUN_00de10e0_cls* FUN_00de10e0(unsigned char flags);
};

// @fnv 0x00de10e0
FUN_00de10e0_cls* FUN_00de10e0_cls::FUN_00de10e0(unsigned char flags) {
    reinterpret_cast<S_00ddfcd0_Obj*>(this)->S_00ddfcd0_Obj::~S_00ddfcd0_Obj();
    if (flags & 1)
        S_00ddfcd0_Obj::operator delete(this);
    return this;
}

'''


def shape_registry(text, path):
    if path == RAW:
        return HEADER + block(text, 'struct S_00ddfcd0_Allocator\n', '// If m_pConvex is null', CREATE)
    if path == STAGING:
        return HEADER + block(text, 'namespace hkRouterDDFB {', 'struct S_00dcb0b0_Target\n', REGISTER)
    if path == DEBUG:
        return '#include "fnv_win32_shape_registry.h"\n#include <cstring>\n' + block(
            text, 'struct FUN_00de10e0_cls\n', 'extern float DAT_01017d00;', RELEASE)
    return text
