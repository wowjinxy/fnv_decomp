"""Exercise PC task map lookups, insertion and reclamation with real TLS and CAS."""
from test_x86_actor_stop import method, source
from test_x86_obstacle_queue import queue_support
from test_x86_pair_map import check
from x86_task_map import LOADER, MANAGER, INTERFACE, ALLOCATE, DISPOSE, TREE
from x86_task_map_reset import INCLUDE
from x86_reference_reset import LIBRARY
from x86_curve_owners import definition


def implementation():
    model, workers, interface, files = map(source, (LOADER, MANAGER, INTERFACE, 'tools/x64/fnv_native_queued_files.cpp'))
    tree = source(TREE)
    library, reset = map(source, (LIBRARY, DISPOSE))
    start = tree.index('struct FUN_00665e30_Class;')
    code = '\n'.join([
        queue_support('fnv_win32_task_map.h'),
        '#include "fnv_win32_reference_queue.h"',
        files[files.index('template<class T> BSTask<T>::BSTask()'):files.index('template class BSTask<__int64>;')],
        method(source(ALLOCATE), 'void* FnvTaskMap::Map::AllocateWorker('),
        tree[start:tree.index('void* __cdecl operator new(size_t);', start)],
        method(interface, 'bool FnvTaskMap::Map::Lookup('),
        method(workers, 'bool FnvTaskMap::Map::LookupUnlocked('),
        method(interface, 'bool FnvTaskMap::Worker::Get('),
        method(model, 'FnvTaskMap::Node::Node('),
        method(reset, 'bool FnvTaskMap::Map::Insert('),
        method(source(ALLOCATE), 'bool FnvTaskMap::Map::InsertAtBucket('),
        method(interface, 'bool FnvTaskMap::Worker::Insert('),
        method(workers, 'bool FnvTaskMap::Worker::InsertAtBucket('),
        method(source(ALLOCATE), 'bool FnvTaskMap::Map::RemoveKey('),
        method(reset, 'bool FnvTaskMap::Worker::RemoveKey('),
        method(model, 'bool FnvTaskMap::Worker::Mark('),
        method(model, 'bool FnvTaskMap::Worker::Unlink('),
        method(model, 'bool FnvTaskMap::Worker::RemoveKeyAtBucket('),
        method(model, 'bool FnvTaskMap::Map::RemoveValue('),
        method(model, 'bool FnvTaskMap::Worker::RemoveValue('),
        method(model, 'bool FnvTaskMap::Worker::FindValue('),
        method(workers, 'bool FnvTaskMap::Worker::First('),
        method(workers, 'bool FnvTaskMap::Worker::Next('),
        method(interface, 'bool FnvTaskMap::Map::Take('),
        method(model, 'bool FnvTaskMap::Worker::GetAtBucket('),
        method(model, 'bool FnvTaskMap::Worker::Find('),
        method(model, 'void FnvTaskMap::Worker::Clear('),
        method(model, 'void FnvTaskMap::Worker::Retire('),
        method(model, 'void FnvTaskMap::Worker::Scan('),
        method(workers, 'void FnvTaskMap::Map::DeleteNode('),
        method(workers, 'void FnvTaskMap::Worker::Drain('),
        method(source(DISPOSE), 'void* FnvTaskMap::Worker::Dispose('),
        INCLUDE,
        method(workers, 'unsigned int __cdecl _TlsAlloc()'),
        library[library.index('#include "fnv_win32_task_map_keys.inl"'):library.index('template<>\n// @fnv 0x0044B750')],
        method(reset, 'void FnvThreadInterface::Manager::DestroyMapEntries('),
        method(reset, 'void* FnvThreadInterface::Manager::DisposeMap('),
        method(reset, 'void FnvTaskMap::Map::RemoveAll('),
        definition(model, 'InterfacedClass::InterfacedClass()'),
        method(interface, 'InterfacedClass::~InterfacedClass()'),
        '#include "fnv_win32_task_map_lookup.inl"',
        workers[workers.index('// @fnv 0x0044d8f0'):workers.index('// @fnv 0x0044dd40')],
        library[library.index('template<>\n// @fnv 0x0044B750'):library.index('template<>\n// @fnv 0x0044C040')],
    ])
    return code, ('include/BSTask.h', 'include/RecursiveSpinLock.h',
                  'include/LockFreeMap.h', 'include/InterfacedClass.h', 'include/NiPointer.h')


