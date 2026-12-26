#pragma once
#include "hkMemoryRouter.h"

using hkSnapshotAddress = unsigned;
struct SnapshotAllocationInfo {
    int size;
    unsigned trace[16];
    int depth;
};
class hkDebugMemorySnapshot {
public:
    hkSnapshotAddress* m_pointers;
    SnapshotAllocationInfo* m_info;
    int m_numPointers;
    void FreeBuffers();
    void Sort();
    void subtract_00dd7090(hkDebugMemorySnapshot& other);
};
static_assert(sizeof(SnapshotAllocationInfo) == 72 && offsetof(SnapshotAllocationInfo, depth) == 68);
static_assert(sizeof(hkDebugMemorySnapshot) == 12 && offsetof(hkDebugMemorySnapshot, m_numPointers) == 8);
static_assert(offsetof(hkMemoryRouter, m_heap) == 16 && offsetof(hkMemoryRouter, m_debug) == 20);
