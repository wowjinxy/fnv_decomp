#include "fnv_win32_hk_union_find.h"
#include "hkMemoryRouter.h"

// @fnv 0x00d27f70
hkUnionFind::hkUnionFind(int** parents, int count)
    : m_ppIndices(parents), m_iIndexCount(count)
{
    for (int i = 0; i < count; ++i)
        indices()[i] = -1;
}

// @fnv 0x00d27fb0
int hkUnionFind::FindRoot(int i)
{
    int root = i;
    while (indices()[root] >= 0)
        root = indices()[root];
    while (indices()[i] >= 0) {
        const int next = indices()[i];
        indices()[i] = root;
        i = next;
    }
    return root;
}

// @fnv 0x00d28030
void hkUnionFind::Union(int a, int b)
{
    const int i = FindRoot(a);
    const int j = FindRoot(b);
    if (i == j) return;
    // The lowest root wins, not the largest set. assignGroups needs
    // the root to have been numbered before any of its children.
    const int first = i < j ? i : j;
    const int second = i < j ? j : i;
    indices()[first] += indices()[second];
    indices()[second] = first;
}

// @fnv 0x00d280e0
void hkUnionFind::collapseTree()
{
    for (int i = 0; i < m_iIndexCount; ++i) {
        int& parent = indices()[i];
        while (parent >= 0 && indices()[parent] >= 0)
            parent = indices()[parent];
    }
}

// @fnv 0x00d28120
void hkUnionFind::assignGroups(hkArrayBase<int>& sizes)
{
    collapseTree();
    int group = 0;
    for (int i = 0; i < m_iIndexCount; ++i) {
        const int parent = indices()[i];
        if (parent < 0) {
            auto& heap = hkMemoryRouter::getInstance().heap();
            if (sizes.getSize() == sizes.getCapacity())
                hkArrayUtil::_reserveMore(heap, &sizes, sizeof(int));
            sizes.m_data[sizes.m_iElementCount++] = -parent;
            indices()[i] = group++;
        } else {
            indices()[i] = indices()[parent];
        }
    }
}

// @fnv 0x00d281b0
int hkUnionFind::moveBiggestGroupToIndexZero(hkArrayBase<int>& sizes)
{
    int largest = 0;
    for (int i = 1; i < sizes.getSize(); ++i)
        if (sizes[i] > sizes[largest]) largest = i;
    if (!largest) return 0;

    int bytes = sizes.getSize() * sizeof(int);
    auto* map = static_cast<int*>(hkMemoryRouter::getInstance().temp().bufAlloc(bytes));
    for (int i = 0; i < sizes.getSize(); ++i) map[i] = i;
    map[0] = largest;
    map[largest] = 0;
    const int first = sizes[0];
    sizes[0] = sizes[largest];
    sizes[largest] = first;
    for (int i = 0; i < m_iIndexCount; ++i)
        indices()[i] = map[indices()[i]];
    if (bytes / 4)
        hkMemoryRouter::getInstance().temp().bufFree(map, (bytes / 4) * 4);
    return largest;
}
