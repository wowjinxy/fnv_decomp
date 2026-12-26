#include <fnv_win32_hk_world_stats.h>

static void testCollectorWalk() {
    using namespace FnvHkStats;
    struct Heap : bhkMemoryAllocator {
        void* frees[16]{};
        int sizes[16]{};
        int count = 0, queries = 0;
        void blockFree(void* p, int n) override {
            if (p) {
                assert(count < 16);
                frees[count] = p;
                sizes[count++] = n;
                bhkMemoryAllocator::blockFree(p, n);
            }
        }
        void* bufAlloc(int& bytes) override {
            bytes += 16;
            return blockAlloc(bytes);
        }
        int getAllocatedSize(const void* p, int n) override {
            assert(p);
            ++queries;
            return n + 2;
        }
    } heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    {
        struct Capture : hkStatisticsCollector {
            Capture() : hkStatisticsCollector(nullptr) {}
            int used = 0, allocated = 0, expectedKind = 3;
            void addReferencedObject(const char*, const void*, int) override { std::abort(); }
            void addObject(const hkClass*, const char*, const void*, int) override { std::abort(); }
            void beginObject(const char*) override { std::abort(); }
            void endObject() override { std::abort(); }
            void AddMemoryChunk(int kind, const char*, const void*, int size, int actual) override {
                assert(kind == expectedKind);
                used = size;
                allocated = actual;
            }
        } capture;
        char bytes[32]{};
        hkArray<char> entries(bytes, 2, 4);
        reportWorldArray(&capture, "CollAgtPtr", entries, 8);
        assert(!heap.queries && !capture.used);
        capture.m_includeUnmanagedArrayMemory = 1;
        reportWorldArray(&capture, "CollAgtPtr", entries, 8);
        assert(heap.queries == 1 && capture.used == 16 && capture.allocated == 34);
        void* listeners[4]{};
        hkArray<void*> list(listeners, 3, 4);
        list.m_iCapacityState |= 0x40000000;
        reportWorldArray(&capture, "OvrlapLisPtr", list);
        assert(heap.queries == 2 && capture.used == 12 && capture.allocated == 18);
        capture.expectedKind = 1;
        capture.addNormalChunk("ChildShapeAabbs", bytes, 32, 0);
        assert(heap.queries == 3 && capture.used == 32 && capture.allocated == 34);
        heap.queries = 0;
    }
    struct Sample : hkReferencedObject {
        mutable int visits = 0;
        mutable const hkClass* observed = nullptr;
        const hkClass* type = nullptr;
        const hkClass* getClassType() const override { return type; }
        void calcContentStatistics(hkStatisticsCollector* c, const hkClass* cls) const override {
            ++visits;
            observed = cls;
            c->addReferencedObject("cycle", this, 0);
        }
    } first, second;
    hkVtableClassRegistry registry;
    const void* table;
    std::memcpy(&table, &first, sizeof(table));
    registry.RegisterVtable(table, &g_01268748); // size 8
    first.type = &g_012691c8; // size 4; direct class wins, size uses registry
    first.m_memSizeAndFlags = 0x8000;
    second.m_memSizeAndFlags = 0x801f;

    auto* storage = heap.blockAlloc(sizeof(Collector));
    std::memset(storage, 0xcd, sizeof(Collector));
    auto* stream = ::new (storage) Collector(&registry, 240);
    hkStatisticsCollector* base = stream;
    assert(base->getReferenceCount() == 1 && !base->m_includeUnmanagedArrayMemory);
    assert(!stream->m14.m_iElementCount && stream->m14.getCapacity() == 256);
    assert(!base->findClass(nullptr) && !base->referencedSize(&first));
    base->m_includeUnmanagedArrayMemory = 1;
    assert(base->referencedSize(&first) == 8 && base->referencedSize(&second) == 31);
    base->addReferencedObject("xy", &first, 0);
    base->addReferencedObject(nullptr, &first, 0);
    base->addReferencedObject(nullptr, &second, 1);
    assert(first.observed == first.type && second.observed == &g_01268748);
    assert(first.visits == 1 && second.visits == 1 && heap.queries == 1);
    unsigned char expected[] = {'P',4,8,0,10,0,'x','y',0,0, 'p',0,0,0,0,0};
    assert(stream->m14.m_iElementCount == sizeof(expected));
    assert(!std::memcmp(stream->m14.m_data, expected, sizeof(expected)));
    int plain = 0;
    base->addObject(&g_012691c8, "z", &plain, 0);
    base->addObject(&g_012691c8, "z", &plain, 0);
    assert(reports == 1 && reported == &g_012691c8 && reportedObject == &plain);
    reports = 0;
    unsigned char plainRecord[] = {'P',2,4,0,6,0,'z',0,'p',0,0,0,0,0};
    assert(!std::memcmp(stream->m14.m_data + sizeof(expected), plainRecord, sizeof(plainRecord)));
    stream->m14.m_iElementCount = 0;
    base->beginObject(nullptr);
    base->AddMemoryChunk(3, nullptr, nullptr, 0, 0);
    base->addNormalChunk("n", &plain, 12, 0);
    base->endObject();
    unsigned char chunks[] = {'P',0,0,0,0,0,'C',2,12,0,16,0,'n',0,'p',0,0,0,0,0};
    assert(stream->m14.m_iElementCount == sizeof(chunks));
    assert(!std::memcmp(stream->m14.m_data, chunks, sizeof(chunks)));
    stream->m14.m_iElementCount = 256 - 70;
    base->addObject(&g_01268748, nullptr, stream, 0);
    base->endObject();
    assert(!reports && stream->m14.m_iElementCount == 186);
    --stream->m14.m_iElementCount;
    base->addObject(&g_01268748, nullptr, stream, 1);
    assert(reports == 1 && reportedObject == stream && stream->m14.m_iElementCount == 185);
    reports = 0;
    auto* map = reinterpret_cast<void*>(stream->seen.m_uiStandInValue);
    auto* buffer = stream->m14.m_data;
    const int cap = stream->m14.m_iCapacityState;
    stream->beginWalk(0);
    assert(stream->m14.m_iElementCount == 185 && stream->seen.remember(0x70));
    stream->endWalk();
    assert(stream->m14.m_iElementCount == 185 && stream->seen.remember(0x70));
    stream->clearStream();
    assert(!stream->m14.m_iElementCount && !stream->seen.m_iValueAfterStandIn);
    assert(buffer == stream->m14.m_data && cap == stream->m14.m_iCapacityState);
    assert(map == reinterpret_cast<void*>(stream->seen.m_uiStandInValue));
    int visits = first.visits;
    base->addReferencedObject("again", &first, 0);
    assert(first.visits == visits + 1);
    base->m_memSizeAndFlags = 0x802c;
    base->m_clientData = 42;
    int mark = heap.count;
    delete base;
    assert(heap.count == mark + 3 && heap.frees[mark] == map);
    assert(heap.frees[mark+1] == buffer && heap.sizes[mark+1] == 256);
    assert(heap.frees[mark+2] == storage && heap.sizes[mark+2] == 0x802c);
    hkMemoryRouter::replaceInstance(nullptr);
}

