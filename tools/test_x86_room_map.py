"""Exercise the PC accumulator's two room operations with the real node pool."""
from test_x86_actor_stop import source
from test_x86_pair_map import check


def run():
    text = source('src/bsshader/bsshaderaccumulator.cpp')
    header = source('include/BSShaderAccumulator.h')
    assert 'bool vf9c(unsigned object) override;' in header
    assert 'void vfa0() override;' in header
    destroy = text.index('#include "fnv_win32_shader_map.h"')
    create = text.index('template <>\ninline NiTMapBase<NiTPointerAllocator<unsigned int>, NiAVObject*, bool>::NiTMapBase(')
    check('room_map', '\n'.join([
        PRELUDE, text[destroy:text.index('// End accumulator room-map destruction.', destroy)],
        text[create:text.index('#include "fnv_win32_accumulator_lifetime.inl"', create)], TEST,
    ]))


PRELUDE = r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cassert>
#include <thread>
#include <atomic>
#include "fnv_native_pointer_pool.inl"
#include "NiTPointerMap.h"
#include "NiCriticalSection.h"
class NiAVObject {};
using Room = NiTPointerMap<NiAVObject*, bool>;
// Only the two actual fields used by these methods; do not emulate other
// accumulator services, its constructor, or rendering.
struct BSShaderAccumulator {
    unsigned char unused[0x1b4];
    Room kRoomSharedMap;
    unsigned char gap[0x3c];
    NiCriticalSection BSCPSharedCrit;
    bool vf9c(unsigned);
    void vfa0();
};
static unsigned allocated, freed;
void* _NiMalloc_00aa1070(unsigned bytes) {
    assert(bytes == 37 * sizeof(void*));
    ++allocated;
    void* data = malloc(bytes);
    memset(data, 0xcc, bytes);
    return data;
}
void _NiFree_00aa10f0(void* data) {
    assert(data && freed < allocated);
    ++freed;
    free(data);
}
'''


TEST = r'''
int main() {
    {
        BSShaderAccumulator owner;
        auto& m = owner.kRoomSharedMap;
        auto* lock = reinterpret_cast<CRITICAL_SECTION*>(&owner.BSCPSharedCrit);
        InitializeCriticalSection(lock);
        owner.BSCPSharedCrit.m_uiLockCount = 0xabcd;
        assert(m.m_uiHashSize == 37 && !m.m_kItemCount.m_uiCount);
        for (unsigned i = 0; i < 37; ++i) assert(!m.m_ppkHashTable[i]);
        NiAVObject keys[38];
        const unsigned k = reinterpret_cast<unsigned>(&keys[0]);
        const unsigned j = reinterpret_cast<unsigned>(&keys[37]);
        assert(m.KeyToHashIndex(keys) == k % 37 && k % 37 == j % 37);
        assert(owner.vf9c(k) && !owner.vf9c(k) && owner.vf9c(j));
        auto* head = m.m_ppkHashTable[k % 37];
        auto* first = head->m_pkNext;
        assert(head->m_key == keys + 37 && head->m_val);
        assert(first->m_key == keys && first->m_val && !first->m_pkNext);
        m.SetAt(keys, false);
        bool value = true;
        assert(!owner.vf9c(k) && m.GetAt(keys, value) && !value);
        assert(m.m_kItemCount.m_uiCount == 2);
        owner.vfa0();
        assert(!m.m_kItemCount.m_uiCount && !m.m_ppkHashTable[k % 37]);
        assert(FormPointerPool().free == reinterpret_cast<PointerPool::Link*>(first));
        assert(!reinterpret_cast<unsigned char*>(first)[8]);
        owner.vfa0();
        std::atomic<unsigned> added{0};
        auto save = [&]() { if (owner.vf9c(k)) ++added; };
        std::thread a(save), b(save);
        a.join();
        b.join();
        assert(added == 1 && m.m_kItemCount.m_uiCount == 1);
        assert(m.m_ppkHashTable[k % 37] == first);
        assert(!lock->RecursionCount && owner.BSCPSharedCrit.m_uiLockCount == 0xabcd);
        DeleteCriticalSection(lock);
    }
    assert(allocated == 1 && freed == 1);
}
'''


if __name__ == '__main__':
    run()
