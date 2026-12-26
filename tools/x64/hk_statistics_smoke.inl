static void testStatisticsTree() {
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
    Seen seen;
    seen.init();
    assert(seen.m_iPairCount == 7 && heap.live == 1);
    for (int i = 1; i <= 20; ++i) {
        assert(seen.remember(i * 128));
        assert(!seen.remember(i * 128));
    }
    assert(seen.m_iPairCount > 7 && seen.m_iValueAfterStandIn == 20);
    for (int i = 20; i; --i)
        assert(!seen.remember(i * 128));
    seen.finish();
    assert(!heap.live);
    Collector c{};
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
    assert(heap.live == 1);
    c.writeStatistics(0, 0);
    assert(heap.live == 1 && heap.nodes == 0);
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
    assert(heap.nodes == 0 && heap.live == 1);
    unsigned char bad[] = {'P',0,1,0,1,0,'!',0,0,0,0,0};
    c.hkStreamStatisticsCollector_setDataByCopying(bad, sizeof(bad), false);
    c.makeTree(roots, nullptr);
    assert(!roots.m_data[0]->values[0]); // unknown command exits before summation
    roots.m_data[0]->destroy(1);
    releaseBuffer(roots);
    heap.bufFree(c.m14.m_data, c.m14.getCapacity());
    assert(!heap.live && !heap.nodes);
    hkMemoryRouter::replaceInstance(nullptr);
}
