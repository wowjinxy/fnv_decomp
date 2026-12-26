"""Connect PC character-controller reads without projecting Win32 offsets onto x64."""

from x64_startup_tasks import replace_region


def port_controller_reads(source, path):
    header = '#include "fnv_win32_character_state.h"\n'
    if path == 'src/staging/blk_00920000_od.cpp':
        source = replace_region(source, 'struct FUN_00cbc510\n', 'namespace fnv_00935cc0 {', '''
// PC 00933810 returns the current state without retaining it.
hkReferencedObject* FnvCharacter::ControllerView::currentState() const
{
    return static_cast<hkpCharacterStateManager*>(context.unk0C)->getState(context.unk10);
}

''')
        source = source.replace('    VirtualElement* FUN_00933810();', '''
    VirtualElement* currentState() {
        auto* controller = reinterpret_cast<FnvCharacter::ControllerView*>(this);
        return reinterpret_cast<VirtualElement*>(controller->currentState());
    }''')
        return header + source.replace('pointer->FUN_00933810()', 'pointer->currentState()')

    if path == 'src/fallout/ai/mobileobject_o2_variant_rtm_variant.cpp':
        source = source.replace('    int hkpCharacterContext_getState();', '')
        source = source.replace('    Action* FUN_00933810();', '')
        source = source.replace('self->state.hkpCharacterContext_getState()',
                                'hkpCharacterContext_getState(&reinterpret_cast<FnvCharacter::ControllerView*>(self)->context)')
        source = source.replace('self->FUN_00933810()', 'reinterpret_cast<Action*>(reinterpret_cast<FnvCharacter::ControllerView*>(self)->currentState())')
        source = replace_region(source, 'struct ActionSet {', 'struct RefObj {')
        fields = ('MovementController', 'actions', 'actionIndex', 'ActionSet', 'Action', 'self', '00c73170')
    elif path == 'src/staging/blk_00cc0000_o2_rtm_variant.cpp':
        source = replace_region(source, 'struct MotionStateManager\n', 'struct CharacterVtable\n')
        fields = ('FUN_00c6cba0_class', 'stateManager', 'stateId', 'MotionStateManager', 'MotionState', 'arInput', '00cd4800')
    elif path == 'src/staging/blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp':
        source = replace_region(source, 'struct ListenerTable {', 'struct MotionVTable {')
        fields = ('MotionController', 'listeners', 'listenerIndex', 'ListenerTable', 'MotionListener', 'arInput', '00cd4280')
    else:
        return source

    # These four lookups call state slot 8 with the full controller, not
    # the context passed to transition slots 4 and 5.
    controller, manager, index, old, dispatch, obj, address = fields
    source = source.replace(f'{old}* {manager};', f'hkpCharacterStateManager* {manager};')
    call = f'{obj}->{manager}->GetIndexedValue_00cbc510({obj}->{index})'
    if source.count(call) != (2 if obj == 'self' else 1):
        raise ValueError(f'Unexpected state lookup calls in {path}')
    source = source.replace(call, f'reinterpret_cast<{dispatch}*>({obj}->{manager}->getState({obj}->{index}))')
    marker = '// @fnv 0x' + address
    checks = (f'static_assert(offsetof({controller}, {manager}) == 0x3ec);\n'
              f'static_assert(offsetof({controller}, {index}) == 0x3f0);\n')
    return header + source.replace(marker, checks + marker)
