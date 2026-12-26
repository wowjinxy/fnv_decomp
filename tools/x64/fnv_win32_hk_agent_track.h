#pragma once
#include "fnv_win32_hk_pair.h"

class hkpAgentNnTrack;
class hkMemoryAllocator;

namespace FnvAgent {
// D9EC10 exchanges data, size and capacity (including the ownership bits).
template<class Array>
inline void swapStorage(Array& a, Array& b)
{
    static_assert(sizeof(Array) == 12);
    auto tmp = a;
    a = b;
    b = tmp;
}
}

namespace fnv_00c909d0 {
void __cdecl hkArrayUtil__reduce(hkMemoryAllocator&, void*, int, void*, int);
}

hkpAgentNnEntry* __cdecl hkAgentNnMachine_CopyAndRelinkAgentEntry(hkpAgentNnTrack*, const hkpAgentNnEntry*);
void __cdecl _hkAgentNnMachine_InternalDeallocateEntry(hkpAgentNnTrack*, hkpAgentNnEntry*);
void __cdecl _hkAgentNnMachine_AppendTrack(hkpAgentNnTrack*, hkpAgentNnTrack*);
void __cdecl hkAgentNnMachine_DestroyTrack(hkpAgentNnTrack*, hkpCollisionDispatcher*, void*);
