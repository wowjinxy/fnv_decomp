"""Win32 queued package actors and change records: exercise production map methods."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_save_maps import SAVE


def run():
    text = source(SAVE)
    start = text.index('using QueuedActorMap =')
    queue = text[start:text.index('// @fnv 0x0084a620', start)]
    assert text.count('::TESForm_GetFormByNumericID(') == 7
    assert text.count('->GetFormType()') >= 12
    # Test only the operations used by the save unit. Table storage belongs
    # to the fixture, not to the scalar DFALL allocator.
    storage = source('include/NiTMapStorage.inl')
    ops = '\n'.join('template <class A, class K, class V>\n' + method(storage, signature)
                    for signature in ('void NiTMapBase<A, K, V>::SetAt(',
                                      'bool NiTMapBase<A, K, V>::RemoveAt(',
                                      'void NiTMapBase<A, K, V>::RemoveAll('))
    check('save_maps', '\n'.join((FIXTURE, ops, queue, TEST)),
          headers=('include/NiTMapIteration.inl',))


FIXTURE = r'''
#include <cassert>
#include <cstddef>
#include <new>
#include "NiTPointerMap.h"
#include "NiTMapIteration.inl"

struct Actor {
    bool running;
    unsigned updates;
    bool GetProcess() { return running; }
    void Actor_InitPackageLocations(bool force) { assert(force); ++updates; }
};
struct FormChangeRecord { int tag; };
struct BGSSaveLoadGame {
    char prior[0x34];
    alignas(4) unsigned char QueuedInitPackageLocationsActorMap[16];
    unsigned sentinel;
    void ClearFormChanges();
};
static unsigned allocs, clears, frees;
static void* clearing;

template<class A, class K, class V>
NiTMapBase<A,K,V>::NiTMapBase(unsigned count) : m_uiHashSize(count),
    m_ppkHashTable(new EntryType*[count]()) { m_kItemCount.m_uiCount = 0; }
template<class A, class K, class V>
NiTMapBase<A,K,V>::~NiTMapBase() { assert(!m_kItemCount.m_uiCount); delete[] m_ppkHashTable; }
template<class A, class K, class V>
unsigned NiTMapBase<A,K,V>::KeyToHashIndex(K key) const { return key % m_uiHashSize; }
template<class A, class K, class V>
bool NiTMapBase<A,K,V>::IsKeysEqual(K a, K b) const { return a == b; }
template<class A, class K, class V>
void NiTMapBase<A,K,V>::SetValue(EntryType* n, K k, V v) { n->m_key = k; n->m_val = v; }
template<class A, class K, class V>
void NiTMapBase<A,K,V>::ClearValue(EntryType* n) {
    for (auto* e = m_ppkHashTable[KeyToHashIndex(n->m_key)]; e; e = e->m_pkNext) assert(n != e);
    assert(!clearing); clearing = n; ++clears;
}
template<class K, class V>
NiTPointerMap<K,V>::NiTPointerMap(unsigned count)
    : NiTMapBase<NiTPointerAllocator<unsigned>,K,V>(count) {}
template<class K, class V> NiTPointerMap<K,V>::~NiTPointerMap() {}
template<class K, class V>
NiTMapItem<K,V>* NiTPointerMap<K,V>::NewItem() { ++allocs; return new NiTMapItem<K,V>; }
template<class K, class V>
void NiTPointerMap<K,V>::DeleteItem(NiTMapItem<K,V>* n) {
    assert(clearing == n); clearing = nullptr; ++frees; delete n;
}
'''

TEST = r'''
int main() {
    BGSSaveLoadGame save{};
    save.sentinel = 0xabcddcba;
    auto* q = ::new (save.QueuedInitPackageLocationsActorMap) QueuedActorMap(7);
    save.ClearFormChanges();
    Actor a{true}, b{false}, c{true};
    q->SetAt(2,&a); q->SetAt(9,&b); q->SetAt(6,&c);
    save.ClearFormChanges();
    save.ClearFormChanges();
    assert(a.updates == 1 && !b.updates && c.updates == 1);
    assert(!q->GetFirstPos() && save.sentinel == 0xabcddcba);
    q->~QueuedActorMap();
    NiTPointerMap<unsigned, FormChangeRecord*> changes(7);
    FormChangeRecord records[3]{{2}, {9}, {6}};
    changes.SetAt(2, &records[2]);
    changes.SetAt(9, &records[1]);
    changes.SetAt(2, &records[0]);
    changes.SetAt(6, &records[2]);
    unsigned order[] = {9,2,6}, count = 0;
    for (void* pos = changes.GetFirstPos(); pos;) {
        unsigned id = 0; FormChangeRecord* record = nullptr;
        changes.GetNext(pos, id, record);
        assert(count < 3 && id == order[count++] && record->tag == id);
    }
    assert(count == 3 && changes.RemoveAt(2) && !changes.RemoveAt(2));
    assert(changes.RemoveAt(9));
    changes.RemoveAll();
    assert(allocs == 6 && clears == allocs && frees == allocs && !clearing);
}
'''


if __name__ == '__main__':
    run()
