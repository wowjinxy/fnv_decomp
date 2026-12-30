"""Check the material loader callback and defaults, isolating the pending NiProperty/vtable."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    lighting = source('src/bsshader/lighting30shaderproperty.cpp')
    sdm = source('src/gamebryo2.2/corelibs/nimain/nimainsdm.cpp')
    registration = next(line for line in sdm.splitlines() if 'RegisterObjectLoader("NiMaterialProperty"' in line)
    check('material_start', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include "fnv_x64.h"
struct NiObject {};
struct NiStream {
    static inline NiObject* (__cdecl *loader)();
    static void RegisterObjectLoader(const char* name, NiObject* (__cdecl *f)()) {
        assert(!strcmp(name,"NiMaterialProperty") && !loader);
        loader = f;
    }
};
alignas(16) static unsigned char area[0x50];
static bool fail;
static int calls;
struct BSFadeNode {
    static void* operator new(size_t n) noexcept {
        assert(n == 0x4C);
        memset(area,0xcc,sizeof area);
        return fail ? nullptr : area;
    }
};
char DAT_0109d6c4;
void __fastcall FUN_00a5c200(void* p) {
    assert(p == area);
    ++calls;
    memset(p, 0x77, 0x18);
}
''', lighting[lighting.index('void* __fastcall NiMaterialProperty_ctor(void*);'):
              lighting.index('void* __fastcall NiMaterialProperty_ctor(void* self)\n{')],
        method(lighting, 'void* __fastcall NiMaterialProperty_ctor(void* self)'),
        'int main() {', registration, r'''
    assert(NiStream::loader == NiMaterialProperty_CreateObject);
    fail = true;
    assert(!NiStream::loader() && materialIndex == 1 && calls == 0);
    fail = false;
    for (int i = 2; i <= 6; ++i) {
        assert(static_cast<void*>(NiStream::loader()) == area);
        auto* p = reinterpret_cast<ObjectWithFloats*>(area);
        assert(p->m_vptr == &DAT_0109d6c4 && p->m_18 == i && calls == i - 1);
        for (int j = 4; j < 0x18; ++j) assert(area[j] == 0x77);
        for (int j = 0x1c; j < 0x38; ++j) assert(area[j] == 0);
        assert(p->m_38 == 4 && p->m_3c == 1 && p->m_40 == 1);
        assert(p->m_44 == 1 && !p->m_48);
        for (int j = 0x4c; j < 0x50; ++j) assert(area[j] == 0xcc);
    }
}
''']))


if __name__ == '__main__':
    run()
