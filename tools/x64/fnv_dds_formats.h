#pragma once
#include "NiPixelFormat.h"
class NiPixelData;
class NiBinaryStream;

// 00A7CD20 builds a full 68-byte format and consumes the low byte of
// the bit depth, after 00A8C100 has validated the complete word.
struct NiPixelFormatMasks : public NiPixelFormat
{
    static unsigned CountBits(unsigned mask)
    {
        unsigned bits = 0;
        while (mask) {
            bits += mask & 1;
            mask >>= 1;
        }
        return bits;
    }
    static NiPixelFormatMasks CreateFromMasks(unsigned char, unsigned, unsigned, unsigned, unsigned);
};
static_assert(sizeof(NiPixelFormatMasks) == 0x44);

// 00A8D0D0: all three calls pop 0x9c bytes in the caller. The trailing
// flag is passed even though none of the PC converter bodies reads it.
namespace FnvDds {
// 00A8C832 scans by semantic and tests the component width at +8.
// GetPixelBitData returns a bit *offset*, which may be zero for real alpha.
inline bool HasAlpha(const NiPixelFormat& format)
{
    for (const auto& component : format.m_akComponents)
        if (component.m_eComponent == NiPixelFormat::COMP_ALPHA)
            return component.m_ucBits != 0;
    return false;
}
using Convert = void __cdecl(NiBinaryStream*, NiPixelData*, NiPixelFormat, NiPixelFormat,
                             unsigned, unsigned, unsigned char);
Convert Read16, Read24, Read32;
}
