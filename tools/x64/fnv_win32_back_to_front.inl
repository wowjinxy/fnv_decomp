// 010A23AC. Geometry, camera and any external sort list are borrowed.
#include "fnv_win32_ni_accumulator.h"
#include "NiCamera.h"
#include "fnv_native_allocator.h"
#include "fnv_scene_bounds.h"
#include <new>

namespace {
using GeometryList = NiBackToFrontAccumulator::ItemList;
void DrainGeometry(GeometryList& list)
{
    while (list.m_kItemCount.m_uiCount) {
        auto* head = list.m_pkHead;
        list.m_pkHead = head->m_pkNext;
        if (list.m_pkHead)
            list.m_pkHead->m_pkPrev = nullptr;
        else
            list.m_pkTail = nullptr;
        head->m_element = nullptr;
        list.m_kItemCount.Deallocate(head);
        --list.m_kItemCount.m_uiCount;
    }
}
}

// AA0DC0 releases scratch first, then drains by count. B71300 finishes
// the embedded list by following links even if the count has reached zero.
NiBackToFrontAccumulator::~NiBackToFrontAccumulator()
{
    _NiFree_00aa10f0(m_ppkItems);
    _NiFree_00aa10f0(m_pfDepths);
    DrainGeometry(m_kItems);
    while (auto* node = m_kItems.m_pkHead) {
        m_kItems.m_pkHead = node->m_pkNext;
        node->m_element = nullptr;
        m_kItems.m_kItemCount.Deallocate(node);
    }
    m_kItems.m_pkTail = nullptr;
}

NiObject* NiBackToFrontAccumulator::MakeClone(CloningProcess& cloning)
{
    auto* copy = new NiBackToFrontAccumulator;
    CopyMemberData(copy, cloning); // AA0F50 -> AA1000 -> A5D450
    return copy;
}

// B58570 / 43A010: the unsigned pointer pool owns the 12-byte nodes.
void NiBackToFrontAccumulator::AppendGeometry(NiGeometry* item)
{
    auto* node = ::new (m_kItems.m_kItemCount.Allocate()) NiTListItem<NiGeometry*>;
    node->m_element = item;
    node->m_pkNext = nullptr;
    node->m_pkPrev = m_kItems.m_pkTail;
    if (m_kItems.m_pkTail)
        m_kItems.m_pkTail->m_pkNext = node;
    else
        m_kItems.m_pkHead = node;
    m_kItems.m_pkTail = node;
    ++m_kItems.m_kItemCount.m_uiCount;
}

void NiBackToFrontAccumulator::RegisterObjectArray(NiVisibleArray* visible)
{
    const auto count = visible->count;
    for (unsigned i = 0; i < count; ++i)
        AppendGeometry(visible->items[i]); // AA0E60, not the single-object virtual
}

// AA0D00: a missing renderer leaves even the camera and cursor intact.
void NiBackToFrontAccumulator::FinishAccumulating()
{
    auto* renderer = NiRenderer::ms_pRenderer;
    if (!renderer)
        return;
    Sort();
    m_iCurrItem = m_iNumItems;
    while (m_iCurrItem) {
        auto* item = m_ppkItems[--m_iCurrItem];
        if (!item)
            break;
        item->RenderImmediate(renderer);
    }
    DrainGeometry(m_kItems);
    NiAccumulator::FinishAccumulating();
}

void NiBackToFrontAccumulator::Sort() { SortByDepth(false, false); }

// This unit supplies the const overloads to the culler, VATS, credits
// and destructible object code too. 6815C0 returns the first field of
// the bound (its center); the historical name doesn't imply a navmesh.
const NiBound& NiAVObject::GetBoundingVolume() const
{
    return *FnvScene::BoundOrDefault(reinterpret_cast<NiBound*>(m_kWorldBound)); // 43D450
}

const NiPoint3& NiBound::GetNavMeshData() const { return m_kCenter; }

// AA0C00 and A9B570: do not recompute the list selection on each frame.
void NiBackToFrontAccumulator::SortByDepth(bool interfaceSort, bool closest)
{
    if (!m_kItemsToSortAndRender)
        m_kItemsToSortAndRender = &m_kItems;
    m_iNumItems = m_kItemsToSortAndRender->m_kItemCount.m_uiCount;
    if (!m_iNumItems)
        return;
    if (m_iNumItems > m_iMaxItems) {
        _NiFree_00aa10f0(m_ppkItems);
        m_iMaxItems = m_iNumItems;
        m_ppkItems = static_cast<NiGeometry**>(_NiMalloc_00aa1070(m_iMaxItems * sizeof(NiGeometry*)));
        _NiFree_00aa10f0(m_pfDepths);
        m_pfDepths = static_cast<float*>(_NiMalloc_00aa1070(m_iMaxItems * sizeof(float)));
    }

    const auto& r = m_pkCamera->m_kWorld.m_Rotate.m_pEntry;
    const float x = r[0][0], y = r[1][0], z = r[2][0];
    auto* pos = m_kItemsToSortAndRender->m_pkHead;
    for (int i = 0; i < m_iNumItems; ++i) {
        auto* item = m_ppkItems[i] = pos->m_element;
        pos = pos->m_pkNext;
        if (interfaceSort) {
            m_pfDepths[i] = item->m_kWorld.m_Translate.y;
        } else {
            const auto& bound = static_cast<const NiAVObject*>(item)->GetBoundingVolume();
            const auto& center = bound.GetNavMeshData();
            const float depth = y * center.y + x * center.x + z * center.z;
            m_pfDepths[i] = closest ? depth - bound.m_fRadius : depth;
        }
    }
    QuickSort(0, m_iNumItems - 1);
}
