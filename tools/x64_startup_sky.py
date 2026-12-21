"""Unify the world, sky and audio units on pointer-sized native ownership."""

import re


def replace_block(source, start, end, replacement=''):
    first = source.index(start)
    last = source.index(end, first)
    return source[:first] + replacement + source[last:]


def port_sky(source, path):
    if path == 'include/TES.h':
        # 0x00457d70 has a location pointer even when a caller passes 0.
        return source.replace('    void RefreshWorldState(int, int, int);', '')
    if path == 'src/fallout_shared/teswater.cpp':
        source = replace_block(source, 'extern double DAT_010231e8;', 'struct FUN_00507700_cls')
        source = replace_block(source, '// @fnv 0x006447d0', 'struct S5460\n{')
        return source.replace('RefreshWorldState(1, (int)pWorldSpace, 0);',
                              'RefreshWorldState(true, pWorldSpace, false);')
    if path == 'include/Sky.h':
        # Some users include Sky under layout_support.h's pack(4).
        return '#pragma pack(push, 8)\n' + source + '\n#pragma pack(pop)\n'
    if path == 'src/fallout_shared/tesweather_decls.h':
        return replace_block(source, 'class TESWeather__WeatherSound\n{', 'void* __cdecl operator new',
                             '#include "fnv_native_weather_sound.h"\n')
    if path == 'src/fallout_shared/tesweather.cpp':
        source = '#include "fnv_native_weather_values.h"\n' + source
        source = replace_block(source, '            apFile->GetChunkData(&iNumCloudLayers,', '            break;',
                               '''            if (!FnvSky::ReadLayerCount(*apFile, iNumCloudLayers, cloudTexture))
                return false;
''')
        source += '''

// 0x004ed230, 0x004ed270, 0x006347a0 and 0x006347c0. No PC byte
// displacements or hard-coded texture strides in the native game.
float TESWeather::GetWeatherData(int index, float maximum, float minimum)
{
    return FnvSky::WeatherValue(GetWeatherDataRaw(index), maximum, minimum);
}
bool TESWeather::IsRainy() { return (ucWeatherData[11] & 4) != 0; }
TESTexture1024* TESWeather::GetCloudTexture(int index)
{
    return index >= 0 && index < 4 ? &cloudTexture[index] : nullptr;
}
float TESWeather::GetCloudLayerSpeed(int index, float maximum, float minimum)
{
    return FnvSky::WeatherValue(FnvSky::CloudSpeed(ucCloudLayerSpeed, iNumCloudLayers, index),
                                maximum, minimum);
}
'''
        source = replace_block(source, '// Deletes each TESWeather__WeatherSound', '// @fnv 0x00580990')
        source = replace_block(source, '// @fnv 0x005813b0', '// @fnv 0x005808e0')
        source = replace_block(source, '            TESWeather__WeatherSound* sound = new TESWeather__WeatherSound;',
                               '            break;', '''            if (!FnvSky::ReadSound(soundList, *apFile, TESForm::RemapFormIDForFile))
                return false;
''')
        source = replace_block(source, 'struct FUN_004b0680\n{', 'class WeatherCopy :')
        return replace_block(source, '    soundList.RemoveAll();', '\n}',
                             '    FnvSky::CopySounds(soundList, weather->soundList);')
    if path == 'src/fallout/audio/falloutaudio_decls.h':
        source = replace_block(source, '// pdb: class SkySound,', 'class RegionDataList',
                               '#include "fnv_native_sky_sound.h"\n\n')
        return source.replace('extern bool DAT_011ccb74;', '')
    if path == 'src/fallout/audio/falloutaudio.cpp':
        return replace_block(source, '        while (!pSkySoundList->IsEmpty())',
                             '        eMode = aeNewMode;', '        ClearWeatherSounds();\n')
    if path == 'src/fallout_shared/tes.cpp':
        return port_loading_menu(source)
    if path == 'src/fallout/audio/impactmixer.cpp':
        return replace_block(source, 'struct FUN_0063a3c0_cls\n{', 'struct BGSImpactDataEntry\n{')
    if path == 'src/staging/blk_00620000_od.cpp':
        source = replace_block(source, 'struct FUN_006347a0_Class', '// @fnv 0x00634850')
        source = replace_block(source, 'extern double DAT_010231e8;', 'struct FUN_0056df00_class')
        # The native compiler emits the deleting destructor itself.
        source = replace_block(source, 'class SceneNode63;', '// hkFileSystem : hkReferencedObject',
                               '#include "../../include/BSSimpleList.h"\n')
        source = replace_block(source, 'struct LocalSoundHandle\n{', 'class NiAVObject;')
        source = replace_block(source, 'struct FUN_00639ce0_Class\n{', 'struct FUN_0063ef00_Class')
        return replace_block(source, 'struct FUN_00639d00_Class\n{', 'char** __cdecl NiTObjectArray_')
    if path == 'src/unmapped/gettickcount.cpp':
        # Both names map to the same PC timer wrapper at 0x00457fe0.
        return source + '\nunsigned int __cdecl gm_GetTickCount() { return Cmd_GetSessionTime_Execute(); }\n'
    if path == 'src/fallout_shared/sky/sky.cpp':
        return port_sky_unit(source)
    if path == 'src/fallout_shared/sky/clouds.cpp':
        source = source.replace('apSky->TESMain_GetThread()', 'apSky->pCurrentWeather')
        source = source.replace('apSky->FUN_00825c00()', 'apSky->pLastWeather')
        return source.replace('if (count > 4)', 'if (count < 0) count = 0;\n    if (count > 4)')
    if path == 'src/fallout_shared/sky/sun.cpp':
        source = source.replace('GetFieldEC((const char*)apSky)', 'apSky->fCurrentGameHour')
        source = source.replace('(TESWeather*)((BSAudio*)apSky)->GetAudioBackendData()', 'apSky->pCurrentWeather')
        source = source.replace('(TESWeather*)((AnimIdle*)apSky)->GetSection()', 'apSky->pLastWeather')
        return source.replace('Sky_GetCurrentWeatherPct((const char*)apSky)', 'apSky->fCurrentWeatherPct')
    return source


