#include <cassert>
#include <initializer_list>
#include <new>
#include <cstring>
#include <intrin.h>
#include <fnv_win32_monitor_slot.h>
#include <fnv_win32_hk_constraint_ops.h>
#include <fnv_win32_hk_fill.h>
#include <fnv_win32_hk_copy.h>
#include <fnv_win32_hk_runtime_storage.h>
#include <fnv_native_havok_memory.h>
#include <fnv_native_allocator.h>
#include <fnv_native_havok_system.h>
#include <fnv_native_havok_base.h>
#include <fnv_win32_hk_cpu_pool.h>
#include <hkMemoryRouter.h>
#include <hkpWorld.h>
#include <hkpSimulationIsland.h>
#include <hkpConstraintInstance.h>
#include <hkMonitorStream.h>
using DWORD = unsigned long;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
#include <callbacks.inl>
#include <fnv_win32_hk_constraint_info.inl>

static hkpConstraintInstance* expected;
static int order;
struct Listener {
    virtual void unused() { assert(false); }
    virtual void added(void* c) { assert(c == expected); order = order * 10 + id; }
    virtual void removed(hkpConstraintInstance* c) { assert(c == expected); order = order * 10 + id + 2; }
    int id;
};

static void checkInsert(bhkMemoryAllocator& heap)
{
    using namespace fnv_00d27ac0;
    ConstraintInternal borrowed[2]{}, extra[5]{};
    borrowed[0].unk24 = 1;
    borrowed[1].unk24 = 4;
    for (int i = 0; i < 5; ++i) extra[i].unk24 = 2 + i;
    InternalArray array{borrowed, 2, 0xc002};
    array.hkSmallArray_hkConstraintInternal_insertAt(1, extra);
    assert(array.size == 3 && array.capacity == 0x4004 && array.data != borrowed);
    assert(borrowed[0].unk24 == 1 && borrowed[1].unk24 == 4);
    auto* first = array.data;
    array.hkSmallArray_hkConstraintInternal_insertAt(2, extra + 1);
    assert(array.size == 4 && array.data == first);
    for (int i = 0; i < 4; ++i) assert(array.data[i].unk24 == i + 1);
    array.Insert(0, extra, 5);
    assert(array.size == 9 && array.capacity == 0x4009);
    for (int i = 0; i < 9; ++i)
        assert(array.data[i].unk24 == (i < 5 ? i + 2 : i - 4));
    heap.blockFree(array.data, 9 * sizeof(*array.data));
    InternalArray empty{nullptr, 0, 0x8000};
    empty.Insert(0, extra, 1);
    assert(empty.size == 1 && empty.capacity == 1 && empty.data->unk24 == 2);
    heap.blockFree(empty.data, sizeof(*empty.data));
}

static void checkRemoval(bool useRuntime)
{
    alignas(hkpConstraintInstance) unsigned char objects[3][sizeof(hkpConstraintInstance)]{};
    S_00d27820_Node master{}, slave{};
    S_00d27820_Node* slots[3]{};
    S_00d27820_Rec records[3]{};
    S_00d27820_A owner{};
    owner.cnt = 3;
    owner.flags = 0xfe;
    char bytes[64];
    for (int i = 0; i < 64; ++i) bytes[i] = char(i);
    master.unkac = records;
    master.unkb0 = 3;
    master.buf = {bytes, 48};
    slave.arr = {slots, 3};
    for (int i = 0; i < 3; ++i) {
        auto* c = reinterpret_cast<hkpConstraintInstance*>(objects[i]);
        slots[i] = reinterpret_cast<S_00d27820_Node*>(c);
        c->m_memSizeAndFlags = sizeof(*c);
        c->m_referenceCount = 2;
        c->m_owner = reinterpret_cast<hkpConstraintOwner*>(&owner);
        c->m_internal = reinterpret_cast<ConstraintRuntimeInfo*>(&records[i]);
        records[i].constraint = c;
        records[i].bodies[0] = &master;
        records[i].bodies[1] = &slave;
        records[i].slot = i;
        records[i].runtime = useRuntime || i ? bytes + 16 * i : nullptr;
        records[i].sz = 16;
    }
    auto* removed = records[0].constraint;
    hkpWorldConstraintUtil_removeConstraint(removed);
    assert(!removed->m_internal && !removed->m_owner && removed->m_referenceCount == 1);
    assert(owner.cnt == 2 && owner.flags == 0xfd && master.unkb0 == 2);
    assert(slave.arr.count == 2 && slots[0] == slots[2] && records[1].slot == 0);
    const int delta = useRuntime ? 16 : 0;
    assert(master.buf.size == 48 - delta);
    for (int i = 0; i < 64; ++i)
        assert(bytes[i] == (i < 32 ? i + delta : i));
    for (int i = 0; i < 2; ++i) {
        assert(records[i].constraint->m_internal == reinterpret_cast<ConstraintRuntimeInfo*>(&records[i]));
        assert(records[i].runtime == bytes + 16 * (i + 1) - delta);
    }
}

static void checkRefill(int start, int count)
{
    char data[1536], before[1536];
    for (int i = 0; i < sizeof(data); ++i) before[i] = data[i] = char(i % 251);
    BufferedReaderBuffer reader{};
    reader.m_buf = data;
    reader.m_markPos = start;
    reader.m_markLimit = count;
    reader.m_readPos = start + count;
    reader.CompactBuffer();
    int end = (count + 511) & ~511;
    assert(reader.m_readPos == end && reader.m_bufferedBytes == end);
    assert(reader.m_markPos == end - count);
    for (int i = 0; i < sizeof(data); ++i)
        assert(data[i] == before[i >= end - count && i < end ? start + i - (end - count) : i]);
}

static void checkTotals(hkpSimulationIsland* island, hkpConstraintInstance* c)
{
    const hkpConstraintInfo delta{80, 48, 3, 6};
    island->addConstraintInfo(c, delta);
    assert(!island->m_iMaxSchemaSize && !island->m_iSchemaByteSize);
    assert(!island->m_iSolverResultCount && !island->m_iSolverElementTemporaryCount);
    fnv_00d27ac0::ConstraintInternal record{};
    c->m_internal = reinterpret_cast<ConstraintRuntimeInfo*>(&record);
    record.priority = 0xab;
    record.masterIndex = 0xcd;
    island->addConstraintInfo(c, delta);
    assert(island->m_iMaxSchemaSize == 80);
    island->addConstraintInfo(c, delta);
    assert(island->m_iMaxSchemaSize == 96 && record.unk14 == 96);
    assert(record.unk16 == 6 && record.unk18 == 12);
    island->addConstraintInfo(c, {0, 65500, 65535, 65535});
    assert(record.unk14 == 60 && record.unk16 == 5 && record.unk18 == 11);
    assert(island->m_iMaxSchemaSize == 65500 && island->m_iSchemaByteSize == 65596);
    assert(island->m_iSolverResultCount == 65541 && island->m_iSolverElementTemporaryCount == 65547);
    island->addConstraintInfo(c, delta);
    assert(island->m_iMaxSchemaSize == 65500 && !island->unk1C);
    assert(record.priority == 0xab && record.masterIndex == 0xcd);
    c->m_internal = nullptr;
}

struct ModifierHeap : bhkMemoryAllocator {
    void* pending = nullptr;
    int releases = 0;
    void blockFree(void* p, int size) override {
        assert(p == pending && size == 32);
        pending = nullptr;
        ++releases;
        bhkMemoryAllocator::blockFree(p, size);
    }
    hkpModifierConstraintAtom* make(int type, hkpModifierConstraintAtom* next, int bytes) {
        auto* m = new (blockAlloc(32)) hkpModifierConstraintAtom{};
        m->m_type = type;
        m->m_usModifierAtomSize = 32;
        m->m_pChildAtom = next;
        m->m_iChildSize = bytes;
        return m;
    }
};

