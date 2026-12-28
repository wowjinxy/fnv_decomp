"""Run radial-blur destruction against recording pointer, base and heap boundaries."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_blur_entries import BLUR, SHADER


def run():
    b, s = source(BLUR), source(SHADER)
    base = s[s.index('class SpawnedPrimary_c03a20'):s.index('struct ShaderObj\n', s.index('void DestroyImageSpaceShader_C03A20'))]
    owner = b[b.index('struct FUN_00b8fba0_class'):b.index('namespace fnv_00b8fbe0')]
    entry = b[b.index('struct RadialBlurSecondary'):b.index('struct S_Base1\n', b.index('struct RadialBlurSecondary'))]
    check('blur_entries', r'''
#include <cassert>
#include <cstddef>
#include <new>
int DAT_010b2f50, DAT_010b2f30;
static unsigned char* base;
static int step;
struct NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    ~NiPointer() {
        assert(step == 0 || step == 1);
        assert(reinterpret_cast<unsigned char*>(this) == base + (step == 0 ? 0xc8 : 0xc4));
        ++step;
    }
};
struct NiMemObject {
    static void operator delete(void* p, size_t size) {
        assert(p == base && size == 0xd0 && step++ == 4);
    }
};
''' + base + owner + entry + r'''
void SpawnedPrimary_c03a20::Vslot00() { assert(false); }
void SpawnedSecondary_c03a20::Vslot00() { assert(false); }
SpawnedSecondary_c03a20::~SpawnedSecondary_c03a20() {
    assert(step++ == 2 && reinterpret_cast<unsigned char*>(this) == base+0x6c);
}
SpawnedPrimary_c03a20::~SpawnedPrimary_c03a20() {
    assert(step++ == 3 && reinterpret_cast<unsigned char*>(this) == base);
}
int main() {
    for (int flags = 0; flags < 4; ++flags) {
        alignas(16) unsigned char memory[0xe0] = {};
        base = memory;
        step = 0;
        new (base) FUN_00c03a20_cls{};
        memory[0xd0] = 42;
        auto* view = reinterpret_cast<RadialBlurSecondary*>(base + 0x6c);
        assert(view->Destroy(flags) == base);
        assert(step == 4 + (flags & 1) && memory[0xd0] == 42);
    }
}
''')


if __name__ == '__main__':
    run()
