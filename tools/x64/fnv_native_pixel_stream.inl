#include "fnv_native_stream_bytes.h"
#include "NiPixelData.h"
#include "NiRTTI.h"
#include <algorithm>
#include <array>
#include <cstring>

void ConvertLegacyPixelFormat(NiPixelFormat&, NiPixelFormat::Format, unsigned char, unsigned*);

namespace {
using FnvStartup::ReadStreamBytes;
using FnvStartup::ReadStreamValue;
using FnvStartup::WriteStreamBytes;
using FnvStartup::WriteStreamValue;

void ReadPixelFormat(NiStream& stream, NiPixelFormat& format)
{
    ReadStreamValue(stream, format.m_eFormat);
    if (stream.m_uiNifFileVersion < 0x0a030003)
    {
        unsigned masks[4]{};
        ReadStreamBytes(stream, masks, sizeof(masks), sizeof(unsigned));
        unsigned bits{}, legacy{};
        ReadStreamValue(stream, bits);
        ReadStreamValue(stream, legacy);
        ReadStreamValue(stream, legacy);
        if (stream.m_uiNifFileVersion >= 0x0a00010b)
            ReadStreamValue(stream, legacy);
        ConvertLegacyPixelFormat(format, format.m_eFormat, static_cast<unsigned char>(bits), masks);
        return;
    }
    ReadStreamValue(stream, format.m_ucBitsPerPixel);
    ReadStreamValue(stream, format.m_uiRendererHint);
    ReadStreamValue(stream, format.m_uiExtraData);
    ReadStreamValue(stream, format.m_uiObjectFlags);
    ReadStreamValue(stream, format.m_eTiling);
    for (auto& component : format.m_akComponents)
    {
        ReadStreamValue(stream, component.m_eComponent);
        ReadStreamValue(stream, component.m_eRepresentation);
        ReadStreamValue(stream, component.m_ucBits);
        unsigned char sign;
        ReadStreamValue(stream, sign);
        component.m_bSigned = sign != 0;
        component.unk0a = 0;
    }
}

void WritePixelFormat(NiStream& stream, const NiPixelFormat& format)
{
    WriteStreamValue(stream, format.m_eFormat);
    WriteStreamValue(stream, format.m_ucBitsPerPixel);
    WriteStreamValue(stream, format.m_uiRendererHint);
    WriteStreamValue(stream, format.m_uiExtraData);
    WriteStreamValue(stream, format.m_uiObjectFlags);
    WriteStreamValue(stream, format.m_eTiling);
    for (const auto& component : format.m_akComponents)
    {
        WriteStreamValue(stream, component.m_eComponent);
        WriteStreamValue(stream, component.m_eRepresentation);
        WriteStreamValue(stream, component.m_ucBits);
        WriteStreamValue(stream, static_cast<unsigned char>(component.m_bSigned));
    }
}
}

#if defined(_M_IX86)
// A7CED0 / A7D1A0: persistent renderer data uses the same pixel format
// codec as NiPixelData. Keep the pointer ABI of the existing callers.
void NiPixelFormat::LoadBinary(NiStream* stream) { ReadPixelFormat(*stream, *this); }
void NiPixelFormat::SaveBinary(NiStream* stream) { WritePixelFormat(*stream, *this); }
#endif

unsigned NiPixelData::CalculateMipmapLevels(unsigned width, unsigned height)
{
    if (!width || !height)
        return 0;
    unsigned levels = 1;
    for (auto dim = (std::max)(width, height); dim >>= 1; )
        ++levels;
    return levels;
}

