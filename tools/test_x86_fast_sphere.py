"""Win32 borrowed collision sphere: CRT initialization, reuse and non-owning shutdown."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from test_x86_collision_stream import HEADERS, volumes
from x86_collision_tables import COLLISION


def run():
    traversal = source(COLLISION + 'nicollisiontraversals.cpp')
    assert '#include "fnv_win32_fast_sphere.inl"' in traversal
    check('fast_sphere', '\n'.join([volumes(),
        '#include "fnv_win32_fast_sphere.inl"',
        method(traversal, 'int* __cdecl NiCollisionConvert_ConvertToSphereBV_Fast('), r'''
int main()
{
    using namespace FnvCollision;
    int* words = fastSphere.words;
    NiSphereBV expected;
    assert(!memcmp(words, &expected, sizeof(void*)));
    assert(reinterpret_cast<NiBoundingVolume*>(words)->F3() == 0);
    assert(!words[1] && !words[2] && !words[3] && words[4] == 0x3f800000);
    int first[] = { -1, 0x7fc00001, 0x41000000 };
    int second[] = { 0, 42, -99 };
    int* borrowed = NiCollisionConvert_ConvertToSphereBV_Fast(2.5f, first);
    assert(borrowed == words && !memcmp(words + 1, first, sizeof(first)));
    assert(words[4] == 0x40200000);
    assert(borrowed == NiCollisionConvert_ConvertToSphereBV_Fast(-0.0f, second));
    assert(!memcmp(borrowed + 1, second, sizeof(second)) && unsigned(words[4]) == 0x80000000u);
    assert(!memcmp(words, &expected, sizeof(void*)));

    // End a separate instance's lifetime in place so the CRT still owns the global.
    alignas(FastSphere) unsigned char storage[sizeof(FastSphere)];
    auto* instance = new(storage) FastSphere;
    instance->~FastSphere();
    assert(!memcmp(words, &expected, sizeof(void*)));
}
''']), HEADERS, native_allocator=True)


if __name__ == '__main__':
    run()
