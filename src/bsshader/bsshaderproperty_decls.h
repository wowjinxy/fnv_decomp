// bsshader/bsshaderproperty_decls.h: declares BSShaderPropertyLightSlot, BSShaderProperty
#ifndef FNV_BSSHADERPROPERTY_DECLS_H
#define FNV_BSSHADERPROPERTY_DECLS_H

#include "layout_support.h"
#include "MemoryManager.h"

extern MemoryManager g_memoryManager;
#include "../../include/BSShaderProperty.h"
class NiGeometry;
class ShadowSceneLight;

// Trivial pointer slots let the shader's private allocator own the light array.
// The storage contains only the light pointer, with no per-array lifetime cookie.
struct BSShaderPropertyLightSlot
{
    ShadowSceneLight* light;
    static void* operator new[](size_t size)
    {
        return g_memoryManager.Allocate(size);
    }
};
FNV_STATIC_ASSERT(sizeof(BSShaderPropertyLightSlot) == sizeof(ShadowSceneLight*));

FNV_STATIC_ASSERT(sizeof(BSShaderProperty::ShaderPassEntry) == 16);
FNV_STATIC_ASSERT(sizeof(BSShaderProperty::ShaderPassList) == 20);
#endif
