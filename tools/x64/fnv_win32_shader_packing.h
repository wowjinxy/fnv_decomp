#pragma once
#include "NiMemObject.h"
#include "NiTMallocInterface.h"
#include "NiTPrimitiveArray.h"
#include <cstddef>

namespace FnvPacking {
// E7A200 stack frame. The 4-weight path has 12 source bytes but stride 16.
struct Parameters {
    unsigned destFormat, sourceFormat;
    unsigned short count, reserved;
    void* indices;
    void* source;
    unsigned sourceBytes, sourceStride, destBytes, destStride, extra;
    bool flag;
    void* dest;
};
using Converter = unsigned (__cdecl *)(Parameters&);
void Store(unsigned type, unsigned input, Converter converter);
struct Entry : NiMemObject {
    unsigned key;
    NiTPrimitiveArray<Converter> callbacks;
    Entry();
    ~Entry();
};
using Registry = NiTPrimitiveArray<Entry*>;
extern Registry* table; // 0126F550
static_assert(sizeof(Parameters) == 0x30 && offsetof(Parameters, count) == 8);
static_assert(offsetof(Parameters, source) == 0x10 && offsetof(Parameters, sourceBytes) == 0x14);
static_assert(offsetof(Parameters, sourceStride) == 0x18 && offsetof(Parameters, destBytes) == 0x1c);
static_assert(offsetof(Parameters, destStride) == 0x20 && offsetof(Parameters, dest) == 0x2c);
static_assert(sizeof(Entry) == 0x14 && offsetof(Entry, callbacks) == 4);
static_assert(sizeof(Registry) == 0x10 && offsetof(Registry, m_pBase) == 4);
static_assert(offsetof(Registry, m_usSize) == 10 && offsetof(Registry, m_usGrowBy) == 14);
}

void __cdecl NiD3DShaderDeclaration_SetDefaultPackingFunction(unsigned type, unsigned input);
bool __cdecl Object_ProcessEntries_00e7a760();
void __cdecl NiD3DShaderDeclaration__SDMInit();
void __cdecl DestroyBucketTable();
