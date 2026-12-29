#pragma once

#include "NiTListItem.h"
#include "fnv_win32_trivial_array.h"
#include "fnv_win32_shadow_entries.inl"

static_assert(sizeof(BSPortalGraph) == 0x78);
static_assert(offsetof(BSPortalGraph, occluders) == 8 && offsetof(BSPortalGraph, portals) == 0x14);
static_assert(offsetof(BSPortalGraph, rooms) == 0x20 && offsetof(BSPortalGraph, roomRoot) == 0x2c);
static_assert(offsetof(BSPortalGraph, accumulatedRooms) == 0x30);
static_assert(offsetof(BSPortalGraph, alwaysRender) == 0x3c && offsetof(BSPortalGraph, portalRoot) == 0x4c);
static_assert(offsetof(BSPortalGraph, attach) == 0x50 && offsetof(BSPortalGraph, detach) == 0x5c);
static_assert(offsetof(BSPortalGraph, unbound) == 0x68);

// 010840E4: BSSimpleArray<NiPointer<NiNode>,1024>. These four slots
// do not share ownership semantics with the borrowed NiNode* array.
using UnboundNodes = BSSimpleArray<NiPointer<NiNode>>;
using UnboundNode = NiPointer<NiNode>;
template<> UnboundNode* UnboundNodes::_Allocate(unsigned n)
{
    return static_cast<UnboundNode*>(FormHeap_Allocate(n * sizeof(UnboundNode)));
}
template<> void UnboundNodes::_Deallocate(UnboundNode* p) { FormHeapFreeAndLog_00401030(p); }
template<> UnboundNode* UnboundNodes::_Reallocate(UnboundNode* p, unsigned n)
{
    return static_cast<UnboundNode*>(Reallocate(p, n * sizeof(UnboundNode)));
}
template<> UnboundNodes::BSSimpleArray() : pBuffer(nullptr), iSize(0), SimpleArrayStorage(0) {}

// 0087D480 -> 006C6200 -> 00822820 destroys populated slots in order.
template<> UnboundNodes::~BSSimpleArray()
{
    if (pBuffer) {
        for (unsigned i = 0; i < iSize; ++i)
            pBuffer[i].~UnboundNode();
        _Deallocate(pBuffer);
        pBuffer = nullptr;
        SimpleArrayStorage = iSize = 0;
    }
}

namespace {
template<class T>
void ClearBorrowedPortalEntries(NiTPointerList<T*>& entries)
{
    NiTPointerAllocator<unsigned> pool;
    for (auto* current = entries.m_pkHead; current;) {
        auto* next = current->m_pkNext;
        current->m_element = nullptr;
        pool.Deallocate(current);
        current = next;
    }
    entries.m_pkHead = entries.m_pkTail = nullptr;
    entries.m_kItemCount.m_uiCount = 0;
}
}

PortalRoomList::~PortalRoomList() { ClearShadowQueue<NiRefObject>(*this); }

// 00C5A9D0, 00C5AC00. The explicit first pass precedes the ordinary
// reverse member destruction (unbound, detach, attach, ..., accumulated rooms).
BSPortalGraph::BSPortalGraph() : alwaysRender(0, 1) {}

BSPortalGraph::~BSPortalGraph()
{
    ClearBorrowedPortalEntries(portals);
    ClearShadowQueue<NiRefObject>(rooms);
    ClearBorrowedPortalEntries(occluders);
    for (unsigned i = 0; i < alwaysRender.m_usSize; ++i)
        alwaysRender.m_pBase[i] = static_cast<NiAVObject*>(nullptr);
    alwaysRender.m_usSize = alwaysRender.m_usESize = 0;
    roomRoot = static_cast<NiRefObject*>(nullptr);
    portalRoot = static_cast<NiNode*>(nullptr);
}

// 00413F40
NiTPointerList<BSOcclusionPlane*>& BSPortalGraph::GetOccluderList() { return occluders; }
