#include "ENUM_FORM_ID.h"
#include "TESBoundObject.h"
#include "Actor.h"
#include <cassert>
#include <cstddef>
#include <cstring>
#include <type_traits>

static_assert(sizeof(TESForm) == 0x18 && offsetof(TESForm, cFormType) == 4);
static_assert(sizeof(TESObject) == 0x24 && sizeof(TESBoundObject) == 0x30);

template<class T>
static void CheckType()
{
    // Only the nonvirtual accessors touch this aligned Win32 record image.
    alignas(T) unsigned char image[sizeof(T)];
    auto* form = reinterpret_cast<T*>(image);
    const T* view = form;
    static_assert(std::is_same_v<decltype(form->GetFormType()), int>);
    static_assert(std::is_same_v<decltype(view->GetFormType()), ENUM_FORM_ID>);

    unsigned char expected[sizeof(T)];
    for (std::size_t i = 0; i < sizeof(T); ++i)
        expected[i] = static_cast<unsigned char>(0xa5 ^ i);
    for (int id = 0; id < 256; ++id)
    {
        expected[4] = static_cast<unsigned char>(id);
        std::memcpy(image, expected, sizeof(image));
        assert(form->GetFormType() == id);
        assert(std::memcmp(image, expected, sizeof(image)) == 0);
        assert(static_cast<int>(view->GetFormType()) == id);
        assert(std::memcmp(image, expected, sizeof(image)) == 0);
    }
}

template<class T>
static void CheckDisabled()
{
    // A hidden method changes the owner; a second overload makes this ambiguous.
    static_assert(std::is_same_v<decltype(&T::GetDisabled), bool (TESForm::*)() const>);
    static_assert(offsetof(T, iFormFlags) == 8);
    alignas(T) unsigned char image[sizeof(T)];
    auto* form = reinterpret_cast<T*>(image);
    const T* view = form;
    unsigned char expected[sizeof(T)];
    std::memset(expected, 0xa5, sizeof(expected));
    const auto check = [&](unsigned flags, bool disabled) {
        std::memcpy(expected + 8, &flags, sizeof(flags));
        std::memcpy(image, expected, sizeof(image));
        assert(form->GetDisabled() == disabled);
        assert(std::memcmp(image, expected, sizeof(image)) == 0);
        assert(view->GetDisabled() == disabled);
        assert(std::memcmp(image, expected, sizeof(image)) == 0);
    };
    check(0, false);
    check(~0u, true);
    for (unsigned bit = 1; bit; bit <<= 1)
    {
        check(bit, bit == 0x800u);
        check(~bit, bit != 0x800u);
    }
}

int main()
{
    CheckType<TESObject>();
    CheckType<TESBoundObject>();
    CheckDisabled<TESForm>();
    CheckDisabled<TESObjectREFR>();
    CheckDisabled<MobileObject>();
    CheckDisabled<Actor>();
}
