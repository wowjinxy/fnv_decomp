"""Recover Win32 process/cache methods behind local Actor.cpp receiver types."""
from x86_doors import AI, SHARED, block, edit


# PC outer/inner routine, member, cache field, owner slot, validity bit.
# Aggression and assistance return integers through EAX, unlike the float queries.
QUERIES = (
    ('008be420', '008be490', 'GetForwardLength', 'forwardLength', 3, '0x8000'),
    ('008beae0', '008beb50', 'GetActorAssistance', 'assistance', 13, '0x800'),
    ('008bebb0', '008bec20', 'GetMedicineEffectivenessMultiplier', 'medicine', 5, '0x10'),
    ('008bec80', '008becf0', 'GetSurvivalEffectivenessMultiplier', 'survival', 6, '0x80000000u'),
    ('008be6d0', '008be740', 'GetHealingRate', 'healingRate', 8, '0x40'),
    ('008be7a0', '008be810', 'GetEndurance', 'endurance', 9, '0x80'),
    ('008be600', '008be670', 'Actor_GetWeaponDamagePerSecond', 'weaponDps', 4, '8'),
    ('008be870', '008be8e0', 'Actor_GetPerceptionCondition', 'perceptionCondition', 10, '0x100'),
    ('008be940', '008be9b0', 'Actor_GetEyeLevel', 'eyeLevel', 11, '0x200'),
    ('008bea10', '008bea80', 'GetActorAggression', 'aggression', 12, '0x400'),
)


def query_methods():
    declarations, actors, processes = [], [], []
    for outer, inner, name, field, slot, mask in QUERIES:
        kind, callback = ('int', 'Integer') if slot in (12, 13) else ('float', 'Float')
        process_name = name.removeprefix('Actor_')
        value = f'owner->Get{callback}Value{slot}()'
        if name == process_name:  # Actor_ forms are already declared on Actor.
            declarations.append(f'    {kind} {name}();')
        actors.append(f'''// @fnv 0x{outer}
{kind} Actor::{name}()
{{
    auto* process = reinterpret_cast<FnvProcessCache*>(pCurrentProcess);
    auto* owner = static_cast<CachedValuesOwner*>(this);
    if (process && process->HasCachedValues())
        return process->{process_name}(owner);
    return {value};
}}

''')
        processes.append(f'''// @fnv 0x{inner}
{kind} FnvProcessCache::{process_name}(CachedValuesOwner* owner) const
{{
    if (!values)
        return 0;
    return values->IsDirty({mask}) ? {value} : values->{field};
}}

''')
    return '\n'.join(declarations), actors, processes


DECLARATIONS, ACTORS, PROCESSES = query_methods()


def calls(text, view, old, new, sites):
    # Longer receiver expressions first: los and pThis->los are distinct.
    for receiver, count in sorted(sites.items(), key=lambda pair: -len(pair[0])):
        prefix = receiver[:len(receiver) - len(receiver.lstrip())]
        text = edit(text, receiver + '->' + old + '(',
                    f'{prefix}reinterpret_cast<{view}*>({receiver.strip()})->{new}(', count)
    return text


