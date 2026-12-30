"""Connect the radio subtitle path through the real interface, HUD and pointer array."""
from x86_doors import block, edit
from x86_radio_stations import RADIO
from x86_subtitle_options import HUD

INTERFACE = 'src/fallout/interface/interface.cpp'
ARRAY = 'src/staging/blk_00760000_od.cpp'
HEADER = '#include "fnv_win32_subtitle.h"\n'
PLAYER = 'extern PlayerCharacter* _g_thePlayer;\n'


def subtitle(s, path):
    if path == ARRAY:
        return edit(s, '// @fnv 0x0077f970', '#include "fnv_win32_subtitle_array.inl"\n\n// @fnv 0x0077f970')
    if path == 'include/HUDMainMenu.h':
        s = edit(s, 'class TESObjectREFR;\n', 'class TESObjectREFR;\nclass NiPoint3;\n')
        return edit(s, '    void HUDMainMenu_KillQuestUpdates();',
                    '    bool ShowSubtitle(const char*, BSSoundHandle, NiPoint3, TESObjectREFR*, bool);\n'
                    '    void HUDMainMenu_KillQuestUpdates();')
    if path == HUD:
        s = block(s, 'struct SubtitlePoint\n', '// @fnv 0x00774fd0',
                  HEADER + '#include "PlayerCharacter.h"\n' + PLAYER +
                  'extern "C" size_t __cdecl strlen(const char*);\n'
                  'static_assert(offsetof(HUDMainMenu, xSubtitles) == 0x198);\n'
                  'static_assert(offsetof(HUDMainMenu, HudTimer) == 0x224);\n'
                  'static_assert(offsetof(GameTimerRecord, iLastTime) == 0x14);\n\n')
        s = edit(s, 'bool SubtitleHUD::HUDMainMenu_ShowSubtitle(', 'bool HUDMainMenu::ShowSubtitle(')
        s = edit(s, 'SubtitlePoint aSpeakerLoc', 'NiPoint3 aSpeakerLoc')
        s = edit(s, 'SubtitleRecord* record = new SubtitleRecord;',
                 'HUDMainMenu__SubtitleData* record = new HUDMainMenu__SubtitleData;')
        s = edit(s, 'strlen(apString) * (*::FnvGame::Float1229.Float())',
                 'static_cast<double>(strlen(apString)) * (*::FnvGame::Float1229.Float())')
        s = edit(s, 'apTarget == g_thePlayer', 'apTarget == ::_g_thePlayer')
        s = edit(s, 'reinterpret_cast<SubtitleTimer*>(&HudTimer)->GetTimeStamp()', 'HudTimer.GetTime()')
        return edit(s, 'reinterpret_cast<SubtitleArray<SubtitleRecord*>*>(&xSubtitles)->Add(record);',
                    'xSubtitles.Add(record);')
    if path == INTERFACE:
        s = block(s, 'struct DecompArg12\n', '// @fnv 0x00705210', HEADER + '\n')
        s = edit(s, 'Interface_ShowSubtitle(int apString, DecompArg12 ahandle, DecompVec3 aSpeakerLoc, int apTarget,',
                 'Interface_ShowSubtitle(const char* apString, BSSoundHandle ahandle, NiPoint3 aSpeakerLoc, TESObjectREFR* apTarget,')
        s = edit(s, '((InterfaceManager*)InterfaceManager_GetSingleton())->TESTextureList_GetTextureCount() && DAT_011d96c0',
                 'InterfaceManager_GetSingleton()->bStateFlag0 && ::HUDMainMenu_pme')
        return edit(s, '((DecompTarget*)DAT_011d96c0)->HUDMainMenu_ShowSubtitle(', '::HUDMainMenu_pme->ShowSubtitle(')
    if path == RADIO:
        s = block(s, 'struct Player;\n', '// Updates the radio station state: plays or stops sounds,', '')
        s = edit(s, 'Interface_ShowSubtitle(track->', '::Interface_ShowSubtitle(track->')
        # Select const GetPos (virtual slot 7D), not the nonvirtual overload.
        return HEADER + edit(s, 'DAT_011dea3c->Position(), DAT_011dea3c, false);',
                             '*static_cast<const TESObjectREFR*>(::_g_thePlayer)->GetPos(), ::_g_thePlayer, false);')
    return s
