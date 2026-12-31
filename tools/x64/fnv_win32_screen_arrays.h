#pragma once

// PC 00C1D790 / 00A47600. The prefix counts constructed slots, not live
// references. Used by screen-camera and mesh-emitter smart-pointer arrays.
#include <new>
#include "MemoryManager.h"
#include "NiTObjectArray.h"

extern MemoryManager g_memoryManager;

namespace FnvScreenCamera {
template<class Slot> Slot* AllocateWide(unsigned count)
{
    static_assert(sizeof(Slot) == 4 && alignof(Slot) == 4);
    const unsigned bytes = count > (~0u - 4) / sizeof(Slot) ? ~0u : 4 + count * sizeof(Slot);
    auto* cookie = static_cast<unsigned*>(g_memoryManager.Allocate(bytes));
    if (!cookie)
        return nullptr;
    *cookie = count;
    auto* slots = reinterpret_cast<Slot*>(cookie + 1);
    for (unsigned i = 0; i < count; ++i)
        ::new (slots + i) Slot();
    return slots;
}

template<class Slot> Slot* Allocate(unsigned short count)
{
    return AllocateWide<Slot>(count);
}

template<class Slot> void Release(Slot* slots)
{
    if (!slots)
        return;
    auto* cookie = reinterpret_cast<unsigned*>(slots) - 1;
    for (unsigned i = *cookie; i; --i)
        slots[i - 1].~Slot();
    g_memoryManager.Deallocate(cookie);
}

// 00A47770 retains the surviving slots before releasing the old allocation.
template<class Slot> void Resize(NiTArray<Slot, NiTNewInterface<Slot>>& a, unsigned capacity)
{
    if (capacity == a.m_usMaxSize)
        return;
    if (capacity < a.m_usSize) {
        for (unsigned i = capacity; i < a.m_usSize; ++i) {
            if (a.m_pBase[i].m_pObject) {
                a.m_pBase[i] = Slot();
                --a.m_usESize;
            }
        }
        a.m_usSize = static_cast<unsigned short>(capacity);
    }
    auto* old = a.m_pBase;
    a.m_usMaxSize = static_cast<unsigned short>(capacity);
    a.m_pBase = capacity ? Allocate<Slot>(a.m_usMaxSize) : nullptr;
    for (unsigned i = 0; i < a.m_usSize; ++i)
        a.m_pBase[i] = old[i];
    Release(old);
}

// 00A908B0 and 00A90980 have separate typed null sentinels. Assignment
// releases the former reference before storing and acquiring its replacement.
template<class Array, class Slot> void Assign(Array& a, unsigned index, const Slot& value)
{
    static const Slot empty;
    const bool occupied = value.m_pObject != empty.m_pObject;
    if (index >= a.m_usSize) {
        a.m_usSize = static_cast<unsigned short>(index + 1);
        if (occupied)
            ++a.m_usESize;
    } else if (occupied != (a.m_pBase[index].m_pObject != empty.m_pObject)) {
        if (occupied)
            ++a.m_usESize;
        else
            --a.m_usESize;
    }
    a.m_pBase[index] = value;
}
}
