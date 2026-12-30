"""Win32 player progression slot, record lifecycle and live XP thresholds."""
from x86_doors import AI, SHARED, block, edit


HEADER = '#include "fnv_win32_progression.h"\n'
FORMULA = 'ActorValueUtility_gameplayformulas'


def formula(s, owner, calls):
    name = 'ActorValueUtility_' + owner
    s = edit(s, 'class ' + name + '''
{
public:
    static int __cdecl GamePlayFormulas_GetRequiredExperiencePoints(int);
};
''', HEADER)
    return edit(s, name + '::GamePlayFormulas_GetRequiredExperiencePoints(',
                FORMULA + '::GamePlayFormulas_GetRequiredExperiencePoints(', calls)


def progression_start(s, path):
    if path == SHARED + 'tesdatahandler_files.h':
        return block(s, 'class PlayerBase\n', 'extern PlayerCharacter* g_thePlayer;', HEADER)
    if path == SHARED + 'tesdatahandler.cpp':
        getter = 'PlayerBase* PlayerCharacter::GetCharacterProgressionInfo()'
        return edit(s, getter, '''static_assert(offsetof(PlayerCharacter, Perks) == 0x878 + sizeof(PlayerBase));
''' + getter)
    if path == SHARED + 'gameplayformulas.cpp':
        s = formula(s, 'gameplayformulas', 1)
        s = edit(s, 'extern SettingT_GameSettingCollection_ iXPBase;\n'
                 'extern SettingT_GameSettingCollection_ iXPBumpBase;', '#include "fnv_game_values.h"')
        for name, address in (('iXPBase', '011d03e8'), ('iXPBumpBase', '011d0ae4')):
            s = edit(s, '*reinterpret_cast<int*>(' + name + '.Int())', '*::FnvGame::Value_' + address + '.Int()')
        return s
    if path == AI + 'falloutcharacterprogression.cpp':
        # 008D5612, 008D55BF, 008D5363 and 008D53B0 all target 00648B50.
        s = formula(s, 'falloutcharacterprogression', 4)
        s = block(s, 'struct PlayerProgressionData\n', 'struct FUN_008d55e0_shell :', '')
        s = block(s, 'namespace fnv_008d55b0 {', '    m_b0 = 0;\n    m_i4 =', '''\
// @fnv 0x008d55b0
void PlayerProgressionData::Initialize()
{
''')
        s = edit(s, '    m_b0 = 0;\n    m_i4 =', '    m_bFirstProgressionFlag = false;\n    m_iProgressionValue =')
        s = edit(s, '    m_b8 = 0;\n}\n}  // namespace fnv_008d55b0', '    m_bSecondProgressionFlag = false;\n}')
        return block(s, 'struct FUN_008d5590_shell\n', 'namespace fnv_008d5270 {', '''\
// @fnv 0x008d5590
PlayerProgressionData::PlayerProgressionData()
{
    Initialize();
}

''')
    if path != 'src/staging/blk_008c0000_od.cpp':
        return s
    # 008D572F shares the XP formula but does not reset the second flag.
    s = formula(s, 'blk_008c0000_od', 1)
    s = block(s, 'struct FUN_008d5020_class\n{\n    void __thiscall', 'struct FUN_008d4360_class\n', '')
    s = edit(s, 'struct FUN_008d4360_class\n', 'struct FUN_008d4360_class : PlayerBase\n')
    s = edit(s, '((FUN_008d5020_class*)this)->CharacterProgression_AllocateData();', 'AllocateData();')
    s = block(s, 'extern "C" void __cdecl FreeAndClear();', '    void __thiscall FreeAndClear_Thunk();',
              'struct FUN_008d4380_class : PlayerBase\n{\n')
    s = edit(s, '    FreeAndClear();', '    DeleteData();')
    s = block(s, 'struct FUN_008d5590_shell\n', 'struct FUN_008d5660_class\n', '''\
// @fnv 0x008d50e0
void PlayerBase::CharacterProgression_InitializeData()
{
    if (data)
        data->Initialize();
}

''')
    s = block(s, 'struct FUN_008d50a0_Class\n', 'struct FUN_008d5680_Class\n', '''\
// @fnv 0x008d50a0
void PlayerBase::DeleteData()
{
    if (data)
    {
        delete data;
        data = nullptr;
    }
}

''')
    s = block(s, 'namespace fnv_008d5020 {', '}  // namespace fnv_008d5020', '''\
// @fnv 0x008d5020
void PlayerBase::AllocateData()
{
    data = new PlayerProgressionData;
}
''')
    return edit(s, '}  // namespace fnv_008d5020', '')
