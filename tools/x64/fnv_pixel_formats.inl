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

// 011AA498/4E0/528: block size is selected by format, not a pixel stride.
constexpr C compressed{F::COMP_COMPRESSED, F::REP_COMPRESSED, 0, true, 0};
F Dxt1{F::FORMAT_DXT1, 0, compressed, empty, empty, empty};
F Dxt3{F::FORMAT_DXT3, 0, compressed, empty, empty, empty};
F Dxt5{F::FORMAT_DXT5, 0, compressed, empty, empty, empty};
}