def actor(text):
    text = block(text, 'struct FUN_008848c0_Class\n', 'struct ActorPackageData;', '''// @fnv 0x008848c0
void FnvCachedValues::MarkValid(unsigned mask)
{
    valid |= mask;
}

// @fnv 0x00884920
bool FnvProcessCache::HasCachedValues() const
{
    return values != nullptr;
}

''')
    text = block(text, 'void __fastcall CachedValues_SetDirty(int, blob4);',
                 '// @fnv 0x00884990', '''// @fnv 0x00884940
void FnvProcessCache::MarkDirty(unsigned mask)
{
    if (values)
        values->MarkDirty(mask);
}

// @fnv 0x00884970
void FnvCachedValues::MarkDirty(unsigned mask)
{
    valid &= ~mask;
}

''')
    text = block(text, 'struct FUN_00884e90_shell', 'namespace fnv_00884eb0 {',
                 '''// @fnv 0x00884e90
bool FnvCachedValues::IsDirty(unsigned mask) const
{
    return (valid & mask) == 0;
}

''')
    text = block(text, 'namespace fnv_008be280 {', 'namespace fnv_008be420 {',
                 '''// @fnv 0x008be280
float Actor::GetPathingWidth()
{
    auto* process = reinterpret_cast<FnvProcessCache*>(pCurrentProcess);
    auto* owner = static_cast<CachedValuesOwner*>(this);
    if (process && process->HasCachedValues())
        return process->GetWidth(owner);
    return owner->GetFloatValue1();
}

''')
    start = text.index('struct S_00884e90\n')
    end = text.index('\n}', text.index('float S_008be2f0::BaseProcess_GetCachedWidth(', start))
    text = text[:start] + '''// @fnv 0x008be2f0
float FnvProcessCache::GetWidth(CachedValuesOwner* owner) const
{
    if (!values)
        return 0.0f;
    return values->IsDirty(2) ? owner->GetFloatValue1() : values->width;
}''' + text[end + 2:]

    # These callers both check for the cache and invalidate specific bits.
    writes = {
        'los': 1, 'p': 1, 'owner->m_pInner': 1, 'actor->effect': 1, 'obj->m68': 1,
        '((P_008b9ab0*)pActor->pCurrentProcess)': 1,
        '((P_008b9ab0*)actor->pCurrentProcess)': 1,
        'reinterpret_cast<S_008b9db0_Proc*>(actor->pCurrentProcess)': 1,
    }
    text = calls(text, 'FnvProcessCache', 'BaseProcess_HasCachedValues', 'HasCachedValues', {
        **writes, 'los': 3, 'pThis->los': 1, 'm_pkHandler': 1, 'm_proc': 1,
        '(*(CombatLOS**)((char*)this - 0x40))': 3,
        '(*(fnv_00884dc0::CombatLOS**)((char*)this + 0x68))': 1,
        '((fnv_00884eb0::CombatLOS*)pCurrentProcess)': 1,
        '(*(CombatLOS**)(self - 0x40))': 1,
        '(*reinterpret_cast<CombatLOS**>(reinterpret_cast<char*>(this) - 0x40))': 1,
        '(*(CombatLOS**)((char*)this + 0x68))': 2,
        '((HolderA*)*(void**)((char*)this - 0x40))': 1,
        '(*(FUN_00885110_stand**)((char*)this - 0x40))': 1,
        '((ProcessStandIn*)pCurrentProcess)': 1,
    })
    text = calls(text, 'FnvProcessCache', 'BaseProcess_SetCachedValueDirty', 'MarkDirty', {
        **writes,
        '(*reinterpret_cast<_Dummy_00884f80**>(reinterpret_cast<char*>(this) + 0x68))': 2,
    })
    for arg, count in {
        '*(void**)((char*)this + 0x68)': 1,
        '((Actor*)this)->pCurrentProcess': 1,
        '*reinterpret_cast<int**>(reinterpret_cast<char*>(this) - 0x40)': 1,
        '*(int**)((char*)this - 0x40)': 3,
        'reinterpret_cast<int*>(\n                (*reinterpret_cast<Actor*>(reinterpret_cast<char*>(this) - 0xa8)).pCurrentProcess)': 1,
        'object->unk68': 1, 'param_1->unk68': 1,
    }.items():
        text = edit(text, f'BaseProcess_HasCachedValues({arg})',
                    f'reinterpret_cast<FnvProcessCache*>({arg})->HasCachedValues()', count)
    text = calls(text, 'FnvProcessCache', 'IsActive', 'HasCachedValues',
                 {'m_pkController': 1, 'pkActor->m_pkProcess': 1})
    text = edit(text, 'xIsDrowning(pProcess)',
                'reinterpret_cast<FnvProcessCache*>(pProcess)->HasCachedValues()', 4)
    text = edit(text, '((S_008b9cc0_Helper*)object->unk68)->Apply(0x20)',
                'reinterpret_cast<FnvProcessCache*>(object->unk68)->MarkDirty(0x20)')
    text = edit(text, 'pkActor->m_pkProcess->SetFlag(0x800)',
                'reinterpret_cast<FnvProcessCache*>(pkActor->m_pkProcess)->MarkDirty(0x800)')
    text = calls(text, 'FnvProcessCache', 'ClearDrown', 'MarkDirty', {'pProcess': 8})
    text = calls(text, 'FnvCachedValues', 'CachedValues_IsDirty', 'IsDirty', {
        'p': 1, 'cached': 3, '_this->m_pCachedValues': 1, 'inner': 1, 'values2c': 1, 'pData': 1,
    })
    text = edit(text, 'm_pHolder->Check(4)', 'reinterpret_cast<FnvCachedValues*>(m_pHolder)->IsDirty(4)')
    # Anchor at the statement indent to exclude reconstructed comments.
    return calls(text, 'FnvCachedValues', 'FUN_008848c0', 'MarkValid', {
        '        ' + receiver: count for receiver, count in {
            'm_pCachedValues': 2, 'cv': 5, 'p': 3, 'pThis->m_pCachedValues': 1,
            '((Inner*)this->field_2c)': 1, 'm_2c': 2, 'reinterpret_cast<Inner*>(p)': 1,
            '_pInner': 1, 'this->m_2c': 1,
        }.items()
    })


