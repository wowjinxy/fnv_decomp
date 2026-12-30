"""Win32 00832AD0: pending requests and current radio state are distinct words."""
from x86_doors import block, edit


def radio_sync(text, path):
    if path != 'src/fallout/audio/falloutradio.cpp':
        return text
    text = block(text, 'class TimeGlobal\n', 'extern unsigned int DAT_011dd42c;', '')
    text = edit(text, 'extern TimeGlobal g_timeGlobal;\n', '')
    text = edit(text, 'g_timeGlobal.GetTimeStamp()', '::g_timeGlobal.GetTime()', 3)
    for decl in ('unsigned int DAT_011dd424', 'unsigned char DAT_011dd435',
                 'unsigned int DAT_011dd43c', 'TESSound* DAT_011dd440'):
        text = edit(text, 'extern ' + decl + ';', decl + ';')
    text = edit(text, 'extern const char DAT_0107ce14[];', 'const char DAT_0107ce14[] = "AMLRadio";')
    text = edit(text, 'extern unsigned int DAT_011dd438;',
                'unsigned int FalloutRadio::ms_uiRadioSyncFlags; // 011DD438')
    text = edit(text, 'DAT_011dd438', 'FalloutRadio::ms_uiRadioSyncFlags', 6)
    # 00832B30/39/48, 00833D7F and 008322B9 all read 011DEA3C.
    text = edit(text, 'extern PlayerCharacter* g_thePlayer;', 'extern PlayerCharacter* _g_thePlayer;')
    text = edit(text, 'BGSTalkingActivator::FindRadioStations((TESObjectREFR*)g_thePlayer,',
                'BGSTalkingActivator::FindRadioStations(::_g_thePlayer,', 2)
    # 008D6F30 is a folded +40h getter. Here ECX is the player, not a process.
    text = block(text, '    if (g_thePlayer != 0)\n', '    if (abForceStationUpdate)', '''    if (::_g_thePlayer && ::_g_thePlayer->pParentCell && ::_g_thePlayer->pParentCell->IsCellInterior())
    {
        update = DAT_011dd435 == 0;
        DAT_011dd435 = 1;
    }

''')
    return ('#include <cstddef>\n#include "PlayerCharacter.h"\n#include "GameTimerRecordGlobals.h"\n'
            'static_assert(offsetof(PlayerCharacter, pParentCell) == 0x40);\n' + text)
