#include <d3d9.h>
#include "fnv_win32_geometry_groups.h"
#include "fnv_win32_d3d9_loader.h"

namespace {
NiUnsharedGeometryGroup* unsharedGroup; // 0126FA34
}

NiUnsharedGeometryGroup* NiUnsharedGeometryGroup::Create()
{
    if (!unsharedGroup)
        unsharedGroup = new NiUnsharedGeometryGroup;
    return unsharedGroup;
}

NiUnsharedGeometryGroup::~NiUnsharedGeometryGroup()
{
    if (unsharedGroup == this)
        unsharedGroup = nullptr;
}

// E94E30: unlike the two pooling policies, each chip owns its buffer.
NiVBChip* NiUnsharedGeometryGroup::CreateChip(NiGeometryBufferData* data, unsigned stream)
{
    unsigned stride = stream < data->m_uiRegisterStreamCount ? data->m_puiVertexStrides[stream] : 0;
    unsigned bytes = data->m_uiVertexDataSize * stride;
    IDirect3DVertexBuffer9* vb = nullptr;
    m_pkD3DDevice->CreateVertexBuffer(bytes, data->m_bIsInitialized ? 0x18 : 8, data->m_uiGroupIndex,
        DAT_0126f0d0 ? D3DPOOL_DEFAULT : D3DPOOL_MANAGED, &vb, nullptr);
    auto* chip = new NiVBChip{};
    if (chip) {
        chip->m_pkVB = vb;
        chip->m_uiSize = bytes;
    }
    return chip;
}

void NiUnsharedGeometryGroup::ReleaseChip(NiGeometryBufferData* data, unsigned stream)
{
    if (stream >= data->m_uiRegisterStreamCount)
        return;
    auto* chip = data->m_ppkVertexBuffers[stream];
    if (!chip)
        return;
    if (chip->m_pkVB)
        chip->m_pkVB->Release();
    if (stream < data->m_uiRegisterStreamCount)
        data->m_ppkVertexBuffers[stream] = nullptr;
    chip->m_pkVB = nullptr;
    delete chip;
}
