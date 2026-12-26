"""Connect verified PC 005C0880 calls without changing local controller layouts."""


def port_controller_id(source, path):
    # All of these pass the complete controller in ECX. The +3E0
    # adjustment belongs in TESScriptFunctions, not in individual users.
    counts = {
        'src/bssystem/archive.cpp': 1,
        'src/fallout/ai/actor.cpp': 9,
        'src/fallout/ai/highprocess.cpp': 2,
        'src/fallout/ai/mobileobject.cpp': 2,
        'src/fallout/ai/movement/detailedactorpathhandler.cpp': 1,
        'src/fallout/ai/playercharacter.cpp': 1,
        'src/fallout_shared/tesscriptfunctions.cpp': 1,
        'src/staging/blk_00920000_od.cpp': 4,
        'src/staging/blk_00960000_od.cpp': 2,
    }
    if path not in counts:
        return source
    for decl in ('int __fastcall bhkCharacterController_GetState(bhkCharacterController*);',
                 'int __fastcall bhkCharacterController_GetState(char*);',
                 'int __fastcall bhkCharacterController_GetState();',
                 'int bhkCharacterController_GetState();'):
        source = source.replace(decl, '')
    if path.endswith('/tesscriptfunctions.cpp'):
        source = source.replace(
            'int __fastcall bhkCharacterController_GetState(char* this_ptr)\n{\n'
            '    return hkpCharacterContext_getState(reinterpret_cast<hkpCharacterContext*>(this_ptr + 0x3e0));',
            'int __fastcall FnvCharacter::controllerStateId(void* controller)\n{\n'
            '    return hkpCharacterContext_getState(&static_cast<ControllerView*>(controller)->context);')
    if path.endswith('/highprocess.cpp'):
        source = source.replace('struct FollowPhysics\n{\n    int GetState();\n};', '')
        for arg in ('physics', 'actor->GetPhysicsCharacterController()'):
            source = source.replace(f'((FollowPhysics*){arg})->GetState()', f'FnvCharacter::controllerStateId({arg})')
    elif path.endswith('/actor.cpp'):
        source = source.replace('    int GetState();\n    void SetState(int aiState);', '    void SetState(int aiState);')
        source = source.replace('qfTOqo->GetState()', 'FnvCharacter::controllerStateId(qfTOqo)')
    elif path.endswith('/detailedactorpathhandler.cpp'):
        source = source.replace('    int Mode();\n    float FallTime();', '    float FallTime();')
        source = source.replace('e->Mode()', 'FnvCharacter::controllerStateId(e)')
    for obj in ('tgt', 'pkController', 'controller8', 'DAT_011dea3c->FUN_009306d0()',
                'g_pWTPlayer->FUN_009306d0()', 'FUN_009306d0()'):
        source = source.replace(f'{obj}->bhkCharacterController_GetState()', f'FnvCharacter::controllerStateId({obj})')
    for arg in ('charCtrl', 'pcon', '(char*)this', 'reinterpret_cast<char*>(self)'):
        source = source.replace(f'bhkCharacterController_GetState({arg})', f'FnvCharacter::controllerStateId({arg})')
    if 'bhkCharacterController_GetState(' in source:
        raise ValueError(f'Unreviewed controller state ID call in {path}')
    if source.count('FnvCharacter::controllerStateId(') != counts[path] + int(path.endswith('/tesscriptfunctions.cpp')):
        raise ValueError(f'Unexpected controller state ID calls in {path}')
    return '#include "fnv_win32_controller_id.h"\n' + source
