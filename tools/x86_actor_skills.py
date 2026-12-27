"""PC actor skill and condition providers; no dependence on retail memory."""
from x86_doors import AI, SHARED, block, edit

HEADER = '#include "fnv_actor_skills.h"\n'


def guard_queries(text, path):
    # 00884350 reads the class of a *live actor*. Do not use this
    # conversion for the 00502430 NPC record reads in script/door code.
    prefix = '../../../include/' if path.startswith(AI) else '../../include/'
    includes = f'#include "{prefix}TESClass.h"\n'
    if path == AI + 'highprocess.cpp':
        text = edit(text, 'struct ResponseActorType\n{\n    bool FUN_005f6e60();\n};\n', '')
        text = edit(text, '((ResponseActorType*)apActor->Actor_GetClass())->FUN_005f6e60()',
                    'static_cast<::TESClass*>(apActor->Actor_GetClass())->IsGuard()')
    elif path == AI + 'middlehighprocess.cpp':
        text = edit(text, 'struct ClassInfo\n{\n    bool Guard();\n};\n', '')
        text = edit(text, '    ClassInfo* Class();\n', '')
        text = edit(text, 'apActor->Class()->Guard()',
                    'static_cast<::TESClass*>(reinterpret_cast<::Actor*>(apActor)->Actor_GetClass())->IsGuard()')
    elif path == SHARED + 'package_rtti_variant.cpp':
        includes += f'#include "{prefix}Actor.h"\n'
        text = edit(text, 'struct Cls\n{\n    bool IsGuard();\n};\n', '')
        text = edit(text, '    Cls* GetClass();\n', '')
        text = edit(text, 'apCrime && GetClass()->IsGuard()',
                    'apCrime && static_cast<::TESClass*>(reinterpret_cast<::Actor*>(this)->Actor_GetClass())->IsGuard()')
    elif path == SHARED + 'tesobjectrefr.cpp':
        text = edit(text, '    InitBase* Actor_GetClass();\n', '')
        text = edit(text, 'InitBase* npc = actor103->Actor_GetClass();',
                    'auto* actorClass = static_cast<::TESClass*>(reinterpret_cast<::Actor*>(actor103)->Actor_GetClass());')
        text = edit(text, 'if (npc)\n                flag = npc->FUN_00440da0();',
                    'if (actorClass)\n                flag = actorClass->IsGuard();')
    else:
        return text
    return includes + text


