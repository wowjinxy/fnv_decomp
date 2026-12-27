#include "fnv_pixel_bump.inl"

using PixelBits = NiDevImageConverter::PixelFormatBitLayout;
using ConvertPixelsFn = void __cdecl(unsigned, unsigned, unsigned, unsigned char*,
    const NiPalette*, const PixelBits&, const unsigned char*, const PixelBits&);

static void CheckPixels(ConvertPixelsFn* convert, const NiPixelFormat& dstFormat,
                        const NiPixelFormat& srcFormat, const unsigned char* src,
                        std::initializer_list<unsigned char> expected)
{
    alignas(4) unsigned char buffer[24];
    std::memset(buffer, 0xcd, sizeof(buffer));
    assert(expected.size() <= 16);
    const PixelBits dstBits(dstFormat), srcBits(srcFormat);
    convert(0, 2, 17, buffer + 4, nullptr, dstBits, src, srcBits);
    convert(2, 0, 17, buffer + 4, nullptr, dstBits, src, srcBits);
    for (auto b : buffer) assert(b == 0xcd);
    convert(2, 2, 17, buffer + 4, nullptr, dstBits, src, srcBits);
    assert(!std::memcmp(buffer + 4, expected.begin(), expected.size()));
    for (unsigned i = 0; i < sizeof(buffer); ++i)
        if (i < 4 || i >= 4 + expected.size()) assert(buffer[i] == 0xcd);
}

static void CheckBumpConversions()
{
    using namespace FnvPixel;
    const unsigned char uv[] = {0x12,0x34, 0x56,0x78, 0x9a,0xbc, 0xde,0xff};
    const unsigned char uvl[] = {0x12,0x34,0x56,0xff, 0x56,0x78,0x9a,0,
                                 0x9a,0xbc,0,0x77, 0xde,0xff,0xff,0xcc};
    CheckPixels(NiDevImageConverter_ConvertBUMP16To32, Rgba32, Bump16, uv,
        {0x12,0x34,0,255, 0x56,0x78,0,255, 0x9a,0xbc,0,255, 0xde,0xff,0,255});
    CheckPixels(NiDevImageConverter_ConvertBUMP16To16, Bgra4444, Bump16, uv,
        {0x30,0xf1, 0x70,0xf5, 0xb0,0xf9, 0xf0,0xfd});
    CheckPixels(NiDevImageConverter_ConvertBUMPLUMA32To32, Rgba32, BumpLuma32, uvl,
        {0x12,0x34,0,0x56, 0x56,0x78,0,0x9a, 0x9a,0xbc,0,0, 0xde,0xff,0,255});
    CheckPixels(NiDevImageConverter_ConvertBUMPLUMA32To16, Bgra4444, BumpLuma32, uvl,
        {0x30,0x51, 0x70,0x95, 0xb0,0x09, 0xf0,0xfd});
    CheckPixels(NiDevImageConverter_ConvertBUMP16To32, BumpLuma32, Bump16, uv,
        {0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0});
}
