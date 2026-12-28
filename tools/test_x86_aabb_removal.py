"""Win32: tree listener receiver, swap removal, owner displacement and node lookup."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_aabb_removal import TREE


def run():
    s = source(TREE)
    index = s[s.index('#include "fnv_win32_aabb_removal.h"'):s.index('struct FUN_00d08a90_class')]
    handler = s[s.index('class hkBroadPhaseD085'):s.index('struct PlaceTagD088')]
    node = s[s.index('#include "fnv_win32_aabb_index.h"'):s.index('extern "C" hkMemoryRouter& __cdecl hkMemoryRouter_getInstance();')]
    pool = source('src/staging/blk_00d80000_o2.cpp')
    stride = pool[pool.index('// @fnv 0x00d9a4d0'):pool.index('struct FnvCpu_FUN_00d9f6b0')]
    check('aabb_removal', r'''
#include <cassert>
#include <cstdint>
#include <cstddef>
#include "hkArrayBase.h"
template<class T> struct hkArray : hkArrayBase<T> {};
class hkpCollidable { public: char bytes[16]; signed char m_ownerOffset; char rest[0x67]; };
struct hkpWorldObject { char pad[16]; hkpCollidable m_kCollidable; void* m_treeData; };
struct hkpEntity : hkpWorldObject {};
''' + s[s.index('template <class T>\n__forceinline void hkArrayBase<T>::removeAt(int index)'):s.index('extern "C" void __cdecl Deallocate(void*);')] + index + handler + node + stride + r'''
static int calls;
static unsigned short last;
static hkBroadPhaseD085 tree;
void hkBroadPhaseD085::hkAabbTree_struct_hkAabbTreeData_hkAabbTreeAabb16_unsigned_short_remove(unsigned short id) {
    assert(this == &tree);
    ++calls;
    last = id;
}
int main() {
    hkHandlerD085 mgr{};
    hkpEntity a{}, b{};
    a.m_kCollidable.m_ownerOffset = b.m_kCollidable.m_ownerOffset = -16;
    a.m_treeData = (void*)0xabcd0017u;
    b.m_treeData = (void*)0xffffffffu;
    assert(hkpAabbTreeWorldManager_getNodeIdx(&a.m_kCollidable) == 23);
    hkpCollidable* pending[] = {&a.m_kCollidable,&b.m_kCollidable};
    mgr.tree = &tree;
    mgr.m_kCollidables.m_data = pending;
    mgr.m_kCollidables.m_iElementCount = 2;
    mgr.entities.entityRemoved(&a);
    assert(mgr.m_kCollidables.m_iElementCount == 2 && calls == 0);
    mgr.m_enabled = true;
    mgr.entities.entityDeleted(&a);
    assert(mgr.m_kCollidables.m_iElementCount == 1 && pending[0] == &b.m_kCollidable);
    mgr.phantoms.phantomRemoved(&b);
    assert(!mgr.m_kCollidables.m_iElementCount && !calls);
    mgr.entities.entityRemoved(&b);
    assert(!calls);
    mgr.phantoms.phantomRemoved(&a);
    assert(calls == 1 && last == 23);
    mgr.entities.entityRemoved(&a);
    mgr.entities.entityDeleted(&a);
    assert(calls == 3 && last == 23);
    struct Pool { char pad[0x1c]; FUN_00d9a4d0_Class nodes; } pool{};
    char storage[24*20];
    pool.nodes.unk00 = reinterpret_cast<int>(storage);
    FUN_00d08c70_class lookup{};
    lookup.tree = reinterpret_cast<char*>(&pool);
    assert(lookup.hkpAabbTreeWorldManager_getNode(&a.m_kCollidable) == storage + 23*20);
}
''')


if __name__ == '__main__':
    run()