static void checkModifiers(hkMemoryRouter& router)
{
    ModifierHeap heap;
    auto* previous = &router.heap();
    router.setHeap(&heap);
    hkpConstraintOwner owner;
    alignas(hkpConstraintInstance) unsigned char bytes[sizeof(hkpConstraintInstance)]{};
    auto* c = reinterpret_cast<hkpConstraintInstance*>(bytes);
    alignas(hkpEntity) unsigned char entities[2][sizeof(hkpEntity)]{};
    for (int i = 0; i < 2; ++i) c->m_entities[i] = reinterpret_cast<hkpEntity*>(entities[i]);
    hkpModifierConstraintAtom leaf{};
    leaf.m_type = 5;
    assert(!hkpWorldConstraintUtil_findLastModifier(c));
    auto* b = heap.make(0x1a, &leaf, 8);
    auto* a = heap.make(0x18, b, 32);
    c->m_constraintModifiers = a;
    assert(hkpWorldConstraintUtil_findLastModifier(c) == b);
    struct { hkpConstraintInfo info; int guard; } output{{400, 0, 9, 11}, 0x76543210};
    unsigned char flags = 0x80;
    assert(!hkpModifierConstraintAtom_addAllModifierDataToConstraintInfo(a, output.info, flags));
    assert(flags == 0x85 && output.info.m_iSchemaByteSize == 160);
    hkpIgnoreModifierConstraintAtom ignore{};
    ignore.m_type = 0x1b;
    ignore.m_pChildAtom = a;
    ignore.m_iChildSize = 32;
    assert(!ignore.addModifierDataToConstraintInfo(output.info, flags));
    assert(output.info.m_iMaxSchemaSize == 400 && output.info.m_iSchemaByteSize == 0);
    assert(output.info.m_iSolverResultCount == 6 && output.info.m_iSolverElementTemporaryCount == 8);
    for (int type : {1, 22}) {
        leaf.m_type = type;
        ignore.addModifierDataToConstraintInfo(output.info, flags);
        assert(!output.info.m_iSchemaByteSize && output.info.m_iSolverResultCount == 6);
    }
    assert(output.guard == 0x76543210 && flags == 0x85);
    fnv_00d27ac0::ConstraintInternal record{};
    record.constraint = c;
    c->m_internal = reinterpret_cast<ConstraintRuntimeInfo*>(&record);
    record.atoms = reinterpret_cast<hkpConstraintAtom*>(a);
    record.atomSize = 32;
    owner.m_iSchemaByteSize = record.unk14 = 160;
    owner.m_iMaxSchemaSize = 240;
    owner.m_iSolverResultCount = owner.m_iSolverElementTemporaryCount = 0;
    hkpWorldConstraintUtil_removeAndDeleteModifier(c, &owner, 0x19);
    assert(!heap.releases && a->m_pChildAtom == b);
    heap.pending = b;
    hkpWorldConstraintUtil_removeAndDeleteModifier(c, &owner, 0x1a);
    assert(a->m_iChildSize == 8 && a->m_pChildAtom == &leaf && heap.releases == 1);
    assert(hkpWorldConstraintUtil_findLastModifier(c) == a && record.atomSize == 32);
    assert(owner.m_iSchemaByteSize == 80 && record.unk14 == 80);
    c->m_entities[1]->m_responseModifierFlags = 1;
    heap.pending = a;
    hkpWorldConstraintUtil_removeAndDeleteModifier(c, &owner, 0x18);
    assert(!c->m_constraintModifiers && record.atoms == reinterpret_cast<hkpConstraintAtom*>(&leaf));
    assert(record.atomSize == 8 && heap.releases == 2);
    assert(owner.m_iSchemaByteSize == 80 && record.unk14 == 80 && owner.m_iMaxSchemaSize == 240);
    c->m_internal = nullptr;
    heap.pending = c->m_constraintModifiers = heap.make(0x1c, &leaf, 8);
    hkpWorldConstraintUtil_removeAndDeleteModifier(c, &owner, 0x1c);
    assert(!c->m_constraintModifiers && heap.releases == 3 && owner.m_iSchemaByteSize == 80);
    router.setHeap(previous);
}

static void checkJobGrowth(bhkMemoryAllocator& heap, int start, int count, int minimum)
{
    hkQueue128 queue{};
    queue.hkQueue_struct_hkJobQueue_JobQueueEntry_setCapacity(4);
    auto* original = queue.m_data;
    assert(original && queue.m_pRayCursor == 4);
    queue.m_pFirstNode = start;
    queue.m_pTail = (start + count) % 4;
    queue.m_iNodeCount = count;
    for (int i = 0; i < 4; ++i)
        std::memset(&original[i], 40 + i, 128);
    queue.hkQueue_struct_hkJobQueue_JobQueueEntry_setCapacity(4);
    assert(queue.m_data == original && queue.m_pFirstNode == start);
    queue.hkQueue_struct_hkJobQueue_JobQueueEntry_setCapacity(minimum);
    assert(queue.m_pRayCursor == (minimum > 8 ? minimum : 8));
    assert(queue.m_pFirstNode == 0 && queue.m_pTail == count && queue.m_iNodeCount == count);
    for (int i = 0; i < count; ++i) {
        const auto* bytes = reinterpret_cast<const unsigned char*>(&queue.m_data[i]);
        for (int j = 0; j < 128; ++j)
            assert(bytes[j] == 40 + (start + i) % 4);
    }
    heap.blockFree(queue.m_data, queue.m_pRayCursor * 128);
}

static void checkEnqueue(bhkMemoryAllocator& heap, bool front)
{
    hkQueue128 queue{};
    for (int i = 0; i < 9; ++i) {
        S_00d05020_Job job;
        std::memset(&job, i + 1, sizeof(job));
        if (front) queue.enqueueInFront(job);
        else queue.enqueue(job);
        assert(queue.m_pRayCursor == (i < 8 ? 8 : 16));
        assert(queue.m_iNodeCount == i + 1);
        for (int j = 0; j <= i; ++j) {
            int slot = (j + queue.m_pFirstNode) % queue.m_pRayCursor;
            auto* bytes = reinterpret_cast<const unsigned char*>(&queue.m_data[slot]);
            for (int k = 0; k < 128; ++k)
                assert(bytes[k] == (front ? i - j + 1 : j + 1));
        }
    }
    heap.blockFree(queue.m_data, 16 * 128);
}

static void checkPoolTable(bhkMemoryAllocator& heap)
{
    static_assert(sizeof(PoolTable) == 0x170);
    alignas(PoolTable) unsigned char storage[sizeof(PoolTable)];
    std::memset(storage, 0x5a, sizeof(storage));
    PoolTable* table = ::new (storage) PoolTable;
    for (unsigned i = 0; i < sizeof(storage); ++i)
        assert(storage[i] == ((i >= 0x2c && i < 0x16c) ? 0 : 0x5a));
    table->reserveEntries();
    for (int i = 0; i < 16; ++i) {
        auto& queue = table->m_entries[i];
        assert(queue.m_data && queue.m_pRayCursor == 128 && queue.m_iNodeCount == 0);
        assert(queue.m_pFirstNode == 0 && queue.m_pTail == 0);
        for (int j = 0; j < i; ++j)
            assert(table->m_entries[j].m_data != queue.m_data);
        LunaCallbackItem out{};
        std::memset(&out.payload, i + 1, sizeof(out.payload));
        queue.enqueue(out.payload);
        std::memset(&out.payload, i + 17, sizeof(out.payload));
        queue.enqueueInFront(out.payload);
        assert(queue.m_pFirstNode == 127 && queue.m_pTail == 1 && queue.m_iNodeCount == 2);
    }
    for (int i = 15; i >= 0; --i) {
        auto& queue = table->m_entries[i];
        auto* bytes = reinterpret_cast<const unsigned char*>(queue.m_data);
        for (int j = 0; j < 128; ++j) {
            assert(bytes[j] == i + 1);
            assert(bytes[127 * 128 + j] == i + 17);
        }
        heap.blockFree(queue.m_data, 128 * 128);
    }
    table->~PoolTable();
    table = new PoolTable;
    assert(table && !table->m_entries[15].m_data);
    table->~PoolTable();
    heap.blockFree(table, sizeof(PoolTable));
}

