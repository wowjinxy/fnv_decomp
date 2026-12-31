"""Win32 production clone-state initialization, policy snapshot and release order."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_clone_process import BIPED, DEFAULTS, HEADER, VIEWS, OBJECT, SHAPE


def run():
    unit = source(BIPED)
    startup = source(DEFAULTS)
    write = startup[startup.index('int DAT_011f4300 = 0;'):startup.index('\n}', startup.index('void __cdecl NiObjectNET_SetCopyType(')) + 2]
    policy = unit[unit.index('// @fnv 0x004ad1b0'):unit.index('extern ::NiFixedString* DAT_011c61e8;')]
    maps = unit[unit.index('static_assert(sizeof(NiTPointerMap<NiObject*'):unit.index('void __fastcall Bipedanim_ForwardCall_004ad270')]
    derived = unit[unit.index('namespace fnv_004ad050 {'):unit.index('struct BipedLoadAccess : BipedAnim')]
    for path, (_, _, view) in VIEWS.items():
        assert view + ' : public FnvCloneMaps' in source(path)
    assert 'kCloning.Release();' in source(OBJECT)
    assert 'CloneProcess : FnvCloneMaps' in source(SHAPE)

    check('clone_process', '\n'.join([HEADER, r'''
#include <cassert>
#include <new>
#include <cstring>
#include <type_traits>

static int events[12], used;
// Record the two distinct downstream map specializations independently.
template<class K, class V> class NiTPointerMap
{
  public:
    static constexpr int tag = std::is_same<V, NiObject*>::value ? 1 : 2;
    unsigned int capacity, unused[2];
    explicit NiTPointerMap(unsigned int n) : capacity(n) { events[used++] = tag; }
    virtual ~NiTPointerMap() { events[used++] = -tag; }
};
''', policy, maps, derived, r'''
#include <initializer_list>
int main()
{
    assert(NiObjectNET_GetDefaultCopyType() == 0);
    for (unsigned n : {0u, 1u, 257u}) {
        used = 0;
        alignas(FnvCloneMaps) unsigned char bytes[20];
        memset(bytes, 0xA5, sizeof bytes);
        NiObjectNET_SetCopyType(1);
        auto pair = new (bytes) FnvCloneMaps(n);
        assert(pair->m_pCloneMap->capacity == n && pair->m_pProcessMap->capacity == n);
        assert(pair->m_cAppendChar == '$');
        NiObjectNET_SetCopyType(2);
        assert(pair->m_eCloneCopyMode == 1);
        pair->~FnvCloneMaps();
        for (int i=13; i<20; ++i) assert(bytes[i] == 0xA5);
        assert(used == 4 && events[0] == 1 && events[1] == 2 && events[2] == -1 && events[3] == -2);
    }
    {
        fnv_004ad050::FUN_004ad050 scaled(-0.75f);
        assert(scaled.m_pCloneMap->capacity == 257 && scaled.m_pProcessMap->capacity == 257);
        assert(scaled.m_eCloneCopyMode == 2 && scaled.m_cAppendChar == '$');
        assert(scaled.x == -0.75f && scaled.y == scaled.x && scaled.z == scaled.x);
        scaled.SetScale(1);
        assert(scaled.z == 1 && scaled.m_eCloneCopyMode == 2 && scaled.m_cAppendChar == '$');
    }
    assert(used == 8 && events[6] == -1 && events[7] == -2);
    FnvCloneState empty{};
    empty.Release();
    assert(used == 8);
}
''']), companions=(HEADER + write,))


if __name__ == '__main__':
    run()