def refill(slot, index, field, mask, calculate, store, formula=None):
    kind, callback, query = ('int', 'Integer', 'GetActorValue') if slot in (12, 13) else (
        'float', 'Float', 'GetCurrentActorValue')
    setter = 'Set' + field[0].upper() + field[1:]
    owner = 'static_cast<ActorValueOwner*>(this)'
    read = (f'{formula}({owner})' if formula else
            f'{owner}->{query}(\n        static_cast<ActorValue::Index>({index}))')
    return f'''// @fnv 0x{calculate}
{kind} Actor::Get{callback}Value{slot}()
{{
    const {kind} value = {read};
    auto* process = reinterpret_cast<FnvProcessCache*>(pCurrentProcess);
    if (process && process->HasCachedValues())
        process->{setter}(value);
    return value;
}}

// @fnv 0x{store}
void FnvProcessCache::{setter}({kind} value)
{{
    if (values)
    {{
        values->{field} = value;
        values->MarkValid({mask});
    }}
}}

'''


def port_recovery(text):
    text = block(text, 'namespace fnv_008b9b70 {', 'namespace fnv_008be0a0 {',
                 'float __cdecl CalculateMagicMedicine(ActorValueOwner*);\n' +
                 refill(5, None, 'medicine', '0x10', '008b9b70', '008b9be0', 'CalculateMagicMedicine'))
    text = block(text, 'class B9C10Controller\n', 'struct S_008b9cc0_Object',
                 'float __cdecl CalculateMagicSurvival(ActorValueOwner*);\n' +
                 refill(6, None, 'survival', '0x80000000u', '008b9c10', '008b9c80', 'CalculateMagicSurvival'))
    text = block(text, 'namespace fnv_008b9c80 {', 'struct H008b9e70', '')
    # The PC vtables point at different routines, but both push 15, not
    # 7. The endurance callback at 008B9EA0 invalidates only bit 0x80.
    for index, begin, end, calculate, store in [
        (4, 'struct H008b9e70', 'struct Dummy008ba270', '008b9e10', '008b9e70'),
        (5, 'namespace fnv_008b9ff0 {', 'namespace fnv_008ba2f0 {', '008b9ff0', '008ba050'),
    ]:
        _, _, _, field, slot, mask = QUERIES[index]
        text = block(text, begin, end, refill(slot, 15, field, mask, calculate, store))
    text = block(text, 'namespace fnv_008b9d20 {', '// @fnv 0x008b9ff0',
                 refill(7, 47, 'paralysis', '0x20', '008b9d20', '008b9d80'))
    text = block(text, 'namespace fnv_008b9790 {', '// @fnv 0x008b9e10',
                 refill(10, 25, 'perceptionCondition', '0x100', '008b9790', '008b97f0'))
    text = block(text, 'namespace fnv_008b97f0 {', 'namespace fnv_008ba2b0 {', '')
    text = block(text, 'namespace fnv_008bbe20 {', 'struct FUN_008bc700_shell',
                 refill(12, 0, 'aggression', '0x400', '008bbe20', '008bbe70'))
    text = block(text, 'struct Aux008bbf00', 'extern double _gModifierZero;',
                 refill(13, 57, 'assistance', '0x800', '008bbeb0', '008bbf00'))
    text = block(text, 'namespace fnv_008be7a0 {', 'namespace fnv_008be940 {',
                 ACTORS[5] + PROCESSES[5])
    text = block(text, 'struct FUN_008be6d0_Target', 'struct S_008be870_Cached', ACTORS[4])
    text = block(text, 'namespace dist8be {', 'class CharacterBase\n', PROCESSES[4])
    text = block(text, 'void __fastcall Actor_GetFatigueReturnRate(void* pThis);',
                 'struct FUN_0087f660_proc', 'float __cdecl GamePlayFormulas_SwimBreathTime(int);\n\n')
    text = edit(text, '    Actor_GetFatigueReturnRate(this);\n'
                '    float f = GamePlayFormulas_SwimBreathTime(FUN_00ec62c0());',
                '    float f = GamePlayFormulas_SwimBreathTime(static_cast<int>('
                'reinterpret_cast<::Actor*>(this)->GetEndurance()));')
    text = edit(text, 'float __cdecl xGetSpeedMult(int aiValue);\n', '')
    text = edit(text, 'xGetSpeedMult((int)GetSize())',
                'GamePlayFormulas_SwimBreathTime(static_cast<int>(reinterpret_cast<::Actor*>(this)->GetEndurance()))')
    text = edit(text, 'GamePlayFormulas_CalcFatigueReturn(Actor_GetFatigueReturnRate())',
                'GamePlayFormulas_CalcFatigueReturn(reinterpret_cast<::Actor*>(this)->GetEndurance())')
    text = edit(text, 'float __cdecl GamePlayFormulas_GetHealingRate(float, bool);',
                'namespace fnv_00648b00 { float __cdecl GamePlayFormulas_GetHealingRate(float, bool); }')
    return edit(text, 'GamePlayFormulas_GetHealingRate(this->Actor_GetHealingRate(),',
                'fnv_00648b00::GamePlayFormulas_GetHealingRate(reinterpret_cast<::Actor*>(this)->GetHealingRate(),')


