"""Win32 loader sizes, base constructor calls and the exact derived writes.

Extract the generated factory bodies. Record base calls and use table markers;
this checks factory behavior, not live virtual dispatch or full constructors.
"""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_startup_loaders import MAIN, ANIM, STAGE, TREAD


def record(text, name):
    pos = text.index('struct ' + name + ' {')
    return text[pos:text.index('\n};', pos) + 3]


def run():
    def staging(n):
        return source(STAGE + f'blk_00a{n}0000_o2.cpp')

    tread, morph, line, shape = map(staging, (2, 4, 6, 8))
    flip = source(ANIM + 'niflipcontroller.cpp')
    polygon = source(MAIN + 'nioldscreenspace.cpp')
    assert '::new (pkObject) NiFlipController' in method(flip, 'void* NiFlipController::CreateFlipController(')
    assert 'FUN_00a4f820(' not in flip + source('include/NiFlipController.h')
    code = [r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <new>
alignas(16) unsigned char arena[256];
static bool fail;
static unsigned requested, calls;
static int seen;
struct NiMemObject {
    static void* operator new(size_t n) noexcept {
        assert(!requested);
        requested = n;
        return fail ? nullptr : arena;
    }
};
struct NiObject {
    int table, marker;
    NiObject() : table(-1), marker(0x321) {
        assert(this == reinterpret_cast<NiObject*>(arena));
        ++calls;
        seen = 1;
    }
};
#define BASE(cls, size, id) struct cls : NiObject { \
    unsigned char pad[size-8]; cls() { seen = id; table = -id; } \
}; static_assert(sizeof(cls) == size);
BASE(NiSourceTexture, 0x48, 2)
BASE(NiGeometry, 0xc4, 3)
BASE(NiGeometryData, 0x40, 4)
BASE(NiTriShape, 0xc4, 5)
BASE(NiFlipController, 0x54, 6)
BASE(NiInterpController, 0x34, 7)
static int DAT_0109d55c, DAT_0109f23c, DAT_0109e834, DAT_0109f914, DAT_010976fc;
static const char DAT_01096694[] = "tread";
''', record(shape, 'NiPairHolder'), record(shape, 'FUN_00a87140_class'),
            method(morph, 'struct A51BF0\n') + ';',
            record(tread, 'ControllerBase'), record(tread, 'Controller : ControllerBase')]
    for text, fn in [(shape, 'CreateNiPairHolder'), (shape, 'BSSegmentedTriShape_CreateObject'),
                     (line, 'CreateSceneFactoryObject'), (line, 'CreateA5FC10Stub'),
                     (flip, 'CreateNiFlipController'), (tread, TREAD), (morph, 'CreateA51BF0'),
                     (polygon, 'NiScreenPolygon_CreateObject')]:
        code.append(method(text, 'NiObject* __cdecl ' + fn + '('))
    code.append(r'''
static void test(NiObject* (__cdecl *factory)(), unsigned size, int parent,
                 const void* table, unsigned begin=0, unsigned end=0) {
    for(int skip=0;skip<2;++skip) {
        fail = skip != 0;
        requested = calls = seen = 0;
        memset(arena, 0xa5, sizeof arena);
        auto* obj = factory();
        assert(size == requested);
        assert(fail ? (!obj && !calls) : ((void*)obj == arena && calls == 1 && parent == seen));
        if(!fail) {
            assert(obj->marker == 0x321);
            assert(obj->table == (table ? reinterpret_cast<int>(table) : -parent));
        }
        for(unsigned i=fail ? 0 : 8; i<sizeof arena; ++i) {
            bool cleared = begin<=i && i<end;
            if(factory == NiScreenPolygon_CreateObject) cleared |= (i==12 || i==13);
            if(factory == BSMultiTargetTreadTransfController_CreateObject)
                cleared |= (0x3c<=i && i<0x42);
            assert(arena[i] == (!fail && cleared ? 0 : 0xa5));
        }
    }
}
int main() {
    test(CreateA5FC10Stub,0x48,2,nullptr);
    test(CreateSceneFactoryObject,0xc4,3,&DAT_0109d55c);
    test(CreateNiPairHolder,0x44,4,&DAT_0109f23c,0x40,0x44);
    test(BSSegmentedTriShape_CreateObject,0xd0,5,&DAT_0109e834,0xc4,0xcd);
    test(NiScreenPolygon_CreateObject,0x1c,1,&DAT_0109f914,0x10,0x1c);
    test(CreateA51BF0,0x18,1,&DAT_010976fc,8,0x15);
    test(CreateNiFlipController,0x54,6,nullptr);
    test(BSMultiTargetTreadTransfController_CreateObject,0x44,7,DAT_01096694,0x34,0x3a);
}
''')
    check('startup_constructors', '\n'.join(code))


if __name__ == '__main__':
    run()
