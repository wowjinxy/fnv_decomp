"""Exercise Win32 progression lifecycle, live XP reads and the distinct revert path."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    formulas = source('src/fallout_shared/gameplayformulas.cpp')
    progression = source('src/fallout/ai/falloutcharacterprogression.cpp')
    stage = source('src/staging/blk_008c0000_od.cpp')
    check('progression_start', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include "fnv_win32_progression.h"
namespace FnvGame {
struct SettingProbe {
    int value, reads;
    int* Int() { ++reads; return &value; }
};
SettingProbe Value_011d03e8{200}, Value_011d0ae4{100};
}
''', method(formulas, 'int ActorValueUtility_gameplayformulas::GamePlayFormulas_GetRequiredExperiencePoints('),
        method(progression, 'void PlayerProgressionData::Initialize('),
        method(progression, 'PlayerProgressionData::PlayerProgressionData('),
        method(stage, 'void PlayerBase::AllocateData('),
        method(stage, 'void PlayerBase::DeleteData('),
        method(stage, 'void PlayerBase::CharacterProgression_InitializeData('),
        stage[stage.index('struct FUN_008d4360_class :'):stage.index('// @fnv 0x008d50e0')],
        stage[stage.index('struct FUN_008d5720\n'):stage.index('// @fnv 0x008d5720')],
        method(stage, 'void __thiscall FUN_008d5720::Init('), r'''
int main() {
    auto& base = FnvGame::Value_011d03e8;
    auto& bump = FnvGame::Value_011d0ae4;
    auto xp = &ActorValueUtility_gameplayformulas::GamePlayFormulas_GetRequiredExperiencePoints;
    FUN_008d4360_class slot{};
    slot.CharacterProgression_InitializeData();
    assert(!slot.data && !xp(-2) && !xp(1) && base.reads == 0 && bump.reads == 0);
    assert(slot.CharacterProgression_CharacterProgression() == &slot);
    auto* record = slot.data;
    assert(record && !record->m_bFirstProgressionFlag && !record->m_bSecondProgressionFlag);
    assert(record->m_iProgressionValue == 200 && base.reads == 1 && bump.reads == 1);
    assert(xp(3) == 500 && xp(4) == 900);
    base.value = 76;
    bump.value = 13;
    assert(xp(4) == 267);
    record->m_bFirstProgressionFlag = record->m_bSecondProgressionFlag = true;
    memset(record->_pad_1, 0x56, 3);
    memset(record->_pad_9, 0x32, 3);
    slot.CharacterProgression_InitializeData();
    const unsigned char expected[] = {0,0x56,0x56,0x56,76,0,0,0,0,0x32,0x32,0x32};
    assert(record == slot.data && !memcmp(record, expected, sizeof(expected)));
    struct Revert { FUN_008d5720 state; unsigned guard; } revert{{1,-2},0xACC1CAFE};
    revert.state.Init(3);
    assert(!revert.state.bFlag && revert.state.nValue == 76 && revert.guard == 0xACC1CAFE);
    FUN_008d4380_class owner{};
    owner.data = slot.data;
    slot.data = nullptr;
    owner.FreeAndClear_Thunk();
    assert(!owner.data);
    owner.FreeAndClear_Thunk();
    assert(!owner.data);
}
''']))


if __name__ == '__main__':
    run()