void testLeakTracking();
static void testStatisticsTree() {
    testCollectorWalk();
    using namespace FnvHkStats;
    struct MonitorHeap : bhkMemoryAllocator {
        int queries = 0;
        int getAllocatedSize(const void* p, int bytes) override {
            assert(p == this && bytes == 31);
            ++queries;
            return 48;
        }
        int live = 0, nodes = 0, nodeFrees = 0;
        void* order[24]{};
        void* blockAlloc(int bytes) override {
            ++live;
            if (bytes == sizeof(Node))
                ++nodes;
            void* p = bhkMemoryAllocator::blockAlloc(bytes);
            std::memset(p, 0xcd, bytes);
            return p;
        }
        void blockFree(void* p, int bytes) override {
            if (!p) {
                assert(bytes == 0);
                return;
            }
            assert(live > 0 && p);
            if (bytes == sizeof(Node)) {
                assert(nodes > 0 && nodeFrees < 24);
                --nodes;
                order[nodeFrees++] = p;
            }
            --live;
            bhkMemoryAllocator::blockFree(p, bytes);
        }
    } heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    assert(hkStatisticsCollector_getAllocatedSize(nullptr, 31) == 31 && !heap.queries);
    assert(hkStatisticsCollector_getAllocatedSize(&heap, 31) == 48 && heap.queries == 1);
    const char* labels[] = {"Unknown", "Object ", "Normal ", "Alloc'd", "Array  ", "Other  ", "Unknown"};
    for (int i = -1; i <= 5; ++i)
        assert(!std::strcmp(hkStatisticsCollector_memoryTypeToCstring(i), labels[i + 1]));
    {
        FnvHkErrorKeys game;
        Reports log;
        FnvHkDefaultError err(Reports::record, &log);
        assert(err.m_referenceCount == 1 && err.callback == Reports::record && err.user == &log);
        hkError& api = err;
        for (int i = 0; i < 2; ++i) {
            game.disable(0x70, 1);
            api.setEnabled(0x70, false);
        }
        assert(game.m_iValueAfterStandIn == 1 && err.filters.m_iValueAfterStandIn == 1);
        game.disable(0xf0, 1);
        api.setEnabled(0xf0, false);
        assert(!api.isEnabled(0x70));
        game.enable(0x70);
        api.setEnabled(0x70, true);
        assert(game.get(0x70, 7) == 7 && game.get(0xf0, 0) == 1);
        assert(api.isEnabled(0x70) && !api.isEnabled(0xf0));
        api.beginSection(17, nullptr);
        api.beginSection(-12, "section");
        game.reset();
        err.enableAll();
        assert(game.get(0xf0, 7) == 7 && api.isEnabled(0xf0));
        assert(err.ids.count == 2 && err.ids.data[0] == 17 && err.ids.data[1] == -12);
        api.endSection();
        assert(err.ids.count == 1);
        api.setEnabled(17, false);
        assert(!api.message(3, -1, "hidden", "test", 1) && !log.count);
        api.enableAll();
        assert(!api.message(1, -1, "section", "test", 2));
        assert(log.count == 1 && !std::strcmp(log.first, "test(2): [0x00000011] Warning : section\n"));
        log.count = 0;
        assert(!api.message(0, 0, "plain %s", nullptr, 0));
        assert(log.count == 1 && !std::strcmp(log.first, "plain %s\n"));
        assert(!FnvHkTrace::instance);
        auto* tracer = FnvHkTrace::acquire();
        assert(tracer && tracer == FnvHkTrace::acquire() && tracer->m_referenceCount == 1);
        testLeakTracking();
        assert(tracer == FnvHkTrace::acquire() && tracer->m_referenceCount == 1);
        FnvHkTrace::Tree tree{nullptr, 0, int(0x80000000u), &heap};
        assert(!tree.capture(tracer) && !tree.nodes);
        unsigned out[4] = {9, 8, 7, 6};
        assert(!tree.insert(out, tracer->capture(out, 4)) && out[0] == 9);
        assert(tree.count == 1 && tree.nodes[0].parent == -1 && tree.nodes[0].child == -1);
        unsigned a[] = {11, 22, 33}, b[] = {44, 22, 33};
        int first = tree.insert(a, 3), next = tree.insert(b, 3);
        assert(first == 3 && next == 4 && tree.insert(a, 3) == first && tree.count == 5);
        assert(tree.read(next, out, 2) == 2 && out[0] == 44 && out[1] == 22 && out[2] == 7);
        assert(tree.read(first, out, 4) == 3 && !std::memcmp(out, a, sizeof(a)) && out[3] == 6);
        heap.bufFree(tree.nodes, (tree.capacity & 0x3fffffff) * sizeof(FnvHkTrace::Node));
    }
    assert(!heap.live);
    Seen seen;
    seen.init();
    assert(seen.m_iPairCount == 7 && heap.live == 1);
    // All four keys hash to slot 7. Probe through zero and close the
    // gap after removing both a middle slot and the head of the cluster.
    const int keys[] = {0x70, 0xf0, 0x170, 0x1f0};
    for (int i = 0; i < 4; ++i) {
        assert(seen.insert(heap, keys[i], i + 10));
        assert(seen.FindSlot(keys[i]) == ((7 + i) & 7));
    }
    assert(!seen.hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(keys[1]));
    assert(seen.hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(keys[1]) == 1);
    seen.RemoveEntry(7);
    assert(seen.m_iValueAfterStandIn == 2 && seen.FindSlot(keys[2]) == 7 && seen.FindSlot(keys[3]) == 0);
    assert(seen.valueAt(7) == 12 && seen.valueAt(0) == 13);
    seen.clear();
    assert(!seen.m_iValueAfterStandIn && seen.valueAt(7) == 12 && seen.valueAt(0) == 13);
    int words[16]{};
    FUN_00cb18f0_t borrowed{reinterpret_cast<int>(words), static_cast<int>(0x80000008u), 7};
    borrowed.clear();
    assert(borrowed.m_iValueAfterStandIn == 0x80000000u);
    for (int i = 0; i < 8; ++i)
        assert(words[2*i] == -1 && words[2*i+1] == 0);
    borrowed.insert(heap, keys[0], 22);
    borrowed.release(heap);
    assert(words[14] == -1 && words[15] == 22 && heap.live == 1);
    for (int i = 1; i <= 20; ++i) {
        assert(seen.remember(i * 128));
        assert(!seen.remember(i * 128));
    }
    assert(seen.m_iPairCount > 7 && seen.m_iValueAfterStandIn == 20);
    for (int i = 20; i; --i)
        assert(!seen.remember(i * 128));
    seen.finish();
    assert(!heap.live);
    {
    Collector c(nullptr, 0);
    // Parent owns 8/16 bytes. Merge repeated children, use zero-size fallback,
    // keep unnamed records distinct and put the parent's own charge first.
    unsigned char commands[] = {
        'P',2,8,0,16,0,'A',0, 'C',2,3,0,0,0,'B',0,
        'C',2,4,0,6,0,'B',0, 'C',0,1,0,0,0, 'p',0,0,0,0,0,
        'C',2,0xfe,0xff,0,0,'Z',0
    };
    c.hkStreamStatisticsCollector_setDataByCopying(commands, sizeof(commands), false);
    Nodes roots;
    Names names;
    c.makeTree(roots, &names);
    assert(roots.getSize() == 1 && names.getSize() == 5 && heap.nodes == 6);
    auto* root = roots.m_data[0];
    assert(root->parent == nullptr && !std::strcmp(root->name, "/") && root->type == 1);
    assert(root->reserved == 0xcdcdcdcd && root->time == 0 && !root->flags);
    assert(root->values[0] == 65550 && root->values[1] == 65560);
    assert(root->children.getSize() == 2 && root->counts[0] == 0);
    auto* a = root->children.m_data[0];
    assert(a->parent == root && a->values[0] == 16 && a->values[1] == 26);
    assert(a->children.getSize() == 3 && a->name == names.m_data[0].text());
    auto** kids = a->children.m_data;
    assert(!std::strcmp(kids[0]->name, "self") && kids[0]->values[0] == 8);
    assert(!std::strcmp(kids[1]->name, "B") && kids[1]->values[1] == 9);
    assert(kids[1]->counts[0] == 2 && kids[1]->counts[1] == 2);
    assert(!std::strcmp(kids[2]->name, "?"));
    for (int i = 2; i < 8; ++i)
        assert(!a->counts[i] && !a->values[i]);
    const auto* first = kids[0];
    const auto* last = kids[2];
    root->children.m_iCapacityState |= 0x40000000;
    root->destroy(1);
    assert(!heap.nodes && heap.order[0] == first && heap.order[2] == last);
    assert(heap.order[3] == a && heap.order[5] == root);
    assert(!std::strcmp(names.m_data[0].text(), "A"));
    for (int i = 0; i < names.getSize(); ++i)
        names.m_data[i].release();
    heap.bufFree(names.m_data, names.getCapacity() * sizeof(Name));
    releaseBuffer(roots);
    assert(heap.live == 2);
    c.writeStatistics(0, 0);
    assert(heap.live == 2 && heap.nodes == 0);
    unsigned char swapped[] = {'C', 0, 1, 2, 3, 4};
    c.hkStreamStatisticsCollector_setDataByCopying(swapped, sizeof(swapped), true);
    Node existing(nullptr, "reuse", 1);
    Node* children[] = {nullptr, nullptr};
    existing.children._useExternalArray(children, 2);
    existing.children.m_iElementCount = 0;
    auto* extra = add(nullptr, "extra", 1, 0, nullptr);
    Node* items[] = {&existing, extra, nullptr};
    Nodes reused(items, 3, 3);
    c.makeTree(reused, nullptr);
    assert(reused.getSize() == 1 && reused.m_data[0] == &existing && heap.nodes == 1);
    assert(existing.values[0] == 258 && existing.values[1] == 772);
    assert(children[0]->name != nullptr && !std::strcmp(children[0]->name, "?"));
    existing.children.m_iElementCount = 2; // null second slot
    assert(existing.destroy(2) == &existing);
    assert(!existing.children.m_data && existing.children.m_iCapacityState == int(0x80000000));
    existing.destroy(0);
    releaseBuffer(reused);
    assert(heap.nodes == 0 && heap.live == 2);
    unsigned char bad[] = {'P',0,1,0,1,0,'!',0,0,0,0,0};
    c.hkStreamStatisticsCollector_setDataByCopying(bad, sizeof(bad), false);
    c.makeTree(roots, nullptr);
    assert(!roots.m_data[0]->values[0]); // unknown command exits before summation
    roots.m_data[0]->destroy(1);
    releaseBuffer(roots);
    }
    assert(!heap.live && !heap.nodes);
    hkMemoryRouter::replaceInstance(nullptr);
}
