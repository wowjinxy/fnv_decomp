// @fnv 0x00d05b50
FnvJobSetup& FnvJobSetup::assign(const FnvJobSetup& source)
{
    rules = source.rules;
    enabled = source.enabled;
    processorCount = source.processorCount;
    auto& heap = hkMemoryRouter::getInstance().heap();
    const int oldCount = lists.count;
    const int n = source.lists.count;
    const int common = n < oldCount ? n : oldCount;
    const int reserved = lists.capacity & 0x3fffffff;
    if (reserved < n) {
        const int grown = reserved * 2;
        hkArrayUtil::_reserve(heap, &lists, n < grown ? grown : n, sizeof(*lists.data));
    }
    for (int i = n; i < oldCount; ++i)
        lists.data[i].release(hkMemoryRouter::getInstance().heap());

    // D05C30: existing lists keep their buffer if it fits. A larger
    // allocation can change capacity, but not the copied element count.
    for (int i = 0; i < common; ++i) {
        auto& dst = lists.data[i];
        const auto& src = source.lists.data[i];
        auto& innerHeap = hkMemoryRouter::getInstance().heap();
        const int cap = dst.capacity & 0x3fffffff;
        if (cap < src.count) {
            if (dst.capacity >= 0)
                innerHeap.bufFree(dst.data, cap * sizeof(int));
            int bytes = src.count * sizeof(int);
            dst.data = static_cast<int*>(innerHeap.bufAlloc(bytes));
            dst.capacity = bytes / 4;
        }
        dst.count = src.count;
        for (int k = 0; k < src.count; ++k)
            dst.data[k] = src.data[k];
    }
    // D05CE8: newly constructed lists use the allocator's returned
    // length for both count and capacity, unlike the assignment above.
    for (int i = common; i < n; ++i) {
        const auto& src = source.lists.data[i];
        auto& dst = lists.data[i];
        dst = {nullptr, 0, static_cast<int>(0x80000000u)};
        int count = src.count;
        auto& innerHeap = hkMemoryRouter::getInstance().heap();
        if (count) {
            int bytes = count * sizeof(int);
            dst.data = static_cast<int*>(innerHeap.bufAlloc(bytes));
            count = bytes / 4;
        }
        dst.count = count;
        if (count)
            dst.capacity = count;
        for (int k = 0; k < count; ++k)
            dst.data[k] = src.data[k];
    }
    lists.count = n;
    return *this;
}
