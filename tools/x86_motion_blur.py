"""Restore the three Win32 calls after image-space setting selection."""
from x86_doors import block, edit


def motion_blur(text, path):
    if path == 'src/bsshader/imagespacemanager.cpp':
        text = edit(text, 'extern ImageSpaceManager* DAT_011f91ac;\n#pragma optimize("", off)',
                    'ImageSpaceManager* DAT_011f91ac = nullptr;\n#pragma optimize("", off)')
        text = edit(text, 'extern ImageSpaceManager* DAT_011f91ac;\n', '')
        text = block(text, 'struct ImageSpaceModifierStrengthState\n{', '// @fnv 0x00b8d020', '')
        text = edit(text, 'ImageSpaceModifierStrengthState', 'FnvMotionBlurPrefix', 2)
        # Keep NiPointer inline bodies enabled before including the effect array.
        marker = '#include "../../include/ImageSpaceManager.h"'
        return edit(text, marker, marker + '\n#include "fnv_win32_motion_blur.h"')
    if path == 'src/fallout_shared/teswater.cpp':
        # 004EBBC0 -> 00877A30 indexes the pointer buffer at manager + 8.
        text = edit(text, '    return (ImageSpaceEffect*)((BSSimpleArray<unsigned int, 1024>*)pEffectList)->GetAt(static_cast<unsigned int>(aiIndex));',
                    '    return reinterpret_cast<FnvEffectList*>(pEffectList)->m_pBase[aiIndex];')
    elif path == 'src/fallout_shared/tesscriptfunctions.cpp':
        text = block(text, 'namespace fnv_005b9f50 {', 'void __cdecl Script_HasLoaded3DConditionFunction(void* p0,', '''
// 005B9F50: the command supplies the Boolean result, not this setter.
void ImageSpaceManager::SetMotionBlurConst(float value)
{
    auto* effect = GetEffect_004ebbc0(ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_MOTION_BLUR);
    static_cast<FnvMotionBlurPrefix*>(effect)->SetStrength(value);
}

''')
        text = edit(text, 'ImageSpaceManager* BSShaderManager_GetImageSpaceManager();\n', '')
        text = edit(text, 'BSShaderManager_GetImageSpaceManager()->ImageSpaceManager_SetMotionBlur(value);',
                    'ImageSpaceManager::BSShaderManager_GetImageSpaceManager()->SetMotionBlurConst(value);')
    elif path == 'src/staging/blk_00860000_od.cpp':
        text = block(text, 'struct ChainLeaf_005b9f80\n{', 'void SkyShader_SetSunBrightness(float value);', '')
        text = edit(text, 'ChainNode_004ebbc0* __stdcall Factory_004e3270(int kind, float value);\n', '')
        text = edit(text, '    Factory_004e3270(12, value)->Next()->Run();', '''    auto* manager = ImageSpaceManager::BSShaderManager_GetImageSpaceManager();
    auto* effect = manager->GetEffect_004ebbc0(ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_MOTION_BLUR);
    static_cast<FnvMotionBlurPrefix*>(effect)->SetStrength(value);''')
    else:
        return text
    return '#include "fnv_win32_motion_blur.h"\n' + text
