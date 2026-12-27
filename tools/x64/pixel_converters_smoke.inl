#include "fnv_pixel_bump.inl"
#include "fnv_d3d_format_name.inl"
#include "fnv_pixel_packed.inl"
#include "fnv_pixel_remap.inl"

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

static void CheckPackedConversions()
{
    using namespace FnvPixel;
    const unsigned char rgb[] = {255,0,0, 0,255,0, 0,0,255, 255,255,255};
    const unsigned char rgba[] = {255,0,0,0, 0,255,0,112, 0,0,255,128, 255,255,255,255};
    CheckPixels(ConvertPixelsTo16Bit, Bgra5551, Rgb24, rgb,
        {0,0xfc, 0xe0,0x83, 31,128, 255,255});
    CheckPixels(ConvertRGBToFormat, Rgba32, Rgb24, rgb,
        {255,0,0,255, 0,255,0,255, 0,0,255,255, 255,255,255,255});
    CheckPixels(ConvertRGBAToPacked, Rgba4444, Rgba32, rgba,
        {15,0, 0xf0,0x70, 0,0x8f, 255,255});
    CheckPixels(Runtime_PackRgbaPixelsByFormat, Rgba32, Rgba32, rgba,
        {255,0,0,0, 0,255,0,112, 0,0,255,128, 255,255,255,255});

    const unsigned char packed[] = {0,0x7c, 0xe0,0x03, 31,128, 255,255};
    CheckPixels(UnpackPixels, Rgb24, Bgra5551, packed,
        {248,0,0, 0,248,0, 0,0,248, 248,248,248});
    CheckPixels(ConvertPixelsToBytes, Rgba32, Bgra5551, packed,
        {248,0,0,0, 0,248,0,0, 0,0,248,128, 248,248,248,128});
    CheckPixels(NiDevImageConverter_Convert16NoAlphaToRGBA32, Rgba32, Bgra5551, packed,
        {248,0,0,255, 0,248,0,255, 0,0,248,255, 248,248,248,255});
    CheckPixels(ConvertPixelsToRgb, Rgb24, Rgba32, rgba,
        {255,0,0, 0,255,0, 0,0,255, 255,255,255});
    CheckPixels(ConvertPixelFormat, Rgba32, Rgba32, rgba,
        {255,0,0,0, 0,255,0,112, 0,0,255,128, 255,255,255,255});
    CheckPixels(ConvertPackedPixelsToRGBA, Rgba32, Rgba32, rgba,
        {255,0,0,255, 0,255,0,255, 0,0,255,255, 255,255,255,255});

    // For 10-bit channels the loss byte is 0xfe and x86 shifts by 30.
    const NiPixelFormat wide{F::FORMAT_RGBA, 32, C{F::COMP_RED, F::REP_FIXED, 10, true, 0},
        C{F::COMP_GREEN, F::REP_FIXED, 10, true, 0}, C{F::COMP_BLUE, F::REP_FIXED, 10, true, 0},
        C{F::COMP_ALPHA, F::REP_FIXED, 2, true, 0}};
    CheckPixels(ConvertPixelFormat, Rgba32, wide, rgba,
        {0,0,0,0, 0,0,0,64, 0,0,0,128, 0,0,0,192});
}

static void CheckDirectConversions()
{
    const unsigned char data[] = {15,0, 0,15, 0,240, 255,255};
    CheckPixels(NiDevImageConverter_ConvertRGBA16ToBGRA16, FnvPixel::Bgra5551, FnvPixel::Rgba4444,
                data, {0,120, 30,0, 0,128, 0xde,0xfb});
    const unsigned char reverse[] = {0,0x7c, 31,0, 0,128, 255,255};
    CheckPixels(NiPalette_NiDevImageConverter_ConvertRGBA16ToBGRA16_Thunk, FnvPixel::Rgba4444,
                FnvPixel::Bgra5551, reverse, {15,0, 0,15, 0,128, 255,0x8f});

    PixelBits format(FnvPixel::Rgb24), rgbaBits(FnvPixel::Rgba32);
    unsigned char pixels[] = {90, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 99};
    auto move = [&](int dst, int src) {
        NiDevImageConverter_ProcessEntries_00a7a1f0(1, 2, 0, pixels + dst, nullptr, format, pixels + src, format);
    };
    move(3, 1);
    const unsigned char forward[] = {90, 1, 2, 1, 2, 3, 4, 5, 6, 9, 10, 11, 12, 99};
    assert(!memcmp(pixels, forward, sizeof(pixels)));
    move(1, 3);
    format.m_uiRedMask = 0xff0000;
    move(7, 1);
    const unsigned char swapped[] = {90, 1, 2, 3, 4, 5, 6, 3, 2, 1, 6, 5, 4, 99};
    assert(!memcmp(pixels, swapped, sizeof(pixels)));
    format.m_uiGreenMask = 0;
    move(1, 7);
    assert(!memcmp(pixels, swapped, sizeof(pixels)));

    const unsigned masks[] = {0xffu, 0xff0000u};
    for (unsigned red : masks) {
        PixelBits info(FnvPixel::Rgb24);
        info.m_uiRedMask = red;
        unsigned char rgba[10] = {90};
        rgba[9] = 99;
        ConvertRgbToRgba(1, 2, 0, rgba + 1, nullptr, rgbaBits, pixels + 1, info);
        assert(rgba[0] == 90 && rgba[9] == 99 && rgba[4] == 255 && rgba[8] == 255);
        assert(rgba[1] == (red == 0xff ? 1 : 3) && rgba[7] == (red == 0xff ? 6 : 4));
        unsigned char rgb[8] = {90, 0, 0, 0, 0, 0, 0, 99};
        NiDevImageConverter_ConvertRGBA32To24(1, 2, 0, rgb + 1, nullptr, info, rgba + 1, rgbaBits);
        assert(rgb[0] == 90 && rgb[7] == 99 && !memcmp(rgb + 1, pixels + 1, 6));
    }
    unsigned char untouched[4] = {8,9,10,11};
    ConvertRgbToRgba(1, 1, 0, untouched, nullptr, rgbaBits, pixels + 1, format);
    assert(untouched[0] == 8 && untouched[3] == 11);
    format.m_uiGreenMask = 0xff00;
    format.m_uiRedMask = 0;
    NiDevImageConverter_ConvertRGBA32To24(1, 1, 0, untouched, nullptr, format, pixels + 1, rgbaBits);
    assert(untouched[0] == 8 && untouched[1] == 9 && untouched[2] == 10);
    ConvertRgbToRgba(1, 1, 0, untouched, nullptr, rgbaBits, pixels + 1, format);
    assert(!memcmp(untouched, pixels + 1, 3) && untouched[3] == 255);
}

