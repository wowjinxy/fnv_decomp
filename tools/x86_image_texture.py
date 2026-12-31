"""Use the native ImageSpaceTexture layout for PC texture and pool operations."""
from x86_doors import block


def image_texture(text, path):
    if path != 'src/bsshader/imagespacetexture_o2_variant.cpp':
        return text
    text = block(text, 'struct FUN_00ba3770_struct', 'struct Tex00ba37f0',
                 '#include "ImageSpaceTexture.h"\n#include "BSRenderedTexture.h"\n'
                 '#include "NiRenderedTexture.h"\n#include "fnv_win32_image_texture.inl"\n\n')
    text = block(text, 'struct R_00ba39a0', 'struct RefBase\n', '')
    text = block(text, 'struct RefObj\n', 'class NiRenderer;', '')
    return block(text, 'struct FUN_00ba3780_struct', 'class BA3760Object', '')
