"""Recover Win32 process/cache methods behind local Actor.cpp receiver types."""
from x86_doors import AI, SHARED, block, edit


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


def port_actor_cache(text, relative):
    if relative == AI + 'actor.cpp':
        text = actor(text)
    elif relative == AI + 'combat/combatstate.cpp':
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
        text = calls(text, 'FnvProcessCache', 'BaseProcess_HasCachedValues', 'HasCachedValues',
                     {'(*(FUN_00884920_holder**)((char*)this + 0x68))': 1, 'unk68': 1})
        text = calls(text, 'FnvProcessCache', 'Probe', 'HasCachedValues', {'m_68': 1})
        text = block(text, 'struct FUN_008be220_vt', 'class Fun008be490Inner',
                     '''// @fnv 0x008be220
float FnvProcessCache::GetRadius(CachedValuesOwner* owner) const
{
    if (!values)
        return 0.0f;
    return values->IsDirty(1) ? owner->GetFloatValue0() : values->radius;
}

''')
        text = calls(text, 'FnvCachedValues', 'CachedValues_IsDirty', 'IsDirty', {'m_2c': 1})
        for name, receiver, mask in [('Check', 'm_pInner', '0x8000'),
                                     ('IsFlagSet', 'm_pUserData', '0x800'),
                                     ('IsSomething', 'm_pInner', '16')]:
            text = edit(text, f'{receiver}->{name}({mask})',
                        f'reinterpret_cast<FnvCachedValues*>({receiver})->IsDirty({mask})')
    else:
        return text
    return '#include "fnv_actor_cache.h"\n' + text
