"""Share the PC station lock and bind the UpdateStation string and playback calls."""
from x86_doors import block, edit
from x86_media_access import GLOBAL_HEADER, GLOBALS
from x86_media_playback import VARIANT
from x86_radio_stations import RADIO

HEADER = '#include "fnv_win32_radio_access.h"\n'


def radio_access(s, path):
    if path == GLOBAL_HEADER:
        return HEADER + edit(s, 'extern GlobalObject_0044fae0 g_011dd5e8;\n', '')
    if path == GLOBALS:
        # Preserve the CRT initializer's position and exit registration.
        return edit(s, 'GlobalObject_0044fae0 g_011dd5e8;', 'FnvWin32CriticalSection g_011dd5e8;')
    if path not in (RADIO, VARIANT):
        return s

    # 004538A0 -> 004538E0 ignores the profiling string; 004538C0
    # forwards to 0082F1F0. Both operate on the embedded critical section.
    if path == VARIANT:
        s = block(s, 'class ATM\n', '// @fnv 0x00835be0', '')
        operation = 'StartRadioConversation'
    else:
        s = block(s, 'struct GlobalObject_0044fae0\n', '// @fnv 0x008359e0', '')
        operation = 'SetBroadcastState'
    s = edit(s, f'g_011dd5e8.BSCriticalSection_Enter("FalloutRadio::{operation}");',
             '::g_011dd5e8.Lock();')
    s = HEADER + edit(s, 'g_011dd5e8.FUN_004538c0();', '::g_011dd5e8.Unlock();')
    if path == VARIANT:
        return s
    s = block(s, 'class RadioUpdateProf\n', '#include "fnv_setting_globals.h"', '')
    s = edit(s, 'extern RadioUpdateProf DAT_011dd5e8;\n', '')
    s = edit(s, 'static const char radioUpdateProfile[] = "FalloutRadio::UpdateStation";\n', '')
    s = edit(s, 'DAT_011dd5e8.BSCriticalSection_Enter(radioUpdateProfile);', '::g_011dd5e8.Lock();')
    # PC 0083436E jumps past the final release if 011DD436 is set.
    # Do not turn the three explicit releases into scope-based cleanup.
    s = edit(s, 'DAT_011dd5e8.FUN_004538c0();', '::g_011dd5e8.Unlock();', 3)

    # 0083509D/008350B2: literal "_mono." anywhere, then the FIRST dot.
    s = edit(s, 'int __cdecl FUN_004812f0(const char*, const char*);\n', '')
    s = edit(s, 'char* __cdecl FUN_0043b9d0(const char*, int);\n', '')
    s = edit(s, 'FUN_004812f0(buf, radioUpdateMonoSuffix)', '::strstr(buf, radioUpdateMonoSuffix)')
    s = edit(s, "FUN_0043b9d0(buf, '.')", "::strchr(buf, '.')")

    # 00836EDD, 0083556C, 0083561D call 008331C0 with a promoted bool.
    s = edit(s, 'void __cdecl FalloutRadio_PipboyUpdate(bool abForceUpdate);\n', '')
    s = edit(s, 'void __cdecl FalloutRadio_PipboyUpdate(int);\n', '')
    for value, force in (('true', 'true'), ('1', 'true'), ('0', 'false')):
        s = edit(s, f'FalloutRadio_PipboyUpdate({value});',
                 f'::RadioUpdate::FalloutRadio_PipboyUpdate({force});')
    return s
