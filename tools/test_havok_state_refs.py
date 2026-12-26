"""Check generated character state registration and lifetime with native Havok memory."""

import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from link_x64 import compile_allocator, compile_global_new, compile_havok_memory, compile_support


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', required=True, type=Path)
    sources = parser.parse_args().build.resolve() / 'sources'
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
        objects = [compile_allocator(cl, env, out, sources), compile_global_new(cl, env, out, sources),
                   compile_support(cl, env, out, 'fnv_native_oei_io', (sources / 'include',),
                                   cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-')),
                   *compile_havok_memory(cl, env, out, sources, smoke=True)]
        for opt in ('/Od', '/O2'):
            test = compile_support(cl, env, out, 'havok_state_ref_smoke', (out, sources / 'include', manager.parent),
                                   cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4100', '/wd4201', opt))
            image = out / ('refs-' + opt[1:] + '.exe')
            subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:X86',
                            '/SUBSYSTEM:CONSOLE', '/INCREMENTAL:NO', '/OPT:REF', '/OUT:' + image.name,
                            test, *objects], cwd=out, env=env, check=True)
            subprocess.run([image], cwd=out, check=True, timeout=15)
            print('Win32', opt, 'Havok state reference checks passed')


if __name__ == '__main__':
    main()
