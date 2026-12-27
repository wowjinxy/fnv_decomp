#include "Ni2DBuffer.h"

namespace FnvTexture {
// @fnv 0x00878f20
// The back buffer owns the renderer data; this lookup borrows the format.
const NiPixelFormat* __fastcall BackBufferFormat(const Ni2DBuffer* buffer)
{
    static_assert(offsetof(Ni2DBuffer, m_spRendererData) == 0x10);
    static_assert(offsetof(Ni2DBuffer::RendererData, m_pkPixelFormat) == 0x0c);
    const auto* data = static_cast<const Ni2DBuffer::RendererData*>(buffer->m_spRendererData);
    return data ? data->m_pkPixelFormat : nullptr;
}
}
