"""Radio startup/update behavior with recording endpoints and the real Win32 clock read."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    radio = source('src/fallout/audio/falloutradio.cpp')
    assert radio.count('BGSTalkingActivator::FindRadioStations(::_g_thePlayer,') == 3
    assert radio.count('BGSTalkingActivator::FindRadioStations(listener,') == 1
    storage = '\n'.join(line for line in radio.splitlines() if line.startswith((
        'unsigned int DAT_011dd424;', 'unsigned int DAT_011dd43c;', 'unsigned char DAT_011dd435;',
        'unsigned int FalloutRadio::ms_uiRadioSyncFlags;', 'TESSound* DAT_011dd440;',
        'const char DAT_0107ce14[] =')))
    check('radio_sync', r'''
#include <cassert>
#include <cstring>
#include "GameTimerRecordGlobals.h"
GameTimerRecord g_timeGlobal;
struct Cell { bool interior; bool IsCellInterior() { return interior; } };
struct Player { Cell* pParentCell; } player, *_g_thePlayer;
struct TESSound {} sound;
struct Interval { unsigned GetUInt() { return 10; } } g_011dd5cc;
namespace Interface { bool paused; bool IsGamePaused() { return paused; } }
static unsigned phase, lookups, active, pausedCalls;
static bool force, queueResume;
struct Data {
    TESSound* GetSound(const char* key) {
        assert(phase == 1 && !strcmp(key,"AMLRadio"));
        ++lookups;
        return &sound;
    }
} data, *g_dataHandler = &data;
struct FalloutRadio {
    struct RadioStationState {};
    static unsigned ms_uiRadioSyncFlags;
    static void RadioSynchUnPaused();
    static void RefreshRadioReceivers(bool);
    static void UpdateRadioConversations(bool);
    static bool Update(bool);
};
unsigned DAT_011dd42c;
void FalloutRadio_UpdateStation(FalloutRadio::RadioStationState* station)
{
    assert(reinterpret_cast<unsigned>(station) == DAT_011dd42c);
    ++pausedCalls;
}
''' + '\n'.join([
        storage,
        method(source('src/fallout_shared/animation.cpp'), 'unsigned int GameTimerRecord::GetTime()'),
        method(radio, 'void __cdecl FalloutRadio_RadioSynchPaused()'),
        method(radio, 'void FalloutRadio::RadioSynchUnPaused()'),
        method(radio, 'bool FalloutRadio::Update(bool abForceStationUpdate)'),
    ]) + r'''
void FalloutRadio::RefreshRadioReceivers(bool value)
{
    assert(!value && (phase == 0 || phase == 2));
    if (phase == 0) assert(!ms_uiRadioSyncFlags);
    ++phase;
}
void FalloutRadio::UpdateRadioConversations(bool update)
{
    assert(phase == 1 && DAT_011dd440 == &sound);
    ++phase;
    active = DAT_011dd43c;
    force = update;
    if (queueResume) RadioSynchUnPaused();
}
void step(unsigned now, bool expected, unsigned flags, bool request = false)
{
    phase = 0;
    g_timeGlobal.iLastTime = now;
    assert(FalloutRadio::Update(request));
    assert(force == expected && active == flags && phase == 3);
    assert(!DAT_011dd43c && lookups == 1);
}
int main()
{
    step(0xfffffff8, false, 0);
    step(2, false, 0); // elapsed == interval after wrap
    Interface::paused = true;
    step(3, false, 0);
    Interface::paused = false;
    step(4, true, 0);
    assert(DAT_011dd424 == 4);
    FalloutRadio::RadioSynchUnPaused();
    FalloutRadio_RadioSynchPaused();
    assert(!pausedCalls && FalloutRadio::ms_uiRadioSyncFlags == 1);
    queueResume = true;
    step(5, false, 1);
    queueResume = false;
    step(6, false, 2);
    step(7, false, 0);
    _g_thePlayer = &player;
    step(8, false, 0);
    Cell cell{false};
    player.pParentCell = &cell;
    step(9, false, 0);
    cell.interior = true;
    step(10, true, 0);
    step(21, false, 0); // latched interior overrides interval
    step(22, true, 0, true);
    FalloutRadio::RadioStationState station;
    DAT_011dd42c = reinterpret_cast<unsigned>(&station);
    FalloutRadio_RadioSynchPaused();
    assert(pausedCalls == 1);
    FalloutRadio::RadioSynchUnPaused();
    step(23, false, 2);
    _g_thePlayer = nullptr;
    step(34, true, 0); // no stale interior override after clearing the player
}
''')


if __name__ == '__main__':
    run()