def port_actor_skills(text, path):
    text = guard_queries(text, path)
    if path == AI + 'lowprocess.cpp':
        return edit(text, '((PC7d*)apActor)->GetClass()->IsGuard()',
                    'static_cast<::TESClass*>(apActor->Actor_GetClass())->IsGuard()')
    if path == SHARED + 'tesaiform.cpp':
        return HEADER + edit(text, 'bool __cdecl ActorValue_IsSkill(int index)',
                             'bool __cdecl ActorValue::IsSkill(ActorValue::Index index)')
    # At each of these six sites the PC pushes an index, calls 00884350
    # on the player, then calls the read-only TESClass check at 005A5F40.
    menus = 'src/fallout/interface/menus/'
    tag_sites = {
        menus + 'chargenmenu.cpp': (
            ('g_thePlayer', 'GetClass()->IsTagSkill(aeIndex)', 'aeIndex'),
            ('g_thePlayer', 'GetClass()->IsTagSkill(skill)', 'skill'),
            ('g_skMgr_11dea3c', 'Actor_GetClass()->FUN_005a5f40(pItemData)',
             'static_cast<ActorValue::Index>(reinterpret_cast<int>(pItemData))')),
        menus + 'levelupmenu.cpp': (
            ('g_11dea3c', 'fn_884350()->fn_5a5f40(avTmp)', 'static_cast<ActorValue::Index>(avTmp)'),),
        SHARED + 'tesconditionfunctions.cpp': (
            ('reinterpret_cast<PC7d*>(g_thePlayer)', 'GetClass()->IsTagSkill(skill)', 'skill'),),
        SHARED + 'tesscriptfunctions.cpp': (
            ('_g_thePlayer', 'GetClass()->IsTagSkill(skill)', 'skill'),),
    }
    if path in tag_sites:
        if path == menus + 'chargenmenu.cpp':
            text = '#include "../../../../include/ActorValue.h"\n' + text
            text = block(text, 'struct Proxy_884350\n', 'extern int DAT_011dea3c;', '')
            text = edit(text, 'g_thePlayer->GetClass()->SetClassSkillAtIndex(',
                        'static_cast<::TESClass*>(reinterpret_cast<::Actor*>(g_thePlayer)->'
                        'Actor_GetClass())->SetClassSkillAtIndex(')
            # 00753800 discards the getter result before testing the four-slot
            # limit. The index and -1 are arguments of 005F6E80, not 00884350.
            text = edit(text, '((Proxy_884350*)DAT_011dea3c)->Actor_GetClass()',
                        'reinterpret_cast<::Actor*>(DAT_011dea3c)->Actor_GetClass()')
            text = edit(text, '((Proxy_5f6e80*)((Proxy_884350b*)DAT_011dea3c)->'
                        'Actor_GetClass(i, -1))->FUN_005f6e80();',
                        'static_cast<::TESClass*>(reinterpret_cast<::Actor*>(DAT_011dea3c)->'
                        'Actor_GetClass())->SetClassSkillAtIndex(i, ActorValue::ActorValue__Index_VALUE_NONE);')
        if path == SHARED + 'tesscriptfunctions.cpp':
            text = block(text, 'class TagSkillClassAccess\n', 'extern void* DAT_011dea3c;', '')
            text = edit(text, '((TagSkillPlayerAccess*)DAT_011dea3c)->Actor_GetClass()->'
                        'FUN_005f6e80(itagindex, eskill);',
                        'static_cast<::TESClass*>(static_cast<::Actor*>(DAT_011dea3c)->'
                        'Actor_GetClass())->SetClassSkillAtIndex(itagindex, eskill);')
            text = edit(text, 'extern bool __cdecl ActorValueIsSkill(ActorValue::Index);', '')
            text = edit(text, 'ActorValueIsSkill(skill)', 'ActorValue::IsSkill(skill)')
        for receiver, call, arg in tag_sites[path]:
            player = 'g_thePlayer' if receiver.startswith('reinterpret_cast') else receiver
            text = edit(text, f'{receiver}->{call}',
                        f'static_cast<const ::TESClass*>(reinterpret_cast<::Actor*>({player})->'
                        f'Actor_GetClass())->IsTagSkill({arg})')
        if path.startswith(menus):
            text = '#include "../../../../include/Actor.h"\n#include "../../../../include/TESClass.h"\n' + text
        return HEADER + text
    if path == SHARED + 'tesnpc.cpp':
        text = edit(text, 'void GetSkillAttributeAndBase(ActorValue::Index, int*, float*);', '')
        return HEADER + edit(text, 'm_pClass->IsTagSkill(',
                             'static_cast<const TESClass*>(m_pClass)->IsTagSkill(', 2)
    if path == SHARED + 'actorvalue.cpp':
        return HEADER + text
    if path == AI + 'actor_magic.cpp':
        text = edit(text, 'fnv_0093ad60::ActorValue_IsSkill(aiWhich)',
                    'ActorValue::IsSkill(static_cast<ActorValue::Index>(aiWhich))')
        text = edit(text, 'fnv_0093ad60::AiFormulas_AVDeriveSkill(', '::AiFormulas_AVDeriveSkill(')
        return HEADER + edit(text, 'fnv_0093ad60::FUN_0066f190(aiWhich, fResult)',
                             'ActorValue::ClampValue(static_cast<ActorValue::Index>(aiWhich), fResult)')
    if path == 'src/fallout/interface/menus/statsmenu.cpp':
        return HEADER + edit(text, 'float __cdecl AiFormulas_AVDeriveSkill(void*, int, bool);', '')
    if path == AI + 'actor.cpp':
        text = block(text, 'namespace fnv_00884350 {', '}  // namespace fnv_00884350',
                     '''// @fnv 0x00884350
// 007AF430 and 00502430 are field reads, not TESObject list traversal.
static_assert(offsetof(TESObjectREFR, data) + offsetof(PlacedObjectInfo, m_pPlacedObject) == 0x20, "base");
static_assert(offsetof(TESNPC, m_pClass) == 0x130, "character class");
void* Actor::Actor_GetClass()
{
    if (!IsCharacter())
        return nullptr;
    const auto* npc = static_cast<const TESNPC*>(data.m_pPlacedObject);
    return npc ? npc->m_pClass : nullptr;
}
''')
        text = edit(text, '}  // namespace fnv_00884350', '')
        text = edit(text, 'Actor_ConditionModifiedCallback(apOwner, aiAV, afOld, afDelta, apAttacker);',
                    'Actor::UpdateActorConditionValue(reinterpret_cast<ActorValueOwner*>(apOwner), '
                    'static_cast<ActorValue::Index>(aiAV), afOld, afDelta, '
                    'reinterpret_cast<ActorValueOwner*>(apAttacker));')
        return edit(text, 'void __cdecl Actor_ConditionModifiedCallback(ActorValueOwner* apActor, int aiWhich,',
                    'void __cdecl Actor::UpdateActorConditionValue(ActorValueOwner* apActor, ActorValue::Index aiWhich,')
    if path == SHARED + 'aiformulas.cpp':
        text = edit(text, 'bool __cdecl ActorValue_IsSkill(int);', '')
        text = edit(text, 'ActorValue_IsSkill(aiWhich)',
                    'ActorValue::IsSkill(static_cast<ActorValue::Index>(aiWhich))')
        text = edit(text, 'extern int DAT_0119b144[];', '')
        text = edit(text, 'extern SettingT_GameSettingCollection_* DAT_0119b17c[];', '')
        text = edit(text, 'void __cdecl GetSkillAttributeAndBase(int aiSkill, int* aiPrimaryAttribute, float* afBase);', '')
        text = block(text, 'void __cdecl GetSkillAttributeAndBase(int aiSkill,', '\n}', '''void __cdecl GetSkillAttributeAndBase(ActorValue::Index skill, int* attribute, float* base)
{
    // PC indexes from 0119B144 / 0119B17C with skill IDs 32..45.
    // The first actual entries are at 0119B1C4 / 0119B1FC.
    using namespace FnvGame;
    static constexpr int attributes[] = {8, 7, 6, 6, 6, 9, 5, 9, 9, 10, 10, 8, 7, 7};
    static decltype(&Float315) const settings[] = {
        &Float315, &Float1539, &Float1540, &Float316, &Float317, &Float318, &Float319,
        &Float320, &Float321, &Float322, &Float323, &Float324, &Float1541, &Float325
    };
    static_assert(sizeof(attributes) / sizeof(*attributes) == ActorValue::ActorValue__Index_SKILL_COUNT);
    static_assert(sizeof(settings) / sizeof(*settings) == ActorValue::ActorValue__Index_SKILL_COUNT);
    const int slot = skill - ActorValue::ActorValue__Index_SKILL_START;
    *attribute = attributes[slot];
    *base = *settings[slot]->Float();''')
        text = edit(text, 'GetSkillAttributeAndBase(aiWhich,',
                    'GetSkillAttributeAndBase(static_cast<ActorValue::Index>(aiWhich),')
        text = HEADER + edit(text, 'float AiFormulas_AVDeriveBodyPartCondition()',
                             'float AiFormulas_AVDeriveBodyPartCondition(ActorValueOwner*, ActorValue::Index)')
        text = edit(text, 'float __cdecl callback4C(void* arg2, int arg3)',
                    'float __cdecl callback4C(ActorValueOwner* arg2, ActorValue::Index arg3)')
        text = edit(text, 'static_cast<ActorValueOwner*>(arg2), arg3, 0', 'arg2, arg3, false')
        text = edit(text, 'CalcSkillBase(fResult,', 'AIFormulas::CalculateSkillValue(fResult,')
        text = edit(text, 'fResult = CalcSkillBase(', 'fResult = AIFormulas::CalculateSkillValue(')
        for arg in ('iAttribute', '11'):
            text = edit(text, f'apActor->GetActorValueFloatByIndex({arg})',
                        f'apActor->GetActorValueFloatByIndex(static_cast<ActorValue::Index>({arg}))')
        return edit(text, '''TESNPC* pNPC = (TESNPC*)pForm;
                if (pNPC->GetClass() && pNPC->GetClass()->IsTagSkill((ActorValue::Index)aiWhich))''',
                    '''Actor* actor = static_cast<Actor*>(pForm);
                if (actor->Actor_GetClass() &&
                    static_cast<const TESClass*>(actor->Actor_GetClass())->IsTagSkill((ActorValue::Index)aiWhich))''')
    return text
