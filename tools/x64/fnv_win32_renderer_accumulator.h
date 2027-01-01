#pragma once

#include <stddef.h>
#include "NiRenderer.h"

namespace FnvAccumulator {
// 0043C4B0 -> 004DC540 -> 0066B0D0. The renderer owns a reference
// independent of the one retained by BSShaderManager.
inline void SetRendererAccumulator(NiObject* next, NiRenderer* receiver = NiRenderer::ms_pRenderer)
{
    static_assert(offsetof(NiRenderer, m_spAccum) == 0x08);
    auto& slot = receiver->m_spAccum;
    if (slot == next)
        return;
    if (slot)
        slot->NiRefObject::DecRefCount();
    slot = next;
    if (slot)
        slot->NiRefObject::IncRefCount();
}
}
