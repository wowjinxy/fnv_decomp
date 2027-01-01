#pragma once
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiRefObject_inline.h"
#include "NiPointer.h"
#include "NiRTTI.h"
#include "NiPSysModifierFloatCtlr.h"
#include "NiViewerStrings.h"
#include <cstring>
#include <new>

namespace FnvParticleFloat {
const NiRTTI& Air();
const NiRTTI& Emitter();
const NiRTTI& Field();
const NiRTTI& Gravity();
const NiRTTI& Rotation();

template<class T>
T* Create()
{
    static_assert(sizeof(T) == 0x40);
    void* storage = NiMemObject::operator new(sizeof(T));
    return storage ? ::new (storage) T : nullptr;
}

// +F0/+F4 access the borrowed modifier, not the controller. Several
// modifiers have only local views. Transfer one float without aliasing
// them to another subclass that happens to share the same offset.
template<unsigned Offset>
float Read(const NiPSysModifier* modifier)
{
    float value;
    std::memcpy(&value, reinterpret_cast<const char*>(modifier) + Offset, sizeof(value));
    return value;
}

template<unsigned Offset>
void Write(NiPSysModifier* modifier, float value)
{
    std::memcpy(reinterpret_cast<char*>(modifier) + Offset, &value, sizeof(value));
}

// C307E0, C30650, C2F3F0: ordered comparisons retain NaN and -0.
inline float Clamp(float value)
{
    if (value < 0.0f)
        return 0.0f;
    if (value > 1.0f)
        return 1.0f;
    return value;
}
}
