"""Verify the Win32 cell effect handoff with controlled collector queues."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_cell_effects import AI, LISTS, GARBAGE, effect_list


def run():
    lists, ai = source(LISTS), source(AI)
    routines = '\n'.join((
        lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):
              lists.index('// Initializes m_item from item')],
        effect_list(),
        method(source(GARBAGE), 'void GarbageCollector::Add(BSTempEffect*'),
        method(ai, 'void ProcessLists::RemoveTempEffectsForCell('),
        method(ai, 'void ProcessLists::ProcessLists_RemoveReference('),
    ))
    check('cell_effects', r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "BSSimpleList.h"

struct TESObjectCELL {};
struct BSTempEffect {
    TESObjectCELL* pCell;
    int refs = 0, released = 0;
    void IncRefCount() { assert(!released); ++refs; }
    void DecRefCount() { assert(refs > 0); if (!--refs) ++released; }
};
static int depth;
struct TwoPointerRecord {
    TwoPointerRecord(int tag, const char* label) {
        assert(tag == 0x10 && !strcmp(label, "GarbageCollector::Add(BSTempEffect)"));
        assert(!depth);
        ++depth;
    }
    ~TwoPointerRecord() { --depth; }
};
thread_local bool DAT_tlsFlag;
struct Queue {
    NiPointer<BSTempEffect> items[8];
    int count = 0;
    void Add(const NiPointer<BSTempEffect>& item) {
        BSTempEffect* p = item;
        assert(depth == 1 && !p->pCell && p->refs == 2 && count < 8);
        items[count++] = item;
    }
    void clear() {
        while (count) items[--count] = nullptr;
    }
} g_011de828, g_011de858;
struct GarbageCollector { static void Add(BSTempEffect*); };
struct MobileObject {};
struct ProcessLists {
    struct MobileList {
        MobileObject* object = nullptr;
        int level = -1;
        void RemoveActor(MobileObject* p, int i) { object = p; level = i; }
    } m_kMobileObjectProcessList;
    BSSimpleList<NiPointer<BSTempEffect>> m_kTemporaryEffectList, m_kTemporaryEffectList2;
    void RemoveTempEffectsForCell(TESObjectCELL*);
    void ProcessLists_RemoveReference(MobileObject*, int);
};
''' + routines + r'''
int main() {
    for (int flag = 0; flag < 2; ++flag) {
        DAT_tlsFlag = flag != 0;
        Queue& q = flag ? g_011de828 : g_011de858;
        Queue& other = flag ? g_011de858 : g_011de828;
        TESObjectCELL a, b;
        BSTempEffect effects[] = {{&a},{&a},{&b},{&a},{&a},{&b},{&a},{&a}};
        ProcessLists state;
        MobileObject actor;
        state.ProcessLists_RemoveReference(&actor, 3);
        assert(state.m_kMobileObjectProcessList.object == &actor);
        assert(state.m_kMobileObjectProcessList.level == 3);
        state.RemoveTempEffectsForCell(&a);
        assert(!depth && !q.count && !other.count);
        auto& first = state.m_kTemporaryEffectList;
        auto& second = state.m_kTemporaryEffectList2;
        auto* node = &first;
        for (int i = 0; i < 7; ++i) {
            if (i) node = node->m_pkNext = new TempEffectList;
            node->m_item = effects + i;
        }
        second.m_item = effects + 7;
        state.RemoveTempEffectsForCell(&a);
        state.RemoveTempEffectsForCell(&a);
        assert(!depth && !other.count && q.count == 6 && second.IsEmpty());
        assert(first.GetItem() == effects + 2 && first.GetNext()->GetItem() == effects + 5);
        assert(!first.GetNext()->GetNext());
        assert(effects[2].pCell == &b && effects[5].pCell == &b);
        for (auto& e : effects) assert(e.refs == 1 && !e.released);
        state.RemoveTempEffectsForCell(&b);
        assert(first.IsEmpty() && !depth && !other.count && q.count == 8);
        const int order[] = {0,1,3,4,6,7,2,5};
        for (int j = 0; j < 8; ++j) assert(q.items[j] == effects + order[j]);
        q.clear();
        for (auto& e : effects) assert(!e.refs && e.released == 1);
    }
}
''', headers=('include/NiPointer.h', 'include/BSSimpleList.h'))


if __name__ == '__main__':
    run()