static void checkJobSetup()
{
    FnvJobSetup setup;
    std::memset(&setup, 0x5a, sizeof(setup));
    setup.initialize();
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    assert(setup.rules == 1 && setup.enabled == 1);
    assert(setup.processorCount == (info.dwNumberOfProcessors < 4 ? info.dwNumberOfProcessors : 4));
    const auto* raw = reinterpret_cast<const unsigned char*>(&setup);
    for (int i = 5; i < 8; ++i)
        assert(raw[i] == 0x5a);
    assert(!setup.lists.data && !setup.lists.count && setup.lists.capacity == int(0x80000000u));
    assert(hkDefaultPopJobFunc(nullptr, nullptr, nullptr, nullptr) == 0);
    assert(hkDefaultFinishJobFunc(nullptr, nullptr, nullptr, nullptr) == 1);

    int first[] = {11, 22, 33, 44};
    int second[] = {99, 100};
    FnvJobBuffer<int> rows[] = {{first, 2, int(0x80000004u)}, {nullptr, 0, int(0x80000000u)},
                                {second, 2, int(0x80000002u)}};
    FnvJobSetup source{7, 0, 3, {rows, 2, int(0x80000003u)}};
    assert(&setup.assign(source) == &setup);
    assert(setup.rules == 7 && setup.enabled == 0 && setup.processorCount == 3 && raw[5] == 0x5a);
    assert(setup.lists.data != rows && setup.lists.count == 2);
    assert(setup.lists.data[1].capacity == int(0x80000000u));
    auto* kept = setup.lists.data[0].data;
    first[1] = 91;
    assert(kept != first && kept[1] == 22);
    source.lists.count = 3;
    setup.assign(source);
    assert(setup.lists.capacity == 4 && setup.lists.data[0].data == kept && kept[1] == 91);
    assert(setup.lists.data[2].data != second && setup.lists.data[2].data[1] == 100);
    rows[0].count = 4;
    source.lists.count = 1;
    setup.assign(source);
    assert(setup.lists.count == 1 && setup.lists.data[0].count == 4);
    assert(setup.lists.data[0].data[3] == 44 && !setup.lists.data[2].data);
    setup.assign(setup);
    assert(setup.lists.data[0].data[1] == 91);
    source.clearLists();
    assert(setup.lists.data[0].data[3] == 44 && first[1] == 91);
    setup.clearLists();
}

static DWORD WINAPI probeJobLock(void* arg)
{
    auto* queue = static_cast<FnvJobQueueStorage*>(arg);
    if (!TryEnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(&queue->lock)))
        return 0;
    queue->lock.leave();
    return 1;
}

static DWORD WINAPI probeWorkerNumber(void*)
{
    assert(fnvJobThread() == nullptr);
    fnvSetJobThread(reinterpret_cast<void*>(2));
    void* previous = fnvJobThread();
    assert(previous == reinterpret_cast<void*>(2));
    fnvSetJobThread(reinterpret_cast<void*>(1));
    assert(fnvJobThread() == reinterpret_cast<void*>(1));
    fnvSetJobThread(previous);
    assert(fnvJobThread() == previous);
    return 0;
}

static void checkWorkerHandles()
{
    FnvPoolShared shared{};
    FnvJobQueueStorage queue{FnvHkLock(0)};
    shared.queue = &queue;
    assert(shared.initialize() == &shared && shared.queue == &queue);
    queue.lock.close();
    FnvPoolWorker worker;
    std::memset(&worker, 0x55, sizeof(worker));
    assert(worker.initialize() == &worker);
    assert(!worker.shared && !worker.thread.handle.m_hHandle && worker.number == -1);
    assert(!worker.stop && !worker.begin && !worker.end && worker.reset == 0x55);
    assert(worker.reserved == 0x55555555 && worker.processor == 0x55555555);
    auto check = [](FUN_00d04370_cls& sem, int limit) {
        assert(WaitForSingleObject(sem.m_hHandle, 0) == WAIT_TIMEOUT);
        assert(sem.release(limit) && !sem.release(1));
        for (int i = 0; i < limit; ++i)
            assert(hkSemaphore_acquire(&sem) == WAIT_OBJECT_0);
        assert(WaitForSingleObject(sem.m_hHandle, 0) == WAIT_TIMEOUT);
        sem.ForwardCall_00d04370();
    };
    check(shared.completion, 6);
    check(worker.wake, 1);
    worker.thread.handle.m_hHandle = CreateThread(nullptr, 0, probeWorkerNumber, nullptr, 0, nullptr);
    assert(WaitForSingleObject(worker.thread.handle.m_hHandle, 3000) == WAIT_OBJECT_0);
    worker.thread.handle.hkThread_stopThread_ForwardCall_00d87a70();
    assert(!worker.thread.handle.m_hHandle);
    worker.thread.handle.hkThread_stopThread();
    assert(worker.thread.reserved == 0x55555555 && worker.thread.idLow == 0x55555555 && worker.thread.idHigh == 0x55555555);
}

static void checkWorkerNumber()
{
    auto* monitor = &hkMonitorStream::getInstance();
    assert(fnvJobThread() == nullptr);
    fnvSetJobThread(reinterpret_cast<void*>(3));
    HANDLE worker = CreateThread(nullptr, 0, probeWorkerNumber, nullptr, 0, nullptr);
    assert(worker && WaitForSingleObject(worker, 3000) == WAIT_OBJECT_0);
    DWORD result;
    assert(GetExitCodeThread(worker, &result) && result == 0);
    CloseHandle(worker);
    assert(fnvJobThread() == reinterpret_cast<void*>(3));
    assert(&hkMonitorStream::getInstance() == monitor);
    fnvSetJobThread(nullptr);
    assert(fnvJobThread() == nullptr);
}

static bool anotherThreadCanEnter(FnvJobQueueStorage& queue)
{
    HANDLE thread = CreateThread(nullptr, 0, probeJobLock, &queue, 0, nullptr);
    assert(thread && WaitForSingleObject(thread, 3000) == WAIT_OBJECT_0);
    DWORD result;
    assert(GetExitCodeThread(thread, &result) && result <= 1);
    CloseHandle(thread);
    return result != 0;
}

static int __cdecl popTestJob(void* context, void* table, void* input, void* output)
{
    assert(static_cast<FnvJobQueueStorage*>(context)->table == table);
    assert((reinterpret_cast<size_t>(input) & 15) == 0);
    auto& item = *static_cast<S_00d056a0_Elem*>(input);
    std::memcpy(output, input, sizeof(item));
    return ++item.unk7c == 41 ? 1 : 0;
}

static DWORD WINAPI wakeJobFinder(void* context)
{
    auto& queue = *static_cast<FnvJobQueueStorage*>(context);
    auto* table = queue.lockQueue(nullptr);
    assert(table->waiting[2] == 1);
    queue.wakeOne(2, table);
    queue.unlockQueue(table);
    return 0;
}

