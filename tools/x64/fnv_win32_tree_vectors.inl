// Compiled once in the B31270 Win32 translation unit.
#include "fnv_win32_tree_vectors.h"
#include <new>
#include <stdexcept>
#include <string.h>
#include <stdlib.h>
#include <utility>

namespace {
void** makeProxy(void* owner) {
    // 0044D670(1) -> 00401000; global operators use the native game heap.
    return new void*(owner);
}

template<class T> unsigned count(T* first, T* last) {
    return first ? static_cast<unsigned>(last - first) : 0;
}

template<class T> unsigned nextCapacity(unsigned old) {
    const unsigned maximum = 0xffffffffu / sizeof(T);
    if (old >= maximum) throw std::length_error("vector<T> too long");
    unsigned half = old / 2;
    return half && old <= maximum - half ? old + half : old + 1;
}

void destroyRows(FUN_00449fd0* first, FUN_00449fd0* last) {
    for (auto p = first; p != last; ++p) p->~FUN_00449fd0();
    if (first) ::operator delete(first);
}
}

FUN_00449fd0::FUN_00449fd0()
    : proxy(makeProxy(this)), first(nullptr), last(nullptr), limit(nullptr) {}

FUN_00449fd0::FUN_00449fd0(const FUN_00449fd0& other) : FUN_00449fd0() {
    // B22FF0 copies the live range, not the source's spare capacity.
    const unsigned n = count(other.first, other.last);
    if (n) {
        first = static_cast<float*>(::operator new(n * sizeof(float)));
        memcpy(first, other.first, n * sizeof(float));
        last = limit = first + n;
    }
}

FUN_00449fd0::~FUN_00449fd0() {
    if (first) ::operator delete(first);
    first = last = limit = nullptr;
    ::operator delete(proxy);
}

void FUN_00449fd0::PushBack(const float& value) {
    if (last == limit) {
        unsigned n = count(first, last);
        unsigned capacity = nextCapacity<float>(n);
        auto buffer = static_cast<float*>(::operator new(capacity * sizeof(float)));
        if (n) memcpy(buffer, first, n * sizeof(float));
        buffer[n] = value; // value may be part of the old buffer
        if (first) ::operator delete(first);
        limit = buffer + capacity;
        last = buffer + n + 1;
        first = buffer;
    } else {
        *last++ = value;
    }
}

float* FUN_00449fd0::GetElementPointerChecked(unsigned n) {
    if (n >= count(first, last)) _invalid_parameter_noinfo();
    return first + n;
}

vec_ctor::FUN_00b31270::FUN_00b31270()
    : proxy(makeProxy(this)), first(nullptr), last(nullptr), limit(nullptr) {}

vec_ctor::FUN_00b31270::~FUN_00b31270() {
    if (first) ::operator delete(first);
    first = last = limit = nullptr;
    ::operator delete(proxy);
}

FUN_00b31270::FUN_00b31270()
    : proxy(makeProxy(this)), first(nullptr), last(nullptr), limit(nullptr) {}

FUN_00b31270::~FUN_00b31270() {
    destroyRows(first, last);
    first = last = limit = nullptr;
    ::operator delete(proxy);
}

FUN_00449fd0& FUN_00b31270::ProcessAndReturnValue_00b319a0(unsigned n) {
    if (n >= count(first, last)) _invalid_parameter_noinfo();
    return first[n];
}

void FUN_00b31270::AppendElementWithGrowth_00b1e640(const FUN_00449fd0& row) {
    if (last != limit) {
        ::new (last) FUN_00449fd0(row);
        ++last;
        return;
    }
    const unsigned n = count(first, last);
    const unsigned capacity = nextCapacity<FUN_00449fd0>(n);
    auto buffer = static_cast<FUN_00449fd0*>(::operator new(capacity * sizeof(*first)));
    auto next = buffer;
    try {
        // B25E20/B26570 move the prefix via empty rows and swap the
        // iterator proxies as well as their owners. The inserted row is
        // copied only after this move (including when it aliases a row).
        {
            FUN_00449fd0 empty;
            for (auto p = first; p != last; ++p, ++next) {
                ::new (next) FUN_00449fd0(empty);
                std::swap(next->proxy, p->proxy);
                std::swap(*next->proxy, *p->proxy);
                std::swap(next->first, p->first);
                std::swap(next->last, p->last);
                std::swap(next->limit, p->limit);
            }
        }
        ::new (next) FUN_00449fd0(row);
        ++next;
        FUN_00449fd0 emptySuffix; // B25E20 also runs on the empty suffix.
    } catch (...) {
        destroyRows(buffer, next);
        throw;
    }
    destroyRows(first, last);
    first = buffer;
    last = next;
    limit = first + capacity;
}
