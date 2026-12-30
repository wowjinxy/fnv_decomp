"""Link the radio conversation job to the native queue and shared station."""
from x86_doors import block, edit
from x86_media_playback import VARIANT
from x86_radio_stations import RADIO


def radio_task(s, path):
    if path == 'include/RadioConvTask.h':
        if s.count('class RadioConvTask\n') != 1:
            raise ValueError('Unexpected RadioConvTask declaration')
        return '#pragma once\n#include "fnv_win32_radio_task.h"\n'
    if path == VARIANT:
        s = edit(s, 'void AdvanceConversation(FalloutRadio::RadioStationState*, TESTopic*);',
                 '#include "fnv_win32_radio_task.h"')
        return s
    if path != RADIO:
        return s

    # The compiler provides the scalar deleting destructor for this job.
    s = block(s, '// Destroys the task, then deallocates this when flags has bit 0 set, and returns this.',
              'struct FUN_00836470_shell\n', '')
    s = block(s, 'namespace fnv_008372e0 {\n', 'TESForm* LookupFormByID(unsigned int auiID);', '')
    s = block(s, 'struct RadioState\n', 'namespace fnv_00832cb0 {\n',
              '#include "fnv_win32_radio_task.inl"\n\n')
    s = edit(s, 'struct RadioUpdateState;\n', '')
    s = edit(s, 'void __cdecl AdvanceConversation(RadioUpdateState*, int);\n', '')
    return edit(s, 'AdvanceConversation(reinterpret_cast<RadioUpdateState*>(pStation), 0);',
                'AdvanceConversation(pStation, nullptr);')
