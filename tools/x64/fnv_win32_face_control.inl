#include "fnv_win32_face_control.h"
#include "fnv_win32_face_path.h"
#include <new>
#include <stdexcept>
#include <string.h>
#include <stdlib.h>
namespace fnv_0065f640 { void __cdecl ThrowVectorTooLong(); }

// @fnv 0x00aade20
FUN_00aade20::FUN_00aade20() : rows(0), columns(0) {
    // 449FD0 builds an empty range; 44A0A0 erases [begin,end) on it.
    name.res = 15;
    name.size = 0;
    name.buffer[0] = 0;
}

// @fnv 0x00aaec10
FUN_00aade20::FUN_00aade20(const FUN_00aade20& other) : FUN_00aade20() {
    resize(other.rows, other.columns);
    if (values.first != values.last && other.values.first != other.values.last)
        memcpy(values.first, other.values.first, rows * columns * sizeof(float));
    name.resize(other.name.size);
    if (name.size) memcpy(name.data(), other.name.data(), name.size);
}

// 44A690 erases a suffix without trimming capacity. AADEB0 appends NUL
// bytes; 44AA10 retries a failed allocation at the exact requested size.
void AAStr::resize(unsigned count) {
    const unsigned maximum = 0xfffffffeu;
    if (count > maximum) throw std::length_error("string too long");
    if (count > res) {
        unsigned next = count | 15u;
        if (next > maximum) next = count;
        else if (next / 3 < res / 2 && res <= maximum - res / 2) next = res + res / 2;
        char* p;
        try {
            p = static_cast<char*>(::operator new(next + 1));
        } catch (...) {
            next = count;
            try {
                p = static_cast<char*>(::operator new(next + 1));
            } catch (...) {
                if (res >= 16) ::operator delete(ptr);
                res = 15;
                size = 0;
                buffer[0] = 0;
                throw;
            }
        }
        if (size) memcpy(p, data(), size);
        if (res >= 16) ::operator delete(ptr);
        ptr = p;
        res = next;
    }
    if (count > size) memset(data() + size, 0, count - size);
    size = count;
    data()[size] = 0;
}

static void ReleaseFaceString(AAStr& name) {
    if (name.res >= 16) ::operator delete(name.ptr);
    name.res = 15;
    name.size = 0;
    name.buffer[0] = 0;
}

FnvFace::NarrowString::NarrowString(const char* text) {
    res = 15;
    size = 0;
    buffer[0] = 0;
    resize(static_cast<unsigned>(strlen(text)));
    if (size) memcpy(data(), text, size);
}

FnvFace::NarrowString::~NarrowString() {
    ReleaseFaceString(*this);
}

// @fnv 0x006593e0
FUN_00aade20::~FUN_00aade20() {
    ReleaseFaceString(name);
    // The float vector releases its buffer and proxy after the string.
}

// 60B3F0 calls 60B410 with zero fill. 60B4D0 grows at end(); shrinking
// erases the suffix. Share the range operation, not the vector owners.
void FnvFace::ResizeFloats(float*& first, float*& last, float*& limit, unsigned count) {
    const unsigned old = first ? unsigned(last - first) : 0;
    if (old == count) return;
    const unsigned maximum = 0x3fffffffu;
    if (count > maximum) fnv_0065f640::ThrowVectorTooLong();
    const unsigned cap = first ? unsigned(limit - first) : 0;
    if (count > cap) {
        unsigned next = maximum - cap / 2 < cap ? 0 : cap + cap / 2;
        if (next < count) next = count;
        float* p = static_cast<float*>(::operator new(next * sizeof(float)));
        for (unsigned i = 0; i < old; ++i) p[i] = first[i];
        for (unsigned i = old; i < count; ++i) p[i] = 0.0f;
        if (first) ::operator delete(first);
        first = p;
        limit = p + next;
    } else {
        for (unsigned i = old; i < count; ++i) first[i] = 0.0f;
    }
    last = first + count;
}

void FUN_00aade20::resize(unsigned height, unsigned width) {
    rows = height;
    columns = width;
    FnvFace::ResizeFloats(values.first, values.last, values.limit, height * width);
}

// @fnv 0x0060b370
AARet FUN_00aade20::ForwardCall_0060b370(int row) {
    return {values.GetElementPointerChecked(0) + row * columns, columns};
}

char& AAStr::at(unsigned index) {
    if (size < index) _invalid_parameter_noinfo();
    return data()[index];
}

FUN_00aade20& VecQ_aadf50::at(unsigned index) {
    if (index >= size()) _invalid_parameter_noinfo();
    return first[index];
}

// @fnv 0x00aadde0
void VecQ_aadf50::ProcessState_00aadde0(unsigned count) {
    ProcessState_00aadf50(count, FUN_00aade20());
}

namespace {
using Control = FUN_00aade20;
void destroyControls(Control* first, Control* last) {
    while (first != last) (first++)->~Control();
}

// AAF8A0 and AAFA80 destroy the partially built range before rethrowing.
void fillControls(Control* first, Control* last, const Control& value) {
    Control* next = first;
    try {
        for (; next != last; ++next) ::new (next) Control(value);
    } catch (...) {
        destroyControls(first, next);
        throw;
    }
}
}

// @fnv 0x00aadf50
void VecQ_aadf50::ProcessState_00aadf50(unsigned count, Control fill) {
    const unsigned old = size();
    if (count == old) return;
    if (count < old) {
        // AAECB0 checks the iterator's owner, AAE200 erases a suffix.
        if (!proxy) _invalid_parameter_noinfo();
        auto* owner = static_cast<VecQ_aadf50*>(*proxy);
        Control* cut = first + count;
        if (cut < owner->first || cut > owner->last) _invalid_parameter_noinfo();
        destroyControls(cut, last);
        last = cut;
        return;
    }

    // AAE3A0 at end(): copy first, commit only after all fills succeed.
    constexpr unsigned maximum = 0xffffffffu / sizeof(Control);
    if (count > maximum) fnv_0065f640::ThrowVectorTooLong();
    const unsigned cap = first ? unsigned(limit - first) : 0;
    if (count <= cap) {
        Control saved(fill);
        fillControls(last, first + count, saved);
        last = first + count;
        return;
    }
    unsigned next = maximum - cap / 2 < cap ? 0 : cap + cap / 2;
    if (next < count) next = count;
    Control* storage = static_cast<Control*>(::operator new(next * sizeof(Control)));
    Control* built = storage;
    try {
        for (auto* p = first; p != last; ++p, ++built) ::new (built) Control(*p);
        fillControls(built, storage + count, fill);
    } catch (...) {
        destroyControls(storage, built);
        ::operator delete(storage);
        throw;
    }
    if (first) {
        destroyControls(first, last);
        ::operator delete(first);
    }
    first = storage;
    last = first + count;
    limit = first + next;
}
