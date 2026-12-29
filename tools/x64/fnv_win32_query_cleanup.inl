#include "BSShaderAccumulator.h"
#include "NiTListItem.h"
#include "fnv_d3d9_query.h"
#include "fnv_render_cleanup.h"
#include "fnv_native_allocator.h"

namespace FnvAccumulator {
struct VolumeQuery {
    unsigned char boundAndId[0x14];
    RenderQuery* query;
};
using VolumeList = NiTPointerList<ReferenceVolume*>;
static_assert(offsetof(VolumeQuery, query) == 0x14);
static_assert(offsetof(NiTListItem<ReferenceVolume*>, m_element) == 8);
static_assert(offsetof(VolumeList, m_pkHead) == 0 && offsetof(VolumeList, m_kItemCount) == 8);
static_assert(offsetof(BSShaderAccumulator, ReferenceVolumeList) == 0x140);
static_assert(offsetof(BSShaderAccumulator, bWaitingForSunQueury) == 0x40);
static_assert(offsetof(BSShaderAccumulator, pSunTests) == 0x48);
static_assert(sizeof(BSShaderAccumulator::RenderQueryState) == 0x14);
static_assert(offsetof(BSShaderAccumulator::RenderQueryState, m_bQueryPending) == 4);
static_assert(offsetof(BSShaderAccumulator, usQueryCount) == 0x88);
static_assert(offsetof(BSShaderAccumulator, usQuerySize) == 0x8a);
static_assert(offsetof(BSShaderAccumulator, ppOcclusionQuery) == 0x8c);
static_assert(sizeof(RenderQuery) == 4);

// @fnv 0x00b631d0
void ClearQueries(BSShaderAccumulator* accumulator)
{
    auto& a = *accumulator;
    for (unsigned i = 0; i < a.usQuerySize; ++i) {
        if (!a.ppOcclusionQuery[i])
            continue;
        unsigned unused = 0;
        a.ppOcclusionQuery[i]->GetResult(unused, true);
        // PC reloads the table after the poll and again after Release.
        delete a.ppOcclusionQuery[i];
        a.ppOcclusionQuery[i] = nullptr;
    }
    for (auto& slot : a.pSunTests) {
        if (!slot.m_pRenderQuery)
            continue;
        FnvStartup::DiscardQuery(slot.m_pRenderQuery);
        slot.m_bQueryPending = false;
    }
    a.bWaitingForSunQueury = false;

    auto& volumes = a.ReferenceVolumeList;
    auto* node = volumes.m_pkHead;
    // Both 00B6328C and 00B632DF test the live count, not the cursor.
    // The PC routine does not unlink nodes or decrement that count here.
    while (volumes.m_kItemCount.m_uiCount) {
        auto* volume = reinterpret_cast<VolumeQuery*>(node->m_element);
        node = node->m_pkNext;
        if (volume)
            FnvStartup::DiscardQuery(volume->query);
    }

    auto* table = a.ppOcclusionQuery;
    a.usQuerySize = 0;
    a.usQueryCount = 0;
    FnvMemory::Free(table);
    a.ppOcclusionQuery = nullptr;
}
} // namespace FnvAccumulator
