"""Exercise the production Win32 station lock and mono path rewrite."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_radio_access import GLOBALS, RADIO, VARIANT


def run():
    radio = source(RADIO)
    station = method(radio, 'void __cdecl FalloutRadio_UpdateStation(FalloutRadio::RadioStationState* pStation)\n{')
    broadcast = method(radio, 'void FalloutRadio_SetBroadcastState(')
    conversation = method(source(VARIANT), 'void FalloutRadio_StartRadioConversation(')
    enter = '::g_011dd5e8.Lock();'
    leave = '::g_011dd5e8.Unlock();'
    for routine in (station, broadcast, conversation):
        assert routine.count(enter) == 1
        assert routine.count(leave) == (3 if routine == station else 1)
        locked = routine.split(enter)[1]
        assert locked.strip().endswith(leave + '\n}')
        if routine == station:
            # PC 0083436E jumps directly to 0083562F (past Unlock).
            # Keep that exceptional path visible rather than silently fixing it.
            assert locked.count('if (DAT_011dd436)\n        return;') == 1
            assert locked.count('return;') == 3
        else:
            assert 'return;' not in locked
    assert station.count(leave + '\n        return;') == 2
    pipboy = '::RadioUpdate::FalloutRadio_PipboyUpdate('
    assert station.count(pipboy + 'true);') == station.count(pipboy + 'false);') == 1
    assert pipboy + 'true);' in method(radio, 'void __cdecl UpdateRadioReceivers(')
    owner = 'FnvWin32CriticalSection g_011dd5e8;'
    assert source(GLOBALS).splitlines().count(owner) == 1
    suffix = next(line for line in radio.splitlines() if line.startswith('static const char radioUpdateMonoSuffix'))
    start = station.index('if (!::strstr(buf, radioUpdateMonoSuffix))')
    end = station.index('pStation->station.SetPlayingSong(1);', start)
    check('radio_access', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <thread>
#include "fnv_win32_radio_access.h"
''', owner, suffix, r'''
bool otherThread() {
    bool acquired = false;
    std::thread t([&] {
        acquired = g_011dd5e8.TryLock();
        if (acquired) g_011dd5e8.Unlock();
    });
    t.join();
    return acquired;
}
void mono(const char* input, const char* expected) {
    char buf[260];
    strcpy_s(buf, input);
''', station[start:end], r'''
    assert(!strcmp(buf, expected));
}
int main() {
    assert(otherThread());
    g_011dd5e8.Lock();
    assert(g_011dd5e8.TryLock());
    assert(!otherThread());
    g_011dd5e8.Unlock();
    assert(!otherThread());
    g_011dd5e8.Unlock();
    assert(otherThread());
    mono("track.wav", "track_mono.wav");
    mono("track_mono.ogg", "track_mono.ogg");
    mono("track_MONO.ogg", "track_MONO_mono.ogg");
    mono("track", "track");
    mono("track.", "track_mono.");
    mono("track.a.b", "track_mono.a.b");
    mono("track_mono.dir\\song.wav", "track_mono.dir\\song.wav");
}
''']))


if __name__ == '__main__':
    run()
