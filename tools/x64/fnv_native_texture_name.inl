// BSUtilities::GetTextureName (PC 0x00c4bb40). The viewer borrows the
// platform name, not the original source path or a new fixed-string handle.
#include "NiSourceTexture.h"
#include "NiRTTI.h"
#include <cstddef>

#if defined(_M_IX86)
static_assert(offsetof(NiSourceTexture, m_kPlatformFilename) == 0x34);
#endif

const char* __cdecl BSUtilities_GetTextureName(void* texture)
{
    const auto* object = static_cast<const NiObject*>(texture);
    if (!object)
        return nullptr;
    for (auto* type = object->GetRTTI(); type; type = type->m_pkBaseRTTI)
        if (type == &NiSourceTexture::ms_RTTI)
            return static_cast<const NiSourceTexture*>(object)->m_kPlatformFilename.m_kHandle;
    return nullptr;
}