static void checkJobFinder()
{
    FnvJobQueueStorage queue{FnvHkLock(0)};
    PoolTable data{};
    queue.table = &data;
    queue.pop = defaultPopDispatchFunc;
    queue.handlers[1].pop = popTestJob;
    queue.typeCount = 2;
    queue.master = 2;
    queue.workerSlots[0] = 1;
    queue.semaphoreCount = 3;
    FUN_00d04370_cls sem{CreateSemaphoreA(nullptr, 0, 2, nullptr)};
    assert(sem.m_hHandle);
    queue.semaphores[2] = &sem;
    std::memset(queue.queryRules, 0xff, sizeof(queue.queryRules));
    queue.queryRules[18] = 0;
    queue.queryRules[19] = 1;
    S_00d056a0_Elem item{}, out{};
    item.unk00 = 0x100;
    item.unk7c = 40;
    auto& ring = data.m_entries[1];
    ring = {&item, 1, 0, 0, 1};
    fnvSetJobThread(reinterpret_cast<void*>(1));
    auto find = [&](int wait) {
        int result = queue.findJobInternal(-1, queue.lockQueue(nullptr), wait, &out);
        assert(anotherThreadCanEnter(queue));
        return result;
    };
    assert(find(1) == 0 && data.m_counts[1] == 1);
    assert(out.unk7c == 40 && item.unk7c == 41 && ring.m_iNodeCount == 1);
    assert(find(1) == 0 && data.m_counts[1] == 2);
    assert(out.unk7c == 41 && item.unk7c == 41 && ring.m_iNodeCount == 0);
    data.waiting[2] = 1;
    assert(find(1) == 1 && data.waiting[2] == 0);
    assert(WaitForSingleObject(sem.m_hHandle, 0) == WAIT_OBJECT_0);
    fnvSetJobThread(nullptr);
    assert(find(1) == 2);
    data.m_i18 = 2;
    assert(find(1) == 1);
    auto& monitor = hkMonitorStream::getInstance();
    auto* start = monitor.m_end.m_storage;
    auto* locked = queue.lockQueue(nullptr);
    HANDLE worker = CreateThread(nullptr, 0, wakeJobFinder, &queue, 0, nullptr);
    assert(worker);
    assert(queue.findJobInternal(-1, locked, 0, &out) == -1);
    assert(WaitForSingleObject(worker, 3000) == WAIT_OBJECT_0);
    CloseHandle(worker);
    assert(!data.waiting[2] && monitor.m_end.m_storage == start + 24);
    const char* names[2];
    std::memcpy(&names[0], start, 4);
    std::memcpy(&names[1], start + 12, 4);
    assert(!std::strcmp(names[0], "TtNoJobAvailable") && !std::strcmp(names[1], "Et"));
    data.m_counts[1] = 0x8000;
    assert(find(1) == 2);
    sem.ForwardCall_00d04370();
    queue.lock.close();
}

static HANDLE finishing;
static int runCount, finishCount;

static int __cdecl copyJob(void*, void*, void* item, void* output)
{
    std::memcpy(output, item, 128);
    return 0;
}

static int __cdecl finishTestJob(void* context, void* data, const void* old, void* created)
{
    assert(static_cast<FnvJobQueueStorage*>(context)->table == data);
    assert((reinterpret_cast<size_t>(created) & 15) == 0);
    ++finishCount;
    if (finishing) {
        assert(SetEvent(finishing));
        return 1;
    }
    auto& out = *static_cast<LunaCallbackItem*>(created);
    out.unk00 = 0;
    std::memcpy(&out.payload, old, 128);
    return ++out.payload.data[31] == 18 ? 0 : 1;
}

static int __cdecl runTestJob(void* context, void* job)
{
    auto* queue = static_cast<FnvJobQueueStorage*>(context);
    assert(queue->table->m_counts[1] == 1);
    assert((reinterpret_cast<size_t>(job) & 15) == 0);
    assert(static_cast<S_00d056a0_Elem*>(job)->unk7c == 17 + runCount);
    ++runCount;
    return queue->finishJobAndGetNextJob(job, job, 0);
}

static DWORD WINAPI finishWaitingJob(void* context)
{
    assert(WaitForSingleObject(finishing, 3000) == WAIT_OBJECT_0);
    auto& queue = *static_cast<FnvJobQueueStorage*>(context);
    auto* data = queue.lockQueue(nullptr);
    assert(data->waiting[0] == 1 && data->m_counts[1] == 0);
    data->m_counts[0] = 0;
    queue.wakeOne(0, data);
    queue.unlockQueue(data);
    return 0;
}

static void checkJobDispatch()
{
    FnvJobQueueStorage queue{FnvHkLock(0)};
    PoolTable data{};
    queue.table = &data;
    queue.typeCount = 2;
    queue.pop = defaultPopDispatchFunc;
    queue.finish = Runtime_UpdateState_00d04570;
    FnvJobRun run[] = {nullptr, nullptr, runTestJob};
    queue.handlers[1] = {run, 3, copyJob, finishTestJob};
    queue.queryRules[0] = 1;
    queue.queryRules[1] = 255;
    S_00d056a0_Elem item{};
    item.unk00 = 0x102;
    item.unk7c = 17;
    data.m_entries[1] = {&item, 1, 0, 0, 1};
    data.m_i18 = 3;
    assert(queue.processAllJobs() == 2);
    assert(runCount == 2 && finishCount == 2 && data.m_counts[1] == 0);
    assert(item.unk7c == 18 && !data.m_entries[1].m_iNodeCount);

    FUN_00d04370_cls sem{CreateSemaphoreA(nullptr, 0, 1, nullptr)};
    queue.semaphores[0] = &sem;
    queue.semaphoreCount = 1;
    data.m_counts[0] = data.m_counts[1] = 1;
    finishing = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    HANDLE worker = CreateThread(nullptr, 0, finishWaitingJob, &queue, 0, nullptr);
    assert(worker && finishing && sem.m_hHandle);
    assert(queue.finishJobAndGetNextJob(&item, &item, 0) == 2);
    assert(WaitForSingleObject(worker, 3000) == WAIT_OBJECT_0);
    assert(finishCount == 3 && data.m_counts[1] == 0 && !data.waiting[0]);
    CloseHandle(worker);
    CloseHandle(finishing);
    finishing = nullptr;
    sem.ForwardCall_00d04370();
    queue.semaphoreCount = 0;
    S_00d056a0_Elem entries[4]{};
    auto& ring = data.m_entries[1];
    ring = {entries, 4, 0, 0, 0};
    item.unk7c = 17;
    data.m_counts[1] = 1;
    queue.finishJob(&item, 1);
    assert(data.m_counts[1] == 1 && ring.m_iNodeCount == 1 && entries[3].unk7c == 18);
    item.unk7c = 19;
    queue.finishJob(&item, 0);
    assert(!data.m_counts[1] && ring.m_iNodeCount == 1 && finishCount == 5);
    // Finish type 0, submit type 1. Front wins immediately; a tail
    // submission returns the old head in the same full-width job slot.
    for (int priority : {0, 1}) {
        data.m_counts[0] = 1;
        item.unk7c = 27;
        assert(queue.finishAddAndGetNextJob(0, priority, &item, 1) == 0);
        assert(item.unk7c == (priority ? 18 : 27));
        assert(!data.m_counts[0] && data.m_counts[1] == 1);
        assert(ring.m_iNodeCount == 1 && entries[ring.m_pFirstNode].unk7c == (priority ? 27 : 18));
        assert(finishCount == 5);
        data.m_counts[1] = 0;
    }
    queue.lock.close();
}

