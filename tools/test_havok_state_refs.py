"""Check generated character state registration and lifetime with native Havok memory."""

import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from link_x64 import compile_allocator, compile_global_new, compile_havok_memory, compile_support
from x64_frontier import Object


def check_dispatch(build):
    # Check real /Od objects: a smoke executable using only two virtual
    # calls would not detect a missing or displaced slot in another state.
    objects = [Object(next((build / 'obj').glob(f'{i:04d}-*.obj'))) for i in (2774, 2796, 2797, 2799)]
    sections = {name: (obj, j) for obj in objects for j, name in obj.labels.items()}

    def references(name):
        obj, j = sections[name]
        return [sym.name for _, sym in sorted(obj.references(j), key=lambda pair: pair[0])]

    ordered = ('OnGround', 'Swimming', 'Jumping', 'InAir', 'Climbing', 'Flying', 'Projectile')
    setup = references('??0FUN_00c6da50@@QAE@_N@Z')
    calls = [s.split('@@')[0] for s in setup if s.startswith(
        ('??0bhkCharacterState', '?registerState@hkpCharacterStateManager', '?removeReference@hkReferencedObject'))]
    assert calls == [call for name in ordered for call in (
        '??0bhkCharacterState' + name, '?registerState@hkpCharacterStateManager', '?removeReference@hkReferencedObject')], calls
    for state in ordered:
        cls = 'bhkCharacterState' + state
        table = references('??_7' + cls + '@@6B@')
        expected = ['??_R4' + cls, '??_E' + cls, '?getClassType@hkReferencedObject',
                    '?calcContentStatistics@hkReferencedObject', '?stateId@' + cls,
                    *('?' + method + '@FnvSimpleCharacterState' for method in ('enter', 'leave', 'change', 'update')),
                    '?updateController@' + cls]
        assert [s.split('@@')[0] for s in table] == expected, table
        assert table[-1].endswith('@@UAEXPAX@Z')
        targets = references(table[-1])
        if state in ('Swimming', 'Jumping', 'Climbing', 'Projectile'):
            body, = [s for s in targets if s.startswith('?' + cls + '_Update@')]
            assert body in sections, body
        elif state == 'Flying':
            assert not targets
        else:
            assert any(s.startswith('?applyPending@PendingStateView@FnvCharacter@') for s in targets)
    print('Win32: verified registration order, reference handoff and seven nine-slot state tables')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', required=True, type=Path)
    parser.add_argument('--check-dispatch', action='store_true', help='also inspect the four Win32 state objects')
    parser.add_argument('--controller-build', type=Path, help='exercise the generated 005C0880 controller getter')
    parser.add_argument('--fall-build', type=Path, help='exercise the generated fall timer and reader')
    args = parser.parse_args()
    if args.check_dispatch:
        check_dispatch(args.build)
    sources = args.build.resolve() / 'sources'
    unit = (sources / 'src/staging/blk_00c60000_o2.cpp').read_text(encoding='latin1')
    start = unit.index('struct RefPtr\n{\n    hkReferencedObject* p;')
    end = unit.index('struct FUN_00c6cde0\n', start)
    manager = sources / 'src/havok/physics/utilities/charactercontrol/statemachine/hkpcharacterstatemanager.cpp'
    assert unit.count('DAT_01267bb8->registerState(') == 7
    pending = unit[unit.index('void FnvCharacter::PendingStateView::applyPending()'):unit.index('struct FUN_00c6cca0\n')]
    climb = (sources / 'src/staging/blk_00cc0000_od_o2_nood_variant.cpp').read_text(encoding='latin1')
    climb = climb[climb.index('class S_00cd3c20_Obj\n'):climb.index('struct ShapeVector\n')]
    assert 'DAT_010c4944' not in unit and 'DAT_010c496c' not in unit
    cl, env = find_msvc('x86')
    with TemporaryDirectory(ignore_cleanup_errors=True) as scratch:
        out = Path(scratch)
        (out / 'state_ref.inl').write_text(unit[start:end], encoding='latin1')
        (out / 'state_update.inl').write_text(pending + climb, encoding='latin1')
        additional = ()
        if args.controller_build:
            script = args.controller_build / 'sources/src/fallout_shared/tesscriptfunctions.cpp'
            text = script.read_text(encoding='latin1')
            first = text.index('int __fastcall FnvCharacter::controllerStateId(void* controller)')
            last = text.index('\n}', first) + 2
            (out / 'state_id.inl').write_text(text[first:last], encoding='latin1')
            additional = ('/DFNV_TEST_CONTROLLER_ID',)
        if args.fall_build:
            bodies = []
            for path, signature in (('fallout/ai/actor.cpp', 'float FnvCharacter::FallStateView::fallTime() const'),
                                    ('staging/blk_00c60000_o2.cpp', 'void FnvCharacter::FallStateView::updateFalling()')):
                text = (args.fall_build / 'sources/src' / path).read_text(encoding='latin1')
                first = text.index(signature)
                bodies.append(text[first:text.index('\n}', first) + 2])
            (out / 'fall_time.inl').write_text('\n'.join(bodies), encoding='latin1')
            additional += ('/DFNV_TEST_FALL_TIME',)
        objects = [compile_allocator(cl, env, out, sources), compile_global_new(cl, env, out, sources),
                   compile_support(cl, env, out, 'fnv_native_oei_io', (sources / 'include',),
                                   cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-')),
                   *compile_havok_memory(cl, env, out, sources, smoke=True)]
        for opt in ('/Od', '/O2'):
            test = compile_support(cl, env, out, 'havok_state_ref_smoke', (out, sources / 'include', manager.parent),
                                   cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4100', '/wd4201', opt, *additional))
            image = out / ('refs-' + opt[1:] + '.exe')
            subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:X86',
                            '/SUBSYSTEM:CONSOLE', '/INCREMENTAL:NO', '/OPT:REF', '/OUT:' + image.name,
                            test, *objects], cwd=out, env=env, check=True)
            subprocess.run([image], cwd=out, check=True, timeout=15)
            print('Win32', opt, 'Havok state reference checks passed')


if __name__ == '__main__':
    main()