def actor_senses(text):
    text = block(text, 'namespace fnv_008be600 {', '// @fnv 0x008be7a0', ACTORS[6] + PROCESSES[6])
    text = block(text, 'struct S_008be870_Cached', 'struct ProcBase\n', ACTORS[7])
    text = block(text, 'class FieldValues\n', 'class Iface;\nclass Proc', PROCESSES[7])
    text = block(text, 'namespace fnv_008be940 {', 'struct FUN_008bf4e0_cls',
                 ACTORS[8] + PROCESSES[8] + ACTORS[9] + PROCESSES[9])
    actor = 'reinterpret_cast<::Actor*>(this)->'
    text = edit(text, 'fnv_008acbe0::Actor_GetWeaponDamagePerSecond(this)',
                actor + 'Actor_GetWeaponDamagePerSecond()')
    for prefix in ('return ', 'abUseEyeLevel ? ', 'float q = '):
        text = edit(text, prefix + 'Actor_GetEyeLevel()', prefix + actor + 'Actor_GetEyeLevel()')
    text = edit(text, 'aOrigin->z += GetEyeHeight();', 'aOrigin->z += ' + actor + 'Actor_GetEyeLevel();')
    text = edit(text, 'xpPlayer->GetCameraDist()', 'reinterpret_cast<::Actor*>(xpPlayer)->Actor_GetEyeLevel()')
    text = edit(text, '((PlayerView*)_g_thePlayer)->Actor_GetEyeLevel()',
                'reinterpret_cast<::Actor*>(_g_thePlayer)->Actor_GetEyeLevel()')
    # Do not touch the disposition virtual that takes a target and an integer.
    text = edit(text, 'bFollowerAggressive3 ? 1 : GetDisposition()',
                'bFollowerAggressive3 ? 1 : ' + actor + 'GetActorAggression()')
    for call in ('apActor->GetDisposition()', '((ActorShell*)apActor)->GetDispositionKind()'):
        text = edit(text, call, 'reinterpret_cast<::Actor*>(apActor)->GetActorAggression()')
    return text


