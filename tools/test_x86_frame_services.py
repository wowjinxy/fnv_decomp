"""Run the Win32 pending-sleep logic with an observable wait boundary."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_frame_services import FRAME, SLEEP, LOADING, PLAYER, UPDATE


def run():
    frame = source(FRAME)
    for text in (frame, source(LOADING), source(PLAYER)):
        assert UPDATE in text and 'FUN_0078cfc0(' not in text
    assert '::Object_DoNothing();\n    ::Script_ClearOptimizations();' in frame
    assert '::SleepManager_RunSleep();' in frame
    delay = source(SLEEP)
    check('frame_services', r"""
#include <cassert>
#include "fnv_win32_frame_services.h"
unsigned calls, seen;
""" + method(delay, 'unsigned int DAT_011c7870 = 0;') + r"""

void __cdecl BSSleep(unsigned long ms)
{
    assert(DAT_011c7870 == ms);
    ++calls;
    seen = ms;
}

int main()
{
    assert(!DAT_011c7870);
    const unsigned inputs[] = {0, 1, 19, 20, 21, 0x80000000u, ~0u};
    for (auto ms : inputs)
    {
        calls = seen = 0;
        DAT_011c7870 = ms;
        SleepManager_RunSleep();
        assert(calls == (ms != 0) && seen == (ms > 20 ? 20 : ms));
        assert(!DAT_011c7870);
        SleepManager_RunSleep();
        assert(calls == (ms != 0));
    }
}
""")


if __name__ == '__main__':
    run()
