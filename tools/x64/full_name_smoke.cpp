#include <cassert>
#include <climits>
#include <cstdio>
#include <cstring>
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
int BSstrcmp(const char* a, const char* b) { return std::strcmp(a, b); }
int BSstricmp(const char* a, const char* b) { return _stricmp(a, b); }
#include "name_strings.inl"
TESFullName::TESFullName() = default;
TESFullName::~TESFullName() = default;
#include "fnv_full_name.inl"

int main()
{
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
