"""Win32 global data revert: both callers, ranges and buffer lifetime."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_save_maps import FOLDER, SAVE


def run():
    save = source(SAVE)
    assert save.count('BGSSaveLoadGlobalData::RevertGlobalData(0);') == 1
    reset = method(save, 'void BGSSaveLoadGame::RevertAllChanges()')
    history = source(FOLDER + 'bgssaveloadhistory.cpp')
    buffer = source(FOLDER + 'bgsloadgamebuffer.cpp')
    data = source(FOLDER + 'bgssaveloadglobaldata.cpp')
    check('global_revert', '\n'.join([
        FIXTURE, method(history, 'void BGSSaveLoadGlobalData::RevertGlobalData('),
        method(buffer, 'void BGSSaveLoadGlobalData_RevertGlobalDataRange('),
        method(data, 'bool BGSSaveLoadGlobalData::RevertGlobalDataRange('),
        method(save, 'void BGSSaveLoadGame::SetSaveGameLoading('), reset, TEST,
    ]))


FIXTURE = r'''
#include <cassert>
#include "fnv_win32_revert_global.h"
static int active, born, ended, events[24], count;
struct BGSLoadGameBuffer {
    int id;
    BGSLoadGameBuffer() : id(++born) { assert(!active); active = id; }
    ~BGSLoadGameBuffer() { assert(active == id); active = 0; ++ended; }
};
void record(int n, BGSLoadGameBuffer* p) {
    assert(active && p->id == active);
    events[count++] = n;
}
void MiscStatManager_Revert(BGSLoadGameBuffer* p) { record(0, p); }
struct World { void TES_Revert(BGSLoadGameBuffer* p) { record(2, p); } } world, *g_TES = &world;
void BGSSaveLoadGlobalData::FreeChangeData() { assert(active); events[count++] = 3; }
void BGSSaveLoadGlobalData::UnloadGameData() { assert(active); events[count++] = 7; }
struct FalloutRadio { void Revert(BGSLoadGameBuffer* p) { record(4, p); } };
struct ProcessLists { void Revert(BGSLoadGameBuffer* p) { record(1000, p); } };
unsigned g_011e0e80;
struct Combat { void Revert(BGSLoadGameBuffer* p) { record(5, p); } } combat, *g_011f1958 = &combat;
namespace BgssaveloadglobaldataInterfaceView {
void Revert(BGSLoadGameBuffer* p) { record(6,p); }
void PrintDebugMessage(BGSLoadGameBuffer* p) { record(11,p); }
}
namespace ActorCause { void ClearActorCauseList(BGSLoadGameBuffer* p) { record(9,p); } }
void ResetRadioGlobals(BGSLoadGameBuffer* p) { record(10,p); }
void LogWarning(const char*, unsigned) { assert(false); }
struct BGSSaveLoadGame {
    unsigned iGlobalFlags;
    void SetSaveGameLoading(bool);
    void RevertAllChanges();
    void RevertCurrentChanges(int a, int b) {
        assert(iGlobalFlags == 0x93 && !a && !b && !active && ended == 2);
        events[count++] = 20;
    }
    void ClearFormChanges() { assert(iGlobalFlags == 0x93); events[count++] = 21; }
};
'''

TEST = r'''
int main() {
    BGSSaveLoadGlobalData::RevertGlobalData(0);
    const int partial[] = {0,2,4,5,6,7,9,10,11,1000};
    assert(count == 10 && born == 2 && ended == 2 && !active);
    for (int i = 0; i < count; ++i) assert(events[i] == partial[i]);
    born = ended = count = 0;
    BGSSaveLoadGame game{0x91};
    game.RevertAllChanges();
    const int full[] = {0,2,3,4,5,6,7,9,10,11,1000,20,21};
    assert(count == 13 && born == 2 && ended == 2 && !active && game.iGlobalFlags == 0x91);
    for (int i = 0; i < count; ++i) assert(events[i] == full[i]);
}
'''


if __name__ == '__main__':
    run()
