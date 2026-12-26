#include "fnv_win32_shape_info.h"
#include "fnv_win32_havok_object.h"
#include "fnv_win32_havok_assign.h"
#include "fnv_win32_havok_zero.h"

const float FnvHavok::defaultRadius = 0.1f;

// @fnv 0x00c84e20
void __fastcall FnvHavok::copyShapeInfo(const void* wrapper, int, void* out)
{
    const auto* shape = wrapper ? borrowed<const unsigned char>(wrapper) : nullptr;
    unsigned int word = 0;
    if (shape)
        std::memcpy(&word, shape + 8, sizeof(word));
    std::memcpy(out, &word, sizeof(word));
}

// @fnv 0x00c9fb70
void __fastcall FnvHavok::copyConvexInfo(const void* wrapper, int, void* out)
{
    copyShapeInfo(wrapper, 0, out);
    const auto* shape = wrapper ? borrowed<const unsigned char>(wrapper) : nullptr;
    float radius = defaultRadius;
    if (shape)
        std::memcpy(&radius, shape + 0x10, sizeof(radius));
    std::memcpy(static_cast<unsigned char*>(out) + 4, &radius, sizeof(radius));
}

// @fnv 0x00caade0
// CAB0B9 passes the capsule and its 30h-byte construction record.
// Re-read the native pointer after the prefix and after the first endpoint.
void __fastcall FnvHavok::copyCapsuleInfo(const void* wrapper, int, void* out)
{
    copyConvexInfo(wrapper, 0, out);
    auto* bytes = static_cast<unsigned char*>(out);
    for (unsigned offset = 0x10; offset <= 0x20; offset += 0x10) {
        const auto* shape = wrapper ? borrowed<const unsigned char>(wrapper) : nullptr;
        const void* endpoint = shape ? static_cast<const void*>(shape + offset + 0x10)
                                     : static_cast<const void*>(&DAT_01267e30);
        assignVector(bytes + offset, nullptr, endpoint);
    }
}
