#include "NiDevImageConverter.h"
#include "NiPalette.h"
#include <cstring>

namespace {
using RemapBits = NiDevImageConverter::PixelFormatBitLayout;

inline unsigned RemapChannel(unsigned pixel, unsigned srcMask, unsigned srcOffset, unsigned srcLoss,
                             unsigned dstMask, unsigned dstOffset, unsigned dstLoss)
{
    // 00A76D70 shifts a byte before widening again, without bit replication.
    unsigned char channel = static_cast<unsigned char>((pixel & srcMask) >> (srcOffset & 31u));
    channel = static_cast<unsigned char>(static_cast<unsigned>(channel) << (srcLoss & 31u));
    return ((static_cast<unsigned>(channel) >> (dstLoss & 31u)) << (dstOffset & 31u)) & dstMask;
}
}

// @fnv 0x00a76d70
void __cdecl NiDevImageConverter_ConvertRGBA16ToBGRA16(unsigned w, unsigned h, unsigned,
    unsigned char* dst, const NiPalette*, const RemapBits& d, const unsigned char* src, const RemapBits& s)
{
    for (unsigned y = 0; y < h; ++y)
        for (unsigned x = 0; x < w; ++x) {
            unsigned short p;
            std::memcpy(&p, src, sizeof(p));
            src += sizeof(p);
            p = static_cast<unsigned short>(
                RemapChannel(p, s.m_uiRedMask, s.m_ucRedDestinationShift, s.m_ucRedSourceShift,
                                d.m_uiRedMask, d.m_ucRedDestinationShift, d.m_ucRedSourceShift) |
                RemapChannel(p, s.m_uiGreenMask, s.m_ucGreenDestinationShift, s.m_ucGreenSourceShift,
                                d.m_uiGreenMask, d.m_ucGreenDestinationShift, d.m_ucGreenSourceShift) |
                RemapChannel(p, s.m_uiBlueMask, s.m_ucBlueDestinationShift, s.m_ucBlueSourceShift,
                                d.m_uiBlueMask, d.m_ucBlueDestinationShift, d.m_ucBlueSourceShift) |
                RemapChannel(p, s.m_uiAlphaMask, s.m_ucAlphaDestinationShift, s.m_ucAlphaSourceShift,
                                d.m_uiAlphaMask, d.m_ucAlphaDestinationShift, d.m_ucAlphaSourceShift));
            std::memcpy(dst, &p, sizeof(p));
            dst += sizeof(p);
        }
}

// @fnv 0x00a76e90
void __cdecl NiPalette_NiDevImageConverter_ConvertRGBA16ToBGRA16_Thunk(unsigned w, unsigned h, unsigned size,
    unsigned char* dst, const NiPalette* pal, const RemapBits& d, const unsigned char* src, const RemapBits& s)
{
    NiDevImageConverter_ConvertRGBA16ToBGRA16(w, h, size, dst, pal, d, src, s);
}