void NiPixelData::LoadBinary(NiStream& stream) // PC 0x00a7c470
{
    NiObject::LoadBinary(stream);
    ReadPixelFormat(stream, m_kPixelFormat);
    stream.ReadLinkID();
    unsigned levels, stride, faces = 1;
    ReadStreamValue(stream, levels);
    ReadStreamValue(stream, stride);
    if (!levels || levels > MaxMipLevels)
        throw std::runtime_error("Invalid NiPixelData mip count");
    std::array<unsigned, MaxMipLevels> widths{}, heights{};
    std::array<unsigned, MaxMipLevels + 1> offsets{};
    for (unsigned i = 0; i < levels; ++i)
    {
        ReadStreamValue(stream, widths[i]);
        ReadStreamValue(stream, heights[i]);
        ReadStreamValue(stream, offsets[i]);
    }
    ReadStreamValue(stream, offsets[levels]);
    if (stream.m_uiNifFileVersion >= 0x0a030006)
        ReadStreamValue(stream, faces);
    if (offsets[0] || !std::is_sorted(offsets.begin(), offsets.begin() + levels + 1))
        throw std::runtime_error("Invalid NiPixelData mip offsets");
    AllocateData(levels, faces, offsets[levels]);
    std::copy_n(widths.data(), levels, m_puiWidth);
    std::copy_n(heights.data(), levels, m_puiHeight);
    std::copy_n(offsets.data(), levels + 1, m_puiOffsetInBytes);
    m_uiPixelStride = stride;
    ReadStreamBytes(stream, m_pucPixels, offsets[levels] * faces, 1);
}

bool NiPixelData::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    if (auto* palette = static_cast<NiPalette*>(m_spPalette.value))
        palette->RegisterStreamables(stream);
    return true;
}

void NiPixelData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
    auto* palette = static_cast<NiPalette*>(stream.GetLoadedObject());
    auto* previous = static_cast<NiPalette*>(m_spPalette.value);
    if (palette != previous)
    {
        if (palette)
            palette->NiRefObject::IncRefCount();
        m_spPalette.value = palette;
        if (previous)
            previous->NiRefObject::DecRefCount();
    }
}

void NiPixelData::SaveBinary(NiStream& stream) // PC 0x00a7c670, current NIF fields
{
    NiObject::SaveBinary(stream);
    WritePixelFormat(stream, m_kPixelFormat);
    stream.SaveLinkID(static_cast<const NiPalette*>(m_spPalette.value));
    WriteStreamValue(stream, m_uiMipmapLevels);
    WriteStreamValue(stream, m_uiPixelStride);
    for (unsigned i = 0; i < m_uiMipmapLevels; ++i)
    {
        WriteStreamValue(stream, m_puiWidth[i]);
        WriteStreamValue(stream, m_puiHeight[i]);
        WriteStreamValue(stream, m_puiOffsetInBytes[i]);
    }
    const unsigned perFace = m_puiOffsetInBytes ? m_puiOffsetInBytes[m_uiMipmapLevels] : 0;
    WriteStreamValue(stream, perFace);
    WriteStreamValue(stream, m_uiFaces);
    WriteStreamBytes(stream, m_pucPixels, perFace * m_uiFaces, 1);
}

bool NiPixelData::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    const auto& other = *static_cast<const NiPixelData*>(object);
    auto* palette = static_cast<NiPalette*>(m_spPalette.value);
    if ((palette ? !palette->IsEqual(static_cast<NiPalette*>(other.m_spPalette.value)) : other.m_spPalette.value != nullptr) ||
        m_uiMipmapLevels != other.m_uiMipmapLevels || m_uiPixelStride != other.m_uiPixelStride ||
        m_uiFaces != other.m_uiFaces || m_kPixelFormat != other.m_kPixelFormat)
        return false;
    if (!m_uiMipmapLevels)
        return true;
    const auto levels = m_uiMipmapLevels;
    if (!std::equal(m_puiWidth, m_puiWidth + levels, other.m_puiWidth) ||
        !std::equal(m_puiHeight, m_puiHeight + levels, other.m_puiHeight) ||
        !std::equal(m_puiOffsetInBytes, m_puiOffsetInBytes + levels + 1, other.m_puiOffsetInBytes))
        return false;
    return std::memcmp(m_pucPixels, other.m_pucPixels, m_uiFaces * m_puiOffsetInBytes[levels]) == 0;
}

void AppendNativeViewerTitle(NiViewerStringsArray*, const NiRTTI&);
void NiPixelData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, ms_RTTI);
}
