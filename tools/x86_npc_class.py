"""Win32 NPC class reads (00502430), distinct from the live Actor wrapper."""
import re

from x86_doors import AI, SHARED, block, edit


def npc_methods(text):
    text = edit(text, 'TESActorBase::GetClass()', 'TESNPC::GetClass()', 6)
    anchor = '// Stores param at offset 0x130 of this and calls the virtual function at vtable offset 0x48 with 0x400.'
    text = edit(text, anchor, '''static_assert(offsetof(TESNPC, m_pClass) == 0x130, "NPC class slot");
// @fnv 0x00502430
TESClass* TESNPC::GetClass()
{
    return m_pClass;
}

''' + anchor)
    text = edit(text, '    ((void(__thiscall*)(void*, int)) * (int**)(*(int*)this + 0x48))(this, 0x400);',
                '    MarkAsModified(0x400);')
    # 00604BA0 receives a subobject. The default source is a local TESNPC;
    # the destination in the template path is the enclosing NPC.
    text = edit(text, '    int FUN_00502430();\n', '')
    text = edit(text, '    void SetClass(int);\n', '')
    text = edit(text, 'source9->SetClass(*DAT_011c3f2c->FUN_006130e0()->FUN_006815c0());',
                'reinterpret_cast<TESNPC*>(source9)->SetClass(reinterpret_cast<TESClass*>('
                '*DAT_011c3f2c->FUN_006130e0()->FUN_006815c0()));')
    return edit(text, '''reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))
                    ->SetClass(source9->FUN_00502430());''',
                '''static_assert(sizeof(CopyPrefix) == 0x30, "NPC template adjustment");
                reinterpret_cast<TESNPC*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))
                    ->SetClass(reinterpret_cast<TESNPC*>(source9)->GetClass());''')


def conditions(text):
    text = edit(text, 'extern bool __cdecl Script_GetIsClassConditionFunction(PlayerCharacter* reference, '
                'void* arg1, void* arg2, double& result);', '')
    text = edit(text, 'return Script_GetIsClassConditionFunction(g_thePlayer,',
                'return fnv_0059f180::Script_GetIsClassConditionFunction(g_thePlayer,')
    text = edit(text, '''if (_FNV_GetFormType(reinterpret_cast<void*>(reinterpret_cast<TESObject*>(apRefObject)->GetNext())) == 0x2a)
            pnpc = reinterpret_cast<TESNPC*>(reinterpret_cast<TESObject*>(apRefObject)->GetNext());''',
                '''if (apRefObject->GetObjectReference()->TESForm::GetFormType() == 0x2a)
            pnpc = static_cast<TESNPC*>(apRefObject->GetObjectReference());''')
    text = edit(text, 'if (_FNV_GetFormType(apParam1) == 7)\n            pclass =',
                'if (static_cast<TESForm*>(apParam1)->GetFormType() == 7)\n            pclass =')
    text = edit(text, 'pnpc->TESActorBase::GetClass() == pclass', 'pnpc->GetClass() == pclass')
    text = block(text, 'struct ActorOps\n', 'extern __declspec(thread) bool tls_conditionEcho;', '')
    return edit(text, '''TESForm* actorBase = 0;
        if (((TESForm*)((TESObjectREFR*)apRefObject)->BGSSaveFormBuffer_GetForm())->FUN_00401170() == 42)
            actorBase = ((TESObjectREFR*)apRefObject)->BGSSaveFormBuffer_GetForm();
        if (actorBase)
        {
            if (((ActorOps*)actorBase)->FUN_00502430() &&
                ((ClassOps*)((ActorOps*)actorBase)->FUN_00502430())->FUN_005f6e60())''',
                '''TESNPC* actorBase = nullptr;
        if (apRefObject->GetObjectReference()->TESForm::GetFormType() == 42)
            actorBase = static_cast<TESNPC*>(apRefObject->GetObjectReference());
        if (actorBase)
        {
            if (actorBase->GetClass() && actorBase->GetClass()->IsGuard())''')


