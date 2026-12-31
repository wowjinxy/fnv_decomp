// 0126FA14 holds creators, not compiled shaders (0126FA10 is the factory).
#include "fnv_win32_creator_map.h"
#include "NiTMapStorage.inl"

// The separate shader cache has its own A642A0 specialization in
// nitstringmap.inl. Do not instantiate the generic insertion over it.
class NiShader;
template<> void NiTMapBase<NiTPointerAllocator<unsigned>, const char*, NiShader*>::SetAt(
    const char*, NiShader*);

using CreatorValue = NiD3DShaderProgramCreator*;
using FnvPooledValue = CreatorValue;
#include "fnv_win32_pooled_string_map.inl"

CreatorMap* NiD3DShaderProgramFactory_ms_pkShaderCreators = nullptr;

// @fnv 0x00e93d80
void __cdecl CreateCreatorMap()
{
    void* memory = g_memoryManager.Allocate(sizeof(CreatorMap));
    NiD3DShaderProgramFactory_ms_pkShaderCreators = memory ? ::new (memory) CreatorMap(37, true) : nullptr;
}
