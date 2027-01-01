#pragma once

#include "NiCriticalSection.h"
#include "NiTPointerList.h"
#include "NiTListItem.h"
#include "BSShaderProperty.h"

namespace FnvAccumulator {
// B71300 returns nodes one at a time, never the pointed-to object.
// The owner drains and destroys its volume records before this runs.
template<class T>
struct BorrowedList : NiTPointerList<T*> {
    BorrowedList() : NiTPointerList<T*>{} {}
    ~BorrowedList() { ClearNodes(); }
    void ClearNodes()
    {
        auto* node = this->m_pkHead;
        while (node) {
            auto* next = node->m_pkNext;
            node->m_element = nullptr;
            this->m_kItemCount.Deallocate(node);
            node = next;
        }
        this->m_kItemCount.m_uiCount = 0;
        this->m_pkHead = this->m_pkTail = nullptr;
    }
};

// B988C0 writes the three pointers but not the count at +10.
struct GeometryCache {
    using Node = NiTListItem<NiGeometry*>;
    Node* head = nullptr;
    Node* tail = nullptr;
    Node* cached = nullptr;
    unsigned count;

    virtual ~GeometryCache();
    void Reset();
    void CleanUnusedNodes();
};

struct AlphaPass : BSShaderProperty::ShaderPassEntry {
    AlphaPass();
    ~AlphaPass();
};

struct RoomLock : NiCriticalSection {
    RoomLock();
    ~RoomLock();
};
}

static_assert(sizeof(FnvAccumulator::GeometryCache) == 0x14);
static_assert(sizeof(FnvAccumulator::AlphaPass) == 0x10);
static_assert(sizeof(FnvAccumulator::RoomLock) == 0x80);
