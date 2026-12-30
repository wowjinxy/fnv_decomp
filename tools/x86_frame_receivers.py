"""Win32 PC frame receivers and their shared actor query providers."""
from x86_doors import AI, SHARED, block, edit
from x86_frame_fov import FRAME, INTERFACE

MENUS = 'src/fallout/interface/menus/'
TICK = 'src/staging/blk_00920000_od.cpp'
ACTOR = AI + 'actor.cpp'
PLAYER = AI + 'playercharacter.cpp'
BASE = SHARED + 'tesactorbasedata.cpp'
KARMA = {
    ACTOR: 'int __cdecl TESActorBaseData_GetAlignmentForKarma(float);',
    PLAYER: 'unsigned int TESActorBaseData_GetAlignmentForKarma(float);',
    MENUS + 'containermenu.cpp': 'unsigned int __cdecl TESActorBaseData_GetAlignmentForKarma(float);',
    MENUS + 'lockpickmenu.cpp': 'int xF47e040(float);',
    MENUS + 'statsmenu.cpp': 'unsigned int __cdecl TESActorBaseData_GetAlignmentForKarma(float);',
    FRAME: 'int __cdecl TESActorBaseData_GetAlignmentForKarma(float);',
    SHARED + 'bgsdehydration.cpp': 'unsigned int GetKarmaLevelFor(float afKarma);',
    SHARED + 'bgsterminal.cpp': 'unsigned int TESActorBaseData_GetAlignmentForKarma(float);',
    SHARED + 'inventorychanges.cpp': 'int __cdecl TESActorBaseData_GetAlignmentForKarma(float a);',
    BASE: 'unsigned int __cdecl TESActorBaseData_GetAlignmentForKarma(float);',
    SHARED + 'tesconditionfunctions.cpp': 'int TESActorBaseData_GetAlignmentForKarma(float);',
    SHARED + 'tesobjectrefr.cpp': 'int FUN_0047e040_fn(float f);',
    'src/staging/blk_008a0000_od.cpp': 'unsigned int __cdecl TESActorBaseData_GetAlignmentForKarma(float f);',
}


def frame_receivers(s, path):
    if path == 'include/PlayerCharacter.h':
        return edit(s, '    void UpdateCameraMode();', '    bool IsVanityMode() const;\n    void UpdateCameraMode();')
    if path in KARMA:
        decl = KARMA[path]
        s = edit(s, decl + '\n', '')
        name = decl.split('(')[0].split()[-1]
        prefix = {ACTOR: 'KillSupport::', MENUS + 'containermenu.cpp': 'fnv_0075e0b0::'}.get(path, '')
        if path == BASE:
            s = edit(s, 'namespace fnv_0047e040 {', '')
            s = edit(s, '}  // namespace fnv_0047e040', '')
            s = edit(s, 'int TESActorBaseData_GetAlignmentForKarma(float afKarma)',
                     'int TESActorBaseData::GetAlignmentForKarma(float afKarma)')
        s = edit(s, prefix + name + '(', '::TESActorBaseData::GetAlignmentForKarma(', 2 if path == BASE else 1)
        s = '#include "TESActorBaseData.h"\n' + s
    if path == 'include/TESActorBaseData.h':
        return edit(s, '    void ModKarma(float value);',
                    '    static int GetAlignmentForKarma(float karma);\n    void ModKarma(float value);')
    if path == PLAYER:
        s = edit(s, 'extern bool DAT_011a3b31, DAT_011e07c1, DAT_011e07b8;',
                 'extern bool DAT_011a3b31, DAT_011e07c1;')
        s = edit(s, 'extern bool DAT_011e07b8, DAT_011e07b9, DAT_011e07c2;',
                 'extern bool DAT_011e07b9, DAT_011e07c2;')
        s = edit(s, 'extern bool DAT_011e07b8;\n', '', 3)
        s = edit(s, 'extern bool xFirstPerson;\n', '')
        s = edit(s, 'if (xFirstPerson)', 'if (DAT_011e07b8)')
        s = block(s, 'struct FUN_00950090_Class\n', '// @fnv 0x00950090', '')
        s = edit(s, 'char FUN_00950090_Class::PlayerCharacter_IsVanityMode()',
                 'bool PlayerCharacter::IsVanityMode() const')
        return 'bool DAT_011e07b8 = false; // vanity mode, zero-filled PC data\n' + s
    if path == ACTOR:
        return 'extern bool DAT_011e07b8;\n' + edit(s, 'extern bool DAT_011e07b8;\n', '')
    if path == AI + 'playercharacter_gf_variant.cpp':
        return edit(s, 'extern unsigned char DAT_011e07b8;', 'extern bool DAT_011e07b8;')
    if path == 'src/staging/blk_00940000_od.cpp':
        return edit(s, 'extern unsigned char DAT_011e07b8, DAT_011a3b31;',
                    'extern bool DAT_011e07b8;\nextern unsigned char DAT_011a3b31;')
    if path in (INTERFACE, TICK):
        s = edit(s, '    bool PlayerCharacter_IsVanityMode();\n', '')
        if path == INTERFACE:
            return edit(s, 'g_thePlayer->PlayerCharacter_IsVanityMode()',
                        'reinterpret_cast<const ::PlayerCharacter*>(g_thePlayer)->IsVanityMode()')
        return '#include "PlayerCharacter.h"\n' + edit(
            s, 'PlayerCharacter_IsVanityMode()', 'reinterpret_cast<const ::PlayerCharacter*>(this)->IsVanityMode()', 2)
    if path == FRAME:
        return frame(s)
    return s


