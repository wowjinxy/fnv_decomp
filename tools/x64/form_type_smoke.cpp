#include "ENUM_FORM_ID.h"
#include "TESBoundObject.h"
#include <cassert>
#include <initializer_list>
#include <cstddef>
#include <cstring>
#include <type_traits>

static_assert(sizeof(TESForm) == 0x18 && offsetof(TESForm, cFormType) == 4);
static_assert(offsetof(TESForm, iFormFlags) == 8);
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
    for (unsigned flags : {0u, 0x800u, 0xfffff7ffu, 0xffffffffu}) {
        std::memcpy(expected + 8, &flags, sizeof(flags));
        std::memcpy(image, expected, sizeof(image));
        assert(form->GetDisabled() == ((flags & 0x800u) != 0));
        assert(view->GetDisabled() == form->GetDisabled());
        assert(std::memcmp(image, expected, sizeof(image)) == 0);
    }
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

int main()
{
    CheckType<TESObject>();
    CheckType<TESBoundObject>();
}
