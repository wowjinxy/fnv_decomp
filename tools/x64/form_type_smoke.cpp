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
static void CheckFlags()
{
    // A hidden method changes the owner; a second overload makes this ambiguous.
    static_assert(std::is_same_v<decltype(&T::GetDisabled), bool (TESForm::*)() const>);
    static_assert(std::is_same_v<decltype(&T::IsAltered), bool (TESForm::*)() const>);
    static_assert(offsetof(T, iFormFlags) == 8);
    alignas(T) unsigned char image[sizeof(T)];
    auto* form = reinterpret_cast<T*>(image);
    const T* view = form;
    unsigned char expected[sizeof(T)];
    std::memset(expected, 0xa5, sizeof(expected));
    const auto check = [&](unsigned flags) {
        std::memcpy(expected + 8, &flags, sizeof(flags));
        std::memcpy(image, expected, sizeof(image));
        const auto verify = [&](bool result, unsigned mask) {
            assert(result == ((flags & mask) != 0));
            assert(std::memcmp(image, expected, sizeof(image)) == 0);
        };
        verify(form->IsAltered(), 0x02);
        verify(view->IsAltered(), 0x02);
        verify(form->IsDeleted(), 0x20);
        verify(view->IsDeleted(), 0x20);
        verify(form->GetDisabled(), 0x800);
        verify(view->GetDisabled(), 0x800);
    };
    constexpr unsigned combinations[] = {0, 2, 0x20, 0x22, 0x800, 0x802, 0x820, 0x822};
    for (unsigned flags : combinations)
        check(flags);
    check(~0u);
    for (unsigned bit = 1; bit; bit <<= 1)
    {
        check(bit);
        check(~bit);
    }
}

int main()
{
    CheckType<TESObject>();
    CheckType<TESBoundObject>();
    CheckFlags<TESForm>();
    CheckFlags<TESObjectREFR>();
    CheckFlags<MobileObject>();
    CheckFlags<Actor>();
}
