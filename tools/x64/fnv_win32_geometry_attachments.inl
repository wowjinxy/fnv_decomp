#include "NiScreenTexture.h"
#include "NiTriShapeData.h"
#include "NiTriStripsData.h"
#include "NiRTTI.h"
#include "BSShaderStage.h"

static_assert(offsetof(FnvPartition, m_usStrips) == 0x22);
static_assert(offsetof(NiGeometryData, m_pkNormal) == 0x24 && offsetof(NiGeometryData, m_pkColor) == 0x28);
static_assert(offsetof(NiGeometryData, m_usDataFlags) == 0xc && offsetof(NiScreenTexture, m_usDirtyFlags) == 0x18);

NiGeometryGroup::~NiGeometryGroup()
{
    if (m_pkD3DDevice)
        m_pkD3DDevice->Release();
}

void NiGeometryGroup::AddObject(NiGeometryBufferData* buffer)
{
    FnvWin32InterlockedIncrement(reinterpret_cast<volatile long*>(&m_uiRefCount));
    buffer->m_pkOwnerGroup = this;
}

// E94A30 doesn't publish the buffer. E94DE0 and E95500 do.
void NiGeometryGroup::AttachScreen(NiScreenTexture* screen, bool publish, bool dirty)
{
    if (screen->m_pkBuffData)
        return;
    auto* buffer = new NiGeometryBufferData;
    if (publish)
        screen->m_pkBuffData = buffer;
    buffer->m_uiValue1 = 0x01400000;
    AddObject(buffer);
    if (dirty)
        screen->m_usDirtyFlags = 0xffff;
}

static bool geometryKind(const NiGeometryData* data, const NiRTTI& kind)
{
    for (auto* type = data->GetRTTI(); type; type = type->m_pkBaseRTTI)
        if (type == &kind)
            return true;
    return false;
}

// E948F0 / E953C0
void NiGeometryGroup::AttachGeometry(NiGeometryData* data, FnvPartition* part, bool dirty)
{
    void*& slot = part ? part->m_pkBuffData : data->m_pkBuffData;
    if (slot)
        return;
    auto* buffer = new NiGeometryBufferData;
    if (part ? part->m_usStrips != 0 :
        (!geometryKind(data, NiTriShapeData::ms_kRTTI) && geometryKind(data, NiTriStripsData::ms_kRTTI)))
        buffer->m_eRequestType = 5;
    slot = buffer;
    unsigned flags = data->m_pkColor ? 0x400000 : 0;
    if (data->m_pkNormal)
        flags |= (data->m_usDataFlags & 0xf000) ? 0xa00000 : 0x800000;
    unsigned stages = data->m_usDataFlags & 1;
    if (stages > BSStageState::maxBlendStages)
        stages = BSStageState::maxBlendStages;
    buffer->m_uiValue1 = flags | (stages << 24);
    AddObject(buffer);
    if (dirty)
        data->SetDirtyFlags(0xffff);
}

void NiGeometryGroup::Detach(void*& slot, bool clearStreams)
{
    auto* buffer = static_cast<NiGeometryBufferData*>(slot);
    if (!buffer)
        return;
    RemoveObject(buffer);
    if (clearStreams && buffer->m_ppkVertexBuffers)
        for (unsigned i = 0; i < buffer->m_uiRegisterStreamCount; ++i)
            buffer->m_ppkVertexBuffers[i] = nullptr;
    delete buffer;
    slot = nullptr;
}

void NiStaticGeometryGroup::AddScreen(NiScreenTexture* screen)
{
    AttachScreen(screen, false, false);
}
void NiStaticGeometryGroup::AddData(NiGeometryData* data, NiSkinInstance*, FnvPartition* part)
{
    AttachGeometry(data, part, false);
}
void NiStaticGeometryGroup::RemoveScreen(NiScreenTexture* screen) { Detach(screen->m_pkBuffData, false); }
void NiStaticGeometryGroup::RemovePartition(FnvPartition* part) { Detach(part->m_pkBuffData, false); }
void NiStaticGeometryGroup::RemoveData(NiGeometryData* data) { Detach(data->m_pkBuffData, false); }

void NiUnsharedGeometryGroup::AddScreen(NiScreenTexture* screen)
{
    AttachScreen(screen, true, false);
}
void NiUnsharedGeometryGroup::AddData(NiGeometryData* data, NiSkinInstance*, FnvPartition* part)
{
    AttachGeometry(data, part, false);
}
void NiUnsharedGeometryGroup::RemoveScreen(NiScreenTexture* screen) { Detach(screen->m_pkBuffData, false); }
void NiUnsharedGeometryGroup::RemovePartition(FnvPartition* part) { Detach(part->m_pkBuffData, false); }
void NiUnsharedGeometryGroup::RemoveData(NiGeometryData* data) { Detach(data->m_pkBuffData, false); }

void NiDynamicGeometryGroup::AddScreen(NiScreenTexture* screen)
{
    AttachScreen(screen, true, true);
}
void NiDynamicGeometryGroup::AddData(NiGeometryData* data, NiSkinInstance*, FnvPartition* part)
{
    AttachGeometry(data, part, true);
}
void NiDynamicGeometryGroup::RemoveScreen(NiScreenTexture* screen) { Detach(screen->m_pkBuffData, true); }
void NiDynamicGeometryGroup::RemovePartition(FnvPartition* part) { Detach(part->m_pkBuffData, true); }
void NiDynamicGeometryGroup::RemoveData(NiGeometryData* data) { Detach(data->m_pkBuffData, true); }
