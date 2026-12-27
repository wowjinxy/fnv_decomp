#include "fnv_pixel_formats.h"
#include <cstddef>

namespace FnvPixel {
using F = NiPixelFormat;
using C = F::NiComponentSpec;
static_assert(sizeof(F) == 0x44 && sizeof(C) == 12);
static_assert(offsetof(F, m_akComponents) == 0x14 && offsetof(C, m_bSigned) == 9);

constexpr C empty{F::COMP_EMPTY, F::REP_UNKNOWN, 0, true, 0};
constexpr C index4{F::COMP_INDEX, F::REP_INDEX, 4, true, 0};
constexpr C index8{F::COMP_INDEX, F::REP_INDEX, 8, true, 0};
constexpr C red{F::COMP_RED, F::REP_FIXED, 8, true, 0};
constexpr C green{F::COMP_GREEN, F::REP_FIXED, 8, true, 0};
constexpr C blue{F::COMP_BLUE, F::REP_FIXED, 8, true, 0};
constexpr C alpha{F::COMP_ALPHA, F::REP_FIXED, 8, true, 0};

// Palette alpha is a property of the format, not a second pixel component.
F Pal4{F::FORMAT_PAL, 4, index4, empty, empty, empty};
F Pal4Alpha{F::FORMAT_PALALPHA, 4, index4, empty, empty, empty};
F Pal8{F::FORMAT_PAL, 8, index8, empty, empty, empty};
F Pal8Alpha{F::FORMAT_PALALPHA, 8, index8, empty, empty, empty};
F Rgba32{F::FORMAT_RGBA, 32, red, green, blue, alpha};
F Rgb24{F::FORMAT_RGB, 24, red, green, blue, empty};

// 011AA330, 011AA3C0 and 011AA9F0, least significant component first.
constexpr C red4{F::COMP_RED, F::REP_FIXED, 4, true, 0};
constexpr C green4{F::COMP_GREEN, F::REP_FIXED, 4, true, 0};
constexpr C blue4{F::COMP_BLUE, F::REP_FIXED, 4, true, 0};
constexpr C alpha4{F::COMP_ALPHA, F::REP_FIXED, 4, true, 0};
F Rgba4444{F::FORMAT_RGBA, 16, red4, green4, blue4, alpha4};
F Bgra5551{F::FORMAT_RGBA, 16, C{F::COMP_BLUE, F::REP_FIXED, 5, true, 0},
           C{F::COMP_GREEN, F::REP_FIXED, 5, true, 0}, C{F::COMP_RED, F::REP_FIXED, 5, true, 0},
           C{F::COMP_ALPHA, F::REP_FIXED, 1, true, 0}};
F Bgra4444{F::FORMAT_RGBA, 16, blue4, green4, red4, alpha4};

// 011AA408 and 011AA450: signed offsets, unsigned luma and padding.
constexpr C offsetU{F::COMP_OFFSET_U, F::REP_FIXED, 8, true, 0};
constexpr C offsetV{F::COMP_OFFSET_V, F::REP_FIXED, 8, true, 0};
F Bump16{F::FORMAT_BUMP, 16, offsetU, offsetV, empty, empty};
F BumpLuma32{F::FORMAT_BUMPLUMA, 32, offsetU, offsetV,
             C{F::COMP_LUMA, F::REP_FIXED, 8, false, 0}, C{F::COMP_PADDING, F::REP_UNKNOWN, 8, false, 0}};

// 011AA498/4E0/528: block size is selected by format, not a pixel stride.
constexpr C compressed{F::COMP_COMPRESSED, F::REP_COMPRESSED, 0, true, 0};
F Dxt1{F::FORMAT_DXT1, 0, compressed, empty, empty, empty};
F Dxt3{F::FORMAT_DXT3, 0, compressed, empty, empty, empty};
F Dxt5{F::FORMAT_DXT5, 0, compressed, empty, empty, empty};

// 011AA570..011AA6D8. One- and two-channel records retain the
// corresponding color semantics; the other slots are explicitly empty.
constexpr C red16{F::COMP_RED, F::REP_HALF, 16, true, 0};
constexpr C green16{F::COMP_GREEN, F::REP_HALF, 16, true, 0};
constexpr C blue16{F::COMP_BLUE, F::REP_HALF, 16, true, 0};
constexpr C alpha16{F::COMP_ALPHA, F::REP_HALF, 16, true, 0};
constexpr C red32{F::COMP_RED, F::REP_FLOAT, 32, true, 0};
constexpr C green32{F::COMP_GREEN, F::REP_FLOAT, 32, true, 0};
constexpr C blue32{F::COMP_BLUE, F::REP_FLOAT, 32, true, 0};
constexpr C alpha32{F::COMP_ALPHA, F::REP_FLOAT, 32, true, 0};
F Rgba32F{F::FORMAT_RGBA, 128, red32, green32, blue32, alpha32};
F Rgba16F{F::FORMAT_RGBA, 64, red16, green16, blue16, alpha16};
F R32F{F::FORMAT_ONE_CHANNEL, 32, red32, empty, empty, empty};
F Rg16F{F::FORMAT_TWO_CHANNEL, 32, red16, green16, empty, empty};
F Rg32F{F::FORMAT_TWO_CHANNEL, 64, red32, green32, empty, empty};
F R16F{F::FORMAT_ONE_CHANNEL, 16, red16, empty, empty, empty};

// 011AA768/8D0/960/AC8/B10/B58/D98. The renderer's 5551 record is
// byte-identical to 011AA3C0 but has a distinct address in the PC image.
F Alpha8{F::FORMAT_ONE_CHANNEL, 8, alpha, empty, empty, empty};
F Bgr565{F::FORMAT_RGB, 16, C{F::COMP_BLUE, F::REP_FIXED, 5, true, 0},
         C{F::COMP_GREEN, F::REP_FIXED, 6, true, 0}, C{F::COMP_RED, F::REP_FIXED, 5, true, 0}, empty};
F RendererBgra5551{F::FORMAT_RGBA, 16, C{F::COMP_BLUE, F::REP_FIXED, 5, true, 0},
                  C{F::COMP_GREEN, F::REP_FIXED, 5, true, 0}, C{F::COMP_RED, F::REP_FIXED, 5, true, 0},
                  C{F::COMP_ALPHA, F::REP_FIXED, 1, true, 0}};
F Bgra32{F::FORMAT_RGBA, 32, blue, green, red, alpha};
F Argb32{F::FORMAT_RGBA, 32, alpha, red, green, blue};
F Bgrx32{F::FORMAT_RGB, 32, blue, green, red, C{F::COMP_PADDING, F::REP_UNKNOWN, 8, true, 0}};
F Luma8{F::FORMAT_ONE_CHANNEL, 8, C{F::COMP_LUMA, F::REP_FIXED, 8, true, 0}, empty, empty, empty};

// 011AA720/888/D08: intensity is not luma; the final empty component
// in the 16-bit bump record has its signed flag cleared.
F Intensity8{F::FORMAT_ONE_CHANNEL, 8, C{F::COMP_INTENSITY, F::REP_FIXED, 8, true, 0}, empty, empty, empty};
F Bgrx5551{F::FORMAT_RGB, 16, C{F::COMP_BLUE, F::REP_FIXED, 5, true, 0},
           C{F::COMP_GREEN, F::REP_FIXED, 5, true, 0}, C{F::COMP_RED, F::REP_FIXED, 5, true, 0},
           C{F::COMP_PADDING, F::REP_UNKNOWN, 1, true, 0}};
F BumpLuma16{F::FORMAT_BUMPLUMA, 16, C{F::COMP_OFFSET_U, F::REP_FIXED, 5, true, 0},
             C{F::COMP_OFFSET_V, F::REP_FIXED, 5, true, 0}, C{F::COMP_LUMA, F::REP_FIXED, 6, false, 0},
             C{F::COMP_EMPTY, F::REP_UNKNOWN, 0, false, 0}};
}
