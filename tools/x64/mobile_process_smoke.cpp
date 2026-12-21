#if !defined(_M_IX86) || defined(NDEBUG)
#error Requires Win32 and enabled assertions
#endif
#include <cassert>
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "PlayerCharacter.h"
#include "BaseProcess.h"

// Only the nonvirtual readers touch these record images. Guard both ends.
template<class T> struct Image {
    alignas(T) unsigned char bytes[sizeof(T) + 2 * alignof(T)];
    T* get() { return reinterpret_cast<T*>(bytes + alignof(T)); }
};

template<class T>
static void CheckProcess()
{
    using Getter = BaseProcess* (MobileObject::*)() const;
    static_assert(std::is_same_v<decltype(&T::GetCurrentAIProcess), Getter>);
    static_assert(std::is_same_v<decltype(&T::GetCurrentProcess), Getter>);
    static_assert(std::is_same_v<decltype(&T::FUN_008d8520), Getter>);
    static_assert(offsetof(T, pCurrentProcess) == 0x68);

    Image<T> record;
    Image<BaseProcess> first, second;
    std::memset(record.bytes, 0xa5, sizeof(record.bytes));
    std::memset(first.bytes, 0x3c, sizeof(first.bytes));
    std::memset(second.bytes, 0x5a, sizeof(second.bytes));
    const auto originalFirst = first, originalSecond = second;
    T* object = record.get();
    const T* view = object;
    const auto exercise = [&](BaseProcess* expected) {
        std::memcpy(record.bytes + alignof(T) + 0x68, &expected, sizeof(expected));
        const auto before = record;
        const auto check = [&](BaseProcess* result) {
            assert(result == expected);
            assert(!std::memcmp(record.bytes, before.bytes, sizeof(record.bytes)));
            assert(!std::memcmp(first.bytes, originalFirst.bytes, sizeof(first.bytes)));
            assert(!std::memcmp(second.bytes, originalSecond.bytes, sizeof(second.bytes)));
        };
        check(object->GetCurrentAIProcess());
        check(view->GetCurrentAIProcess());
        check(object->GetCurrentProcess());
        check(view->GetCurrentProcess());
        check(object->FUN_008d8520());
        check(view->FUN_008d8520());
        if constexpr (std::is_base_of_v<Actor, T>)
        {
            static_assert(std::is_same_v<decltype(&T::GetProcess), BaseProcess* (Actor::*)() const>);
            check(object->GetProcess());
            check(view->GetProcess());
        }
    };
    exercise(nullptr);
    exercise(first.get());
    exercise(second.get());
    exercise(nullptr);
}

int main()
{
    CheckProcess<MobileObject>();
    CheckProcess<Actor>();
    CheckProcess<PlayerCharacter>();
}
