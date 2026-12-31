"""Use the native ImageSpaceTexture layout for PC texture and pool operations."""
from x86_doors import block


def image_texture(text, path):
    if path == 'src/bsshader/bsshaderbloodsplatter.cpp':
        text = block(text, 'struct FUN_00b80b30_mgr', 'extern int DAT_011f91e4;',
                     '#include "ImageSpaceTexture.h"\nextern ImageSpaceTexture ImageSpaceEffectHDR_spAdaptedLight;\n')
        return text.replace('ImageSpaceEffectHDR_spAdaptedLight.ImageSpaceTexture_GetTexture()',
                            'ImageSpaceEffectHDR_spAdaptedLight.GetTexture()')
    if path == 'src/staging/blk_00ba0000_o2.cpp':
        return hdr_storage(text)
    if path == 'src/staging/blk_00b40000_o2.cpp':
        return text.replace('unsigned int unk00, unk04, unk08, unk0c;\n    ~FUN_00ba3a00();',
                            'ImageSpaceTexture value;\n    ~FUN_00ba3a00() = default;')
    if path != 'src/bsshader/imagespacetexture_o2_variant.cpp':
        return text
    text = '#define FNV64_NIPOINTER_INLINE_BODIES\n#include "NiRenderer.h"\n' + text
    text = block(text, 'struct FUN_00ba3770_struct', 'struct Tex00ba37f0',
                 '#include "ImageSpaceTexture.h"\n#include "BSRenderedTexture.h"\n'
                 '#include "NiRenderedTexture.h"\n#include "fnv_win32_image_texture.inl"\n\n')
    text = block(text, 'struct R_00ba39a0', 'struct RefBase\n', '')
    text = block(text, 'struct RefObj\n', 'class NiRenderer;', '')
    text = block(text, 'struct FUN_00ba3780_struct', 'class BA3760Object', '')
    text = block(text, 'class NiRenderer;\n', 'struct FUN_00ba2590_struct', '')
    return block(text, 'struct RefObj3940', 'extern __declspec(thread) unsigned int g_tlsAllocTag;', '')

def hdr_storage(text):
    text = block(text, 'struct FUN_00bae560_tex', 'struct FUN_00bae560_h', '')
    text = text.replace('extern FUN_00bae560_tex ImageSpaceEffectHDR_spAdaptedLight;',
                        'extern ImageSpaceTexture ImageSpaceEffectHDR_spAdaptedLight;')
    text = text.replace('ImageSpaceEffectHDR_spAdaptedLight.ImageSpaceTexture_GetTexture()',
                        'ImageSpaceEffectHDR_spAdaptedLight.GetTexture()')
    text = block(text, 'struct Tex\n{', 'struct Node\n{', '')
    text = block(text, 'static __forceinline IST& GlobalTex()', 'static __forceinline ISM* GlobalISM()', '')
    text = block(text, 'struct FUN_00ba3a00\n', 'struct FUN_00ba12d0 :', '')
    text = text.replace('FUN_00ba3a00 m_', 'ImageSpaceTexture m_')
    text = block(text, '// Releases the slot\'s texture reference when the destructor ends',
                 'struct FFTUploadEffect', '')
    start = text.index('struct Node\n{')
    end = text.index('namespace fnv_00baeb80 {', start)
    hdr = text[start:end].replace('IST*', 'ImageSpaceTexture*').replace('IST tex', 'ImageSpaceTexture tex')
    hdr = hdr.replace('GlobalTex()', 'ImageSpaceEffectHDR_spAdaptedLight')
    hdr = hdr.replace('ImageSpaceTexture_GetTexture()', 'GetTexture()').replace('Tex* ', 'NiTexture* ')
    hdr = hdr.replace('->GetW37()', '->GetWidth()').replace('->GetH38()', '->GetHeight()')
    hdr = hdr.replace('texB.ImageSpaceTexture_SetBorrowed(1);', 'texB.bIsTextureBorrowed = true;')
    hdr = hdr.replace('texC.InitializeFields_00ba3940(texA.InitializeFields_00ba3940(&texB));',
                      'texA.InitializeFields_00ba3940(&texB);\n    texC.InitializeFields_00ba3940(&texA);')
    hdr = hdr.replace('texB.ImageSpaceTexture_SetTexture(DAT_011f91a8->BSTextureManager_BorrowRenderedTexture_0(',
                      'texB.ImageSpaceTexture_SetTexture(static_cast<BSRenderedTexture*>(DAT_011f91a8->BSTextureManager_BorrowRenderedTexture_0(')
    hdr = hdr.replace('nw, nh, 4, 0x71, 0, 0, 0, 0, 0));', 'nw, nh, 4, 0x71, 0, 0, 0, 0, 0)));')
    return text[:start] + hdr + text[end:]
