#pragma once
#include "NiPixelFormat.h"
namespace FnvPixel {
// A77980 reads the first matching bit count, not the shift from A62230.
inline unsigned char ComponentWidth(const NiPixelFormat& format, int component)
{
    for (const auto& item : format.m_akComponents)
        if (item.m_eComponent == component)
            return item.m_ucBitsPerComponent;
    return 0;
}
}
