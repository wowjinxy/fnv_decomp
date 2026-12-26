#pragma once
#include "hkArray.h"

// The input is a reference to a caller-owned pointer, not a complete hkArray.
// Negative roots store the negated population until assignGroups runs.
class hkUnionFind {
public:
    hkUnionFind(int** parents, int count);
    int FindRoot(int i);
    void Union(int a, int b);
    void collapseTree();
    void assignGroups(hkArrayBase<int>& sizes);
    int moveBiggestGroupToIndexZero(hkArrayBase<int>& sizes);
    void reindex(int* const* map, int newCount, hkArrayBase<int>& sizes);

    bool isOneGroup() const { return **m_ppIndices == -m_iIndexCount; }
    int* indices() const { return *m_ppIndices; }
    int** m_ppIndices;
    int m_iIndexCount;
};
static_assert(sizeof(hkUnionFind) == 8 && offsetof(hkUnionFind, m_iIndexCount) == 4);
static_assert(sizeof(hkArrayBase<int>) == 12);
