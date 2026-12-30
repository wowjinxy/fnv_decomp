"""Win32 player placement and reset use the same player and process list."""
from x86_doors import block, edit


def player_reset(text, path):
    if path == 'src/fallout/ai/playercharacter.cpp':
        # 00950BB0 takes an explicit view, unlike 00950BE0 which
        # chooses the current one. Neither read acquires a reference.
        return block(text, 'struct FUN_00950bb0_shell : P09H',
                     'bool __fastcall PlayerCharacter_IsActually3rdPerson(bool*);', '''
static_assert(offsetof(PlayerCharacter, firstPersonNode) == 0x694);
// @fnv 0x00950bb0
NiNode* PlayerCharacter::GetNode(bool firstPerson)
{
    if (firstPerson)
        return firstPersonNode.m_pObject;
    return static_cast<NiNode*>(TESObjectREFR::Get3D());
}

''')
    if path != 'src/fallout/misc/main.cpp':
        return text
    text = edit(text, 'namespace fnv_00877260 {\n', '''extern PlayerCharacter* _g_thePlayer; // 011DEA3C
static_assert(offsetof(PlayerCharacter, pParentCell) == 0x40);
static_assert(offsetof(PlayerCharacter, unk77C) == 0x77C);
static_assert(offsetof(NiAVObject, m_pkParent) == 0x18);
namespace fnv_00877260 {
''')
    text = edit(text, 'extern PlayerVT* _g_thePlayer;\n', '')
    # Retain the local virtual slots +2C4 and +2A8, but don't take a
    # snapshot of the player across the placement and scene callbacks.
    start = text.index('// @fnv 0x00877260\n')
    end = text.index('}  // namespace fnv_00877260', start)
    place = edit(text[start:end], '_g_thePlayer->', 'reinterpret_cast<PlayerVT*>(_g_thePlayer)->', 2)
    place = edit(place, '_g_thePlayer', '::_g_thePlayer', 7)
    place = edit(place, '((PC_00605d70*)::_g_thePlayer)->GetNode(false)',
                 '::_g_thePlayer->GetNode(false)', 2)
    text = text[:start] + place + text[end:]
    text = edit(text, 'struct PC_00605d70\n{\n    NiNode* GetNode(bool);\n};\nusing ::NiAdditionalGeometryData;',
                'using ::NiAdditionalGeometryData;')
    start = text.index('namespace fnv_008774a0 {')
    end = text.index('}  // namespace fnv_008774a0', start)
    reset = text[start:end]
    reset = block(reset, 'struct FUN_00970d50_lists\n', 'struct FUN_004614e0_dh\n', '')
    reset = edit(reset, '((FUN_00970d50_lists*)&DAT_011e0e80)->ProcessLists_InitPackageLocations();',
                 '::FnvAI::InitPackageLocations();')
    reset = edit(reset, 'extern FUN_008774a0_player* DAT_011dea3c;\n', '')
    reset = edit(reset, '    void PlayerCharacter_StopHeartbeatSound();\n', '')
    reset = edit(reset, '    FUN_0054ca90_cell* FUN_008d6f30();\n', '')
    reset = edit(reset, 'DAT_011dea3c->PlayerCharacter_StopHeartbeatSound();',
                 '::PlayerCharacter_StopHeartbeatSound(reinterpret_cast<::BSSoundHandle*>(::_g_thePlayer));')
    reset = edit(reset, '''if (DAT_011dea3c->FUN_008d6f30())
        DAT_011dea3c->FUN_008d6f30()->TESObjectCELL_RemoveReference(DAT_011dea3c);''',
                 '''if (::_g_thePlayer->pParentCell)
        reinterpret_cast<FUN_0054ca90_cell*>(::_g_thePlayer->pParentCell)
            ->TESObjectCELL_RemoveReference(::_g_thePlayer);''')
    reset = edit(reset, '    FUN_008774a0_node* PlayerCharacter_Get3D_00950bb0(bool abFirstPerson);\n', '')
    for view in ('true', 'false'):
        reset = edit(reset, f'DAT_011dea3c->PlayerCharacter_Get3D_00950bb0({view})',
                     f'reinterpret_cast<FUN_008774a0_node*>(::_g_thePlayer->GetNode({view}))')
    reset = edit(reset, 'DAT_011dea3c->', 'reinterpret_cast<FUN_008774a0_player*>(::_g_thePlayer)->')
    reset = edit(reset, '    FUN_009611e0_ctrl* NiAVObject_GetParent();\n', '')
    reset = edit(reset, '''if (pRoot && pRoot->NiAVObject_GetParent())
        pRoot->NiAVObject_GetParent()->v058(pNode);''',
                 '''if (pRoot && reinterpret_cast<::NiAVObject*>(pRoot)->m_pkParent)
        reinterpret_cast<FUN_009611e0_ctrl*>(reinterpret_cast<::NiAVObject*>(pRoot)->m_pkParent)
            ->v058(pNode);''', 2)
    return text[:start] + reset + text[end:]
