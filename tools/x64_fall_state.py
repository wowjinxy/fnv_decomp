"""Win32 character fall time: 0088B0F0 reads the value accumulated at 00C6E2E0."""

from x64_startup_tasks import replace_region


def port_fall_state(source, path):
    if path == 'src/staging/blk_00c60000_o2.cpp':
        source = replace_region(source, 'struct FUN_00c6e2e0_cls\n', '// @fnv 0x00c6ead0', '''
// @fnv 0x00c6e2e0
void FnvCharacter::FallStateView::updateFalling()
{
    elapsed = step + elapsed;
}

''')
    elif path == 'src/staging/blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp':
        source = source.replace('struct S00cd3fb0_FUN_00c6e2e0_cls { void bhkCharacterController_UpdateFalling(); };', '')
        source = source.replace('((S00cd3fb0_FUN_00c6e2e0_cls*)arInput)->bhkCharacterController_UpdateFalling();',
                                'reinterpret_cast<FnvCharacter::FallStateView*>(arInput)->updateFalling();')
    elif path == 'src/fallout/ai/actor.cpp':
        source = replace_region(source, 'struct FUN_0088b0f0_Class\n', '// @fnv 0x0088b0f0')
        source = source.replace('float FUN_0088b0f0_Class::GetField548() const\n{\n    return *(float*)((char*)this + 0x548);',
                                'float FnvCharacter::FallStateView::fallTime() const\n{\n    return elapsed;')
        for obj, name, qualifier in (('controller8', 'GetField548', ''), ('qfTOqo', 'GetFallTime', ' const')):
            source = source.replace(f'    float {name}(){qualifier};', '')
            source = source.replace(f'{obj}->{name}()', f'reinterpret_cast<const FnvCharacter::FallStateView*>({obj})->fallTime()')
    elif path == 'src/fallout/ai/movement/detailedactorpathhandler.cpp':
        source = source.replace('    float FallTime();', '')
        source = source.replace('e->FallTime()', 'reinterpret_cast<const FnvCharacter::FallStateView*>(e)->fallTime()')
    else:
        return source
    if source.count('FallStateView') != (3 if path.endswith('/actor.cpp') else 1):
        raise ValueError(f'Unexpected character fall time sites in {path}')
    return '#include "fnv_win32_fall_state.h"\n' + source
