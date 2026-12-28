#pragma once
#include "fnv_x64.h"

// Include after the full NiProperty definition. The owning global and a
// scene's retained reference have different lifetimes. SDM shutdown clears
// the global; the exit destructor releases only a still-present reference.
namespace fnv_scene {
inline void Drop(NiProperty* p)
{
    if (p && !FnvWin32InterlockedDecrement((volatile long*)&p->m_uiRefCount))
        p->DeleteThis();
}

inline void Assign(NiProperty*& slot, NiProperty* incoming)
{
    if (slot == incoming)
        return;
    Drop(slot);
    slot = incoming;
    if (incoming)
        FnvWin32InterlockedIncrement((volatile long*)&incoming->m_uiRefCount);
}

struct DefaultProperty
{
    NiProperty* value;
    constexpr DefaultProperty() noexcept : value(nullptr) {}
    DefaultProperty(const DefaultProperty&) = delete;
    DefaultProperty& operator=(const DefaultProperty&) = delete;
    ~DefaultProperty() { Drop(value); }
    void Set(NiProperty* incoming) { Assign(value, incoming); }
};
static_assert(sizeof(DefaultProperty) == 4);

extern DefaultProperty alpha;    // 011F4410
extern DefaultProperty culling;  // 011F5D28, not part of the RTTI at 011F5D20
extern DefaultProperty material; // 011F4A64
extern DefaultProperty shade;    // 011F5AE8
extern DefaultProperty stencil;  // 011F4A14
extern DefaultProperty texture;  // 011F49AC
}