def run():
    code, headers = implementation()
    check('task_map', code + '\n' + TEST, headers)


TEST = r'''
#include <initializer_list>
using namespace FnvTaskMap;
static int dropped, depth, scans, allocated;
AutoMemContext::AutoMemContext(MEM_CONTEXT n, bool track, const char* file, int line)
{
    assert(n == 6 && track);
    if (line == 0x18e) {
        assert(!strcmp(file, allocated == 0 ? R"(..\BSMain\ThreadSafeStructures.h)" :
                       R"(d:\_fallout3\platforms\common\code\bsmain\ThreadSafeStructures.h)"));
        ++allocated;
    } else {
        assert(file == kThreadSafeStructuresSourceFile);
        if (line == 0x362) ++scans;
        else assert(line == 20 || line == 0x42c || line == 0x187 || line == 912);
    }
    ++depth;
}
AutoMemContext::~AutoMemContext() { assert(depth > 0); --depth; }
struct Job final : FnvTaskReference::Task {
    Node* mark = nullptr;
    ~Job() override {
        assert(!BackgroundTask);
        if (mark) mark->next |= 1;
        ++dropped;
    }
    void Run() override { assert(false); }
    void Finish() override { assert(false); }
};
struct Jobs final : Map {
    unsigned deleted = 0;
    bool locked = false;
    void* CreateInterface(unsigned i) override { return AllocateWorker(i); }
    bool GetAt(unsigned k, Ptr& o) override { return Lookup(k, o); }
    bool GetAtAlt(unsigned k, Ptr& o) override { return LookupUnlocked(k, o); }
    unsigned Bucket(unsigned k) override {
        assert(lock.m_uiRecursionCount == unsigned(locked));
        return k % numBuckets;
    }
    void DeleteKey(unsigned k) override { deleted += k; }
    bool AtLeast(unsigned a, unsigned b) const override { return a >= b; }
    mutable Node* changed = nullptr;
    mutable Node* predecessor = nullptr;
    bool Equal(unsigned a, unsigned b) const override {
        if (changed) {
            changed->next = reinterpret_cast<unsigned>(predecessor);
            changed = nullptr;
            predecessor = nullptr;
        } else if (predecessor) {
            predecessor->next = buckets[b % numBuckets];
            buckets[b % numBuckets] = reinterpret_cast<unsigned>(predecessor);
            predecessor = nullptr;
        }
        return a == b;
    }
    void Slot03() override { assert(false); }
    void Slot04() override { assert(false); }
    void Slot05() override { assert(false); }
    void Slot06() override { assert(false); }
    void Slot07() override { assert(false); }
    Node* competitor = nullptr;
    unsigned copies = 0;
    unsigned CopyKey(unsigned k) override {
        assert(lock.m_uiRecursionCount == 1);
        ++copies;
        if (competitor) {
            assert(!buckets[k % numBuckets]);
            buckets[k % numBuckets] = reinterpret_cast<unsigned>(competitor);
            ++count;
            competitor = nullptr;
        }
        return k;
    }
    void IncrementCount() override { assert(lock.m_uiRecursionCount == 1); ++count; }
    void DecrementCount() override { assert(lock.m_uiRecursionCount == 1 && count); --count; }
    void CopyKeyDirect(unsigned key, unsigned& out) override { out = key; }
};
static Node* add(unsigned key, unsigned next)
{
    Node* node = new Node(key, Ptr{new Job});
    node->next = next;
    return node;
}
template<class K, class V> void typed(Jobs& jobs, Ptr& result)
{
    using M = LockFreeMap<K*, NiPointer<V>>;
    auto& map = reinterpret_cast<M&>(jobs);
    auto& slot = reinterpret_cast<NiPointer<V>&>(result);
    auto* worker = static_cast<Worker*>(map.M::AllocateInterface(1));
    assert(worker->map == &jobs && worker->hpPrevious == jobs.hazards + 5);
    worker->Dispose(1);
    jobs.locked = true;
    assert(map.M::GetAt(reinterpret_cast<K*>(7), slot));
    assert(!jobs.lock.m_uiRecursionCount);
    auto* task = result.p;
    jobs.locked = false;
    assert(map.M::GetAtAlt(reinterpret_cast<K*>(7), slot));
    assert(result.p == task && task->BackgroundTask == 2);
    jobs.locked = true;
    assert(!map.M::SetAtAlt(reinterpret_cast<K*>(7), slot, false));
    assert(map.M::SetAt(1, reinterpret_cast<K*>(7), slot, true));
    assert(!map.M::RemoveAt(reinterpret_cast<K*>(10)));
    assert(!jobs.lock.m_uiRecursionCount && !jobs.copies && task->BackgroundTask == 2);
    jobs.locked = false;
}
static void iteration()
{
    ReferenceTaskMap map(1, 5, 1);
    auto& core = reinterpret_cast<Map&>(map);
    Ptr out{};
    const int initial = dropped;
    for (unsigned key : {11u, 1u, 6u, 14u}) {
        Ptr temp{new Job};
        assert(core.Insert(key, temp, false));
    }
    Iterator it;
    it.flags = 0x80;
    unsigned key = 42;
    assert(!core.Take(it, key, out, false) && key == 42 && !out.p);
    assert(it.Started() && !it.Finished() && it.index == 1 && !it.key);
    for (unsigned expected : {1u, 6u, 11u, 14u}) {
        assert(core.Take(it, key, out, true) && key == expected && it.key == key);
        assert(it.index == expected % 5 && out.p && out.p->BackgroundTask == 1);
        assert(!core.lock.m_uiRecursionCount && !core.hazards[0] && !core.hazards[1] && !core.hazards[2]);
    }
    assert(!core.Take(it, key, out, true) && it.index == 5 && it.flags == 0x83);
    assert(!core.Take(it, key, out, true) && it.index == 5 && key == 14 && out.p);
    assert(!core.count && dropped == initial+3);
    out.Assign(nullptr);
    assert(dropped == initial+4);

    assert(core.Insert(2, Ptr{new Job}, false) && core.Insert(7, Ptr{new Job}, false));
    auto* w = FnvThreadInterface::Get<Worker>(&core);
    assert(w->First(2, key, out) && key == 2);
    assert(w->Next(2, key, out) && key == 7 && out.p->BackgroundTask == 2);
    assert(!w->Next(2, key, out) && key == 7 && out.p);
    out.Assign(nullptr);
    auto* marker = new Job;
    marker->mark = Worker::Decode(Worker::Decode(core.buckets[2])->next);
    out.Assign(marker);
    key = 2;
    assert(!w->Next(2, key, out) && key == 7 && !out.p && dropped == initial+6);
    assert(!core.hazards[0] && !core.hazards[1] && !core.hazards[2]);
}
template<class K, class V> void concrete()
{
    using M = LockFreeMap<K*, NiPointer<V>>;
    M map(2, 3, 1);
    const int baseline = dropped;
    Ptr task{}, other{}, empty{};
    task.Assign(new Job);
    other.Assign(new Job);
    auto& value = reinterpret_cast<NiPointer<V>&>(task);
    auto& different = reinterpret_cast<NiPointer<V>&>(other);
    auto& nullValue = reinterpret_cast<NiPointer<V>&>(empty);
    auto key = [](unsigned k) { return reinterpret_cast<K*>(k); };
    assert(map.SetAtAlt(key(4), different, false));
    assert(map.SetAtAlt(key(7), value, false));
    assert(map.SetAtAlt(key(8), value, false));
    assert(map.GetCount() == 3 && task.p->BackgroundTask == 3);
    assert(!map.Remove(0, value) && !map.RemoveAlt(nullValue));
    assert(map.RemoveAlt(value) && !map.kLock.m_uiRecursionCount);
    assert(!map.GetAt(key(7), different) && map.GetAtAlt(key(8), value));
    assert(task.p->BackgroundTask == 2 && other.p->BackgroundTask == 2);
    assert(map.Remove(2, value) && !map.RemoveAlt(value) && task.p->BackgroundTask == 1);
    assert(map.GetCount() == 3); // PC 009066D0 does not update this field
    assert(map.RemoveAt(key(4)) && map.GetCount() == 2 && other.p->BackgroundTask == 1);
    assert(map.SetAtAlt(key(2), nullValue, false) && map.RemoveAlt(nullValue));
    assert(map.SetAtAlt(key(3), different, false) && map.SetAtAlt(key(6), value, false));
    other.Assign(nullptr);
    auto& core = reinterpret_cast<Map&>(map);
    Worker::Decode(core.buckets[0])->next |= 1;
    assert(map.RemoveAlt(value) && !core.buckets[0] && dropped == baseline+1);
    assert(!core.hazards[0] && !core.hazards[1] && !core.hazards[2]);
    assert(task.p->BackgroundTask == 1 && !map.kLock.m_uiRecursionCount && !depth);
    task.Assign(nullptr);
    assert(dropped == baseline+2);
}
int main()
{
    TreeMapNode* treeSlots[6]{};
    FUN_00665e30_Class tree{0, treeSlots};
    auto* tw = tree.LockFreeMap_TESObjectREFR_BSTreeNode_AllocateInterface(1);
    assert(tw->map == &tree && tw->hpNext == treeSlots+3 && tw->hpPrevious == treeSlots+5);
    assert(!tw->current && !tw->next && !tw->previous && !tw->retired && !tw->retiredCount);
    delete tw;
    auto slot = TlsAlloc();
    assert(slot != TLS_OUT_OF_INDEXES);
    FnvThreadInterface::Entry entries[2]{};
    FnvThreadInterface::Manager manager{2, slot, entries, 0};
    Node* hazards[6]{};
    unsigned buckets[3]{};
    Jobs m;
    m.manager = &manager;
    m.numBuckets = 3;
    m.hazards = hazards;
    m.buckets = buckets;
    m.retireLimit = 1;
    auto* last = static_cast<Worker*>(m.AllocateWorker(1));
    assert(last->hpNext == hazards+3 && last->hpPrevious == hazards+5 && !last->retired);
    last->Dispose(1);
    Ptr result{};
    result.Assign(new Job);
    auto* old = static_cast<Job*>(result.p);
    assert(!m.GetAtAlt(1, result) && result.p == old);
    auto* b = add(7, 0);
    auto* a = add(4, reinterpret_cast<unsigned>(b));
    buckets[1] = reinterpret_cast<unsigned>(a);
    m.locked = true;
    assert(!m.GetAt(1, result) && result.p == old);
    assert(!m.GetAt(10, result) && result.p == old);
    assert(m.GetAt(7, result) && result.p == b->value.p);
    typed<TESObjectREFR, QueuedReference>(m, result);
    typed<AnimIdle, QueuedAnimIdle>(m, result);
    typed<Animation, QueuedReplacementKFList>(m, result);
    typed<TESObjectREFR, QueuedHelmet>(m, result);
    m.locked = true;
    assert(!hazards[0] && !hazards[1] && !hazards[2] && dropped == 1);
    auto* temp = new Job;
    temp->mark = a; // dropping the previous output marks this node during assignment
    result.Assign(temp);
    assert(!m.GetAt(4, result) && result.p == a->value.p && dropped == 2);
    assert(result.p->BackgroundTask == 2 && !m.lock.m_uiRecursionCount);
    auto* worker = static_cast<Worker*>(entries[0].value);
    assert(allocated == 7 && manager.claimed == 1 && worker->hpCurrent == hazards+1);
    hazards[5] = a;
    m.locked = false;
    assert(m.GetAtAlt(7, result) && result.p == b->value.p);
    assert(scans == 1 && worker->retired == a && !m.deleted && dropped == 3);
    assert(buckets[1] == reinterpret_cast<unsigned>(b));
    hazards[5] = nullptr;
    b->next = 1;
    assert(!m.GetAtAlt(7, result) && result.p && result.p->BackgroundTask == 1);
    assert(!buckets[1] && !hazards[0] && !hazards[1] && !hazards[2]);
    worker->Dispose(1);
    result.Assign(nullptr);
    assert(scans == 2 && dropped == 4 && m.deleted == 11 && !depth);
    assert(TlsFree(slot));
    m.manager = reinterpret_cast<FnvThreadInterface::Manager*>(new ReferenceTaskMap::Manager(2));
    auto* lastWorker = static_cast<Worker*>(m.AllocateWorker(1));
    m.manager->entries[1].value = lastWorker;
    m.retireLimit = 8;
    lastWorker->Retire(add(9, 0));
    buckets[1] = reinterpret_cast<unsigned>(add(1, reinterpret_cast<unsigned>(add(4, 0)) | 1)) | 1;
    buckets[2] = reinterpret_cast<unsigned>(add(2, 0));
    m.count = 3;
    m.RemoveAll(false);
    assert(m.manager && m.manager->capacity == 2 && !m.manager->claimed);
    assert(!buckets[1] && !buckets[2] && !m.count && !m.lock.m_uiRecursionCount);
    assert(m.hazards == hazards && m.buckets == buckets && scans == 3 && dropped == 8);
    assert(m.deleted == 27 && !depth);
    buckets[1] = reinterpret_cast<unsigned>(add(7, 0));
    assert(m.GetAtAlt(7, result));
    m.RemoveAll(true);
    assert(!m.manager && m.deleted == 34 && result.p->BackgroundTask == 1);
    m.RemoveAll(true);
    assert(!m.lock.m_uiRecursionCount && m.deleted == 34 && !depth);
    result.Assign(nullptr);
    assert(dropped == 9);

    m.manager = reinterpret_cast<FnvThreadInterface::Manager*>(new ReferenceTaskMap::Manager(2));
    m.locked = true;
    result.Assign(new Job);
    m.competitor = add(7, 0);
    assert(!m.Insert(7, result, false));
    assert(!m.competitor && m.count == 1 && m.copies == 1 && result.p->BackgroundTask == 1);
    assert(m.Insert(7, result, true) && dropped == 10 && result.p->BackgroundTask == 2);
    assert(m.Insert(4, result, false) && m.Insert(10, result, false));
    assert(m.InsertAtBucket(0, 1, result, false)); // explicit bucket, not hash(1)
    m.competitor = add(5, 0);
    assert(m.Insert(2, result, false)); // retries with a new successor and the same retained node
    assert(m.count == 6 && m.copies == 5 && result.p->BackgroundTask == 6);
    auto* head = Worker::Decode(buckets[1]);
    assert(head->key == 4 && Worker::Decode(head->next)->key == 7);
    assert(Worker::Decode(Worker::Decode(head->next)->next)->key == 10);
    assert(Worker::Decode(buckets[0])->key == 1 && Worker::Decode(buckets[2])->key == 2);
    assert(Worker::Decode(Worker::Decode(buckets[2])->next)->key == 5);
    assert(!hazards[0] && !hazards[1] && !hazards[2] && !m.lock.m_uiRecursionCount && !depth);
    assert(m.RemoveKey(7) && m.count == 5 && result.p->BackgroundTask == 5);
    assert(!m.RemoveKey(7) && m.count == 5 && result.p->BackgroundTask == 5);
    assert(Worker::Decode(head->next)->key == 10);
    assert(m.RemoveKey(10) && !head->next && m.count == 4);
    assert(m.RemoveKey(4) && !buckets[1] && m.count == 3);
    assert(!hazards[0] && !hazards[1] && !hazards[2] && !m.lock.m_uiRecursionCount);
    result.Assign(nullptr);
    m.RemoveAll(true);
    assert(m.deleted == 63 && dropped == 12 && !m.count && !depth);

    m.manager = reinterpret_cast<FnvThreadInterface::Manager*>(new ReferenceTaskMap::Manager(2));
    m.changed = add(7, 0);
    buckets[1] = reinterpret_cast<unsigned>(m.changed);
    m.predecessor = add(10, 0);
    m.count = 2;
    assert(m.RemoveKey(7) && m.count == 1 && dropped == 13);
    assert(Worker::Decode(buckets[1])->key == 10);
    m.predecessor = add(4, 0);
    ++m.count;
    assert(m.RemoveKey(10) && m.count == 1 && dropped == 14);
    assert(Worker::Decode(buckets[1])->key == 4 && !Worker::Decode(buckets[1])->next);
    m.RemoveAll(true);
    assert(dropped == 15 && m.deleted == 84 && !m.count && !depth);
    concrete<TESObjectREFR, QueuedReference>();
    concrete<AnimIdle, QueuedAnimIdle>();
    concrete<Animation, QueuedReplacementKFList>();
    concrete<TESObjectREFR, QueuedHelmet>();
    {
        Job* first = new Job;
        Job* second = new Job;
        NiPointer<QueuedHelmet> a(reinterpret_cast<QueuedHelmet*>(first));
        NiPointer<QueuedHelmet> b(reinterpret_cast<QueuedHelmet*>(second));
        NiPointer<QueuedHelmet> out(nullptr);
        out = a;
        out = a;
        assert(first->BackgroundTask == 2);
        a = b;
        assert(first->BackgroundTask == 1 && second->BackgroundTask == 2);
    }
    assert(dropped == 25 && !depth);
    iteration();
    assert(dropped == 32 && !depth);
}
'''


if __name__ == '__main__':
    run()