def port_actor_cache(text, relative):
    if relative == 'src/staging/blk_00640000_od.cpp':
        # 00649530 and 00649580 both use the clamped enum overload at
        # 0066EF50, then round the normalized skill to float before scaling.
        return block(text, 'extern double g_d100;\n\n\n// Computes carry weight from actor value 37',
                     'struct S_0064dac0', '''// @fnv 0x00649530
float __cdecl CalculateMagicMedicine(ActorValueOwner* owner)
{
    const float skill = static_cast<float>(owner->GetActorValueFloatByIndex(
        static_cast<ActorValue::Index>(37)) / 100.0);
    return static_cast<float>(*::FnvGame::Float1753.Float() +
        static_cast<double>(skill) * *::FnvGame::Float1216.Float());
}

// @fnv 0x00649580
float __cdecl CalculateMagicSurvival(ActorValueOwner* owner)
{
    const float skill = static_cast<float>(owner->GetActorValueFloatByIndex(
        static_cast<ActorValue::Index>(44)) / 100.0);
    return static_cast<float>(*::FnvGame::Float1754.Float() +
        static_cast<double>(skill) * *::FnvGame::Float1217.Float());
}

''')
    if relative == AI + 'actor_magic.cpp':
        return edit(text, 'abUseEyeLevel ? Actor_GetEyeLevel()',
                    'abUseEyeLevel ? reinterpret_cast<::Actor*>(this)->Actor_GetEyeLevel()')
    if relative == AI + 'combat/combatgroup.cpp':
        return edit(text, '((AssessmentActor*)_g_thePlayer)->Actor_GetWeaponDamagePerSecond()',
                    'reinterpret_cast<::Actor*>(_g_thePlayer)->Actor_GetWeaponDamagePerSecond()')
    if relative in (SHARED + 'bgsdehydration.cpp', SHARED + 'package.cpp'):
        receivers = ('actor', 'h') if relative.endswith('bgsdehydration.cpp') else ('unused',)
        for receiver in receivers:
            text = edit(text, receiver + '->Actor_GetEyeLevel()',
                        f'reinterpret_cast<::Actor*>({receiver})->Actor_GetEyeLevel()')
        return text
    if relative == 'src/fallout/interface/menus/hudmainmenu.cpp':
        text = edit(text, 'float __cdecl MaxBreath(int);', 'float __cdecl GamePlayFormulas_SwimBreathTime(int);')
        return edit(text, 'MaxBreath((int)breathPlayer->GetValue())',
                    'GamePlayFormulas_SwimBreathTime(static_cast<int>(reinterpret_cast<::Actor*>(breathPlayer)->GetEndurance()))')
    if relative == SHARED + 'gameplayformulas.cpp':
        # PC 01012640 = 3600.0, 01020758 = 10.0. Preserve intermediate
        # precision until the explicit float stores in each routine.
        text = edit(text, 'extern double _DAT_01012640;', 'constexpr double secondsPerHour = 3600.0;')
        text = edit(text, ' / _DAT_01012640', ' / secondsPerHour', 2)
        text = edit(text, 'result * (*::FnvGame::Float1093.Float())',
                    'static_cast<double>(result) * (*::FnvGame::Float1093.Float())')
        text = edit(text, '(fValue * 10.0f)', '(fValue * 10.0)')
        return edit(text, '(float)aiEndurance *', 'static_cast<double>(aiEndurance) *')
    if relative == 'include/Actor.h':
        return edit(text, '    float GetPathingWidth();', '    float GetPathingWidth();\n' + DECLARATIONS +
                    '\n    float GetFloatValue5() override;\n    float GetFloatValue6() override;'
                    '\n    float GetFloatValue7() override;\n    float GetFloatValue8() override;'
                    '\n    float GetFloatValue9() override;\n    float GetFloatValue10() override;'
                    '\n    int GetIntegerValue12() override;\n    int GetIntegerValue13() override;')
    if relative == AI + 'actor.cpp':
        text = actor(text)
        text = port_recovery(text)
        text = block(text, 'namespace fnv_008be420 {', 'namespace fnv_008be600 {', ACTORS[0])
        text = actor_senses(text)
        text = edit(text, 'int iKindA = GetAlignmentKind();',
                    'int iKindA = reinterpret_cast<::Actor*>(this)->GetActorAssistance();')
    elif relative == AI + 'combat/combatstate.cpp':
        text = edit(text, 'pActorOld->Actor_GetForwardLength()',
                    'reinterpret_cast<::Actor*>(pActorOld)->GetForwardLength()')
        text = block(text, 'class CombatLocations\n', 'class GlobalObject_0044f440', '')
        text = block(text, '// If los is set and its check passes, calls los->FUN_008be220',
                     '// @fnv 0x0064bf90', '''// @fnv 0x008be1b0
float Actor::GetPathingRadius()
{
    auto* process = reinterpret_cast<FnvProcessCache*>(pCurrentProcess);
    auto* owner = static_cast<CachedValuesOwner*>(this);
    if (process && process->HasCachedValues())
        return process->GetRadius(owner);
    return owner->GetFloatValue0();
}

''')
    elif relative == SHARED + 'tesobjectrefr.cpp':
        # The former local TESObjectREFR subclass placed the callback at
        # +68 (process), not the actual CachedValuesOwner subobject at +A8.
        text = block(text, 'struct FUN_008be4f0_shell : public TESObjectREFR',
                     'struct Sky;', '''// @fnv 0x008be4f0
bool __fastcall Actor_IsParalyzed(::Actor* actor)
{
    auto* process = reinterpret_cast<FnvProcessCache*>(actor->pCurrentProcess);
    auto* owner = static_cast<CachedValuesOwner*>(actor);
    if (process && process->HasCachedValues())
        return process->GetParalysis(owner) > 0.0;
    return owner->GetFloatValue7() > 0.0;
}
}  // namespace fnv_008be4f0

// @fnv 0x008be5a0
float FnvProcessCache::GetParalysis(CachedValuesOwner* owner) const
{
    if (!values)
        return 0.0f;
    return values->IsDirty(0x20) ? owner->GetFloatValue7() : values->paralysis;
}

''')
    elif relative == 'src/staging/blk_008a0000_od.cpp':
        text = block(text, 'struct FUN_00884920_holder', 'struct FUN_008a88b0_ListBase', ACTORS[1])
        text = block(text, 'struct FUN_008be220_vt', 'class Fun008be490Inner',
                     '''// @fnv 0x008be220
float FnvProcessCache::GetRadius(CachedValuesOwner* owner) const
{
    if (!values)
        return 0.0f;
    return values->IsDirty(1) ? owner->GetFloatValue0() : values->radius;
}

''')
        text = block(text, 'class Fun008be490Inner', 'struct PkgData\n',
                     ''.join(PROCESSES[:4]) + ACTORS[2] + ACTORS[3])
    elif relative == AI + 'combat/combatutilities.cpp':
        text = edit(text, '// The shared Actor header does not yet declare this entry point.\n'
                    'extern "C" void Actor_GetForwardLength();\n', '')
        for receiver in ('r1', 'r2'):
            text = edit(text, 'reinterpret_cast<float (__thiscall*)(Actor*)>(Actor_GetForwardLength)'
                        f'({receiver})', f'{receiver}->GetForwardLength()')
        return text
    elif relative == AI + 'movement/detailedactorpathhandler.cpp':
        return edit(text, 'apActor->Actor_GetForwardLength()',
                    'reinterpret_cast<::Actor*>(apActor)->GetForwardLength()')
    elif relative == 'src/fallout/magic/magiccaster.cpp':
        for old, new in [('AttachSubObject', 'GetMedicineEffectivenessMultiplier'),
                         ('Actor_GetSurvivalEffectivenessMultiplier', 'GetSurvivalEffectivenessMultiplier')]:
            text = edit(text, f'casterActorSlot25->{old}()',
                        f'reinterpret_cast<::Actor*>(casterActorSlot25)->{new}()')
        return text
    elif relative == SHARED + 'magic/effectitemlist.cpp':
        for address, _, name, *_ in QUERIES[2:4]:
            # 00406620 multiplies by a qword conversion of the integer magnitude.
            text = edit(text, f'kAMagnitude * _g_thePlayer->_ref_{address}()',
                        f'static_cast<double>(kAMagnitude) * reinterpret_cast<::Actor*>(_g_thePlayer)->{name}()')
        return '#include "../../../include/Actor.h"\n' + text
    else:
        return text
    return '#include "fnv_actor_cache.h"\n' + text