def player_save_map(text, size_only):
    # 009383D3 constructs the map at +854h. The 0108B474 RTTI is
    # NiTMap<unsigned int, unsigned char>, not the form or Havok getter.
    old = 'FUN_0084e3a0_shell' if size_only else 'SaveMap'
    text = block(text, 'struct ' + old + '\n', 'struct ' + (
        'FUN_00609c70_shell' if size_only else 'SaveSubobject') + '\n', '')
    text = edit(text, f'    {old} unk854;\n' + '''    unsigned int unk858;
    unsigned int unk85c;
    unsigned int unk860;''', '    FnvPlayerSaveMap unk854;')
    text = edit(text, 'unk854.GetHavokWorldObjectCountInSceneGraph_0084e3a0()',
                'unk854.m_kItemCount.m_uiCount')
    owner = 'This954' if size_only else 'PlayerSave'
    anchor = ('unsigned short This954::PlayerCharacter_GetSaveSize(int aiFlags)' if size_only
              else 'void PlayerSave::PlayerCharacter_SaveGame(unsigned int aiFlags)')
    text = edit(text, anchor, f'static_assert(offsetof({owner}, unk854) == 0x854);\n' + anchor)
    if size_only:
        # The load view maps the whole 0x24-byte span to one opaque
        # object. Only the first 16 bytes belong to the map.
        text = block(text, 'class SaveSub854\n', 'class SaveSub878\n', '')
        text = edit(text, '    SaveSub854 sub854;', '''    FnvPlayerSaveMap sub854;
    unsigned char unknown864[0x14];''')
        text = edit(text, 'sub854.Clear();', 'sub854.RemoveAll();')
        text = edit(text, 'TESForm* form854;', 'unsigned int form854;')
        text = edit(text, 'sub854.Add(form854, value854);', 'sub854.SetAt(form854, value854);')
        anchor = 'void PlayerLoadStateQ::PlayerCharacter_LoadGame(unsigned int aiFlags, unsigned int aiCurrentFlags)'
        text = edit(text, anchor, '''static_assert(offsetof(PlayerLoadStateQ, sub854) == 0x854);
static_assert(offsetof(PlayerLoadStateQ, sub878) == 0x878);
''' + anchor)
        text = '#include "NiTMapStorage.inl"\n' + text
    else:
        text = edit(text, 'unk854.GetNextEntry(', 'unk854.GetNext(')
        text = edit(text, '    unsigned int GetHavokWorldObjectCountInSceneGraph_0084e3a0();\n', '')
        # 00955620: the remaining 23 receivers are forms, including the
        # two raw list IDs. Do not change the map or other +0Ch getters.
        for name in ('(*entries2->FUN_006815c0())', 'unk208', 'g_011e0784', 'reinterpret_cast<FormRecord*>(spell)',
                     'unk760', 'unk6f0', 'unk73c', '((FormRecord*)unk758)', 'unk7ac', 'unk638', 'g_011e078c',
                     'unk604', 'world', 'item63', 'unk760->FUN_0059bb30()', 'item73', 'unk6b8', 'topic',
                     'questForm', 'objectiveQuest', 'actorClass5', 'unk740'):
            receiver = {'reinterpret_cast<FormRecord*>(spell)': 'spell', '((FormRecord*)unk758)': 'unk758'}.get(name, name)
            text = edit(text, name + '->GetHavokWorldObjectCountInSceneGraph_0084e3a0()',
                        f'reinterpret_cast<::TESForm*>({receiver})->GetFormID()', 2 if name.startswith('(*') else 1)
    return '#include "fnv_player_save_map.h"\n' + text


