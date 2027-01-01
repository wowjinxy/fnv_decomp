"""Win32: one cache, current pass and pair of post-processing managers."""
from x86_doors import block, edit

CACHE = '#include "fnv_win32_shader_reset.h"\n'


def shader_reset(text, path):
    if path == 'src/bsshader/distantlodshaderproperty.cpp':
        # The old 31C-byte local stand-in and the texture manager copy
        # only served B578A0. Keep S_Pool, used later in this same unit.
        return block(text, 'struct S_A\n{', 'extern unsigned int DAT_011f9640;', '')
    if path == 'src/fallout_shared/tes.cpp':
        text = edit(text, 'void ReloadInterfaceReset();\n', '')
        return CACHE + edit(text, 'ReloadInterfaceReset();',
                            '::B4F9A0ShaderManager::ClearAllCachedStates();')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        text = edit(text, 'extern "C" void FUN_00b4f9a0();\n', '')
        return CACHE + edit(text, 'RefrShadow_564a00::FUN_00b4f9a0();',
                            '::B4F9A0ShaderManager::ClearAllCachedStates();')
    if path != 'src/bsshader/bsshadermanager.cpp':
        return text
    text = block(text, 'class B4F9A0ShaderManager\n{', '// @fnv 0x00b4f9a0', CACHE)
    # B54668 and B578E9 call the same three release functions. The nested
    # CleanupState declarations hid both their global definitions and
    # the real manager and current pass owners.
    releases = 'void ParticleShader_Free();\nvoid BoltShader_Free();\nvoid ClearRefObject();\n'
    text = edit(text, releases, '')
    text = edit(text, 'extern ImageSpaceManager* DAT_011f91ac;\n\nstruct CleanupPool',
                'struct CleanupPool')
    text = edit(text, 'extern void* DAT_011f91e0;\n', '')
    return ('#include "BSShaderProperty.h"\n'
            'extern BSShaderProperty::ShaderPassEntry* DAT_011f91e0;\n'
            + releases + text + REINITIALIZE)


REINITIALIZE = r'''
// 00B578A0 shares the allocation operators, 011F91A8/AC slots and
// cleanup order of the manager, but does not perform final shutdown.
void BSShaderManager_Reinitialize()
{
    static_assert(sizeof(ImageSpaceManager) == 0x31C);
    if (!DAT_011f91c6)
    {
        BSShaderManager_Initialize();
        return;
    }
    B4F9A0ShaderManager::ClearAllCachedStates();
    ParticleShader_Free();
    BoltShader_Free();
    ClearRefObject();
    if (DAT_011f91ac)
    {
        delete DAT_011f91ac;
        DAT_011f91ac = nullptr;
    }
    if (DAT_011f91a8)
    {
        delete DAT_011f91a8;
        DAT_011f91a8 = nullptr;
    }
    DAT_011f91e0 = nullptr;
    DAT_011f91a8 = new BSTextureManager;
    // B57974/B579AF: use the shader manager's retained renderer, not
    // the separate NiRenderer::ms_pRenderer singleton.
    if (DAT_011f9508)
        DAT_011f91ac = new ImageSpaceManager;
    DAT_011f91a8->PrecreateTextures(DAT_011f9508);
}
'''
