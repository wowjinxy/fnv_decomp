#pragma once
#include "fnv_key_equal.h"

struct NiStream;
class PositionKeyInterpolator;

namespace FnvPositionIO {
// These four signatures are stored erased in the animation registry.
// Linear and step position keys share the same 16-byte implementation.
template<class Key> void* __cdecl Allocate(unsigned count);
template<class Key> void __cdecl Copy(void* destination, const void* source);
template<class Key> PositionKeyInterpolator* __cdecl Create(NiStream&, unsigned count);
template<class Key> void __cdecl Save(NiStream&, PositionKeyInterpolator*, unsigned count);
}