def frame(s):
    s = edit(s, '    bool PlayerCharacter_IsVanityMode();\n', '', 2)
    s = edit(s, 'DAT_011dea3c->PlayerCharacter_IsVanityMode()', '::_g_thePlayer->IsVanityMode()', 2)
    a = s.index('namespace FrameUpdate {')
    b = s.index('namespace fnv_008707c0 {', a)
    f = s[a:b]
    f = block(f, 'struct Values\n', 'struct Service\n', '')
    f = block(f, '    virtual void* Position();', '    void SteamAPI_RunCallbacks_();', '')
    f = edit(f, '    void* FUN_008d6f30();\n', '')
    f = edit(f, 'extern Service* DAT_011dea3c;\n', '')
    f = edit(f, 'extern Service* DAT_011dea10;\n', '')
    f = edit(f, 'DAT_011dea10->TES_', 'reinterpret_cast<Service*>(::g_TES)->TES_', 3)
    f = edit(f, 'DAT_011dea3c &&', '::_g_thePlayer &&')
    f = edit(f, 'DAT_011dea3c->FUN_008d6f30(), DAT_011dea3c->Position()',
             '::_g_thePlayer->pParentCell, static_cast<const ::TESObjectREFR*>(::_g_thePlayer)->GetPos()')
    f = edit(f, '(float)DAT_011dea3c->values.Get(23)',
             '\n        static_cast<float>(static_cast<::ActorValueOwner*>(::_g_thePlayer)->GetActorValue('
             'ActorValue::ActorValue__Index_KARMA))')
    # PC 524C90 borrows the world camera; 450B80(0) is a different scene node.
    # Keep the remaining unported callee views local to their own calls.
    f = edit(f, 'Service* __cdecl Main_WorldRootCamera();\n', '')
    f = edit(f, 'Service* __cdecl FUN_00450b80(int);\n', '')
    f = edit(f, 'BSTreeManager_Update(Main_WorldRootCamera(),',
             'BSTreeManager_Update(reinterpret_cast<Service*>(FnvStartup::WorldScene()->GetCamera()),')
    f = edit(f, 'FUN_00450b80(0)->FUN_00b5ac90(',
             'reinterpret_cast<Service*>(::NiAdditionalGeometryData::GetShadowSceneNodeForIndex(0))->FUN_00b5ac90(')
    return '#include "ActorValue.h"\n' + s[:a] + f + s[b:]