static void checkWakeups()
{
    FnvJobQueueStorage queue{FnvHkLock(0)};
    PoolTable data{};
    FUN_00d04370_cls sem[5]{};
    for (int i = 0; i < 5; ++i) {
        sem[i].m_hHandle = CreateSemaphoreA(nullptr, 0, 4, nullptr);
        assert(sem[i].m_hHandle);
        queue.semaphores[i] = &sem[i];
    }
    queue.semaphoreCount = 4;
    queue.firstWorker = 1;
    queue.workerLimit = 3;
    queue.queueLimit = 9;
    queue.table = &data;
    queue.master = 2;
    alignas(16) unsigned char scratch[0x170];
    std::memset(scratch, 0x5a, sizeof(scratch));
    assert(queue.lockQueue(scratch) == &data);
    assert(!anotherThreadCanEnter(queue));
    queue.unlockQueue(scratch);
    assert(anotherThreadCanEnter(queue));
    for (auto value : scratch)
        assert(value == 0x5a);
    data.m_counts[0] = 9;
    data.m_b21 = 0xab;
    data.waiting[0] = 1;
    data.waiting[1] = 2;
    data.waiting[2] = 0x8001;
    data.waiting[4] = 3;
    auto check = [&](int chosen) {
        for (int i = 0; i < 5; ++i)
            assert(WaitForSingleObject(sem[i].m_hHandle, 0) == (i == chosen ? WAIT_OBJECT_0 : WAIT_TIMEOUT));
    };
    queue.setWaitPolicy(1);
    assert(data.m_i1c == 1 && queue.finishingFlags() == 0);
    check(-1);
    queue.setFinishingFlags(0x418);
    assert(data.waiting[2] == 0x8000 && queue.finishingFlags() == 0x418);
    assert(data.m_i1c == 1);
    check(2);
    data.waiting[2] = 0;
    data.m_entries[1].m_iNodeCount = 1;
    queue.setFinishingFlags(2);
    check(-1);
    assert(data.waiting[1] == 2 && queue.finishingFlags() == 2);
    data.m_entries[1].m_iNodeCount = 0;
    data.waiting[2] = 0x8001;
    queue.wakeOne(2, &data);
    assert(data.waiting[2] == 0x8000);
    check(2);
    queue.wakeOne(4, &data);
    check(-1);
    data.m_entries[2].m_iNodeCount = 1;
    queue.wakeOne(3, &data);
    check(2);
    data.waiting[2] = 0;
    queue.wakeOne(8, &data);
    check(1);
    data.m_entries[2].m_iNodeCount = 0;
    data.m_entries[9].m_iNodeCount = 1;
    queue.wakePending(&data);
    check(-1);
    data.m_entries[8].m_iNodeCount = 1;
    queue.wakePending(&data);
    check(1);
    queue.wakePending(&data);
    check(-1);
    data.waiting[3] = 2;
    queue.setWaitPolicy(0);
    assert(data.m_i1c == 0 && queue.finishingFlags() == 2);
    assert(anotherThreadCanEnter(queue));
    assert(!data.waiting[0] && !data.waiting[3] && data.waiting[4] == 3);
    assert(data.m_counts[0] == 9 && data.m_b21 == 0xab);
    assert(hkSemaphore_acquire(&sem[0]) == WAIT_OBJECT_0);
    assert(hkSemaphore_acquire_ForwardCall_00d043b0(&sem[3]) == WAIT_OBJECT_0);
    check(3);
    check(-1);
    assert(hkSemaphoreBusyWait_release(&sem[4], 4));
    assert(!hkSemaphoreBusyWait_release(&sem[4], 1));
    for (auto& item : sem)
        item.ForwardCall_00d04370();
    queue.lock.close();
}

static void checkRoutes()
{
    FnvJobQueueStorage queue{FnvHkLock(0)};
    queue.queueBase = 3;
    queue.routes[0] = {200, {}, 231, 201, {}};
    queue.routes[1] = {200, {}, 231, 4, {}};
    Item job{};
    auto* key = reinterpret_cast<unsigned char*>(&job);
    key[0] = 231;
    key[1] = 200;
    for (int count : {-1, 0, 1, 2}) {
        queue.routeCount = count;
        assert(queue.selectQueue(&job) == (count > 0 ? 201 : 203));
    }
    queue.routes[0].subtype = 11;
    assert(queue.selectQueue(&job) == 4);
    key[1] = 199;
    assert(queue.selectQueue(&job) == 202);
    S_00d05020_Job other{};
    for (int type = 0; type < 256; ++type) {
        reinterpret_cast<unsigned char*>(&other)[1] = static_cast<unsigned char>(type);
        assert(queue.selectQueue(&other) == type + 3);
    }
    queue.lock.close();
}

struct JobTestHeap : bhkMemoryAllocator {
    void* expected[24]{};
    int sizes[24]{};
    int count = 0, next = 0;
    void expect(void* p, int bytes) {
        assert(count < 24);
        expected[count] = p;
        sizes[count++] = bytes;
    }
    void blockFree(void* p, int bytes) override {
        assert(next < count && expected[next] == p && sizes[next] == bytes);
        ++next;
        bhkMemoryAllocator::blockFree(p, bytes);
    }
};

// Observe the command machine's two external calls only in this test.
static hkpWorld* commandWorld;
static int commandTrace;
static CommandFlags commandState;
void __cdecl hkpWorldOperationUtil_addConstraintToCriticalLockedIsland(hkpWorld* w, hkpConstraintInstance* c)
{
    assert(w == commandWorld && c == expected && commandTrace == 0);
    assert(commandState.flags12 == 0x80);
    reinterpret_cast<CommandObject*>(c)->state30 = &commandState;
    commandTrace = 1;
}
void __cdecl hkpWorldOperationUtil_removeConstraintFromCriticalLockedIsland(hkpWorld* w, hkpConstraintInstance* c)
{
    assert(w == commandWorld && c == expected && commandTrace == 1);
    assert(commandState.flags12 == 0x83);
    commandTrace = 2;
}

static void checkCommandMachine(hkpWorld* world)
{
    SectorWorker::Owner worker{};
    auto& q = worker.commands;
    std::memset(&q, 0xa5, sizeof q);
    assert(q.initialize() == &q && q.offset == 16 && q.size == 0 && q.capacity == 256);
    for (int i = 12; i < sizeof q; ++i)
        assert(reinterpret_cast<unsigned char*>(&q)[i] == 0xa5);
    worker.pending = 1;
    worker.critical = 0x103;
    worker.object = reinterpret_cast<int>(expected);
    worker.flush();
    worker.pending = -1;
    worker.flush();
    assert(q.size == 32);
    q.commands[2].tag = 2;
    q.commands[3] = q.commands[0];
    commandWorld = world;
    for (int bytes : {0, 16, 32, 64}) {
        commandState.flags12 = 0x80;
        commandTrace = 0;
        hkPhysicsCommandMachineProcess(world, q.commands, bytes);
        assert(commandTrace == (bytes == 0 ? 0 : bytes == 16 ? 1 : 2));
        assert(commandState.flags12 == (bytes ? 0x83 : 0x80));
    }
}

static void checkProcessInput(hkMemoryRouter& router, bhkMemoryAllocator& original)
{
    JobTestHeap heap;
    router.setHeap(&heap);
    FnvProcessInput src, dst;
    auto* source = reinterpret_cast<unsigned char*>(&src);
    auto* result = reinterpret_cast<unsigned char*>(&dst);
    for (int i = 0; i < 128; ++i) source[i] = static_cast<unsigned char>(i + 1);
    std::memset(result, 0xcc, 128);
    src.spare = heap.blockAlloc(512);
    dst.spare = heap.blockAlloc(512);
    void* spare = dst.spare;
    assert(spare && src.spare && spare != src.spare);
    unsigned char before[128];
    std::memcpy(before, result, 128);
    assert(dst.copyFields(src) == &dst && dst.spare == spare);
    for (int i = 0; i < 128; ++i) {
        bool copy = i < 0x18 || (i >= 0x20 && i < 0x64) ||
                    (i >= 0x68 && i < 0x6e) || (i >= 0x70 && i < 0x74);
        assert(result[i] == (copy ? source[i] : before[i]));
    }
    FnvProcessInput::releaseSpare(nullptr);
    heap.expect(spare, 512);
    FnvProcessInput::releaseSpare(dst.spare);
    heap.expect(src.spare, 512);
    FnvProcessInput::releaseSpare(src.spare);
    assert(heap.next == 2);
    router.setHeap(&original);
}

struct SectorHeap : JobTestHeap {
    int calls = 0, failAt = -1;
    void* allocated[18]{};
    int allocatedBytes[18]{};
    void* blockAlloc(int bytes) override {
        assert(calls < 18);
        void* p = calls == failAt ? nullptr : bhkMemoryAllocator::blockAlloc(bytes);
        if (p) std::memset(p, 0xa5, bytes);
        allocatedBytes[calls] = bytes;
        return allocated[calls++] = p;
    }
    void blockFree(void* p, int bytes) override {
        if (p) return JobTestHeap::blockFree(p, bytes);
        assert(next < count && !expected[next] && sizes[next] == bytes);
        ++next;
    }
};

