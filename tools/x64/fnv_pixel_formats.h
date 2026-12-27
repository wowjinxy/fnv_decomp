#pragma once
#include "NiPixelFormat.h"

// Shared PC .data descriptors, in order starting at 011AA180.
namespace FnvPixel {
extern NiPixelFormat Pal4, Pal4Alpha, Pal8, Pal8Alpha, Rgba32, Rgb24;
extern NiPixelFormat Dxt1, Dxt3, Dxt5;
}
