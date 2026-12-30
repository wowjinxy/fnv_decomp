#pragma once
#include "NiAnimationKey.h"
#include "fnv_animation_keys.h"
#include "fnv_position_curve.h"
#include "fnv_win32_position_io.h"

// NiRotData and NiPosData use the same typed callbacks as the corresponding
// channels of NiTransformData, including the cdecl no-op for linear position.
namespace FnvTracks {
template<class Fn> Fn RotationOp(FnvKeys::Operation op, unsigned type)
{
    return FnvKeys::View<Fn>{op, 12}[type];
}

template<class Fn> Fn PositionOp(FnvKeys::Operation op, unsigned type)
{
    return FnvKeys::View<Fn>{op, 6}[type];
}

inline void FillPosition(unsigned type, PositionKeyInterpolator* keys, unsigned count, unsigned char stride)
{
    if (type == NiAnimationKey::BEZKEY)
        PositionOp<void (__cdecl*)(BezierPositionKey*, unsigned, unsigned char)>(FnvKeys::Fill, type)(
            reinterpret_cast<BezierPositionKey*>(keys), count, stride);
    else if (type == NiAnimationKey::TCBKEY)
        PositionOp<decltype(&NiTCBPosKey_FillDerivedVals)>(FnvKeys::Fill, type)(
            reinterpret_cast<TCBPositionKey*>(keys), count, stride);
    else
        PositionOp<FnvKeys::Callback>(FnvKeys::Fill, type)(); // 00A29680
}

inline bool EqualRotation(unsigned type, unsigned count, unsigned stride, void* a, void* b)
{
    auto* left = reinterpret_cast<char*>(a);
    auto* right = reinterpret_cast<char*>(b);
    using namespace FnvRotationIO;
    for (unsigned i = 0; i < count; ++i, left += stride, right += stride)
    {
        bool same;
        if (type == NiAnimationKey::TCBKEY)
            same = RotationOp<decltype(&BezRotKeyEqual)>(FnvKeys::Equal, type)(
                *reinterpret_cast<const TCB*>(left), *reinterpret_cast<const TCB*>(right));
        else if (type == NiAnimationKey::BEZKEY)
            same = RotationOp<decltype(&NiBezRotKey_Equal)>(FnvKeys::Equal, type)(
                reinterpret_cast<Bezier*>(left), reinterpret_cast<Bezier*>(right));
        else if (type == NiAnimationKey::EULERKEY)
            same = RotationOp<bool (__cdecl*)(const void*, const void*)>(FnvKeys::Equal, type)(left, right);
        else
            same = RotationOp<decltype(&Object_ForwardCall_00a2d680)>(FnvKeys::Equal, type)(
                reinterpret_cast<Linear*>(left), reinterpret_cast<Linear*>(right));
        if (!same)
            return false;
    }
    return true;
}

inline bool EqualPosition(unsigned type, unsigned count, unsigned stride, void* a, void* b)
{
    auto compare = [&](auto prototype) {
        using Key = decltype(prototype);
        auto equal = PositionOp<bool (__cdecl*)(Key, Key)>(FnvKeys::Equal, type);
        auto* left = reinterpret_cast<char*>(a);
        auto* right = reinterpret_cast<char*>(b);
        for (unsigned i = 0; i < count; ++i)
            if (!equal(reinterpret_cast<Key>(left + i * stride),
                       reinterpret_cast<Key>(right + i * stride)))
                return false;
        return true;
    };
    if (type == NiAnimationKey::BEZKEY)
        return compare(static_cast<const BezierPositionKey*>(nullptr));
    if (type == NiAnimationKey::TCBKEY)
        return compare(static_cast<const TCBPositionKey*>(nullptr));
    return compare(static_cast<void*>(nullptr));
}
}
