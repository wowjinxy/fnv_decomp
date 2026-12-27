#include "fnv_checkerboard.h"
#include "NiPixelData.h"
#include <cstring>

namespace FnvTexture {
// FB5820 then FB5860: ten independently retained images, then the default
// format constructor. SDM installs the source format later at 00A62110.
static NiPointer<NiPixelData> images[10];
NiPixelFormat activeFormat;
static_assert(sizeof(images) == 0x28 && sizeof(activeFormat) == 0x44);
static_assert(sizeof(gNiPoint3StartupSrc) == sizeof(activeFormat));
static_assert(offsetof(NiPixelFormat, m_uiExtraData) == 0x10);

// 011AA2A0 is the initialized pixel format in the existing startup unit.
// This copy does not invalidate the cache, unlike 00A622D0.
void InitializeFormat()
{
    std::memcpy(&activeFormat, &gNiPoint3StartupSrc, sizeof(activeFormat));
}

NiPixelData* Cached(unsigned index) { return images[index].m_pObject; }
void Store(unsigned index, NiPixelData* pixels) { images[index] = pixels; }
}