static void checkSectorResults(hkMemoryRouter& router, bhkMemoryAllocator& original)
{
    for (int tasks : {0, 1, 8, 9, 17}) {
        SectorHeap heap;
        if (tasks == 9) heap.failAt = 4;
        router.setHeap(&heap);
        int entries = tasks + 1;
        int bytes = 32 + 16 * entries;
        auto* h = FnvAgentSectorHeader::allocate(tasks, entries);
        assert(h == heap.allocated[0] && heap.allocatedBytes[0] == 12 + 4 * tasks);
        assert(h->count == tasks && h->remaining == tasks && h->blockBytes == bytes);
        assert(heap.calls == tasks + 1);
        for (int i = 0; i < tasks; ++i) {
            auto* r = h->result(i);
            assert(r == heap.allocated[i + 1] && heap.allocatedBytes[i + 1] == bytes);
            heap.expect(r, bytes);
            if (i + 1 == heap.failAt) { assert(!r); continue; }
            auto* raw = reinterpret_cast<unsigned char*>(r);
            assert(r && r->commands.offset == 16 && r->commands.capacity == bytes - 32);
            assert(!r->commands.size && r->commands.get() == reinterpret_cast<char*>(raw + 32));
            for (int j = 0; j < bytes; ++j)
                if (j < 16 || j >= 28) assert(raw[j] == 0xa5);

            SectorWorker::Owner worker{};
            worker.maximum = i;
            worker.added = 1;
            worker.removed = 2;
            worker.changed = 3;
            worker.commands.initialize();
            int used = entries < 16 ? entries : 16;
            if (i == 1) used = 0;
            worker.commands.size = used * 16;
            std::memset(worker.commands.commands, 0x42, worker.commands.size);
            SectorWorker::storeResults(r, worker);
            assert(r->maximum == i && r->added == 1 && r->removed == 2 && r->changed == 3);
            assert(r->commands.size == used * 16 && r->commands.capacity == bytes - 32);
            for (int j = 32; j < bytes; ++j)
                assert(raw[j] == (j < 32 + used * 16 ? 0x42 : 0xa5));
        }
        heap.expect(h, 12 + 4 * tasks);
        h->deallocate();
        assert(heap.next == heap.count);
        router.setHeap(&original);
    }
}

static void checkJobRules(hkMemoryRouter& router, bhkMemoryAllocator& original)
{
    JobTestHeap heap;
    router.setHeap(&heap);
    FnvJobQueueStorage queue{FnvHkLock(0)};
    PoolTable data{};
    queue.table = &data;
    queue.setup.enabled = 1;
    queue.setup.rules = 1;
    queue.setup.processorCount = 3;
    queue.typeCount = 2;
    FUN_00d04370_cls borrowed{CreateSemaphoreA(nullptr, 0, 1, nullptr)};
    assert(borrowed.m_hHandle);
    queue.semaphoreCount = 1;
    queue.semaphores[0] = &borrowed;
    auto verify = [&](int count) {
        for (auto& n : data.waiting)
            n = 3;
        queue.updateJobQueryRules();
        assert(queue.ownsSemaphores && queue.semaphoreCount == count && heap.next == heap.count);
        for (int i = 0; i < 5; ++i) {
            assert(data.waiting[i] == (i < count ? 0 : 3));
            if (i < count) {
                auto* sem = queue.semaphores[i];
                heap.expect(sem, 4);
                assert(WaitForSingleObject(sem->m_hHandle, 0) == WAIT_TIMEOUT);
                assert(sem->release(1000) && !sem->release(1));
            }
        }
        assert(WaitForSingleObject(borrowed.m_hHandle, 0) == WAIT_TIMEOUT);
    };
    auto order = [&](int index, std::initializer_list<int> expected) {
        auto* cursor = queue.queryRules + 18 * index;
        for (int value : expected)
            assert(*cursor++ == value);
        assert(*cursor == 255);
    };
    verify(2);
    assert(queue.master == 1 && queue.defaultWorker == 0 && queue.workerSlot(1) == 0);
    order(0, {0, 1, 2});
    int a[] = {0, 1}, b[] = {2};
    FnvJobBuffer<int> lists[] = {{a, 2, 2}, {b, 1, 1}};
    queue.setup.lists = {lists, 2, 2};
    FnvJobQueueStorage::Entry entry{{0x10203001, 233, 1}};
    queue.indexed = {&entry, 1, 1};
    verify(3);
    assert(queue.master == 0 && queue.workerSlot(1) == 2 && queue.workerSlot(2) == 1);
    assert(queue.firstWorker == 0 && queue.workerLimit == 3 && queue.queueLimit == 5);
    assert(!std::memcmp(queue.routes, &entry, 4));
    unsigned char job[] = {233, 1};
    assert(queue.selectQueue(job) == 2);
    order(0, {0, 1, 3, 4, 2});
    order(1, {1, 0, 3, 4, 2});
    order(2, {2, 0, 1, 3, 4});
    queue.indexed.count = 0;
    queue.setup.rules = 0;
    queue.setup.enabled = 0;
    verify(5);
    assert(queue.master == 4 && queue.defaultWorker == 2 && queue.workerSlot(1) == 2);
    order(2, {2, 3, 4, 5, 0, 1});
    order(3, {3, 2, 4, 5, 0, 1});
    queue.releaseSemaphores();
    assert(heap.next == 10);
    borrowed.ForwardCall_00d04370();
    queue.lock.close();
    router.setHeap(&original);
}

static void checkShutdown(hkMemoryRouter& router, bhkMemoryAllocator& original)
{
    JobTestHeap heap;
    router.setHeap(&heap);
    FnvJobQueueStorage queue{FnvHkLock(0)};
    queue.table = new PoolTable;
    queue.table->reserveEntries();
    for (int i = 15; i >= 0; --i)
        heap.expect(queue.table->m_entries[i].m_data, 128 * 128);
    heap.expect(queue.table, 0x170);
    auto* sem = ::new (heap.blockAlloc(4)) FUN_00d04370_cls{CreateSemaphoreA(nullptr, 0, 1, nullptr)};
    HANDLE handle = sem->m_hHandle;
    assert(handle);
    queue.ownsSemaphores = 1;
    queue.semaphores[1] = sem;
    queue.semaphoreCount = 2;
    heap.expect(sem, 4);
    queue.indexed = {static_cast<FnvJobQueueStorage::Entry*>(heap.blockAlloc(24)), 1, 0x40000002};
    heap.expect(queue.indexed.data, 24);
    int borrowed = 42;
    FnvJobBuffer<int> lists[] = {
        {static_cast<int*>(heap.blockAlloc(8)), 1, 2},
        {&borrowed, 1, int(0x80000001u)},
        {static_cast<int*>(heap.blockAlloc(4)), 0, 1}};
    queue.setup.lists = {lists, 3, int(0x80000003u)};
    heap.expect(lists[0].data, 8);
    heap.expect(lists[2].data, 4);
    queue.shutdown();
    DWORD flags = 0;
    assert(!GetHandleInformation(handle, &flags) && GetLastError() == ERROR_INVALID_HANDLE);
    assert(heap.next == heap.count && borrowed == 42);
    for (const auto& list : lists)
        assert(!list.data && !list.count && list.capacity == int(0x80000000u));
    assert(!queue.indexed.data && !queue.indexed.count && !queue.setup.lists.data);

    FnvJobQueueStorage external{FnvHkLock(0)};
    FUN_00d04370_cls shared{CreateSemaphoreA(nullptr, 1, 1, nullptr)};
    external.semaphores[0] = &shared;
    external.semaphoreCount = 1;
    external.indexed.capacity = int(0x80000000u);
    auto* records = ::new (heap.blockAlloc(12)) FnvJobBuffer<int>{&borrowed, 1, int(0x80000001u)};
    external.setup.lists = {records, 1, 0x40000001};
    heap.expect(records, 12);
    external.shutdown();
    assert(heap.next == heap.count && borrowed == 42);
    assert(WaitForSingleObject(shared.m_hHandle, 0) == WAIT_OBJECT_0);
    shared.ForwardCall_00d04370();
    router.setHeap(&original);
}

