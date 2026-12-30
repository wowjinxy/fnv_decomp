"""Win32: the talking activator registry is separate from active radio playback."""
from x86_doors import block, edit

GLOBALS = 'src/generated/global_object_initializers2.cpp'
ACTIVATOR = 'src/fallout_shared/bgstalkingactivator.cpp'
REF = 'src/fallout_shared/tesobjectrefr.cpp'
HANDLER = 'src/fallout_shared/tesdatahandler.cpp'
OWNER = 'BSSimpleList<TESObjectREFR*> BGSTalkingActivator::ms_kRadioStations;'
HEADER = '#include "../../include/BGSTalkingActivator.h"\n'


def station_registry(s, path):
    if path == GLOBALS:
        # F44AA0/FCA070: keep both the CRT order and the list destructor.
        return HEADER + edit(s, 'GlobalObject2_0096a2d0 g_011c8264;',
                             OWNER + '\nstatic_assert(sizeof(BGSTalkingActivator::ms_kRadioStations) == 8);')
    if path == 'include/BGSTalkingActivator.h':
        anchor = '    static void AddRadioStation(TESObjectREFR* apRef);'
        return edit(s, anchor, anchor + '\n    static void ClearRadioStationList();')
    if path == ACTIVATOR:
        s = edit(s, 'void BGSTalkingActivator_ClearRadioStationList()',
                 'void BGSTalkingActivator::ClearRadioStationList()')
        anchor = 'bool BGSTalkingActivator::IsRadioStation()\n'
        return edit(s, anchor, '''// 004FEDC0 calls 004011D0 directly, not the virtual method of the activator.
static_assert(offsetof(TESForm, iFormFlags) == 8);
bool TESForm::IsRadioStationObject()
{
    return (iFormFlags & 0x20000u) != 0;
}

''' + anchor)
    if path == HANDLER:
        s = edit(s, 'void xFUN_004ff190();\n', '')
        return edit(s, '    xFUN_004ff190();', '    BGSTalkingActivator::ClearRadioStationList();')
    if path == REF:
        # Only the registration preamble has been checked against 0055D760.
        # Other users of this unit's local base view are independent.
        s = edit(s, '    bool FUN_004013e0();\n', '')
        s = edit(s, 'bool FUN_004fede0(InitBase*, int);\nvoid FUN_004ff150(InitReference*);',
                 HEADER + 'static_assert(offsetof(InitReference, base) == 0x20 && offsetof(TESObjectREFR, data) == 0x20);')
        return block(s, '    if (FUN_004013e0())\n', '    int previousDebug = MessageHandler_QWarningCount();',
                     '''    auto* ref = reinterpret_cast<TESObjectREFR*>(this);
    if (static_cast<const TESForm*>(ref)->GetInitialized())
        return;
    if (BGSTalkingActivator::IsRadioStation(ref->GetObjectReference(), 0))
        BGSTalkingActivator::AddRadioStation(ref);
''')
    return s
