"""Win32 LoadedAreaBound factory, intrusive releases and non-owning body map."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_loaded_bound import HEADER, OWNER, OLD, UPDATE


def run():
    assert '#include "fnv_win32_loaded_bound.inl"' in source(OWNER)
    assert 'DAT_0104e130' not in source(OLD)
    for path in (UPDATE, 'src/fallout_shared/tes.cpp', 'src/fallout_shared/teswater.cpp'):
        assert 'FUN_00628da0' not in source(path)
    check('loaded_bound', r'''
#include <cassert>
#include <intrin.h>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "LoadedAreaBound.h"
#include "fnv_native_nirefobject.inl"
#include "fnv_win32_loaded_bound.inl"
#include "fnv_native_global_new.cpp"

static TESObjectCELL* expected;
static unsigned count;
struct Watch final : NiRefObject
{
    LoadedAreaBound* owner;
    unsigned index;
    Watch(LoadedAreaBound* b, unsigned i) : owner(b), index(i) {}
    ~Watch() override
    {
        assert(owner->cell == expected && index == count++);
        assert(owner->bodies.m_kItemCount.m_uiCount == 2);
    }
};

static void populate(LoadedAreaBound* b)
{
    count = 0;
    for (unsigned i = 0; i < 6; ++i)
        b->layers[i] = new Watch(b, i);
    auto& map = b->bodies;
    auto* key = reinterpret_cast<bhkRigidBody*>(0x1200);
    assert(map.KeyToHashIndex(key) == 0x1200 % 37);
    auto*& head = map.m_ppkHashTable[map.KeyToHashIndex(key)];
    for (unsigned n = 0; n < 2; ++n)
    {
        auto* item = map.NewItem();
        auto* borrowed = reinterpret_cast<bhkRigidBody*>(0x1200 + 37 * 4 * n);
        map.SetValue(item, borrowed, 0xfedc);
        assert(map.IsKeysEqual(item->m_key, borrowed) && item->m_val == 0xfedc);
        assert(map.IsKeysEqual(key, borrowed) == !n);
        item->m_pkNext = head;
        head = item;
        ++map.m_kItemCount.m_uiCount;
    }
    b->cell = reinterpret_cast<TESObjectCELL*>(0x4400);
}

int main()
{
    const auto before = NiRefObject::ms_lObjectCount;
    auto* b = FnvStartup::CreateLoadedAreaBound(20.0f, 600.0f, 1000.0f, 0.3f);
    assert(!b->cell && !b->GetRefCount() && b->bodies.m_uiHashSize == 37);
    assert(b->boundOffset == 20 && b->boundDepth == 600 &&
           b->sideWallHeightOffset == 1000 && b->velocityDampen == 0.3f);
    auto** heads = b->bodies.m_ppkHashTable;
    assert(heads && !b->bodies.m_kItemCount.m_uiCount);
    for (auto& layer : b->layers)
        assert(!layer.m_pObject);
    b->IncRefCount();
    populate(b);
    b->Clear();
    assert(count == 6 && !b->cell && !b->bodies.m_kItemCount.m_uiCount);
    assert(heads == b->bodies.m_ppkHashTable);
    for (unsigned i = 0; i < 37; ++i)
        assert(!heads[i]);
    b->Clear();
    auto* shared = new NiRefObject;
    shared->IncRefCount();
    b->layers[0] = shared;
    b->layers[5] = shared;
    assert(shared->GetRefCount() == 3);
    b->Clear();
    assert(shared->GetRefCount() == 1);
    shared->DecRefCount();
    populate(b);
    expected = b->cell;
    b->DecRefCount();
    assert(count == 6 && NiRefObject::ms_lObjectCount == before);
}
''', [HEADER, 'include/NiPointer.h', 'include/NiRefObject.h', 'include/NiTMapBase.h',
      'include/NiTMap.h', 'include/NiTMapItem.h'], native_allocator=True)


if __name__ == '__main__':
    run()
