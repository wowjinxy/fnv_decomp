#include "fnv_native_allocator.h"
#include "fnv_win32_geometry_groups.h"

NiGeometryData::RendererData::~RendererData() = default;

void* NiGeometryBufferData::operator new(size_t bytes)
{
    return MemoryManager::Instance().Allocate(bytes);
}
void NiGeometryBufferData::operator delete(void* data) noexcept
{
    MemoryManager::Instance().Deallocate(data);
}

// E8F0F0. A previously detached buffer already has a null owner.
NiGeometryBufferData::~NiGeometryBufferData()
{
    if (m_pkOwnerGroup)
        for (unsigned i = 0; i < m_uiRegisterStreamCount; ++i)
            m_pkOwnerGroup->ReleaseChip(this, i);
    ReleaseBuffers();
    _NiFree_00aa10f0(m_ppkVertexBuffers);
    _NiFree_00aa10f0(m_puiVertexStrides);
    if (m_pkVertexDeclaration)
        m_pkVertexDeclaration->Release();
}

// E8EF10. Release removed chips while callbacks can still see the old arrays.
void NiGeometryBufferData::SetStreamCount(unsigned count)
{
    if (count == m_uiRegisterStreamCount)
        return;
    auto** chips = static_cast<NiVBChip**>(_NiMalloc_00aa1070(count * sizeof(NiVBChip*)));
    auto* strides = static_cast<unsigned*>(_NiMalloc_00aa1070(count * sizeof(unsigned)));
    for (unsigned i = 0; i < count; ++i) {
        chips[i] = i < m_uiRegisterStreamCount ? m_ppkVertexBuffers[i] : nullptr;
        strides[i] = i < m_uiRegisterStreamCount ? m_puiVertexStrides[i] : 0;
    }
    if (m_pkOwnerGroup)
        for (unsigned i = count; i < m_uiRegisterStreamCount; ++i)
            m_pkOwnerGroup->ReleaseChip(this, i);
    MemoryManager::Instance().Deallocate(m_ppkVertexBuffers);
    _NiFree_00aa10f0(m_puiVertexStrides);
    m_ppkVertexBuffers = chips;
    m_puiVertexStrides = strides;
    m_uiRegisterStreamCount = count;
}
