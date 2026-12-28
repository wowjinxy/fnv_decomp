"""Win32: separate combat records and teleport links sharing PC 006D5320."""
from x86_doors import edit

PLAN = 'src/fallout/ai/combat/combatutilities.cpp'
DOORS = 'src/fallout_shared/doorlock.cpp'
LINK = 'src/fallout_shared/extradataobjects.cpp'
ARRAY = 'src/staging/blk_006c0000_od.cpp'
HEADER = '#include "fnv_win32_teleport_entry.h"'


def position_entries(text, path):
    if path == PLAN:
        # 9A9A20 constructs 40h positions with stride 18h, then clears
        # 600h bytes. Same point offset as a door link, different tail.
        text = edit(text, 'struct FUN_006d5320\n{', '#include <cstring>\nstruct CombatAngleEntry\n{')
        text = edit(text, 'void __cdecl ourMemset(void* p, int v, unsigned int n);',
                    '''static_assert(sizeof(CombatAngleEntry) == 0x18 && offsetof(CombatAngleEntry, pos) == 4);
static_assert(offsetof(CombatAngleEntry, angle) == 0x10 && offsetof(CombatAngleEntry, flag) == 0x15);''')
        return edit(text, '        FUN_006d5320 holder[64]{};',
                    '''        CombatAngleEntry holder[64];
        std::memset(holder, 0, sizeof(holder));''')
    if path == DOORS:
        return edit(text, '''struct FUN_006d5320
{
    Door* unk00;
    NiPoint3 unk04;
    FUN_006d5320();
};''', HEADER)
    if path == ARRAY:
        return edit(text, '''struct FUN_006d5320
{
    FUN_006d5320();
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
};''', HEADER)
    if path == LINK:
        return edit(text, '''struct B006815c0
{
    B006815c0();
};
struct FUN_006d5320
{
    int a;
    B006815c0 b;
    FUN_006d5320();
};''', HEADER)
    return text
