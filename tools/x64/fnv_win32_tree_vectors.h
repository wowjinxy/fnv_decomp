#pragma once
#include <stddef.h>

// The PC vector stores an iterator proxy pointing back to its owner. The two
// allocator slots between it and the range are not initialized by the PC.
struct FUN_00449fd0 {
    void** proxy;
    unsigned allocatorTags[2];
    float *first, *last, *limit;

    FUN_00449fd0();
    FUN_00449fd0(const FUN_00449fd0&);
    FUN_00449fd0& operator=(const FUN_00449fd0&) = delete;
    ~FUN_00449fd0();
    void PushBack(const float&);
    float* GetElementPointerChecked(unsigned);
    float& operator[](unsigned index) { return *GetElementPointerChecked(index); }
};

// B1FE80: each 24-byte frond element owns a vector of floats.
struct FUN_00b31270 {
    void** proxy;
    unsigned allocatorTags[2];
    FUN_00449fd0 *first, *last, *limit;

    FUN_00b31270();
    FUN_00b31270(const FUN_00b31270&) = delete;
    FUN_00b31270& operator=(const FUN_00b31270&) = delete;
    ~FUN_00b31270();
    void AppendElementWithGrowth_00b1e640(const FUN_00449fd0&);
    FUN_00449fd0& ProcessAndReturnValue_00b319a0(unsigned);
};

namespace vec_ctor {
// B397F0: a spline point has the same stride but no owned inner buffer.
struct SplinePoint { unsigned words[6]; };
class FUN_00b31270 {
public:
    void** proxy;
    unsigned allocatorTags[2];
    SplinePoint *first, *last, *limit;

    FUN_00b31270();
    FUN_00b31270(const FUN_00b31270&) = delete;
    FUN_00b31270& operator=(const FUN_00b31270&) = delete;
    ~FUN_00b31270();
};
static_assert(sizeof(SplinePoint) == 24);
}

template<class T> constexpr bool fnv_tree_layout() {
    return sizeof(T) == 24 && offsetof(T, proxy) == 0 && offsetof(T, first) == 12 &&
           offsetof(T, last) == 16 && offsetof(T, limit) == 20;
}
static_assert(fnv_tree_layout<FUN_00449fd0>());
static_assert(fnv_tree_layout<FUN_00b31270>());
static_assert(fnv_tree_layout<vec_ctor::FUN_00b31270>());
