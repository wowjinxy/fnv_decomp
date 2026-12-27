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


def port_npc_class(text, path):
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
