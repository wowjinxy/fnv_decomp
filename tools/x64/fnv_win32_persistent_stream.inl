// Persistent source data: 010A08AC/010F099C share the same on-disk payload.
#include "fnv_native_allocator.h"
#include "fnv_native_stream_bytes.h"
#include "NiViewerStrings.h"
#include <array>
#include <cstring>
#include <limits>
#include <new>

namespace {
// 011F5F00 is zero on PC, with reads at E91A43 and A984C5.
bool toolModeStreaming = false;
}

void NiPersistentSrcTextureRendererData::AllocateMipMap(unsigned levels, unsigned faces, unsigned bytes)
{
    // A98090: faces * align4(bytes), not align4(faces * bytes).
    using Wide = unsigned long long;
    constexpr auto maxBytes = (std::numeric_limits<unsigned>::max)();
    const Wide stride = (Wide{bytes} + 3) & ~Wide{3};
    const Wide tableStart = stride * faces;
    const Wide tables = (3 * Wide{levels} + 1) * sizeof(unsigned);
    if (tableStart > maxBytes || tables > maxBytes - tableStart)
        throw std::length_error("Persistent texture exceeds the Gamebryo allocation range");
    auto* storage = static_cast<unsigned char*>(_NiMalloc_00aa1070(static_cast<unsigned>(tableStart + tables)));
    if (!storage)
        throw std::bad_alloc();
    m_pucPixels = storage;
    m_puiWidth = reinterpret_cast<unsigned*>(storage + static_cast<unsigned>(tableStart));
    m_puiHeight = m_puiWidth + levels;
    m_puiOffsetInBytes = m_puiHeight + levels;
}

void NiPersistentSrcTextureRendererData::LoadBinary(NiStream& stream) // E917E0
{
    using namespace FnvStartup;
    NiObject::LoadBinary(stream);
    m_kPixelFormat.LoadBinary(&stream);
    stream.ReadLinkID();
    ReadStreamValue(stream, m_uiMipmapLevels);
    ReadStreamValue(stream, m_uiPixelStride);
    constexpr unsigned maxLevels = std::numeric_limits<unsigned>::digits;
    std::array<unsigned, maxLevels> widths, heights;
    std::array<unsigned, maxLevels + 1> offsets;
    if (m_uiMipmapLevels > maxLevels)
        throw std::length_error("Invalid persistent mip count");
    for (unsigned i = 0; i < m_uiMipmapLevels; ++i)
    {
        ReadStreamValue(stream, widths[i]);
        ReadStreamValue(stream, heights[i]);
        ReadStreamValue(stream, offsets[i]);
    }
    const auto levels = m_uiMipmapLevels;
    ReadStreamValue(stream, offsets[levels]);
    if (stream.m_uiNifFileVersion >= 0x14020006)
        ReadStreamValue(stream, m_uiPadOffsetInBytes);
    else
        m_uiPadOffsetInBytes = offsets[levels];
    ReadStreamValue(stream, m_uiFaces);
    ReadStreamValue(stream, m_eTargetPlatform);
    AllocateMipMap(levels, m_uiFaces, offsets[levels]);
    std::memcpy(m_puiWidth, widths.data(), levels * sizeof(unsigned));
    std::memcpy(m_puiHeight, heights.data(), levels * sizeof(unsigned));
    std::memcpy(m_puiOffsetInBytes, offsets.data(), (levels + 1) * sizeof(unsigned));
    const auto bytes = offsets[levels] * m_uiFaces;
    ReadStreamBytes(stream, m_pucPixels, bytes, 1);
    if (toolModeStreaming)
    {
        m_uiPristineMaxOffsetInBytes = offsets[levels];
        m_uiPristinePadOffsetInBytes = m_uiPadOffsetInBytes;
        m_pucPristinePixels = static_cast<unsigned char*>(_NiMalloc_00aa1070(bytes));
        if (!m_pucPristinePixels)
            throw std::bad_alloc();
        std::memcpy(m_pucPristinePixels, m_pucPixels, bytes);
    }
}

void NiPersistentSrcTextureRendererData::SaveBinary(NiStream& stream) // A984B0
{
    using namespace FnvStartup;
    NiObject::SaveBinary(stream);
    const bool pristine = toolModeStreaming && m_uiPristineMaxOffsetInBytes &&
        m_uiPristinePadOffsetInBytes && m_pucPristinePixels;
    m_kPixelFormat.SaveBinary(&stream);
    stream.SaveLinkID(m_spPalette);
    WriteStreamValue(stream, m_uiMipmapLevels);
    WriteStreamValue(stream, m_uiPixelStride);
    for (unsigned i = 0; i < m_uiMipmapLevels; ++i)
    {
        WriteStreamValue(stream, m_puiWidth[i]);
        WriteStreamValue(stream, m_puiHeight[i]);
        WriteStreamValue(stream, m_puiOffsetInBytes[i]);
    }
    const unsigned bytes = pristine ? m_uiPristineMaxOffsetInBytes : m_puiOffsetInBytes[m_uiMipmapLevels];
    WriteStreamValue(stream, bytes);
    WriteStreamValue(stream, pristine ? m_uiPristinePadOffsetInBytes : m_uiPadOffsetInBytes);
    WriteStreamValue(stream, m_uiFaces);
    WriteStreamValue(stream, m_eTargetPlatform);
    WriteStreamBytes(stream, pristine ? m_pucPristinePixels : m_pucPixels, bytes * m_uiFaces, 1);
}

void AppendViewerString(NiViewerStringsArray&, const char*);
void AppendNativeViewerTitle(NiViewerStringsArray*, const NiRTTI&);
void AppendNativeViewerText(NiViewerStringsArray*, const char*, const char*);

void NiPersistentSrcTextureRendererData::GetViewerStrings(NiViewerStringsArray* strings) // A98740
{
    NiObject::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, ms_kRTTI);
    auto add = [strings](const char* name, unsigned value) {
        AppendViewerString(*strings, NiGetViewerString_00a7d510(name, value));
    };
    add("Width", GetWidth());
    add("Height", GetHeight());
    add("MipmapLevels", GetMipmapLevels());
    add("Faces", GetFaces());
    add("TotalSizeInBytes", GetTotalSizeInBytes());
    add("FaceSizeInBytes", GetFaceSizeInBytes());
    const char* platform = "UNKNOWN!";
    switch (m_eTargetPlatform)
    {
        case 0: platform = "NI_ANY - Generic (default)"; break;
        case 1: platform = "NI_XENON"; break;
        case 2: platform = "NI_PS3"; break;
        case 3: platform = "NI_DX9"; break;
    }
    AppendNativeViewerText(strings, "TargetPlatform", platform);
}
