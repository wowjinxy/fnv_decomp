#include "NiDevImageConverter.h"
#include "NiPalette.h"
#include <cstddef>

namespace {
using BumpBits = NiDevImageConverter::PixelFormatBitLayout;
static_assert(sizeof(BumpBits) == 24 && offsetof(BumpBits, m_uiAlphaMask) == 12);
static_assert(offsetof(BumpBits, m_ucAlphaDestinationShift) == 0x13);
static_assert(offsetof(BumpBits, m_ucAlphaSourceShift) == 0x17);

// PC: BUMP carries two bytes. BUMPLUMA consumes four but packs byte
// two into the alpha field, ignoring byte three. Neither writes blue.
template<class Pixel, bool Luma>
void ConvertBumpPixels(unsigned width, unsigned height, unsigned char* dst,
                       const BumpBits& bits, const unsigned char* src)
{
    auto* output = reinterpret_cast<Pixel*>(dst);
    for (unsigned y = 0; y < height; ++y)
        for (unsigned x = 0; x < width; ++x) {
            const unsigned red = src[0], green = src[1];
            const unsigned alpha = Luma ? src[2] : 0xffffffffu;
            src += Luma ? 4 : 2;
            *output++ = static_cast<Pixel>(
                ((red >> (bits.m_ucRedSourceShift & 31u) << (bits.m_ucRedDestinationShift & 31u)) & bits.m_uiRedMask) |
                ((green >> (bits.m_ucGreenSourceShift & 31u) << (bits.m_ucGreenDestinationShift & 31u)) & bits.m_uiGreenMask) |
                ((alpha >> (bits.m_ucAlphaSourceShift & 31u) << (bits.m_ucAlphaDestinationShift & 31u)) & bits.m_uiAlphaMask));
        }
}
}

// @fnv 0x00a776b0
void __cdecl NiDevImageConverter_ConvertBUMPLUMA32To32(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const BumpBits& bits, const unsigned char* src, const BumpBits&)
{
    ConvertBumpPixels<unsigned, true>(w, h, dst, bits, src);
}

// @fnv 0x00a77740
void __cdecl NiDevImageConverter_ConvertBUMPLUMA32To16(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const BumpBits& bits, const unsigned char* src, const BumpBits&)
{
    ConvertBumpPixels<unsigned short, true>(w, h, dst, bits, src);
}

// @fnv 0x00a77800
void __cdecl NiDevImageConverter_ConvertBUMP16To32(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const BumpBits& bits, const unsigned char* src, const BumpBits&)
{
    ConvertBumpPixels<unsigned, false>(w, h, dst, bits, src);
}

// @fnv 0x00a77880
void __cdecl NiDevImageConverter_ConvertBUMP16To16(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const BumpBits& bits, const unsigned char* src, const BumpBits&)
{
    ConvertBumpPixels<unsigned short, false>(w, h, dst, bits, src);
}