def player_versions(text, path):
    if path == SHARED + 'tessaveloadgame.cpp':
        text = block(text, 'struct FUN_008df040_cls\n', '// @fnv 0x00862110',
                     'extern TESSaveLoadGame* g_TESSaveLoadGame;\n\n')
        text = edit(text, 'bool FUN_00862110_cls::TESSaveLoadGame_UseSaveGameBlocks()',
                    'bool TESSaveLoadGame::TESSaveLoadGame_UseSaveGameBlocks()')
        # 0085A520 also used the private singleton declaration. All six
        # transfers target the raw 008579B0 writer, not ID remapping.
        text = edit(text, '((SaveStream85A520*)::DAT_011de45c)->TESSaveLoadGame_SaveGameDataOLD(',
                    '::g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(', 6)
        for test in ('>= 0x1f', '< 0x5a'):
            text = edit(text, 'DAT_011de45c->FUN_008df040() ' + test,
                        'g_TESSaveLoadGame->GetCurrentVersion() ' + test)
        return text
    text = edit(text, 'extern Save451* g_TESSaveLoadGame;', 'extern TESSaveLoadGame* g_TESSaveLoadGame;')
    version = '::g_TESSaveLoadGame->GetCurrentVersion()'
    blocks = '::g_TESSaveLoadGame->TESSaveLoadGame_UseSaveGameBlocks()'
    if path == AI + 'playercharacter.cpp':
        # Preserve the unrelated Save451 call and its method name.
        text = edit(text, 'g_TESSaveLoadGame->FUN_0047c850()',
                    'reinterpret_cast<Save451*>(g_TESSaveLoadGame)->FUN_0047c850()')
        text = edit(text, 'reinterpret_cast<SaveVersion*>(g_TESSaveLoadGame)->FUN_008df040()', version, 4)
        text = edit(text, 'DAT_011de45c->FUN_008df040()', version, 25)
        text = edit(text, '((SaveLoadGame*)DAT_011de45c)->GetVersion()', version, 40)
        text = edit(text, 'DAT_011de45c->TESSaveLoadGame_UseSaveGameBlocks()', blocks, 2)
        text = edit(text, '((SaveLoadGame*)DAT_011de45c)->IsLoading()', blocks, 4)
        # Both 004FD3E0 calls also use this receiver (00954DDB, 0095558B).
        text = edit(text, 'TESWorldSpace* p3;', 'void* p3;')
        text = edit(text, 'TESWorldSpace* cls1;', 'void* cls1;')
        text = edit(text, '((TES*)DAT_011de45c)->GetHitSound()',
                    '::g_TESSaveLoadGame->GetSavingFormHeader()', 2)
        return edit(text, 'extern TESSaveLoadGame* DAT_011de45c;', '')
    stream = 'reinterpret_cast<SaveStream*>(g_TESSaveLoadGame)->'
    text = edit(text, stream + 'FUN_008df040()', version, 25)
    return '#include "../../../include/TESSaveLoadGame.h"\n' + edit(
        text, stream + 'TESSaveLoadGame_UseSaveGameBlocks()', blocks, 4)


