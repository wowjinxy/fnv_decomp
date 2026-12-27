"""Win32 combat group accessors: target records are borrowed, not copied."""
from x86_curve_owners import definition


BASE = 'src/fallout/ai/combat/combatgroup'
MAIN = BASE + '.cpp'
ISO = BASE + '_iso_variant.cpp'
ARRAY = 'src/staging/blk_00960000_od.cpp'
USERS = 'src/staging/blk_00980000_od.cpp'


def replace(text, old, new, count=1):
    if text.count(old) != count:
        raise ValueError(f'Recheck combat group: {old}')
    return text.replace(old, new)


def body(text, prefix, new=''):
    return replace(text, definition(text, prefix), new)


def get_at(receiver, index, result=''):
    value = f'&reinterpret_cast<BSSimpleArray<CombatTarget>*>({receiver})->GetAt({index})'
    return f'reinterpret_cast<{result}*>({value})' if result else value


def group_target(result, index):
    return f'reinterpret_cast<{result}*>(reinterpret_cast<FnvCombat::GroupPrefix*>(this)->GetCombatTarget({index}))'


def group_accessors(text, path):
    if path not in (MAIN, ISO, ARRAY, USERS):
        return text
    text = '#include "fnv_win32_combat_targets.h"\n' + text
    if path == ARRAY:
        text = body(text, 'struct FUN_0096a330_Class\n{')
        text = body(text, 'char* FUN_0096a330_Class::GetEntryAt(', '''template<>
CombatTarget* BSSimpleArray<CombatTarget>::GetAtPointer(int index)
{
    return pBuffer + index;
}''')
        text = replace(text, 'return *((CombatGroupMemberArray*)((char*)this + 8))->BSSimpleArray_CombatTarget_1024_GetAt(aiIndex);',
                       'return *reinterpret_cast<Member**>(&reinterpret_cast<FnvCombat::GroupPrefix*>(this)->targets.GetAt(aiIndex));')
    if path == ISO:
        # The iso variant owns GetAt; its empty actor lookup must not
        # replace 009865D0. Its search/detection add spurious constructors.
        text = body(text, 'void* __thiscall ActorCombatGroup::CombatGroup_GetCombatTargetForActor(')
        text = body(text, 'void Group::CombatGroup_GetTargetDetectionLevel(')
        text = body(text, 'void Group::CombatGroup_UpdateSearch()')
        text = body(text, 'struct FUN_0096a330_shell\n{')
        text = body(text, 'void FUN_0096a2b0_stub::BSSimpleArray_CombatTarget_1024_GetAt(', '''template<>
CombatTarget& BSSimpleArray<CombatTarget>::GetAt(int index)
{
    return *GetAtPointer(index);
}''')
    if path == MAIN:
        text = body(text, 'void FUN_0096a2b0_stub::BSSimpleArray_CombatTarget_1024_GetAt(')
        text = body(text, 'void FUN_009871c0_shell::CombatGroup_GetCombatTarget(', '''CombatTarget* FnvCombat::GroupPrefix::GetCombatTarget(int index)
{
    return &targets.GetAt(index);
}''')
        text = main_reads(text)
    if path in (MAIN, ISO):
        text = body(text, 'struct FUN_0096a2b0_stub\n{')
        text = replace(text, 'struct FUN_009871c0_shell\n{\n    void CombatGroup_GetCombatTarget(int aiIndex);\n};', '')
    if path == USERS:
        text = body(text, 'struct P029Manager\n{')
        text = replace(text, '*destination->GetEntryAt(index) = m_items[index];',
                       '{ static_assert(sizeof(FUN_0098f580_Item) == sizeof(CombatTarget));\n'
                       '        *reinterpret_cast<FUN_0098f580_Item*>(reinterpret_cast<BSSimpleArray<CombatTarget>*>(destination)->GetAtPointer(index)) = m_items[index]; }')
        text = replace(text, 'GroupMember* member = CombatGroup_GetCombatTarget(index);',
                       'GroupMember* member = ' + group_target('GroupMember', 'index') + ';')
        text = replace(text, 'reinterpret_cast<WeightedMember*>(CombatGroup_GetCombatTarget(j))',
                       group_target('WeightedMember', 'j'))
        text = replace(text, 'Member_98d030* member2 = GetMember(i);',
                       'Member_98d030* member2 = ' + group_target('Member_98d030', 'i') + ';')
        text = replace(text, 'targets.BSSimpleArray_CombatTarget_1024_GetAt(i)', get_at('&targets', 'i'))
    if path in (MAIN, ARRAY):
        for speaker, count in ((('bestLocal4', 2), ('actor', 2)) if path == MAIN else (('l', 1),)):
            text = replace(text, 'DAT_011f1708->TryStartDialogue(' + speaker + ',',
                           'reinterpret_cast<::P029Manager*>(DAT_011f1708)->TryStartDialogue('
                           'reinterpret_cast<::P029Actor*>(' + speaker + '),', count)
    return text


