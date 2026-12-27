"""Restore the two sides of actor value callback dispatch on Win32."""
from x86_doors import AI, SHARED, edit

# Each site queries 0066EE10 and then dispatches through 0066EE50.
# Keep the caller's existing previous-value computation and source argument.
SITES = {
    AI + 'actor.cpp': [
        ('00880700', 'ActorValue::HasActorValueChangedCallback', 'ActorValue::NotifyActorValueChanged', 'aiWhich'),
        ('00880ad0', 'P09AV::HasActorValueChangedCallback', 'P09AV::NotifyActorValueChanged', 'aiWhich'),
        ('00881360', 'P09AV::HasActorValueChangedCallback', 'P09AV::NotifyActorValueChanged', 'aiWhich'),
        ('00880c70', 'P09AV::HasActorValueChangedCallback', 'P09AV::NotifyActorValueChanged', 'av'),
        ('00880e00', 'FUN_0066ee10', 'FUN_0066ee50', 'aiAV'),
        ('00880fb0', 'AVFlagsStand::HasActorValueChangedCallback', 'AVFlagsStand::NotifyActorValueChanged', 'av'),
        ('00881130', 'FUN_0066ee10', 'FUN_0066ee50', 'index'),
        ('00880950', 'P09AV::HasActorValueChangedCallback', 'P09AV::NotifyActorValueChanged', 'aiWhich'),
    ],
    AI + 'character.cpp': [('0093a8f0', 'IsAVModifiable', 'NotifyAVChange', 'aiAV')],
    AI + 'playercharacter.cpp': [
        ('0093aa10', 'IsAVModifiable', 'HandleAVChanged', 'av'),
        ('0093ae80', 'FUN_0066ee10', 'FUN_0066ee50', 'actorValue'),
        ('0093afb0', 'MAVHasValue', 'MAVHandleChange', 'aeAV'),
        ('0093b0f0', 'FUN_0066ee10_stub', 'FUN_0066ee50_stub', 'actorValue'),
        ('0093b240', 'FUN_0066ee10', 'FUN_0066ee50', 'actorValue'),
        ('0093b3a0', 'FUN_0066ee10', 'FUN_0066ee50', 'av'),
        ('0093b7a0', 'IsTracked', 'NotifyChange', 'av'),
    ],
}

# Local owner base views: first perform the original +A4 base conversion.
# Converting the whole object directly to ActorValueOwner* would skip it.
VIEWS = {
    '00880700': ('AVO_00880700', '(AX_00880700*)this', None),
    '00880fb0': ('AVOwnerStand', 'this', 'attacker'),
    '00881130': ('Owner1130', 'this', 'source'),
    '0093afb0': ('MAVOwner', 'this', 'apAttacker'),
}


def owner(view, expr):
    return f'reinterpret_cast<::ActorValueOwner*>(static_cast<{view}*>({expr}))'


def port_actor_callbacks(text, path):
    if path not in SITES and path not in (SHARED + 'actorvalue.cpp', SHARED + 'tesscriptfunctions.cpp'):
        return text
    text = '#include "fnv_actor_callbacks.h"\n' + text
    for address, check, notify, key in SITES.get(path, ()):
        begin = text.index('\n{', text.index('// @fnv 0x' + address))
        end = text.index('\n}', begin)
        body = text[begin:end]
        index = f'static_cast<::ActorValue::Index>({key})'
        body = edit(body, f'{check}({key})', f'::ActorValue::HasActorValueChangedCallback({index})')
        call = body.index(notify + '(')
        stop = body.index(';', call)
        args = body[call + len(notify) + 1:stop - 1]
        receiver, which, old, delta, source = (part.strip() for part in args.split(','))
        if which != key:
            raise ValueError('unexpected actor-value dispatch at ' + address)
        if address in VIEWS:
            view, obj, attacker = VIEWS[address]
            if receiver != obj or source != (attacker or '0'):
                raise ValueError('unexpected owner at ' + address)
            receiver = owner(view, obj)
            if attacker:
                source = owner(view, attacker)
        elif address == '0093b7a0':
            receiver = f'reinterpret_cast<::ActorValueOwner*>({receiver})'
            source = f'reinterpret_cast<::ActorValueOwner*>({source})'
        replacement = f'::ActorValue::NotifyActorValueChanged({receiver}, {index}, {old}, {delta}, {source})'
        text = text[:begin] + body[:call] + replacement + body[stop:] + text[end:]
    if path == SHARED + 'actorvalue.cpp':
        return text + '''
static_assert(offsetof(ActorValueInfo, m_pDerivedValueFunction) == 0x4c, "derived value callback");
static_assert(offsetof(ActorValueInfo, pModifiedCallback) == 0x54, "modified value callback");
'''
    if path == AI + 'actor.cpp':
        return edit(text, 'ActorValue_GetDerivedActorValue(this, aiWhich, &result3)',
                    '::ActorValue::GetDerivedActorValue(' + owner('AVOwner_8803a0', 'this') +
                    ', static_cast<::ActorValue::Index>(aiWhich), result3)')
    if path == SHARED + 'tesscriptfunctions.cpp':
        return edit(text, 'ActorValue_GetDerivedActorValue(static_cast<ActorValueOwner*>(actorLocal), id4, &delta)',
                    '::ActorValue::GetDerivedActorValue(static_cast<ActorValueOwner*>(actorLocal), '
                    'static_cast<::ActorValue::Index>(id4), delta)')
    return text