def port_npc_class(text, path):
    if path in (SHARED + 'tessaveloadgame.cpp', AI + 'playercharacter.cpp', AI + 'playercharacter_rtti2_variant.cpp'):
        text = player_versions(text, path)
    if path == SHARED + 'tesform.cpp':
        text = edit(text, 'unsigned char TESSaveLoadGame::GetCurrentVersion()',
                    'static_assert(offsetof(TESSaveLoadGame, m_cCurrentVersion) == 0x80);\n'
                    'unsigned char TESSaveLoadGame::GetCurrentVersion()')
    if path == 'include/TESClass.h':
        return edit(text, '    bool IsGuard();', '''    unsigned short LegacyClassSize() const;
    void SaveLegacyClass();
    void LoadLegacyClass();
    bool IsGuard();''')
    if path == SHARED + 'tesclass.cpp':
        return text + '''
#include <cstddef>
static_assert(sizeof(TESClass) == 0x60 && sizeof(TESClassData) == 0x1c);
static_assert(offsetof(TESClass, data) == 0x44);
static_assert(offsetof(TESClass, m_kName) == 0x1c);
static_assert(offsetof(TESClass, FullNameComponent) == 0x30);
#include "fnv_class_save.inl"
'''
    # Supersede the three detached views with the typed TESClass members.
    if path == SHARED + 'tesobject.cpp':
        return block(text, 'struct FNStub\n', 'struct FUN_0050ece0_class', '')
    if path == 'src/staging/blk_005e0000_od.cpp':
        text = block(text, 'struct FNStub\n', 'struct FUN_005e0950\n', '')
        end = 'alternateName.SetFullName(szAlternateName);\n    }\n}'
        return edit(block(text, 'struct SaveManager\n', end, ''), end, '')
    if path == SHARED + 'tesform.cpp':
        return '#include "fnv_form_lookup.h"\n' + text
    numeric = {
        AI + 'alarmpackage.cpp': ('__cdecl ', '', 2),
        AI + 'middlelowprocess.cpp': ('', '', 1),
        SHARED + 'packagedatadialogue.cpp': ('__cdecl ', ' formID', 1),
        SHARED + 'tesdatahandler.cpp': ('', '', 1),
        SHARED + 'tesobjectacti.cpp': ('', ' formID', 5),
    }
    if path in numeric:
        convention, param, count = numeric[path]
        text = edit(text, f'TESForm* {convention}_GetFormByNumericID(unsigned int{param});', '')
        text, changed = re.subn(r'\b_GetFormByNumericID\(', '::TESForm_GetFormByNumericID(', text)
        if changed != count:
            raise ValueError(f'{path}: expected {count} numeric form reads, found {changed}')
        return '#include "fnv_form_lookup.h"\n' + text
    if path == SHARED + 'tesnpc.cpp':
        return npc_methods(text)
    if path == SHARED + 'tesconditionfunctions.cpp':
        return '#include "fnv_npc_class.h"\n' + conditions(text)
    if path == SHARED + 'tesscriptfunctions.cpp':
        text = edit(text, 'bool __cdecl Script_GetIsClassConditionFunction(PlayerCharacter*, void*, void*, double&);', '', 2)
        text = edit(text, 'return Script_GetIsClassConditionFunction((PlayerCharacter*)thisObject,',
                    'return fnv_0059f180::Script_GetIsClassConditionFunction(thisObject,')
        return '#include "fnv_npc_class.h"\n' + edit(text, 'fnv_005c7a30::Script_GetIsClassConditionFunction(',
                                                   'fnv_0059f180::Script_GetIsClassConditionFunction(')
    if path == SHARED + 'doorlock.cpp':
        return '#include "../../include/TESNPC.h"\n' + edit(
            text, 'data.pClass = data.m_pActorBaseFormItem->GetClass();',
            'data.pClass = static_cast<TESNPC*>(data.m_pActorBaseFormItem)->GetClass();')
    if path == SHARED + 'tesscriptfunctions_rtti2_variant.cpp':
        return edit(text, 'npc4->TESActorBase::GetClass()', 'npc4->GetClass()')
    if path not in (AI + 'playercharacter.cpp', AI + 'playercharacter_rtti2_variant.cpp'):
        return text
    text = player_save_map(text, path == AI + 'playercharacter.cpp')
    text = '#include "../../../include/Actor.h"\n#include "../../../include/TESNPC.h"\n' + text
    base = 'static_cast<::TESNPC*>(reinterpret_cast<::Actor*>(this)->GetActorBase())'
    if path == AI + 'playercharacter.cpp':
        text = '#include "fnv_form_lookup.h"\n' + text
        text = edit(text, '((FUN_005f6ed0_shell*)name)->GetSizeWithFullNames()', 'name->LegacyClassSize()')
        text = edit(text, 'LoadSavedPlayerClass(owned);', 'owned->LoadLegacyClass();')
        text = edit(text, 'TESForm* LookupFormByID(unsigned int formID);  // 0x4839c0', '')
        text = edit(text, 'LookupFormByID(', '::TESForm_GetFormByNumericID(', 17)
        text = edit(text, 'q = DAT_011c3f2c->GetTESClassByID(*(int*)::FnvGame::Value_011d0a9c.Int());',
                    'q = reinterpret_cast<::TESDataHandler*>(DAT_011c3f2c)->GetClass(*::FnvGame::Value_011d0a9c.Int());')
        text = edit(text, 'TESForm* current5 = ((SaveFormTable*)DAT_011c3f2c)->Find(*::FnvGame::Value_011d0a9c.Int());',
                    'TESClass* current5 = reinterpret_cast<::TESDataHandler*>(DAT_011c3f2c)->GetClass(*::FnvGame::Value_011d0a9c.Int());')
        text = edit(text, 'BGSProjectile* p1;', '::TESNPC* p1;')
        text = edit(text, 'p1 = (BGSProjectile*)((Projectile*)this)->GetProjectileBase();', f'p1 = {base};')
        text = edit(text, 'name = ((TESActorBase*)p1)->GetClass();', 'name = p1->GetClass();')
        text = edit(text, 'SaveFormOwner* owner = GetOwner();', f'::TESNPC* owner = {base};')
        return edit(text, 'owner->Add(owned);', 'owner->SetClass(owned);')
    text = '#include "../../../include/TESDataHandler.h"\n' + text
    text = edit(text, 'actorClass5->TESClass_SaveGameTES();',
                'reinterpret_cast<::TESClass*>(actorClass5)->SaveLegacyClass();')
    text = edit(text, 'reinterpret_cast<DataLookup*>(g_dataHandler)->GetTESClassByID(*::FnvGame::Value_011d0a9c.Int())',
                'reinterpret_cast<FormRecord*>(reinterpret_cast<::TESDataHandler*>(g_dataHandler)->'
                'GetClass(*::FnvGame::Value_011d0a9c.Int()))')
    text = edit(text, 'FormRecord* actorBase = FUN_004181e0();', f'::TESNPC* actorBase = {base};')
    return edit(text, 'FormRecord* actorClass5 = actorBase->FUN_00502430();',
                'FormRecord* actorClass5 = reinterpret_cast<FormRecord*>(actorBase->GetClass());')
