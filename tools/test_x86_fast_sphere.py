"""Win32 borrowed collision sphere: CRT initialization, reuse and non-owning shutdown."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_collision_tables import COLLISION


def run():
    traversal = source(COLLISION + 'nicollisiontraversals.cpp')
    sphere = source(COLLISION + 'nispherebv.cpp')
    point = source('src/gamebryo2.2/corelibs/nimain/nipoint3.cpp')
    assert '#include "fnv_win32_fast_sphere.inl"' in traversal
    check('fast_sphere', '\n'.join([r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <new>
#include "fnv_sphere_init.h"
#include "NiSphereBV.h"

// Test-only table identities. Virtual dispatch remains a separate dependency.
int DAT_010f1854;
struct HeapGuard { void Deallocate(void*) { std::abort(); } } g_memoryManager;
''', next(line for line in point.splitlines() if line.startswith('const NiPoint3 NiPoint3::ZERO')),
        method(sphere, 'NiSphereBV* __fastcall InitSphereFromParams('),
        'namespace fnv_00eac1d0 { int DAT_010f16f4;',
        method(sphere, 'void* __fastcall InitAndMaybeFree('), '}',
        '#include "fnv_win32_fast_sphere.inl"',
        method(traversal, 'int* __cdecl NiCollisionConvert_ConvertToSphereBV_Fast('), r'''
int main()
{
    using namespace FnvCollision;
    int* words = fastSphere.words;
    assert(words[0] == reinterpret_cast<int>(&DAT_010f1854));
    assert(!words[1] && !words[2] && !words[3] && words[4] == 0x3f800000);
    int first[] = { -1, 0x7fc00001, 0x41000000 };
    int second[] = { 0, 42, -99 };
    int* borrowed = NiCollisionConvert_ConvertToSphereBV_Fast(2.5f, first);
    assert(borrowed == words && !memcmp(words + 1, first, sizeof(first)));
    assert(words[4] == 0x40200000);
    assert(borrowed == NiCollisionConvert_ConvertToSphereBV_Fast(-0.0f, second));
    assert(!memcmp(borrowed + 1, second, sizeof(second)) && unsigned(words[4]) == 0x80000000u);
    assert(words[0] == reinterpret_cast<int>(&DAT_010f1854));

    // End a separate instance's lifetime in place so the CRT still owns the global.
    alignas(FastSphere) unsigned char storage[sizeof(FastSphere)];
    auto* instance = new(storage) FastSphere;
    instance->~FastSphere();
    int* baseTable;
    memcpy(&baseTable, storage, sizeof(baseTable));
    assert(baseTable == &fnv_00eac1d0::DAT_010f16f4);
}
''']))


if __name__ == '__main__':
    run()
