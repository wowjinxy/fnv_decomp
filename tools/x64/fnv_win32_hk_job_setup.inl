// @fnv 0x00cbf490
void FnvJobSetup::clearLists()
{
    auto& outerHeap = hkMemoryRouter::getInstance().heap();
    const int count = lists.count;
    auto* items = lists.data;
    for (int i = 0; i < count; ++i)
        items[i].release(hkMemoryRouter::getInstance().heap());
    lists.release(outerHeap);
}
