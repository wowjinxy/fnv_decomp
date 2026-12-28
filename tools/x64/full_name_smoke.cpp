#include <cassert>
#include <climits>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <new>
#include <string>
#include "TESFullName.h"

// Only this test supplies the polymorphic form shell and CRT boundaries.
// Use real cross-casts, actual TESFullName storage and production string bodies.
struct TESForm { virtual ~TESForm() = default; };
struct Named : TESForm, TESFullName {};
BaseFormComponent::BaseFormComponent() = default;
void BaseFormComponent::Init() {}
void BaseFormComponent::Free() {}
void BaseFormComponent::CopyFromBase(BaseFormComponent*) {}
bool BaseFormComponent::CompareWithBase(BaseFormComponent*) { return false; }
int BSstricmp(const char* a, const char* b) { return _stricmp(a, b); }
#include "name_strings.inl"
TESFullName::TESFullName() = default;
#include "fnv_full_name.inl"

struct TESObjectREFR {
    struct { TESForm* m_pPlacedObject; } data;
    const char* GetFullName();
};
#include "placed_name.inl"

// Observe only the test's array allocations. The string owns its buffer.
static unsigned allocated, released;
void* operator new[](size_t bytes)
{
    if (void* p = std::malloc(bytes ? bytes : 1)) {
        ++allocated;
        return p;
    }
    throw std::bad_alloc();
}
void operator delete[](void* p) noexcept
{
    if (p) ++released;
    std::free(p);
}
void operator delete[](void* p, size_t) noexcept { ::operator delete[](p); }

struct ThrowingName : Named {
    ThrowingName() {
        m_kName.Set("unwind", 0);
        throw 42;
    }
};

static void CheckCleanup()
{
    const auto before = allocated;
    const auto freed = released;
    {
        Named name;
        name.m_kName.Set("owned", 0);
        name.Free();
        assert(released == freed);
    }
    assert(allocated == before + 1 && released == freed + 1);
    try { ThrowingName name; assert(false); }
    catch (int code) { assert(code == 42); }
    assert(allocated == before + 2 && released == freed + 2);
    std::puts("Win32 normal destruction and failed construction each freed one name buffer.");
}

static void CheckCompare()
{
    // Distinct suffixes must be ignored after a NUL.
    for (int offset = 0; offset < 4; ++offset) {
        char a[] = "abcX\0a";
        char b[] = "abcY\0b";
        for (int x = 0; x < 256; ++x) {
            for (int y = 0; y < 256; ++y) {
                a[3] = static_cast<char>(x);
                b[3] = static_cast<char>(y);
                assert(BSstrcmp(a + offset, b + offset) == (x > y) - (x < y));
            }
        }
    }
    std::puts("Win32 BSstrcmp: 256 x 256 unsigned bytes, four offsets, NUL and exact sign passed.");
}

int main()
{
    CheckCompare();
    CheckCleanup();
    Named x, y;
    TESForm other;
    BaseFormComponent wrong;
    BaseFormComponent* dst = &y;
    assert(!*x.GetFullName() && !*TESFullName::GetFullName(&other));
    assert(!*TESFullName::GetFullName(nullptr) && !dst->CompareWithBase(&x));
    x.m_kName.Set("Goodsprings", 0);
    auto* data = x.m_kName.pString;
    assert(data == x.GetFullName() && data == TESFullName::GetFullName(&x));
    assert(data == TESFullName_GetFullName(&x));
    TESObjectREFR placed{{&x}};
    assert(placed.GetFullName() == data);
    placed.data.m_pPlacedObject = &other;
    assert(!*placed.GetFullName());
    placed.data.m_pPlacedObject = nullptr;
    assert(!*placed.GetFullName());
    assert(dst->CompareWithBase(&x));
    dst->CopyFromBase(&x);
    assert(y.GetFullName() != data && !dst->CompareWithBase(&x));
    dst->CopyFromBase(&wrong);
    assert(dst->CompareWithBase(&wrong) && !strcmp(y.GetFullName(), "Goodsprings"));
    x.m_kName.Set("goodsprings", 0);
    assert(dst->CompareWithBase(&x));
    dst->Free();
    assert(!strcmp(y.GetFullName(), "Goodsprings"));
    dst->Init();
    assert(!*y.GetFullName() && !y.m_kName.pString);
    std::string longName(65536, 'z');
    x.m_kName.Set(longName.c_str(), 0);
    assert(x.m_kName.sLen == 0xffff && x.GetFullNameLength() == 65536);
    std::puts("Win32 name borrowing, RTTI, copy, compare, init/free and 65536-byte length passed.");
}
