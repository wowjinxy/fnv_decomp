#include "fnv_win32_texture_loaders.h"
#include "NiPersistentSrcTextureRendererData.h"
#include "NiRTTI.h"
#include "NiStream.h"
#include <cstddef>
#include <new>

static_assert(sizeof(NiTexture::RendererData) == 0x60);
static_assert(sizeof(NiPersistentSrcTextureRendererData) == 0x94);
static_assert(offsetof(NiPersistentSrcTextureRendererData, m_kPixelFormat) == 0x14);
static_assert(offsetof(NiPersistentSrcTextureRendererData, DegradePriorityRange) == 0x58);
static_assert(offsetof(NiPersistentSrcTextureRendererData, m_pucPixels) == 0x60);
static_assert(offsetof(NiPersistentSrcTextureRendererData, m_uiMipmapLevels) == 0x74);
static_assert(offsetof(NiPersistentSrcTextureRendererData, m_eTargetPlatform) == 0x80);
static_assert(offsetof(NiPersistentSrcTextureRendererData, m_spPalette) == 0x90);

// 010F099C overrides the type exposed to the renderer, but not the type
// written to the NIF. Slot 19 (E917E0) is literally shared with 010A08AC.
class NiDX9PersistentSrcTextureRendererData final : public NiPersistentSrcTextureRendererData
{
public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    const NiRTTI* GetStreamableRTTI() override { return &ms_kRTTI; }
    void LinkObject(NiStream& s) override { NiPersistentSrcTextureRendererData::LinkObject(s); }
    bool RegisterStreamables(NiStream& s) override { return NiPersistentSrcTextureRendererData::RegisterStreamables(s); }
    void SaveBinary(NiStream& s) override { NiPersistentSrcTextureRendererData::SaveBinary(s); }
    bool IsEqual(NiObject* other) const override;
    void GetViewerStrings(NiViewerStringsArray* strings) override;
};
static_assert(sizeof(NiDX9PersistentSrcTextureRendererData) == 0x94);

// FB63F0 / FC7620. The base descriptor inherits directly from NiObject.
NiRTTI NiPersistentSrcTextureRendererData::ms_kRTTI("NiPersistentSrcTextureRendererData", &NiObject::ms_RTTI);
const NiRTTI NiDX9PersistentSrcTextureRendererData::ms_RTTI("NiDX9PersistentSrcTextureRendererData",
    &NiPersistentSrcTextureRendererData::ms_kRTTI);

NiPersistentSrcTextureRendererData::NiPersistentSrcTextureRendererData() // A981D0
    : m_pucPixels(nullptr), m_puiWidth(nullptr), m_puiHeight(nullptr), m_puiOffsetInBytes(nullptr),
      m_uiPadOffsetInBytes(0), m_uiMipmapLevels(0), m_uiPixelStride(0), m_uiFaces(0),
      m_eTargetPlatform(0), m_pucPristinePixels(nullptr), m_uiPristineMaxOffsetInBytes(0),
      m_uiPristinePadOffsetInBytes(0), m_spPalette(nullptr)
{
    unk08 = unk0C = unk10 = 0;
    DegradePriorityRange[0] = DegradePriorityRange[1] = DegradePriorityRange[2] = 0xff;
    DegradePriorityRange[3] = 0;
}

NiPersistentSrcTextureRendererData::~NiPersistentSrcTextureRendererData() // A98240
{
    if (m_spPalette)
    {
        m_spPalette->NiRefObject::DecRefCount();
        m_spPalette = nullptr;
    }
    FreePixelData();
    if (m_spPalette)
        m_spPalette->NiRefObject::DecRefCount();
}

const NiRTTI* NiPersistentSrcTextureRendererData::GetRTTI() const { return &ms_kRTTI; }

bool NiDX9PersistentSrcTextureRendererData::IsEqual(NiObject* other) const // E91790
{
    for (auto* type = other ? other->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &ms_RTTI)
            return NiPersistentSrcTextureRendererData::IsEqual(other);
    return false;
}

void AppendNativeViewerTitle(NiViewerStringsArray*, const NiRTTI&);
void NiDX9PersistentSrcTextureRendererData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPersistentSrcTextureRendererData::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, ms_RTTI);
}

NiObject* __cdecl NiPersistentSrcTextureRendererDataLoader() // E916D0
{
    void* p = NiMemObject::operator new(sizeof(NiDX9PersistentSrcTextureRendererData));
    return p ? ::new (p) NiDX9PersistentSrcTextureRendererData : nullptr;
}

void FnvTextures::RegisterDX9Loader() // E762CF
{
    NiStream::UnregisterObjectLoader("NiPersistentSrcTextureRendererData");
    NiStream::RegisterObjectLoader("NiPersistentSrcTextureRendererData", NiPersistentSrcTextureRendererDataLoader);
}

void FnvTextures::RestoreDefaultLoader() // E76004 then A98460
{
    NiStream::UnregisterObjectLoader("NiPersistentSrcTextureRendererData");
    RegisterNiStreamFactory();
}