static void checkQuerySplits()
{
    struct Test { FnvJobPop pop; int kind, offset, stride; };
    using namespace FnvHkQueries;
    const Test cases[] = {
        {popQuery, 0, 0x34, 48}, {popQuery, 1, 0x24, 32}, {popQuery, 2, 0x30, 16},
        {popQuery, 3, 0x30, 64}, {popQuery, 4, 0x20, 48},
        {popRay, 0, 0x20, 80}, {popRay, 1, 0x20, 64}
    };
    for (auto test : cases) {
        for (int count : {1, 2, 3}) {
            alignas(16) unsigned char commands[240]{};
            alignas(16) int source[33], dest[33];
            std::memset(source, 0x5a, sizeof(source));
            std::memset(dest, 0x3c, sizeof(dest));
            source[0] = test.kind;
            int i = test.offset / 4;
            source[i] = 2;
            source[i + 1] = reinterpret_cast<int>(commands);
            source[i + 2] = count;
            const bool split = count > 2;
            assert(test.pop(nullptr, nullptr, source, dest) == int(split));
            assert(source[i + 2] == (split ? count - 2 : count));
            assert(dest[i + 2] == (split ? 2 : count));
            assert(dest[i + 1] == reinterpret_cast<int>(commands));
            assert(source[i + 1] == dest[i + 1] + (split ? test.stride * 2 : 0));
            if (test.pop == popRay)
                assert(source[12] == (test.kind == 1 && split ? 0 : 0x5a5a5a5a));
            assert(dest[31] == 0x5a5a5a5a && dest[32] == 0x3c3c3c3c && source[32] == 0x5a5a5a5a);
        }
    }
}

template<size_t Stride>
static void checkJobArray()
{
    struct Record { unsigned char bytes[Stride]; } jobs[4]{};
    for (int i = 0; i < 4; ++i)
        std::memset(&jobs[i], 0x30 + i, Stride);
    for (int i = 0; i < 4; ++i) {
        auto slot = fnvJobWindow(jobs, i);
        assert(!std::memcmp(&slot, &jobs[i], Stride));
        const auto* bytes = reinterpret_cast<const unsigned char*>(&slot);
        for (size_t n = Stride; n < sizeof(slot); ++n)
            assert(bytes[n] == (i == 3 ? 0 : 0x31 + i));
    }
}

static void checkInsert(FnvJobQueueStorage* q)
{
    struct ShortJob { int header, size, payload[6]; } shortJob{12, int(0xffff0020u)};
    shortJob.payload[5] = 0x12345678;
    auto slot = fnvJobSlot(shortJob);
    assert(slot.unk1c == 0x12345678 && !slot.unk20 && !slot.unk7c);
    const int route = q->selectQueue(&slot);
    assert(route == 1);
    auto& ring = q->table->m_entries[route];
    q->table->waiting[route] = 1;
    slot.unk20 = 0x2222;
    slot.unk7c = 0x7777;
    q->addJobCopy(&slot, 1);
    assert(!q->table->waiting[route]);
    assert(WaitForSingleObject(q->semaphores[route]->m_hHandle, 0) == WAIT_OBJECT_0);
    assert(WaitForSingleObject(q->semaphores[route]->m_hHandle, 0) == WAIT_TIMEOUT);
    assert(ring.m_iNodeCount == 1 && ring.m_data[0].unk1c == 0x12345678);
    assert(!ring.m_data[0].unk20 && !ring.m_data[0].unk7c);
    q->addJob(slot, 0);
    assert(ring.m_pFirstNode == 127 && ring.m_data[127].unk7c == 0x7777);
    slot.unk04 = 128;
    slot.unk7c = 0x3333;
    q->addJobCopy(&slot, 2);
    assert(ring.m_iNodeCount == 3 && ring.m_pTail == 2 && ring.m_data[1].unk7c == 0x3333);
    // Route 1 serves type 0. Even a type 1 request must grow this ring
    // and preserve its wrapped contents; other default queues stay put.
    q->setQueueCapacityForJobType(1, 129);
    assert(q->table->m_entries[q->queueBase].m_pRayCursor == 128);
    assert(q->table->m_entries[q->queueBase + 1].m_pRayCursor == 256);
    assert(ring.m_pRayCursor == 256 && !ring.m_pFirstNode && ring.m_pTail == 3);
    assert(ring.m_data[0].unk7c == 0x7777 && ring.m_data[1].unk7c == 0 && ring.m_data[2].unk7c == 0x3333);
    ring.m_iNodeCount = ring.m_pFirstNode = ring.m_pTail = 0;
}

static void checkCpuQueue()
{
    checkJobArray<0x60>();
    checkJobArray<0x70>();
    auto* router = FnvHavok::StartMemorySystem();
    assert(router && !hkBaseSystem_initThread(router));
    const int saved = FnvMemory::SetContext(7);
    for (int count : {2, 4}) {
        FnvHkMtSystem system{};
        system.owner = GetCurrentThreadId();
        system.reserved = 123;
        hkCpuJobThreadPoolCinfo info;
        system.pool = new hkCpuJobThreadPool(info);
        FnvJobSetup setup;
        setup.initialize();
        setup.processorCount = count;
        fnvSetJobThread(reinterpret_cast<void*>(1));
        auto* q = system.queue = FnvJobQueueStorage::create(setup, 10);
        assert(q && !fnvJobThread() && q->typeCount == 10 && q->setup.processorCount == count);
        assert(q->ownsSemaphores && q->semaphoreCount == 2 && q->table->m_i18 == 1023);
        for (auto& ring : q->table->m_entries)
            assert(ring.m_data && ring.m_pRayCursor == 128 && !ring.m_iNodeCount);
        for (int i = 0; i < 10; ++i) {
            auto& handler = q->handlers[i];
            assert(!handler.run && !handler.count && handler.pop == hkDefaultPopJobFunc);
            assert(handler.finish == hkDefaultFinishJobFunc && !q->table->m_counts[i]);
        }
        FnvJobQueueStorage::Entry borrowed{{-1, 0x77777777, -1}};
        if (count == 2)
            q->indexed = {&borrowed, 0, int(0x80000001u)};
        q->registerJobWithCpuThread(0, 12, 1);
        assert(q->routeCount == 1 && q->workerSlot(1) == 1 && q->routes[0].subtype == 12);
        assert(q->indexed.count == 1 && q->indexed.data[0].words[2] == 1);
        if (count == 2)
            assert(borrowed.words[1] == 0x7777770c);
        else
            assert(q->indexed.capacity > 0);
        FnvJobRun run[] = {nullptr, nullptr, runTestJob};
        q->setHandler(1, {run, 3, copyJob, finishTestJob});
        assert(!q->handlers[0].run && !q->handlers[2].run && q->handlers[1].count == 3);
        S_00d056a0_Elem item{};
        item.unk00 = 0x102;
        item.unk7c = 17;
        checkInsert(q);
        q->addJob(item, 1);
        runCount = finishCount = 0;
        system.pool->processAllJobs(q, 0);
        system.pool->waitForCompletion();
        assert(runCount == 2 && finishCount == 2);
        system.quit();
        assert(!system.owner && !system.pool && !system.queue && system.reserved == 123);
        system.quit();
        assert(FnvMemory::Context() == 7);
    }
    FnvMemory::SetContext(saved);
    assert(!hkBaseSystem_quitThread());
    FnvHavok::StopMemorySystem();
}

