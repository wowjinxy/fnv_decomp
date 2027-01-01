"""PC water preload (0045A600) and post-device-reset path (0087272D)."""
from x86_doors import block, edit
from x86_water_system import WATER, HEADER

TES = 'src/fallout_shared/tes.cpp'
FORM = 'src/fallout_shared/teswaterform.cpp'


def water_startup(text, path):
    if path == TES:
        text = block(text, 'struct WaterFormNode\n', '// Iterates the water form list', '')
        text = edit(text, 'void WaterTextureLoader::LoadWaterTextures()',
                    'void TES::PreloadPlaceableWaterNoiseTextures()')
        text = edit(text, '    DetailedActorPathHandler_GetCurrentNodeIndex((char*)this);',
                    '    (void)GetWaterSystem();  // 0045A648: no null gate here')
        text = edit(text, '    WaterFormNode* pNode = (WaterFormNode*)g_dataHandler->GetTESWaterFormList();',
                    '    static_assert(offsetof(TESDataHandler, listWater) == 0x130);\n'
                    '    auto* pNode = g_dataHandler->GetTESWaterFormList();')
        i = text.index('void TES::PreloadPlaceableWaterNoiseTextures()')
        j = text.index('\n}', i)
        body = edit(text[i:j], '!pNode->IsEmpty()', '(pNode->m_pkNext || pNode->m_item)')
        body = edit(body, '*pNode->GetItem()', 'pNode->m_item')
        body = edit(body, 'SetTexture(spTexture)', 'SetTexture(spTexture.m_pObject)')
        return text[:i] + edit(body, 'pNode->GetNext()', 'pNode->m_pkNext') + text[j:]
    if path == FORM:
        text = edit(text, '#include "../../include/NP.h"', '#include "NiSourceTexture.h"')
        text = edit(text, 'void TESWaterForm::SetNP(void* apValue)', 'void TESWaterForm::SetTexture(NiSourceTexture* apTexture)')
        text = edit(text, '    *reinterpret_cast<NP*>(&spNoiseTexture) = apValue;',
                    '    static_assert(offsetof(TESWaterForm, spNoiseTexture) == 0x17c);\n'
                    '    spNoiseTexture = apTexture;')
        return edit(text, '    reinterpret_cast<NP*>(&spNoiseTexture)->operator=((void*)0);',
                    '    spNoiseTexture = nullptr;')
    if path == HEADER:
        return edit(text, '    bool DisableWaterSystem(bool release, bool final);',
                    '    bool DisableWaterSystem(bool release, bool final);\n'
                    '    bool EnableWaterSystem();\n'
                    '    void DisplayWater(bool visible, bool lod, bool inverse);')
    if path != WATER:
        return text
    text = edit(text, 'extern int g_TES;', 'extern TES* g_TES;')
    text = block(text, 'namespace fnv_004e65d0 {', '// @fnv 0x004e65d0', 'extern Setting g_011c7adc;\n')
    text = edit(text, '}  // namespace fnv_004e65d0\n', '')
    text = edit(text, 'bool S_004e65d0::TESWaterSystem_EnableWaterSystem()', 'bool TESWaterSystem::EnableWaterSystem()')
    text = edit(text, 'extern unsigned char DAT_01189624;\n\n// @fnv 0x005d2a40',
                'unsigned char DAT_01189624 = 1;\n\n// @fnv 0x005d2a40')
    text = edit(text, 'extern unsigned char DAT_01189624;\n', '')
    text = block(text, 'struct WaterSystem6370 : TESWaterSystem\n', '// Iterates water groups and their refs', '')
    text = edit(text, 'void WaterSystem6370::TESWaterSystem_DisplayWater(', 'void TESWaterSystem::DisplayWater(')
    text = edit(text, '            TESWaterSystem_DisplayWater(1, 0, 0);', '            DisplayWater(true, false, false);')
    text = edit(text, '    void TESWaterSystem_DisplayWater(int, int, int);\n', '')
    text = edit(text, '        TESWaterSystem_DisplayWater(0, 0, 0);',
                '        reinterpret_cast<TESWaterSystem*>(this)->DisplayWater(false, false, false);')
    # 4E4730 / 4E4C80 and 4E5140 / 4E5370 pass the saved ECX unchanged.
    text = edit(text, '    void TESWaterSystem_EnableWaterSystem();\n', '', 2)
    text = edit(text, '    TESWaterSystem_EnableWaterSystem();',
                '    reinterpret_cast<TESWaterSystem*>(this)->EnableWaterSystem();', 2)
    for args in ('int a, int b', 'int, int'):
        text = edit(text, f'    void TESWaterSystem_DisableWaterSystem({args});\n', '')
    text = edit(text, 'TESWaterSystem_DisableWaterSystem(1, 0);',
                'reinterpret_cast<TESWaterSystem*>(this)->DisableWaterSystem(true, false);', 2)
    return text + '''
namespace FnvStartup {
// 0087272D: the disable path can change the current water system.
void ReinitializeWaterForDeviceReset()
{
    if (::g_TES->GetWaterSystem() && TESWaterSystem_GetWaterEnabled())
    {
        ::g_TES->GetWaterSystem()->DisableWaterSystem(true, false);
        ::g_TES->GetWaterSystem()->EnableWaterSystem();
    }
}
}
'''
