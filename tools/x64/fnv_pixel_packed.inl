#include "NiDevImageConverter.h"
#include "NiPalette.h"
#include <cstring>

namespace {
using PackedBits = NiDevImageConverter::PixelFormatBitLayout;

// PC variable shifts use only the low five bits of the count. A component
// wider than eight bits can have a wrapped loss byte (e.g. 0xfe for 10).
inline unsigned PackByte(unsigned value, unsigned mask, unsigned offset, unsigned loss)
{
    return ((value >> (loss & 31u)) << (offset & 31u)) & mask;
}

inline unsigned char UnpackByte(unsigned value, unsigned mask, unsigned offset, unsigned loss)
{
    return static_cast<unsigned char>(((value & mask) >> (offset & 31u)) << (loss & 31u));
}

template<class Word, bool Alpha>
void PackColorRows(unsigned w, unsigned h, unsigned char* dst, const PackedBits& b, const unsigned char* src)
{
    for (unsigned y = 0; y < h; ++y)
        for (unsigned x = 0; x < w; ++x) {
            const unsigned alpha = Alpha ? src[3] : 255;
            const Word pixel = static_cast<Word>(
                PackByte(src[0], b.m_uiRedMask, b.m_ucRedDestinationShift, b.m_ucRedSourceShift) |
                PackByte(src[1], b.m_uiGreenMask, b.m_ucGreenDestinationShift, b.m_ucGreenSourceShift) |
                PackByte(src[2], b.m_uiBlueMask, b.m_ucBlueDestinationShift, b.m_ucBlueSourceShift) |
                PackByte(alpha, b.m_uiAlphaMask, b.m_ucAlphaDestinationShift, b.m_ucAlphaSourceShift));
            std::memcpy(dst, &pixel, sizeof(pixel));
            dst += sizeof(pixel);
            src += Alpha ? 4 : 3;
        }
}

enum class OutputAlpha { None, Stored, Opaque };

template<class Word, OutputAlpha Alpha>
void UnpackColorRows(unsigned w, unsigned h, unsigned char* dst, const unsigned char* src, const PackedBits& b)
{
    for (unsigned y = 0; y < h; ++y)
        for (unsigned x = 0; x < w; ++x) {
            Word pixel;
            std::memcpy(&pixel, src, sizeof(pixel));
            src += sizeof(pixel);
            *dst++ = UnpackByte(pixel, b.m_uiRedMask, b.m_ucRedDestinationShift, b.m_ucRedSourceShift);
            *dst++ = UnpackByte(pixel, b.m_uiGreenMask, b.m_ucGreenDestinationShift, b.m_ucGreenSourceShift);
            *dst++ = UnpackByte(pixel, b.m_uiBlueMask, b.m_ucBlueDestinationShift, b.m_ucBlueSourceShift);
            if (Alpha == OutputAlpha::Stored)
                *dst++ = UnpackByte(pixel, b.m_uiAlphaMask, b.m_ucAlphaDestinationShift, b.m_ucAlphaSourceShift);
            else if (Alpha == OutputAlpha::Opaque)
                *dst++ = 255;
        }
}
}

// @fnv 0x00a76ea0
void __cdecl ConvertPixelsTo16Bit(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const PackedBits& bits, const unsigned char* src, const PackedBits&)
{
    PackColorRows<unsigned short, false>(w, h, dst, bits, src);
}

// @fnv 0x00a76f80
void __cdecl ConvertRGBToFormat(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const PackedBits& bits, const unsigned char* src, const PackedBits&)
{
    PackColorRows<unsigned, false>(w, h, dst, bits, src);
}

// @fnv 0x00a77040
void __cdecl ConvertRGBAToPacked(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const PackedBits& bits, const unsigned char* src, const PackedBits&)
{
    PackColorRows<unsigned short, true>(w, h, dst, bits, src);
}

// @fnv 0x00a771d0
void __cdecl Runtime_PackRgbaPixelsByFormat(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const PackedBits& bits, const unsigned char* src, const PackedBits&)
{
    PackColorRows<unsigned, true>(w, h, dst, bits, src);
}

// @fnv 0x00a772b0
void __cdecl UnpackPixels(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const PackedBits&, const unsigned char* src, const PackedBits& bits)
{
    UnpackColorRows<unsigned short, OutputAlpha::None>(w, h, dst, src, bits);
}

// @fnv 0x00a77330
void __cdecl ConvertPixelsToBytes(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const PackedBits&, const unsigned char* src, const PackedBits& bits)
{
    UnpackColorRows<unsigned short, OutputAlpha::Stored>(w, h, dst, src, bits);
}

// @fnv 0x00a773d0
void __cdecl NiDevImageConverter_Convert16NoAlphaToRGBA32(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const PackedBits&, const unsigned char* src, const PackedBits& bits)
{
    UnpackColorRows<unsigned short, OutputAlpha::Opaque>(w, h, dst, src, bits);
}

// @fnv 0x00a77510
void __cdecl ConvertPixelsToRgb(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const PackedBits&, const unsigned char* src, const PackedBits& bits)
{
    UnpackColorRows<unsigned, OutputAlpha::None>(w, h, dst, src, bits);
}

// @fnv 0x00a77590
void __cdecl ConvertPixelFormat(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const PackedBits&, const unsigned char* src, const PackedBits& bits)
{
    UnpackColorRows<unsigned, OutputAlpha::Stored>(w, h, dst, src, bits);
}

// @fnv 0x00a77630
void __cdecl ConvertPackedPixelsToRGBA(unsigned w, unsigned h, unsigned, unsigned char* dst,
    const NiPalette*, const PackedBits&, const unsigned char* src, const PackedBits& bits)
{
    UnpackColorRows<unsigned, OutputAlpha::Opaque>(w, h, dst, src, bits);
}

// @fnv 0x00a77110
void __cdecl NiDevImageConverter_ConvertRGBA32To24(unsigned w, unsigned h, unsigned,
    unsigned char* dst, const NiPalette*, const PackedBits& d, const unsigned char* src, const PackedBits&)
{
    const bool swap = d.m_uiRedMask == 0xff0000;
    if (d.m_uiGreenMask != 0xff00 || (!swap && d.m_uiRedMask != 0xff))
        return;
    for (unsigned y = 0; y < h; ++y)
        for (unsigned x = 0; x < w; ++x) {
            *dst++ = src[swap ? 2 : 0];
            *dst++ = src[1];
            *dst++ = src[swap ? 0 : 2];
            src += 4;
        }
}

// @fnv 0x00a77460
void __cdecl ConvertRgbToRgba(unsigned w, unsigned h, unsigned,
    unsigned char* dst, const NiPalette*, const PackedBits&, const unsigned char* src, const PackedBits& s)
{
    if (s.m_uiGreenMask != 0xff00)
        return;
    // Unlike the reverse converter, every other red mask takes the copy path.
    const bool swap = s.m_uiRedMask == 0xff0000;
    for (unsigned y = 0; y < h; ++y)
        for (unsigned x = 0; x < w; ++x) {
            *dst++ = src[swap ? 2 : 0];
            *dst++ = src[1];
            *dst++ = src[swap ? 0 : 2];
            *dst++ = 255;
            src += 3;
        }
}