def main_reads(text):
    for old, receiver, index, view in (
        ('((FUN_0096a2b0_stub2*)((char*)this + 8))->BSSimpleArray_CombatTarget_1024_GetAt(i)',
         '(char*)this + 8', 'i', ''),
        ('reinterpret_cast<FUN_0098ef10_shell*>(reinterpret_cast<char*>(this) + 8)->BSSimpleArray_CombatTarget_1024_RemoveFast(apActor)',
         '(char*)this + 8', 'apActor', ''),
        ('((FUN_0098ef10_shell*)((char*)this + 8))->BSSimpleArray_CombatTarget_1024_RemoveFast(i)',
         '(char*)this + 8', 'i', ''),
        ('m_08.BSSimpleArray_CombatTarget_1024_GetAt(i)', '&m_08', 'i', ''),
        ('otherMembers->BSSimpleArray_CombatTarget_1024_GetAt(i)', 'otherMembers', 'i', 'MergeTarget'),
        ('otherMembers->BSSimpleArray_CombatTarget_1024_GetAt(n)', 'otherMembers', 'n', 'MergeTarget'),
        ('targets.BSSimpleArray_CombatTarget_1024_GetAt(j)', '&targets', 'j', 'MergeTarget'),
        ('first.BSSimpleArray_CombatTarget_1024_GetAt(indexFirst2)', '&first', 'indexFirst2', 'UpdateElement'),
    ):
        text = replace(text, old, get_at(receiver, index, view))
    for old, view, index in (
        ('reinterpret_cast<identity::FUN_009871c0_shell*>(this)->CombatGroup_GetCombatTarget(i)', 'CombatTarget', 'i'),
        ('((ResultLookup*)this)->CombatGroup_GetCombatTarget(state)', 'void', 'state'),
        ('Target* target = CombatGroup_GetCombatTarget(index)', 'Target', 'index'),
        ('CandidateLink* entry36 = CombatGroup_GetCombatTarget(index)', 'CandidateLink', 'index'),
        ('CombatGroup_GetCombatTarget(i)', 'B989700Entry', 'i'),
    ):
        prefix = old.partition(' = ')[0] + ' = ' if ' = ' in old else ''
        text = replace(text, old, prefix + group_target(view, index), 2 if view == 'Target' else 1)
    text = replace(text, 'Group* otherSlot37 = reinterpret_cast<Group*>(actor->GetCombatTarget());',
                   'Actor* otherSlot37 = actor->GetCombatTarget();')
    text = replace(text, 'region.FUN_006f4ed0(location.FUN_006815c0());', 'region.FUN_006f4ed0(&location);')
    for argument, view in (('otherSlot37', 'Target'), ('pkRef', 'B989230Entry'),
                           ('target->actor', 'MergeTarget'), ('apTarget', 'Target')):
        text = replace(text, '= CombatGroup_GetCombatTargetForActor(' + argument + ');',
                       '= static_cast<' + view + '*>(reinterpret_cast<ActorCombatGroup*>(this)->'
                       'CombatGroup_GetCombatTargetForActor(reinterpret_cast<int>(' + argument + ')));')
    return text
