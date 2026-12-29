"""PC BSShaderSDM::InitSDM/KillSDM and the shared fade and string owners."""
from x86_doors import block, edit

HEADER = '#include "fnv_win32_shader_sdm.h"\n'


def shader_sdm(text, path):
    if path == 'src/bsshader/bsshadersdm_decls.h':
        return edit(text, 'extern bool DAT_01201f70;', '')
    if path == 'src/bsshader/bsshadersdm.cpp':
        text = block(text, '// BSShaderRenderUtility_bsshadersdm:', '// @fnv 0x00bc2940',
                     'bool FnvShader::Initialized = false;\n\n')
        text = edit(text, 'BSShaderRenderUtility_bsshadersdm::InitSDM();', 'BSShaderUtil::InitSDM();')
        return HEADER + edit(text, 'DAT_01201f70', 'FnvShader::Initialized', 2)
    if path == 'src/staging/blk_00bc0000_o2.cpp':
        text = block(text, 'extern bool DAT_01201f70;', '// @fnv 0x00bc2960', '')
        return HEADER + edit(text, 'DAT_01201f70', 'FnvShader::Initialized', 2)
    if path == 'src/bsshader/bsfadenode.cpp':
        # The alpha owner also has a process-exit release at 00FDC750.
        text = edit(text, '// @fnv 0x00b4e270', '''NiPointer<NiAlphaProperty> BSFadeNode::ms_pAlphaProperty;
NiFixedString* BSFadeNode::ms_pFadeNodeAnimationName = nullptr;
static_assert(sizeof(BSFadeNode::ms_pAlphaProperty) == 4);

// @fnv 0x00b4e270''')
        text = block(text, '    NiFixedString* animName = BSFadeNode::ms_pFadeNodeAnimationName;',
                     '    BSFadeNode::ms_pFadeNodeAnimationName = 0;',
                     '    delete BSFadeNode::ms_pFadeNodeAnimationName;\n')
        return '#define FNV_X86_POINTER_DEFAULT\n#define FNV_X86_POINTER_DTOR\n' + HEADER + text
    if path == 'src/bsshader/bsshaderutil.cpp':
        text = block(text, '// BSShaderRenderUtility_bsshaderutil:', '#include "../../include/BSSimpleArray.h"', '')
        text = edit(text, 'extern void* DAT_011fa050;\nextern void* DAT_011fa054;',
                    'NiFixedString* FnvShader::ConvertedTexture = nullptr;\n'
                    'NiFixedString* FnvShader::BackgroundConvertedTexture = nullptr;\n'
                    'static_assert(sizeof(NiFixedString) == 4);')
        text = edit(text, '*(void**)DAT_011fa050', 'FnvShader::ConvertedTexture->m_kHandle')
        for addr, key in [('011fa050', 'ConvertedTexture'), ('011fa054', 'BackgroundConvertedTexture')]:
            text = edit(text, 'DAT_' + addr + ' = new NiFixedString(', 'FnvShader::' + key + ' = new NiFixedString(')
        return HEADER + text
    if path == 'src/staging/blk_00b60000_o2.cpp':
        # The other use of the local char declaration for 011F6238 is
        # 00B63C28: size 8, thiscall 00AA3E40, null result allowed.
        text = block(text, 'struct PoolAllocator_b8522\n{', 'struct FUN_00b63bf0_cls', '')
        text = edit(text, '// @fnv 0x00b63bf0',
                    'static_assert(sizeof(FUN_00b63bf0_cls) == 8 && offsetof(FUN_00b63bf0_cls, next) == 4);\n'
                    '// @fnv 0x00b63bf0')
        text = edit(text, '(FUN_00b63bf0_cls*)reinterpret_cast<PoolAllocator_b8522*>(&DAT_011f6238)->Game_DoHeapAlloc(8)',
                    'static_cast<FUN_00b63bf0_cls*>(g_memoryManager.Allocate(sizeof(FUN_00b63bf0_cls)))')
        # PC 00B6C130 releases both strings before clearing either slot.
        text = block(text, 'struct Pool_b6c130\n{', '// Releases the two global string holders', '')
        text = block(text, '    DeleteHolder(DAT_011fa050);', '\n}', '''    delete FnvShader::ConvertedTexture;
    delete FnvShader::BackgroundConvertedTexture;
    FnvShader::BackgroundConvertedTexture = nullptr;
    FnvShader::ConvertedTexture = nullptr;''')
        return HEADER + text
    return text