static void checkCpuPool()
{
    auto* router = FnvHavok::StartMemorySystem();
    assert(router && !hkBaseSystem_initThread(router));
    hkCpuJobThreadPoolCinfo info;
    assert(info.m_numThreads == 1 && info.m_havokStackSize == 4000000);
    info.m_numThreads = 7;
    int ids[6]{};
    info.m_numHardwareThreadIds = 6;
    info.m_hardwareThreadIds = ids;
    info.m_threadPriority = 4096; // PC +0xc: monitor stream size
    auto* pool = new hkCpuJobThreadPool(info);
    assert(pool->getReferenceCount() == 1 && pool->getAllocatedSize() == sizeof(*pool));
    assert(pool->getNumThreads() == 5 && !pool->isProcessing());
    assert(hkReferencedObject::getLockMode() == hkReferencedObject::LOCK_MODE_AUTO);
    for (int i = 0; i < 5; ++i)
        assert(!pool->workers[i].processor && pool->workers[i].number == i + 1);
    pool->setNumThreads(7);
    assert(pool->getNumThreads() == 6);
    for (auto& worker : pool->workers)
        assert(worker.thread.handle.m_hHandle && worker.thread.idLow && !worker.thread.idHigh);
    pool->setNumThreads(0);
    for (auto& worker : pool->workers)
        assert(!worker.thread.handle.m_hHandle);
    pool->waitForCompletion();

    FnvJobQueueStorage queue{FnvHkLock(0)};
    PoolTable data{};
    queue.table = &data;
    queue.typeCount = 2;
    queue.setup.enabled = 1;
    queue.setup.processorCount = 2;
    queue.setup.rules = 1;
    queue.updateJobQueryRules();
    queue.pop = defaultPopDispatchFunc;
    queue.finish = Runtime_UpdateState_00d04570;
    FnvJobRun run[] = {nullptr, nullptr, runTestJob};
    queue.handlers[1] = {run, 3, copyJob, finishTestJob};
    S_00d056a0_Elem item{};
    item.unk00 = 0x102;
    item.unk7c = 17;
    data.m_entries[2] = {&item, 1, 0, 0, 1};
    data.m_i18 = 3;
    runCount = finishCount = 0;
    pool->setNumThreads(1);
    pool->processAllJobs(&queue, 0);
    assert(pool->isProcessing());
    pool->waitForCompletion();
    assert(runCount == 2 && finishCount == 2 && !data.m_counts[1]);
    assert(item.unk7c == 18 && !pool->isProcessing());
    hkArrayBase<FnvTimerRange> timers;
    pool->appendTimerData(timers, router->heap());
    assert(timers.m_iElementCount == 1 && timers[0].begin && timers[0].end > timers[0].begin);
    pool->clearTimerData();
    auto& first = pool->workers[0];
    assert(first.reset && first.end == first.begin);
    pool->processAllJobs(&queue, 0);
    pool->waitForCompletion();
    assert(!first.reset && runCount == 2);
    pool->appendTimerData(timers, router->heap());
    assert(timers.m_iElementCount == 2 && timers[1].begin == timers[0].begin);
    router->heap().bufFree(timers.m_data, (timers.m_iCapacityState & 0x3fffffff) * sizeof(FnvTimerRange));
    // Five workers plus the main thread fit the six PC queue slots.
    queue.setup.processorCount = 6;
    queue.updateJobQueryRules();
    pool->setNumThreads(5);
    for (int round = 0; round < 4; ++round) {
        pool->processAllJobs(&queue, 0);
        pool->waitForCompletion();
        for (int i = 0; i < 5; ++i) {
            const auto& worker = pool->workers[i];
            assert(worker.begin && worker.end > worker.begin && !worker.reset);
            for (int j = 0; j < i; ++j)
                assert(worker.begin != pool->workers[j].begin);
        }
        pool->clearTimerData();
    }
    pool->processAllJobs(&queue, 0);
    delete static_cast<hkReferencedObject*>(pool);
    assert(hkReferencedObject::getLockMode() == hkReferencedObject::LOCK_MODE_NONE);
    queue.releaseSemaphores();
    queue.lock.close();
    assert(!hkBaseSystem_quitThread());
    FnvHavok::StopMemorySystem();
}

int main()
{
    for (int value : {-1, 0, 0x20, 0xcd, 0x1234}) {
        for (unsigned n : {0u, 1u, 15u, 16u, 40u, 128u}) {
            unsigned char bytes[130];
            std::memset(bytes, 0x7a, sizeof(bytes));
            hkString_memSet(bytes + 1, value, n);
            for (unsigned i = 0; i < sizeof(bytes); ++i)
                assert(bytes[i] == (i && i <= n ? static_cast<unsigned char>(value) : 0x7a));
        }
    }
    alignas(hkpWorld) unsigned char worldData[sizeof(hkpWorld)]{};
    alignas(hkpSimulationIsland) unsigned char islandData[sizeof(hkpSimulationIsland)]{};
    alignas(hkpConstraintInstance) unsigned char data[sizeof(hkpConstraintInstance)]{};
    auto* island = reinterpret_cast<hkpSimulationIsland*>(islandData);
    expected = reinterpret_cast<hkpConstraintInstance*>(data);
    checkTotals(island, expected);
    checkCommandMachine(reinterpret_cast<hkpWorld*>(worldData));
    alignas(16) unsigned char internal[0x30]{};
    expected->m_internal = reinterpret_cast<ConstraintRuntimeInfo*>(internal);
    std::memset(internal, 0x20, sizeof(internal));
    island->hkpSimulationIsland::addCallbackRequest(expected, 0x1201);
    island->hkpSimulationIsland::addCallbackRequest(expected, 0x80);
    for (int i = 0; i < sizeof(internal); ++i)
        assert(internal[i] == (i == 0x12 ? 0xa1 : 0x20));

    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.m_debug = &heap;
    hkMemoryRouter::replaceInstance(&router);
    checkModifiers(router);
    checkSectorResults(router, heap);
    checkProcessInput(router, heap);
    checkJobGrowth(heap, 0, 0, 5);
    checkJobGrowth(heap, 1, 2, 5);
    checkJobGrowth(heap, 3, 3, 9);
    checkJobGrowth(heap, 2, 4, 8);
    checkEnqueue(heap, false);
    checkEnqueue(heap, true);
    checkPoolTable(heap);
    checkShutdown(router, heap);
    checkJobRules(router, heap);
    checkRoutes();
    checkWakeups();
    checkJobSetup();
    checkInsert(heap);
    checkRemoval(false);
    checkRemoval(true);
    checkRefill(128, 512);
    checkRefill(32, 700);
    checkRefill(512, 0);
    for (unsigned i = 0; i < 8; ++i)
        assert(FnvConstraint::extraBytes[i] == ((i & 1) ? 80 : 0) + ((i & 2) ? 208 : 0) + ((i & 4) ? 80 : 0));
    hkMonitorStream::init();
    hkMonitorStream::getInstance().resize(512);
    checkWorkerNumber();
    checkWorkerHandles();
    checkJobFinder();
    checkJobDispatch();
    auto* world = reinterpret_cast<hkpWorld*>(worldData);
    Listener a, b;
    a.id = 1;
    b.id = 2;
    for (int remove = 0; remove < 2; ++remove) {
        void* entries[] = {nullptr, &a, nullptr, &b, nullptr};
        auto& listeners = world->m_constraintListeners;
        listeners.m_data = entries;
        listeners.m_iElementCount = 5;
        listeners.m_iCapacityState = int(0x80000005u);
        order = 0;
        if (remove) hkpWorldCallbackUtil_fireConstraintRemoved(world, expected);
        else hkpWorldCallbackUtil_fireConstraintAdded(world, expected);
        assert(order == (remove ? 43 : 21));
        assert(listeners.m_iElementCount == 2 && entries[0] == &a && entries[1] == &b);
    }
    hkMonitorStream::getInstance().quit();
    hkMemoryRouter::replaceInstance(nullptr);
    checkCpuPool();
    checkCpuQueue();
    checkQuerySplits();
}
