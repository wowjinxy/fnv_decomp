#pragma once

#include "NiFrustum.h"

// ScreenCustomSplatter::Init (004DEB30) and ScreenSplatter::Init (004E0540).
namespace FnvSplatter {
constexpr float CameraDepth = 1.00001f; // 01022960: 0x3f800054

template<class Renderer>
static inline float Aspect(Renderer* renderer)
{
    const unsigned width = renderer->GetRenderTargetWidth();
    const unsigned height = renderer->GetRenderTargetHeight();
    return static_cast<float>(static_cast<double>(width) / height);
}

static inline void InitFrustum(NiFrustum& view, float aspect)
{
    static_assert(sizeof(NiFrustum) == 0x1c);
    view.Init(false);
    view.top = 0.5f;
    view.bottom = -0.5f;
    view.left = static_cast<float>(aspect * -0.5);
    view.right = static_cast<float>(aspect * 0.5);
    view.farPlane = 10000.0f;
    view.nearPlane = 1.0f;
}
}
