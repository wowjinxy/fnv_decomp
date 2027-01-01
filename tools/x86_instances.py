"""Win32: BSInstanceRendering allocation and the shared texture-stage count."""
from x86_doors import block, edit

CORE = 'src/gamebryo2.2/corelibs/'
DX9 = CORE + 'niconsolerenderer/'
SHADER = 'src/bsshader/'
HEADER = '#include "fnv_win32_instance_rendering.h"\n'
STAGE_READS = {
    CORE + 'nianimation/nifloatsextradatapoint3controller.cpp': ('unsigned int', 2),
    DX9 + 'niconsolevbmanager.cpp': ('unsigned int', 3),
    DX9 + 'nid3ddefaultshader.cpp': ('unsigned int', 1),
    DX9 + 'nidynamicgeometrygroup.cpp': ('int', 2),
    DX9 + 'nistaticgeometrygroup.cpp': ('unsigned int', 2),
    CORE + 'nimain/nipersistentsrctexturerendererdata.cpp': ('int', 1),
}


def instance_rendering(text, path):
    if path in STAGE_READS:
        kind, reads = STAGE_READS[path]
        text = edit(text, f'extern {kind} DAT_011bf558;\n', '')
        return '#include "BSShaderStage.h"\n' + edit(
            text, 'DAT_011bf558', '::BSStageState::maxBlendStages', reads)
    if path == DX9 + 'nid3dpass.cpp':
        # Win32 BSShader owns this alongside maxAnisotropy and textures.
        return edit(text, '    unsigned int maxBlendStages = 2;\n', '')
    if path == SHADER + 'bsshaderaccumulator.cpp':
        text = edit(text, 'void __fastcall Runtime_ReleaseStorage_00bd9150(void*);\n', '')
        text = block(text, 'struct OMObjD9\n', 'struct OMData140\n', '')
        text = edit(text, 'OMObjD9* m_p170;', 'BSInstanceRendering* m_p170;')
        text = edit(text, '// @fnv 0x00b656e0', 'static_assert(offsetof(FUN_00b656e0, m_p170) == 0x170);\n'
                    '// @fnv 0x00b656e0')
        text = block(text, 'struct FUN_00bd9120\n', 'void* __cdecl Object_DispatchCommandFour(', '')
        return HEADER + edit(text, 'FUN_00bd9120', 'BSInstanceRendering', 2)
    if path == SHADER + 'bsbatchrenderer.cpp':
        text = block(text, 'namespace fnv_00b9aa80 {\n', '// @fnv 0x00b9aa80',
                     'static_assert(offsetof(BSBatchRenderer, pInstanceRenderer) == 0x28);\n'
                     '#include "fnv_win32_instance_rendering.inl"\n\n')
        text = block(text, '    fnv_00b9aa80::FUN_00bd9150_Inst* pInstance =',
                     '    for (unsigned int i = 0; i < 13; i++)', '''
    uiRenderPassCount = 0;
    if (pInstanceRenderer)
    {
        delete reinterpret_cast<BSInstanceRendering*>(pInstanceRenderer);
        pInstanceRenderer = nullptr;
    }
''')
        text = edit(text, 'fnv_00b9aa80::_g_memoryManager.Deallocate(', '::g_memoryManager.Deallocate(', 3)
        text = block(text, 'struct FUN_00bd9120\n', 'struct FUN_00b9a560 :', '')
        return HEADER + edit(text, 'new fnv_00b9a5b0::FUN_00bd9120', 'new BSInstanceRendering')
    if path == 'src/staging/blk_00bc0000_o2.cpp':
        text = block(text, '// @fnv 0x00bd9150', 'struct ShadowSceneLight;', '')
        text = block(text, '// FUN_00bd9120: builds an array', 'struct Global_00bd9240\n', '')
        # These other users of the local allocator also call AA3E40, unlike
        # the separate message allocator in its own namespace.
        text = edit(text, 'return DAT_011f6238.Game_DoHeapAlloc(n);',
                    'return ::g_memoryManager.Allocate(n);')
        text = edit(text, 'return DAT_011f6238.Game_DoHeapAlloc(bytes);',
                    'return ::g_memoryManager.Allocate(bytes);', 2)
        for count in ('capacity', 'count'):
            text = edit(text, f'(ShaderVector4*)new (DAT_011f6238) unsigned char[{count}][sizeof(ShaderVector4)]',
                        f'FnvInstance::AllocateArray<ShaderVector4>({count})')
        text = block(text, 'struct PoolFreeStandIn\n', 'class FUN_00bc1fa0 :', '')
        text = edit(text, 'reinterpret_cast<PoolFreeStandIn*>(&DAT_011f6238)->MemoryManager_Deallocate(m_p60);',
                    '::g_memoryManager.Deallocate(m_p60);')
        return HEADER + text
    return text
