"""Run radial-blur destruction against recording pointer, base and heap boundaries."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_blur_entries import BLUR, SHADER, TEXTURE, FILTERS


def run():
    b, s = source(BLUR), source(SHADER)
    base = s[s.index('class SpawnedPrimary_c03a20'):s.index('struct ShaderObj\n', s.index('void DestroyImageSpaceShader_C03A20'))]
    owner = b[b.index('struct FUN_00b8fba0_class'):b.index('namespace fnv_00b8fbe0')]
    entry = b[b.index('struct RadialBlurSecondary'):b.index('struct S_Base1\n', b.index('struct RadialBlurSecondary'))]
    texture = source(TEXTURE)
    fog = b[b.index('struct FUN_00b8d580_Class {'):b.index('void FUN_00c03a20();', b.index('struct FUN_00b8d580_Class {'))]
    fog += b[b.index('// B8D4D0 restores'):b.index('struct Header6c\n')]
    filters = ''
    tests = ''
    for addr, shader, effect in FILTERS:
        i = b.index(f'namespace filter_{addr:08x} {{')
        filters += f'int DAT_{shader:08x}, DAT_{effect:08x};\n' + b[i:b.index('\n}\n}', i) + 5]
        tests += f'''
        step = 0;
        new (base) FUN_00c03a20_cls{{}};
        assert(reinterpret_cast<filter_{addr:08x}::EffectEntry*>(base+0x6c)->destroy(flags)==base);
        assert(step==4+(flags&1) && memory[0xd0]==42);
'''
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
''' + base + owner + entry + filters + FOG_TEST + texture[texture.index('struct RenderedGetterB63D\n'):] + fog + r'''
void ReturnManagerB63D::BSTextureManager_ReturnRenderedTexture(unsigned id) {
    assert(id == 53 && ++returned == 1 && !step);
}
int RenderedGetterB63D::ImageSpaceTexture_GetRenderedTexture() {
    return reinterpret_cast<OwnerStandIn*>(this)->target;
}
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
        step = returned = disposed = 0;
        new (base) FUN_00c03a20_cls{};
        ImageSpaceTexture* slots[] = {nullptr, nullptr, flags ? new (wrapper) ImageSpaceTexture{} : nullptr};
        if (flags) slots[2]->target = (flags & 1) ? 53 : 0;
        auto* tex = &reinterpret_cast<FnvFogStorage*>(base)->textures;
        *tex = {nullptr, slots, 3, 3, static_cast<unsigned short>(!!flags), 1};
        assert(reinterpret_cast<FnvFogSecondary*>(base+0x6c)->destroy(flags)==base);
        assert(!slots[2] && !tex->effective && tex->size==3 && tex->capacity==3);
        assert(returned == (flags & 1) && disposed == 2 * !!flags);
        assert(step == 4 + (flags & 1) && memory[0xd0]==42);
''' + tests + r'''
    }
}
''')


FOG_TEST = r'''
int DAT_010b0518, DAT_010b04f4;
int returned, disposed;
struct OwnerStandIn {
    int target;
    void ImageSpaceTexture_SetTexture(int id) {
        assert(returned && !id);
        target = id;
    }
};
struct ImageSpaceTexture : OwnerStandIn {
    ~ImageSpaceTexture() { assert(!target && !step && disposed++ == 0); }
};
alignas(16) unsigned char wrapper[sizeof(ImageSpaceTexture)];
struct Manager {
    void Deallocate(void* p) { assert(!step && p==wrapper && disposed++ == 1); }
} g_memoryManager;
Manager* DAT_011f91a8 = &g_memoryManager;
'''


if __name__ == '__main__':
    run()
