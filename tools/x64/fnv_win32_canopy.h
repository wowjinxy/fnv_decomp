#pragma once

#include <cstddef>
#include "BSExtraData.h"

class NiCanopyTexture;
class ExtraDataList;

namespace FnvCanopy {
// 0041C580: the second output points into the extra. Neither output
// transfers ownership. The texture slot is the value read by 00559450.
struct LockedRect {
    int pitch;
    unsigned char* pixels;
};
struct MaskView : BSExtraData {
    MaskView() : BSExtraData(10) {}
    int state;
    NiCanopyTexture* texture;
    LockedRect rect;
};
static_assert(offsetof(MaskView, state) == 0x0c);
static_assert(offsetof(MaskView, texture) == 0x10);
static_assert(offsetof(MaskView, rect) == 0x14);
static_assert(offsetof(LockedRect, pixels) == 4 && sizeof(LockedRect) == 8);

int GetMask(ExtraDataList& list, NiCanopyTexture** texture, LockedRect** rect);
} // namespace FnvCanopy
