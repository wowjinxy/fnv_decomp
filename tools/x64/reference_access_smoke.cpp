#if !defined(_M_IX86) || defined(NDEBUG)
#error Requires Win32 and enabled assertions
#endif
#include <cassert>
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "TESObjectREFR.h"
#include "TESBoundObject.h"
#include "PlayerCharacter.h"

// Guard the receiver and both borrowed objects. No constructors or virtual calls.
template<class T> struct Image {
    alignas(T) unsigned char bytes[sizeof(T) + 2 * alignof(T)];
    unsigned char* body() { return bytes + alignof(T); }
    T* get() { return reinterpret_cast<T*>(body()); }
};

template<class T>
static void CheckReference()
{
    static_assert(offsetof(T, data) + offsetof(PlacedObjectInfo, m_pPlacedObject) == 0x20);
    static_assert(offsetof(T, m_Extra) == 0x44 && sizeof(ExtraDataList) == 0x20);
    static_assert(offsetof(T, pParentCell) == 0x40 && offsetof(T, pLoadedData) == 0x64);
    Image<T> record;
    Image<TESBoundObject> first, second;
    std::memset(first.bytes, 0x3c, sizeof(first.bytes));
    std::memset(second.bytes, 0xc3, sizeof(second.bytes));
    const auto originalFirst = first, originalSecond = second;
    for (std::size_t i = 0; i < sizeof(record.bytes); ++i)
        record.bytes[i] = static_cast<unsigned char>(i ^ 0xa5);
    T* ref = record.get();
    const T* view = ref;
    static_assert(std::is_same_v<decltype(ref->GetObjectReference()), TESBoundObject*>);
    static_assert(std::is_same_v<decltype(view->GetObjectReference()), TESBoundObject*>);
    static_assert(std::is_same_v<decltype(ref->GetExtraData()), ExtraDataList*>);
    static_assert(std::is_same_v<decltype(view->GetExtra()), const ExtraDataList*>);

    auto* list = reinterpret_cast<ExtraDataList*>(record.body() + 0x44);
    const auto exercise = [&](TESBoundObject* expected, int listFill) {
        std::memcpy(record.body() + 0x20, &expected, sizeof(expected));
        // A zero or poisoned first word must never be returned as the list pointer.
        std::memset(record.body() + 0x44, listFill, sizeof(ExtraDataList));
        const auto before = record;
        const auto verify = [&](bool matches) {
            assert(matches);
            assert(!std::memcmp(record.bytes, before.bytes, sizeof(record.bytes)));
            assert(!std::memcmp(first.bytes, originalFirst.bytes, sizeof(first.bytes)));
            assert(!std::memcmp(second.bytes, originalSecond.bytes, sizeof(second.bytes)));
        };
        verify(ref->GetObjectReference() == expected);
        verify(view->GetObjectReference() == expected);
        verify(ref->GetExtraData() == list);
        verify(view->GetExtra() == list);
        verify(ref->GetExtra() == list);
        verify(ref->BGSSaveFormBuffer_GetForm() == expected);
        // PlayerCharacter has another legacy overload, not used for this read.
        verify(static_cast<TESObjectREFR*>(ref)->BSFile_GetDevice() == list);
    };
    exercise(nullptr, 0);
    exercise(first.get(), 0);
    exercise(first.get(), 0x5a);
    exercise(second.get(), 0x5a);
    exercise(nullptr, 0x5a);
}

int main()
{
    CheckReference<TESObjectREFR>();
    CheckReference<Actor>();
    CheckReference<PlayerCharacter>();
}
