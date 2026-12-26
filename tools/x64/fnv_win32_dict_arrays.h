#pragma once
#include "hkArray.h"
#include "hkMemoryRouter.h"
#include <cstring>

// Win32 hkDataArrayImpl subclasses have the same +0x0C array header,
// but their element widths and resizing rules differ.
namespace FnvHavok {
template<class T>
struct DictArray {
    unsigned char base[12];
    hkArrayBase<T> values;

    void ensure(int count)
    {
        auto& heap = hkMemoryRouter::getInstancePtr()->heap();
        const int capacity = values.getCapacity();
        if (capacity < count) {
            const int doubled = capacity * 2;
            hkArrayUtil::_reserve(heap, &values, count < doubled ? doubled : count, sizeof(T));
        }
    }
};
static_assert(offsetof(DictArray<unsigned char>, values) == 12);
static_assert(offsetof(DictArray<float>, values) == 12);
static_assert(offsetof(DictArray<__int64>, values) == 12);
}

namespace fnv_00dc9b20 {
struct VecArrayImplementation : FnvHavok::DictArray<float> {
    int width;
    void reserve_00dc9b20(int count);
};
static_assert(offsetof(VecArrayImplementation, width) == 0x18);
}
namespace fnv_00dc9b60 {
struct VecArrayImplementation : FnvHavok::DictArray<float> {
    int width;
    void Resize(int count);
};
static_assert(offsetof(VecArrayImplementation, width) == 0x18);
}
namespace fnv_00dc9cd0 {
struct FUN_00dc9cd0_Class : FnvHavok::DictArray<unsigned char> {
    void BasicArrayImplementation_unsigned_char_1_reserve(int count);
};
}
namespace fnv_00dc9d70 {
struct FUN_00dc9d70_Class : FnvHavok::DictArray<__int64> {
    void BasicArrayImplementation_int64_2_reserve(int count);
};
}
namespace fnv_00dca4e0 {
struct FUN_00dca4e0_Class : FnvHavok::DictArray<__int64> {
    void AssignIntArray(int* input, int count);
};
}
namespace fnv_00dca5f0 {
struct DCA5F0Owner : FnvHavok::DictArray<float> {
    void AssignElements(const void* input, int count);
};
}
