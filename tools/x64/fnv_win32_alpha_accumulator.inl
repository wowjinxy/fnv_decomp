// 010A13AC. The stream and comparison slots forward to NiObject.
#include "fnv_win32_ni_accumulator.h"
#include "NiAlphaProperty.h"

static_assert(offsetof(NiGeometry, m_PropertyState) == 0x9c);
static_assert(offsetof(NiAlphaProperty, m_uFlags) == 0x18);
static_assert(offsetof(NiGeometry, m_uFlags) == 0x30);

NiAlphaAccumulator::~NiAlphaAccumulator() = default;
const NiRTTI* NiAlphaAccumulator::GetRTTI() const { return &ms_kRTTI; }

// A9B730: register the clone before copying flags. Interface sorting
// stays at its constructor default; no camera or queued items are copied.
NiObject* NiAlphaAccumulator::MakeClone(CloningProcess& cloning)
{
    auto* copy = new NiAlphaAccumulator;
    CopyMemberData(copy, cloning);
    copy->m_bObserveNoSortHint = m_bObserveNoSortHint;
    copy->m_bSortByClosestPoint = m_bSortByClosestPoint;
    return copy;
}

namespace {
void RegisterAlpha(NiAlphaAccumulator& accumulator, NiGeometry* item, NiRenderer* renderer)
{
    auto* alpha = static_cast<NiAlphaProperty*>(item->m_PropertyState.m_aspProps[0]);
    const auto flags = alpha->m_uFlags;
    if ((flags & 1) && !(accumulator.m_bObserveNoSortHint && (flags & 0x2000)) && !(item->m_uFlags & 0x40))
        accumulator.AppendGeometry(item);
    else
        item->RenderImmediate(renderer);
}
}

bool NiAlphaAccumulator::RegisterObject(NiGeometry* item)
{
    RegisterAlpha(*this, item, NiRenderer::ms_pRenderer); // A9B850
    return true;
}

void NiAlphaAccumulator::RegisterObjectArray(NiVisibleArray* visible)
{
    // A9B790 snapshots renderer and count, not the data pointer. Do not
    // route through a subclass override of the single-item entry point.
    auto* renderer = NiRenderer::ms_pRenderer;
    const unsigned count = visible->count;
    for (unsigned i = 0; i < count; ++i)
        RegisterAlpha(*this, visible->items[i], renderer);
}

void NiAlphaAccumulator::Sort() { SortByDepth(m_bInterfaceSort, m_bSortByClosestPoint); }
