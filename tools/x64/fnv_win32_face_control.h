#pragma once
#include "fnv_win32_tree_vectors.h"

namespace FnvFace {
    void ResizeFloats(float*& first, float*& last, float*& limit, unsigned count);
}

struct AARet {
    float* data;
    unsigned columns;
    float& operator[](unsigned index) { return data[index]; }
};

struct AAStr {
    unsigned allocatorTag;
    union { char buffer[16]; char* ptr; };
    unsigned size, res;
    char* data() { return res >= 16 ? ptr : buffer; }
    const char* data() const { return res >= 16 ? ptr : buffer; }
    void resize(unsigned);
    char& at(unsigned);
};

// AADE20 and 6593E0 operate on the same by-value FanLinCtlS element.
// Avoid modern STL COMDATs: the executable has a proxy and two allocator
// slots before the float range, and a 28-byte string with inline capacity 15.
struct FUN_00aade20 {
    FUN_00449fd0 values;
    unsigned rows, columns;
    AAStr name;

    FUN_00aade20();
    ~FUN_00aade20();
    FUN_00aade20(const FUN_00aade20&);
    FUN_00aade20& operator=(const FUN_00aade20&) = delete;
    AARet ForwardCall_0060b370(int row);
    void resize(unsigned height, unsigned width);
};

static_assert(sizeof(AAStr) == 28 && offsetof(AAStr, buffer) == 4);
static_assert(offsetof(AAStr, size) == 20 && offsetof(AAStr, res) == 24);
static_assert(sizeof(FUN_00aade20) == 60 && offsetof(FUN_00aade20, values) == 0);
static_assert(offsetof(FUN_00aade20, rows) == 24 && offsetof(FUN_00aade20, columns) == 28);
static_assert(offsetof(FUN_00aade20, name) == 32);

struct VecQ_aadf50 {
    void** proxy;
    unsigned allocatorTags[2];
    FUN_00aade20 *first, *last, *limit;
    unsigned size() const { return first ? unsigned(last - first) : 0; }
    FUN_00aade20& at(unsigned index);
    void ProcessState_00aadde0(unsigned count);
    void ProcessState_00aadf50(unsigned count, FUN_00aade20 fill);
};
static_assert(fnv_tree_layout<VecQ_aadf50>());
