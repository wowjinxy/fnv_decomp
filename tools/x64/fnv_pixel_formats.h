#pragma once
#include "NiPixelFormat.h"

// Shared PC .data descriptors, in order starting at 011AA180.
namespace FnvPixel {
extern NiPixelFormat Pal4, Pal4Alpha, Pal8, Pal8Alpha, Rgba32, Rgb24;
extern NiPixelFormat Rgba4444, Bgra5551, Bgra4444, Bump16, BumpLuma32;
extern NiPixelFormat Dxt1, Dxt3, Dxt5;
extern NiPixelFormat Rgba32F, Rgba16F, R32F, Rg16F, Rg32F, R16F;
extern NiPixelFormat Alpha8, Bgr565, RendererBgra5551, Bgra32, Argb32, Bgrx32, Luma8;
extern NiPixelFormat Intensity8, Bgrx5551, BumpLuma16;
}
