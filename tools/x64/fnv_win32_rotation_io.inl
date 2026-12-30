#include "fnv_win32_rotation_io.h"
#include "fnv_win32_key_release.h"
#include "fnv_native_stream_bytes.h"
#include "MemoryManager.h"
#include <cstring>
#include <new>
#include <type_traits>

extern MemoryManager g_memoryManager;

namespace FnvRotationIO {
template<class Key> static Linear& Base(Key& key)
{
    if constexpr (std::is_same_v<Key, Linear>)
        return key;
    else
        return key.base;
}

// 00A2AB40 / 00A28F00 / 00A2BE60. The constructor at 00A2BDB0 sets
// only the four quaternion components. The count precedes element zero.
template<class Key> void* __cdecl Allocate(unsigned count)
{
    static_assert(std::is_trivial_v<Key> && alignof(Key) == 4);
    if (count > (0xffffffffu - 4) / sizeof(Key))
        throw std::bad_array_new_length();
    auto* block = static_cast<unsigned*>(g_memoryManager.Allocate(4 + count * sizeof(Key)));
    if (!block)
        return nullptr;
    *block = count;
    auto* keys = ::new (block + 1) Key[count];
    for (unsigned i = 0; i < count; ++i)
        for (float& f : Base(keys[i]).rotation)
            f = 0.0f;
    return keys;
}

// 00A28D40 / 00A2BBF0 copy the entire record, including derived quaternions.
// Linear and step use the existing 00A2AB10 shared with color keys.
template<class Key> void __cdecl Copy(void* destination, const void* source)
{
    if (destination != source)
        std::memcpy(destination, source, sizeof(Key));
}

// 00A29640 / 00A28720 transfer one time and four individual components.
// Only TCB transfers additional fields (00A2C300 / 00A2C390).
template<class Key, class Scalar> static void Fields(Key& key, Scalar scalar)
{
    auto common = [&](auto& value) {
        scalar(value.time);
        for (auto& f : value.rotation)
            scalar(f);
    };
    using Record = std::remove_const_t<Key>;
    if constexpr (std::is_same_v<Record, Linear>)
        common(key);
    else
        common(key.base);
    if constexpr (std::is_same_v<Record, TCB>)
    {
        scalar(key.tension);
        scalar(key.continuity);
        scalar(key.bias);
    }
}

// 00A2ABC0 / 00A290A0 / 00A2C420
template<class Key> void* __cdecl Create(NiStream& stream, unsigned count)
{
    auto* keys = static_cast<Key*>(Allocate<Key>(count));
    if (!keys)
        return nullptr;
    try
    {
        for (unsigned i = 0; i < count; ++i)
            Fields(keys[i], [&](float& f) { FnvStartup::ReadStreamValue(stream, f); });
    }
    catch (...)
    {
        NiStepPosKey_DeleteArray(keys);
        throw;
    }
    return keys;
}

// 00A2D690 / 00A28ED0 / 00A2C490
template<class Key> void __cdecl Save(NiStream& stream, const void* raw, unsigned count)
{
    auto* keys = static_cast<const Key*>(raw);
    for (unsigned i = 0; i < count; ++i)
        Fields(keys[i], [&](const float& f) { FnvStartup::WriteStreamValue(stream, f); });
}

template void* __cdecl Allocate<Linear>(unsigned);
template void* __cdecl Create<Linear>(NiStream&, unsigned);
template void __cdecl Save<Linear>(NiStream&, const void*, unsigned);

template void* __cdecl Allocate<Bezier>(unsigned);
template void* __cdecl Create<Bezier>(NiStream&, unsigned);
template void __cdecl Save<Bezier>(NiStream&, const void*, unsigned);
template void __cdecl Copy<Bezier>(void*, const void*);

template void* __cdecl Allocate<TCB>(unsigned);
template void* __cdecl Create<TCB>(NiStream&, unsigned);
template void __cdecl Save<TCB>(NiStream&, const void*, unsigned);
template void __cdecl Copy<TCB>(void*, const void*);
}
