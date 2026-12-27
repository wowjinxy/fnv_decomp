#include "fnv_position_curve.h"
#include "fnv_position_sample.h"
#include "fnv_point_zero.h"
#include "MemoryManager.h"
#include <limits.h>
#include <string.h>

extern MemoryManager g_memoryManager;
void __cdecl NiInterpScalar_AdjustBezier(float, float, float*, float, float, float*,
                                         float, float, float*, float*);

// PC 00A27EE0. Only keys that start a segment have derived coefficients.
// @fnv 0x00a27ee0
void __cdecl NiBezPosKey_FillDerivedVals(BezierPositionKey* keys, unsigned count, unsigned char)
{
    for (unsigned i = 0; i < count - 1; ++i) {
        auto& a = keys[i];
        const auto& b = keys[i + 1];
        const auto delta = FnvPosition::Subtract(b.base.m_kValue, a.base.m_kValue);
        using namespace FnvPosition;
        a.derived[0] = Subtract(Scale(delta, 3), Add(b.first, Scale(a.second, 2)));
        a.derived[1] = Subtract(Add(b.first, a.second), Scale(delta, 2));
    }
}

namespace FnvPosition {
inline void SplitBezier(BezierPositionKey& left, BezierPositionKey& key, BezierPositionKey& right)
{
    auto split = [&](float Point::*axis) {
        NiInterpScalar_AdjustBezier(left.base.m_kValue.*axis, left.base.time, &(left.second.*axis),
                                    right.base.m_kValue.*axis, right.base.time, &(right.first.*axis),
                                    key.base.time, key.base.m_kValue.*axis, &(key.first.*axis), &(key.second.*axis));
    };
    split(&Point::x);
    split(&Point::y);
    split(&Point::z);
}

constexpr unsigned ArrayBytes(unsigned count, unsigned stride)
{
    return count > (UINT_MAX - 4u) / stride ? UINT_MAX : 4u + count * stride;
}
static_assert(ArrayBytes(1, 76) == 80 && ArrayBytes(UINT_MAX / 16, 16) == 0xfffffff4u);
static_assert(ArrayBytes(UINT_MAX / 16 + 1, 16) == UINT_MAX);

// 00A2A940 / 00A2D4A0 / 00A282A0 / 00A2B850 share a Win32 array
// cookie even when the C++ key type itself has a trivial destructor.
template<NiAnimationKey::KeyType Mode, class Key>
bool Insert(float time, Key*& keys, unsigned& count)
{
    static_assert(__is_trivially_copyable(Key) && alignof(Key) == 4);
    static_assert(sizeof(Key) == (Mode == NiAnimationKey::TCBKEY ? 76 :
                                  Mode == NiAnimationKey::BEZKEY ? 64 : 16));
    Key* old = keys;
    unsigned at;
    if (!NiAnimationKey::FindKeyIndex(time, reinterpret_cast<NiAnimationKey*>(old), count, at, sizeof(Key)))
        return false;

    auto* block = static_cast<unsigned*>(g_memoryManager.Allocate(ArrayBytes(count + 1, sizeof(Key))));
    Key* next = nullptr;
    if (block) {
        *block = count + 1;
        next = reinterpret_cast<Key*>(block + 1);
    }
    if (at)
        memmove(next, old, at * sizeof(Key));
    if (at < count)
        memmove(next + at + 1, old + at, (count - at) * sizeof(Key));
    const auto value = GetKeyPosAtTime(time, reinterpret_cast<PositionKeyInterpolator*>(old),
                                       Mode, count, sizeof(Key));
    auto& key = next[at];
    const A27760Data sampled{time, {value.x, value.y, value.z}};
    if constexpr (Mode == NiAnimationKey::BEZKEY) {
        key.base = sampled;
        FnvPoint::CopyZero(&key.first);
        FnvPoint::CopyZero(&key.second);
        if (at && at != count)
            SplitBezier(next[at - 1], key, next[at + 1]);
    } else if constexpr (Mode == NiAnimationKey::TCBKEY) {
        key.base = sampled;
        key.tension = key.continuity = key.bias = 0.0f;
    } else {
        key = sampled;
    }
    ++count;
    if (old)
        g_memoryManager.Deallocate(reinterpret_cast<unsigned*>(old) - 1);
    keys = next;
    if constexpr (Mode == NiAnimationKey::BEZKEY)
        NiBezPosKey_FillDerivedVals(next, count, sizeof(Key));
    if constexpr (Mode == NiAnimationKey::TCBKEY)
        NiTCBPosKey_FillDerivedVals(next, count, sizeof(Key));
    return true;
}
}

// @fnv 0x00a2a940
bool __cdecl NiLinPosKey_Insert(float time, A27760Data*& keys, unsigned& count)
{
    return FnvPosition::Insert<NiAnimationKey::LINKEY>(time, keys, count);
}

// @fnv 0x00a2d4a0
bool __cdecl NiStepPosKey_Insert(float time, A27760Data*& keys, unsigned& count)
{
    return FnvPosition::Insert<NiAnimationKey::STEPKEY>(time, keys, count);
}

// @fnv 0x00a282a0
bool __cdecl NiBezPosKey_Insert(float time, BezierPositionKey*& keys, unsigned& count)
{
    return FnvPosition::Insert<NiAnimationKey::BEZKEY>(time, keys, count);
}

// @fnv 0x00a2b850
bool __cdecl NiTCBPosKey_Insert(float time, TCBPositionKey*& keys, unsigned& count)
{
    return FnvPosition::Insert<NiAnimationKey::TCBKEY>(time, keys, count);
}
