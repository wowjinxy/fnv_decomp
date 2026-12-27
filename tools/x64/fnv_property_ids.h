#pragma once

#include "fnv_shade_type.h"

// Match the existing providers. The Z-buffer ID is 11 even though the
// attached-property search only accepts the first seven IDs.
unsigned int __cdecl NiMaterialProperty_GetType(); // 004AF350
int __cdecl NiStencilProperty_GetType();           // 005D9660
int __cdecl NiZBufferProperty_GetType();           // 0043B290
