"""Win32 combat gravity: separate the borrowed vector from the converted scalar."""
from x86_doors import AI, block, edit

COMBAT = AI + 'combat/'
INIT = 'src/staging/blk_009a0000_od.cpp'
READER = 'src/staging/blk_00960000_od.cpp'
SHOT = COMBAT + 'projectile_o2_variant_od_oy_noo2_variant.cpp'
HEADER = '#include "fnv_win32_combat_gravity.h"\n'


def combat_gravity(s, path):
    if path == INIT:
        s = block(s, 'extern float DAT_011f1c00;\nfloat HK2NI(float);', 'extern int DAT_011a55b0[2];',
                  '#include "fnv_win32_combat_gravity.inl"\n\n')
        s = block(s, "// Return the current response's voice file path", 'extern Vector3Value g_defaultVec3;', '')
        s = edit(s, 'extern float DAT_011f1c00;\n', '')
        return edit(s, ' * DAT_011f1c00;', ' * FnvCombat::worldGravity;')
    if path == READER:
        s = edit(s, 'extern float _DAT_011f1c00;\n', '')
        return HEADER + edit(s, 'return _DAT_011f1c00;', 'return FnvCombat::worldGravity;')
    if path == SHOT:
        s = block(s, 'class HavokWorldPB\n', 'class WorldObjectPB\n', 'class CellPB;\n\n')
        s = edit(s, 'HavokWorldPB* pkWorld = GetParentCell()->GetWorld();',
                 'bhkWorld* pkWorld = TESObjectCELL_GetbhkWorld(reinterpret_cast<TESObjectCELL*>(GetParentCell()));')
        return HEADER + edit(s, '*(const hkVector4*)pkWorld->GetGravity()', '*FnvCombat::Gravity(pkWorld)')
    if path == COMBAT + 'combatutilities.cpp':
        s = edit(s, 'extern "C" float DAT_011f1c00;\n', '')
        return HEADER + edit(s, 'DAT_011f1c00', 'FnvCombat::worldGravity', 4)
    if path == COMBAT + 'combatutilities_o2_variant_od_oy_noo2_variant.cpp':
        s = edit(s, 'extern float DAT_011f1c00;\n', '')
        return HEADER + edit(s, 'DAT_011f1c00', 'FnvCombat::worldGravity')
    return s