static void CheckFormatQueries()
{
    for (const auto& expected : formatCases) {
        const char* actual = FnvD3D::FormatName(expected.id);
        assert(actual && !std::strcmp(actual, expected.name));
        if (!std::strcmp(expected.name, "UNKNOWN"))
            assert(actual == DAT_01015890);
    }
    using namespace FnvPixel;
    F format = Rgba32;
    for (int i = 0; i <= F::FORMAT_MAX; ++i) {
        format.m_eFormat = static_cast<F::Format>(i);
        assert(IsPalettizedFormat(&format, nullptr) == (i == 2 || i == 3));
        assert(format.IsCompressed() == (i >= 4 && i <= 6));
    }
    assert(!IsPowerOf2(0) && !IsPowerOf2(3) && !IsPowerOf2(0xffffffffu));
    for (unsigned bit = 1; bit; bit <<= 1) {
        assert(IsPowerOf2(bit));
        if (bit > 1) assert(!IsPowerOf2(bit + 1));
    }
    assert(&RendererBgra5551 != &Bgra5551 && !std::memcmp(&RendererBgra5551, &Bgra5551, sizeof(F)));
    assert(PixelBits(Alpha8).m_uiAlphaMask == 255 && PixelBits(Luma8).m_uiAlphaMask == 0);
    assert(PixelBits(Bgra32).m_uiAlphaMask == 0xff000000u && PixelBits(Bgrx32).m_uiAlphaMask == 0);
    assert(PixelBits(Argb32).m_uiAlphaMask == 255 && PixelBits(Argb32).m_uiRedMask == 0xff00);
    const auto d3d = &NiD3DTextureData::ConvertPixelFormatToD3DFormat;
    assert(d3d(Bgr565) == D3DFMT_R5G6B5 && d3d(Bgra5551) == D3DFMT_A1R5G5B5);
    assert(d3d(Bgra4444) == D3DFMT_A4R4G4B4 && d3d(Rgba4444) == D3DFMT_UNKNOWN);
    assert(d3d(Bgrx32) == D3DFMT_X8R8G8B8 && d3d(Bgra32) == D3DFMT_A8R8G8B8);
    assert(d3d(Rgba32) == D3DFMT_A8B8G8R8 && d3d(Rgb24) == D3DFMT_R8G8B8);
    assert(d3d(Alpha8) == D3DFMT_A8 && d3d(Luma8) == D3DFMT_L8);
    assert(d3d(Bump16) == D3DFMT_V8U8 && d3d(BumpLuma32) == D3DFMT_X8L8V8U8);
    assert(d3d(BumpLuma16) == D3DFMT_L6V5U5 && d3d(Bgrx5551) == D3DFMT_X1R5G5B5);
    assert(d3d(Intensity8) == D3DFMT_L8 && Intensity8.m_akComponents[0].m_eComponent == F::COMP_INTENSITY);
    const F lumAlpha{F::FORMAT_RGBA, 8, C{F::COMP_LUMA, F::REP_FIXED, 4, true, 0}, alpha4, empty, empty};
    assert(d3d(lumAlpha) == D3DFMT_A4L4);
    format.m_uiRendererHint = D3DFMT_DXT3;
    assert(d3d(format) == D3DFMT_DXT3);
    const unsigned char rgb565[] = {0,248, 0xe0,7, 31,0, 255,255};
    CheckPixels(UnpackPixels, Rgb24, Bgr565, rgb565,
        {248,0,0, 0,252,0, 0,0,248, 248,252,248});
}