def port_loading_menu(source):
    source = replace_block(source, 'struct Tex457\n{', 'struct Mgr457\n{')
    source = replace_block(source, 'struct Form457\n{', '// On the abFlag1 path')
    source = source.replace('int Cmd_GetSessionTime_Execute();', 'unsigned long Cmd_GetSessionTime_Execute();')
    start = source.index('bool S457d70::TES_ShowLoadingMenu(')
    end = source.index('\n#include <windows.h>', start)
    body = source[start:end].replace('bool S457d70::TES_ShowLoadingMenu(bool abFlag1, Form457* apForm, bool abFlag2)',
                                    'bool TES::RefreshWorldState(bool abFlag1, TESForm* apForm, bool abFlag2)')
    body = body.replace('if (TES_CellTestRunning())', 'if (IsTraveling())')
    body = body.replace('pTex68->Sky_StopPlayingAllWeatherSounds();', 'if (pSky) pSky->StopPlayingAllWeatherSounds();')
    body = replace_block(body, '        Form457* v8 = 0;', '        Interface_CreateLoadingMenu', '''        if (apForm && apForm->GetFormType() == 0x39) {
            // Only an exterior cell is replaced by its world space here.
            auto* cell = static_cast<TESObjectCELL*>(apForm);
            if (!cell->IsCellInterior())
                apForm = cell->GetParentWorldSpace();
        }
''')
    return source[:start] + body + source[end:]


def port_sky_unit(source):
    source = '#include "../../../include/GameTimerRecordGlobals.h"\n' + source
    source = source.replace('extern AnimIdle g_timeGlobal;', '')
    source = source.replace('g_timeGlobal.GetSection()', '::g_timeGlobal.GetTime()')
    start = source.index('void Sky::UpdateWind()')
    end = source.index('extern float runtimeInitializationFloat2719;', start)
    wind = source[start:end]
    for kind, offset, member in (('TESWeather**', '10', 'pCurrentWeather'), ('TESWeather**', '14', 'pLastWeather'),
                                 ('float*', 'cc', 'fWindSpeed'), ('float*', 'f4', 'fCurrentWeatherPct'),
                                 ('int*', 'f8', 'eMode')):
        wind = wind.replace(f'*reinterpret_cast<{kind}>(reinterpret_cast<char*>(this) + 0x{offset})', member)
    source = source[:start] + wind + source[end:]
    source = source.replace('    unsigned char TESWeather_GetWeatherDataRaw(int);', '')
    source = source.replace('WeatherAccessMethods::TESWeather_GetWeatherDataRaw(int index)',
                            'TESWeather::GetWeatherDataRaw(int index)')
    source = replace_block(source, '// These declarations expose the same APIs', 'class TESForm_SkyExt',
                           '#include "fnv_native_sky_lifetime.inl"\n#include "fnv_native_sky_audio.inl"\n')
    source = replace_block(source, 'namespace fnv_0063e010 {', 'void __fastcall Clouds_RemoveTextures')
    source = replace_block(source, 'struct FUN_0063dd90_shell', '// @fnv 0x0063dff0')
    source = replace_block(source, 'struct FUN_0063dd70_shell', '// Returns a pointer to the item at index')
    source = replace_block(source, 'struct Host\n{', '// @fnv 0x00639c90')
    source = source.replace('bool Host::SkySound_HandleCheckTime', 'bool SkySound::SkySound_HandleCheckTime')
    source = source.replace('curTick > FUN_0042f5a0(0x80000000, last)', 'curTick > last')
    source = replace_block(source, 'class SkySound\n{', 'struct FogVector\n{')
    source = replace_block(source, 'struct FUN_0063e0d0_shell', 'class Texture139;')
    source = replace_block(source, 'extern Setting g_011ccb8c;\nextern unsigned char DAT_011ccb74;',
                           'struct SkyInterpolationData', 'extern Setting g_011ccb8c;\n')
    # The matching SL and NodeList shells describe the same BSSimpleList.
    # Use the native head and links, retaining the game's weather blend math.
    source = replace_block(source, 'namespace fnv_0063d5e0 {', '// @fnv 0x0063d5e0',
                           'unsigned int DialogueRandom();\n\n')
    source = replace_block(source, '    using namespace fnv_0063d5e0;', '        if (!m_pkActiveSoundList->hSound.IsValid())',
                           '''    PruneWeatherSounds();
    if (GetWeatherUpdateFlag())
        ActivateWeatherSounds(pCurrentWeather);
    for (auto* node = pSkySoundList; node && node->m_item; node = node->m_pkNext)
    {
        auto* m_pkActiveSoundList = node->m_item;
''')
    source = re.sub(r'(?m)^ +pCurrentNode = NextSoundListNode\(pCurrentNode\);\n', '', source)
    source = re.sub(r'\(\(SkyEx\*\)this\)\s*->Sky_FindSkySound', 'FindSkySound', source)
    source = source.replace('DAT_011ccd04 = true;', 'FnvSky::pendingRemoval = true;')
    source = source.replace('DialogueRandom() % (m_pkActiveSoundList->m_pWeatherObject->GetWeatherDataRaw(10) * DAT_011ccb74) == 0',
                            'FnvSky::ThunderDue(m_pkActiveSoundList->m_pWeatherObject->GetWeatherDataRaw(10), '
                            'FnvSky::thunderCount, DialogueRandom)')
    return source
