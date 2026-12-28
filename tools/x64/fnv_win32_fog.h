#pragma once
#include <stddef.h>

struct TextureNodeB63D;
struct TextureOwnerB63D
{
    unsigned fields[0x98 / 4];
    TextureNodeB63D* node;
    void ImageSpaceShaderVolumetricFog_ReturnVolumetricFogTexture();
};
static_assert(offsetof(TextureOwnerB63D, node) == 0x98);
