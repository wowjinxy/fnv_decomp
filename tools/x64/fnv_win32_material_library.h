#pragma once
#include "fnv_sequence_array.h"

class NiSingleShaderMaterialLibrary;
namespace FnvMaterials {
// 011F5E40 is a single library, not an instance of a shader material.
extern NiSingleShaderMaterialLibrary* single;
struct LibraryList : FUN_00a311e0_s {
    ~LibraryList();
    void Reserve(unsigned n) {
        NiTSet_NiScreenGeometryData_ScreenElement_NiTMallocInterface_NiScreenGeometryData_ScreenElement_Add(n);
    }
};
static_assert(sizeof(LibraryList) == 12);
extern LibraryList libraries; // 011F5E44
}

class NiShaderLibraryDesc {
public:
    unsigned char requirements[0x3c];
    void** entries;
    unsigned unknown40;
    unsigned short count;
    unsigned short unknown46;
    unsigned NiShaderLibraryDesc_GetShaderCount();
    void* NiShaderLibraryDesc_GetShaderDesc(int index);
};
static_assert(sizeof(NiShaderLibraryDesc) == 0x48);
static_assert(offsetof(NiShaderLibraryDesc, entries) == 0x3c);
static_assert(offsetof(NiShaderLibraryDesc, count) == 0x44);
