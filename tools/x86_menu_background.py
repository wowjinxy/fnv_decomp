"""Win32 menu background: share the manager's effect and Main's active flag."""
from x86_doors import block, edit

MAIN = 'src/fallout/misc/main.cpp'
INTERFACE = 'src/fallout/interface/interfacemanager.cpp'
IDLE = 'src/staging/blk_00700000_od.cpp'
GET = 'ImageSpaceManager::BSShaderManager_GetImageSpaceManager()'


def menu_background(text, path):
    if path == MAIN:
        # 00877430 never uses the Main receiver. Keep the render target and
        # the active flag distinct: the final store also runs without a target.
        text = block(text, 'namespace fnv_00877430 {', '// @fnv 0x00877430',
                     'namespace FnvStartup {\n')
        text = edit(text, '}  // namespace fnv_00877430', '}  // namespace FnvStartup')
        text = edit(text, 'void FUN_00877430_shell::TESMain_KillMenuBGTexture()',
                    'void ReleaseMenuBackgroundForDeviceReset()')
        text = edit(text, 'BSShaderManager_GetImageSpaceManager()->SetMenuBGBlend',
                    GET + '->SetMenuBGBlend', 2)
        text = edit(text, 'extern bool DAT_011dea29;\n', '', 2)
        text = edit(text, 'extern unsigned char DAT_011dea29;\n', '')
        text = edit(text, 'DAT_011d890a, DAT_011c6fb8, DAT_011dea29;', 'DAT_011d890a, DAT_011c6fb8;')
        return 'bool DAT_011dea29 = false; // Menu background active, written at 008722E9/00877488\n' + text
    if path == INTERFACE:
        text = block(text, 'struct InterfaceImageSpaceAccess : ImageSpaceManager',
                     'struct InterfaceRenderedMenuAccess :', '#include "fnv_win32_menu_background.h"\n')
        text = block(text, 'struct S5\n{\n    void SetByteAtOffset60();', 'struct BSRenderedTexture;', '''
// @fnv 0x007123a0
void ImageSpaceManager::SetMenuBGBlendEnabled(bool enabled)
{
    auto* effect = GetEffect_004ebbc0(ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_MENUBG);
    static_cast<FnvMenuBackgroundPrefix*>(effect)->SetEnabled(enabled);
}

''')
        text = block(text, 'struct FUN_007123f0_shell : public ImageSpaceManager',
                     '// Copies the given port rectangle', '''
// @fnv 0x007123f0
void ImageSpaceManager::SetMenuBGBlendValue(float value)
{
    auto* effect = GetEffect_004ebbc0(ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_MENUBG);
    static_cast<FnvMenuBackgroundPrefix*>(effect)->SetBlend(value);
}

''')
        text = block(text, 'struct FUN_00712420_Class\n', 'extern int renderUpdateCount;', '''
// @fnv 0x00712420
void FnvMenuBackgroundPrefix::SetBlend(float value)
{
    if (enabled)
        blend = value;
}

''')
        text = block(text, 'struct FUN_007123d0_class\n', 'struct FUN_007185e0_class', '''
// @fnv 0x007123d0
void FnvMenuBackgroundPrefix::SetEnabled(bool value)
{
    enabled = value;
}

''')
        text = edit(text, 'struct S4\n{\n    void ImageSpaceManager_SetMenuBGBlendEnabled(unsigned char);\n};\n', '')
        text = edit(text, 'InterfaceImageSpaceAccess::BSShaderManager_GetImageSpaceManager()', GET, 8)
        text = edit(text, '((S4*)' + GET + ')->ImageSpaceManager_SetMenuBGBlendEnabled(1)',
                    GET + '->SetMenuBGBlendEnabled(true)', 3)
        return edit(text, GET + '->ImageSpaceManager_SetMenuBGBlendEnabled', GET + '->SetMenuBGBlendEnabled', 2)
    if path == IDLE:
        # 00711EA0: the argument pushed before the manager lookup is
        # consumed by 007123F0 or 007123A0, not by the cdecl getter.
        for kind in ('float', 'int'):
            text = edit(text, f'MenuComponent* __stdcall BSShaderManager_GetImageSpaceManager({kind});\n', '')
        for prop in ('Value', 'Enabled'):
            text = edit(text, f'    void ImageSpaceManager_SetMenuBGBlend{prop}();\n', '')
        for value in ('0.0f', '1.0f - amount', '1.0f', 'amount'):
            text = edit(text, f'BSShaderManager_GetImageSpaceManager({value})->ImageSpaceManager_SetMenuBGBlendValue()',
                        f'{GET}->SetMenuBGBlendValue({value})')
        text = edit(text, 'BSShaderManager_GetImageSpaceManager(0)->ImageSpaceManager_SetMenuBGBlendEnabled()',
                    GET + '->SetMenuBGBlendEnabled(false)', 2)
        return '#include "ImageSpaceManager.h"\n' + text
    return text
