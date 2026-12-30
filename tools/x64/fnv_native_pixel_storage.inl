#include "NiPixelData.h"
#include "NiRTTI.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>

void* _NiMalloc_00aa1070(unsigned);
void _NiFree_00aa10f0(void*);

namespace {
using PixelSize = unsigned long long;
constexpr unsigned MaxPixelBytes = (std::numeric_limits<unsigned>::max)();
constexpr unsigned MaxMipLevels = (std::numeric_limits<unsigned>::digits);

PixelSize LevelByteCount(unsigned width, unsigned height, const NiPixelFormat& format)
{
    if (format.IsCompressed())
    {
        const PixelSize columns = (PixelSize{width} + 3) / 4;
        const PixelSize rows = (PixelSize{height} + 3) / 4;
        const unsigned blockBytes = format.m_eFormat == NiPixelFormat::FORMAT_DXT1 ? 8 : 16;
        if (columns * rows > MaxPixelBytes / blockBytes)
            throw std::length_error("NiPixelData compressed level exceeds the Gamebryo offset range");
        return columns * rows * blockBytes;
    }
    const PixelSize pixels = PixelSize{width} * height;
    const unsigned stride = format.m_ucBitsPerPixel / 8;
    if (!stride)
        return pixels / 2; // the retail 4-bit palettized path
    if (pixels > MaxPixelBytes / stride)
        throw std::length_error("NiPixelData level exceeds the Gamebryo offset range");
    return pixels * stride;
}
}

const NiRTTI NiPixelData::ms_RTTI("NiPixelData", &NiObject::ms_RTTI);
const NiRTTI* NiPixelData::GetRTTI() const { return &ms_RTTI; }
NiPixelData::NiPixelData() = default; // PC 0x00a7c3f0, before stream loading

// PC 0x00a7c190: allocate the face data and copy the level dimensions and offsets.
NiPixelData::NiPixelData(unsigned width, unsigned height, const NiPixelFormat& format, unsigned levels, unsigned faces)
    : m_kPixelFormat(format)
{
    const unsigned complete = CalculateMipmapLevels(width, height);
    if (!levels)
        levels = complete;
    if (!complete || levels > MaxMipLevels || !faces)
        throw std::invalid_argument("NiPixelData dimensions, mip count or face count");
    std::array<unsigned, MaxMipLevels> widths{}, heights{};
    std::array<unsigned, MaxMipLevels + 1> offsets{};
    for (unsigned level = 0; level < levels; ++level)
    {
        widths[level] = width;
        heights[level] = height;
        const PixelSize next = offsets[level] + LevelByteCount(width, height, format);
        if (next > MaxPixelBytes)
            throw std::length_error("NiPixelData mip chain exceeds the Gamebryo offset range");
        offsets[level + 1] = static_cast<unsigned>(next);
        width = (std::max)(1u, width / 2);
        height = (std::max)(1u, height / 2);
    }
    AllocateData(levels, faces, offsets[levels]);
    std::copy_n(widths.data(), levels, m_puiWidth);
    std::copy_n(heights.data(), levels, m_puiHeight);
    std::copy_n(offsets.data(), levels + 1, m_puiOffsetInBytes);
    m_uiPixelStride = format.IsCompressed() ? 0 : format.m_ucBitsPerPixel / 8;
}

NiPixelData::NiPixelData(unsigned width, unsigned height, const NiPixelFormat* format, unsigned levels, unsigned faces)
    : NiPixelData(width, height, format ? *format : throw std::invalid_argument("NiPixelData format"), levels, faces)
{
}

// PC 0x00a8f010: one allocation, packed faces followed by aligned level tables.
void NiPixelData::AllocateData(unsigned levels, unsigned faces, unsigned bytesPerFace)
{
    if (!levels || levels > MaxMipLevels || !faces)
        throw std::invalid_argument("NiPixelData invalid level or face count");
    const PixelSize pixelBytes = PixelSize{faces} * bytesPerFace;
    if (pixelBytes > MaxPixelBytes)
        throw std::length_error("NiPixelData faces exceed the Gamebryo offset range");
    const PixelSize tableStart = (pixelBytes + 3) & ~PixelSize{3};
    const PixelSize total = tableStart + (3 * PixelSize{levels} + 1) * sizeof(unsigned);
    if (total > MaxPixelBytes)
        throw std::length_error("NiPixelData tables exceed the Gamebryo allocator range");
    auto* memory = static_cast<unsigned char*>(_NiMalloc_00aa1070(static_cast<unsigned>(total)));
    if (!memory)
        throw std::bad_alloc();
    std::memset(memory, 0, static_cast<size_t>(total));
    if (m_pucPixels)
        _NiFree_00aa10f0(m_pucPixels);
    m_pucPixels = memory;
    m_puiWidth = reinterpret_cast<unsigned*>(memory + tableStart);
    m_puiHeight = m_puiWidth + levels;
    m_puiOffsetInBytes = m_puiHeight + levels;
    m_uiMipmapLevels = levels;
    m_uiFaces = faces;
}

NiPixelData::~NiPixelData()
{
    if (m_pucPixels)
        _NiFree_00aa10f0(m_pucPixels);
    if (auto* palette = static_cast<NiPalette*>(m_spPalette.value))
        palette->NiRefObject::DecRefCount();
}

void NiPixelData::DeleteThis() { delete this; }

unsigned char* NiPixelData::GetPixels() { return m_pucPixels ? Pixels() : nullptr; }

#if defined(_M_IX86)
// A7C3F0, registered at A89F71. A64900 accepts an NiObject* loader.
static_assert(sizeof(NiPixelData) == 0x74);
static_assert(offsetof(NiPixelData, m_uiRevID) == 0x68);
NiObject* __cdecl CreateSpawnedPixelData() { return new NiPixelData; }
#else
void* CreateSpawnedPixelData() { return new NiPixelData; }
#endif
