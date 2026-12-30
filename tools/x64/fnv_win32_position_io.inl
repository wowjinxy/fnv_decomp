// PC position tracks: the on-disk fields precede the derived curve data.
// Only the in-memory copy includes the derived fields.
#include "fnv_win32_position_io.h"
#include "fnv_win32_key_release.h"
#include "fnv_native_stream_bytes.h"
#include "MemoryManager.h"
#include <cstring>
#include <new>
#include <type_traits>

extern MemoryManager g_memoryManager;

namespace FnvPositionIO {
// 00A27040 / 00A27C40 / 00A2AF30. 00A2A600 frees the count word.
template<class Key> void* __cdecl Allocate(unsigned count)
{
    static_assert(std::is_trivial_v<Key> && alignof(Key) == 4);
    if (count > (0xffffffffu - 4) / sizeof(Key))
        throw std::bad_array_new_length();
    auto* block = static_cast<unsigned*>(g_memoryManager.Allocate(4 + count * sizeof(Key)));
    if (!block)
        return nullptr;
    *block = count;
    return ::new (block + 1) Key[count];
}

// 00A2A7B0 / 00A27B60 / 00A2AE10.
template<class Key> void __cdecl Copy(void* destination, const void* source)
{
    if (destination != source)
        std::memcpy(destination, source, sizeof(Key));
}

// 00A27430/50: time followed by XYZ. Bezier adds two tangent vectors;
// 00A2B980 / 00A2BA10 transfer only the three scalar TCB parameters.
template<class Key, class Scalar> static void Fields(Key& key, Scalar scalar)
{
    auto point = [&](auto& p) { scalar(p.x); scalar(p.y); scalar(p.z); };
    auto base = [&](auto& p) { scalar(p.time); point(p.m_kValue); };
    if constexpr (std::is_same_v<Key, A27760Data>)
        base(key);
    else
    {
        base(key.base);
        if constexpr (std::is_same_v<Key, BezierPositionKey>)
        {
            point(key.first);
            point(key.second);
        }
        else
        {
            static_assert(std::is_same_v<Key, TCBPositionKey>);
            scalar(key.tension);
            scalar(key.continuity);
            scalar(key.bias);
        }
    }
}

// 00A2A8E0 / 00A281E0 / 00A2BB00.
template<class Key> PositionKeyInterpolator* __cdecl Create(NiStream& stream, unsigned count)
{
    auto* keys = static_cast<Key*>(Allocate<Key>(count));
    if (!keys)
        return nullptr;
    try
    {
        for (unsigned i = 0; i < count; ++i)
            Fields(keys[i], [&](float& value) { FnvStartup::ReadStreamValue(stream, value); });
    }
    catch (...)
    {
        NiStepPosKey_DeleteArray(keys);
        throw;
    }
    return reinterpret_cast<PositionKeyInterpolator*>(keys);
}

// 00A2D470 / 00A28260 / 00A2BB60.
template<class Key> void __cdecl Save(NiStream& stream, PositionKeyInterpolator* raw, unsigned count)
{
    auto* keys = reinterpret_cast<Key*>(raw);
    for (unsigned i = 0; i < count; ++i)
        Fields(keys[i], [&](const float& value) { FnvStartup::WriteStreamValue(stream, value); });
}

template void* __cdecl Allocate<A27760Data>(unsigned);
template void __cdecl Copy<A27760Data>(void*, const void*);
template PositionKeyInterpolator* __cdecl Create<A27760Data>(NiStream&, unsigned);
template void __cdecl Save<A27760Data>(NiStream&, PositionKeyInterpolator*, unsigned);

template void* __cdecl Allocate<BezierPositionKey>(unsigned);
template void __cdecl Copy<BezierPositionKey>(void*, const void*);
template PositionKeyInterpolator* __cdecl Create<BezierPositionKey>(NiStream&, unsigned);
template void __cdecl Save<BezierPositionKey>(NiStream&, PositionKeyInterpolator*, unsigned);

template void* __cdecl Allocate<TCBPositionKey>(unsigned);
template void __cdecl Copy<TCBPositionKey>(void*, const void*);
template PositionKeyInterpolator* __cdecl Create<TCBPositionKey>(NiStream&, unsigned);
template void __cdecl Save<TCBPositionKey>(NiStream&, PositionKeyInterpolator*, unsigned);
}
