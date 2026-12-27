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
}
