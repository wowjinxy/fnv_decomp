"""PC 462290: real unload guards and TLS, controlled cell/scene boundaries."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_cell_eviction import HANDLER, LOADER


def run():
    unit, loader = source(HANDLER), source(LOADER)
    save = source('src/fallout/misc/saveload/bgssaveloadgame.cpp')
    def one(text, signature):
        return next(line for line in text.splitlines() if line.startswith(signature))
    def native(name, signature):
        return one((ROOT / ('tools/x64/fnv_native_tes_' + name + '.inl')).read_text(), signature)
    check('cell_unload', '\n'.join([
        SETUP,
        method(source('src/fallout/ai/combat/projectile.cpp'), 'bool PlayerCharacter::IsSleepingOrResting()'),
        one(loader, 'unsigned char DAT_01202df0;'),
        method(loader, 'void BSTaskThread_SetPauseSleepEnabled(unsigned char value)'),
        native('form_types', 'bool TESForm::IsDeleted() const'),
        native('data_handler', 'bool TESDataHandler::TESDataHandler_GetClearingData()'),
        native('cell_offset', 'bool TESObjectCELL::IsInterior()'),
        one(save, 'bool BGSSaveLoadGame::GetSaveGameLoading()'),
        one(unit, 'namespace { thread_local unsigned saveLoadThreadFlags'),
        one(unit, 'bool BGSSaveLoadGame::GetThreadAllowChanges()'),
        method(unit, 'bool BGSSaveLoadGame::SetThreadAllowChanges('),
        method(unit, 'void TESDataHandler::UnloadCell('),
        TEST,
    ]))


SETUP = r'''
#include <cassert>
#include <string>
#include <thread>
struct BGSSaveLoadGame {
    unsigned iGlobalFlags;
    bool GetSaveGameLoading();
    bool GetThreadAllowChanges();
    bool SetThreadAllowChanges(bool);
} save, *g_BGSSaveLoadGame = &save;
struct TESForm { unsigned iFormFlags; bool IsDeleted() const; };
struct TESObjectCELL;
struct TESDataHandler {
    bool bClearingData;
    bool TESDataHandler_GetClearingData();
    void UnloadCell(TESObjectCELL*);
} data, *g_dataHandler = &data;
std::string events;
unsigned remaining;
bool during, after, level;
extern unsigned char DAT_01202df0;
struct ReferenceOwner { void TESObjectLAND_UnLoadVertices() { events += 'L'; } } land;
struct DeletionObject {
    void TESObjectCELL_Detach(bool first) {
        assert(first && DAT_01202df0 == 1 && save.GetThreadAllowChanges() == during);
        events += 'D';
    }
    void RemoveNonPersistentRefs();
    void TESObjectCELL_ClearReference3D() { events += 'R'; }
    void TESObjectCELL_SetLowestProcessToMiddleLow(bool enable) {
        assert(!enable && remaining);
        --remaining;
        events += 'P';
    }
    void ChangeProcessLevel(bool value) { assert(value == level); events += 'C'; }
    void TESObjectCELL_Clear3D() { save.iGlobalFlags = after ? 2 : 0; events += 'S'; }
    void SetByteAt54(bool value) { assert(!value && DAT_01202df0 == 1); events += 'B'; }
};
struct ReferenceManager { void TESWorldSpace_UnLoadCell(DeletionObject*) { events += 'W'; } } world;
struct PlayerCharacter {
    unsigned char pad[0x654];
    int hours;
    bool IsSleepingOrResting();
} player, *_g_thePlayer = &player;
struct DeletionQueueMethods {
    void ProcessLists_RemoveTempEffectsForCell(DeletionObject*) { events += 'E'; }
} DAT_011e0e80;
struct TESObjectCELL : DeletionObject, TESForm {
    unsigned char cCellState;
    bool interior;
    bool GetLowestProcessMiddleLow() { return remaining != 0; }
    bool IsCellInterior() const { return interior; }
    bool IsInterior();
    ReferenceOwner* GetLandscape() { return &land; }
    ReferenceManager* GetParentWorldSpace() { return &world; }
} cell;
void DeletionObject::RemoveNonPersistentRefs() { assert(cell.cCellState == 1); events += 'N'; }
'''

TEST = r'''
int main() {
    assert(!DAT_01202df0);
    DAT_01202df0 = 9;
    cell.iFormFlags = 0x20;
    data.UnloadCell(nullptr);
    data.UnloadCell(&cell);
    assert(events.empty() && DAT_01202df0 == 9 && !cell.cCellState);
    cell.iFormFlags = 0x40;
    for (unsigned i = 0; i < 64; ++i) {
        events.clear();
        bool before = i & 1, allow = i & 2;
        after = i & 4;
        level = i & 8;
        player.hours = level ? (i & 1 ? -1 : 0) : 1;
        cell.interior = i & 16;
        data.bClearingData = i & 32;
        save.iGlobalFlags = before ? 6 : 4;
        saveLoadThreadFlags = allow ? 6 : 7;
        during = !before && allow;
        remaining = 2;
        cell.cCellState = 5;
        data.UnloadCell(&cell);
        std::string expected = "DENRPP";
        if (!data.bClearingData) expected += 'C';
        expected += cell.interior ? "SB" : "LSBW";
        assert(events == expected && !remaining && DAT_01202df0 == 0);
        bool restored = after ? (before && allow) : during;
        assert(saveLoadThreadFlags == (restored ? 6u : 7u));
    }
    saveLoadThreadFlags = 7;
    std::thread worker([] { assert(save.GetThreadAllowChanges()); });
    worker.join();
    assert(saveLoadThreadFlags == 7);
}
'''


if __name__ == '__main__':
    run()
