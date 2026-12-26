"""Run the Win32 position query with the generated proxy and slot-37 methods."""

import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from link_x64 import compile_support


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', required=True, type=Path)
    parser.add_argument('--shape-build', type=Path, help='also check the generated 00CAC980 getter')
    parser.add_argument('--object-build', type=Path, help='also check typed 00620B80 reads')
    args = parser.parse_args()
    sources = args.build.resolve() / 'sources'
    query = (sources / 'src/havok/physics/utilities/charactercontrol/characterproxy/hkpcharacterproxy.cpp').read_text(encoding='latin1')
    dispatch = (sources / 'src/staging/blk_00c80000_o2.cpp').read_text(encoding='latin1')
    first = query.index('const void* FnvCharacter::ProxyPosition::get() const')
    body = query[first:query.index('\n}', first) + 2]
    start = dispatch.index('struct FnvCpu_FUN_00c89720_CpuInterface\n')
    end = dispatch.index('\n}', dispatch.index('void __fastcall FnvCharacter::markRead(', start)) + 2
    body += '\n' + dispatch[start:end]
    if args.shape_build:
        shape = (args.shape_build / 'sources/src/staging/blk_00ca0000_o2.cpp').read_text(encoding='latin1')
        first = shape.index('FnvCharacter::ProxyPosition::Phantom* FnvCharacter::ProxyPosition::shapePhantom() const')
        body += '\n#define FNV_TEST_PHANTOM\n' + shape[first:shape.index('\n}', first) + 2]
    if args.object_build:
        root = args.object_build / 'sources/src/fallout_shared'
        body += '\n#define FNV_TEST_OBJECT\n#include "fnv_win32_havok_object.h"\n#include "NavMeshCollection.h"\n'
        for file, signature in [('tesdatahandler.cpp', 'unsigned int __fastcall GetNavMeshCollectionFlags('),
                                ('bipedanim.cpp', 'int __fastcall Bipedanim_GetReferenceFlagsOrZero(')]:
            source = (root / file).read_text(encoding='latin1')
            first = source.index(signature)
            body += source[first:source.index('\n}', first) + 2] + '\n'
    cl, env = find_msvc('x86')
    with TemporaryDirectory(ignore_cleanup_errors=True) as scratch:
        out = Path(scratch)
        (out / 'proxy_methods.inl').write_text(body, encoding='latin1')
        for opt in ('/Od', '/O2'):
            test = compile_support(cl, env, out, 'havok_position_smoke', (out, sources / 'include'),
                                   cxx=True, options=('/std:c++17', '/wd4201', '/wd4458', opt))
            image = out / ('pos-' + opt[1:] + '.exe')
            subprocess.run([Path(cl).with_name('link.exe'), '/NOLOGO', '/MACHINE:X86',
                            '/SUBSYSTEM:CONSOLE', '/INCREMENTAL:NO', '/OUT:' + image.name, test],
                           cwd=out, env=env, check=True)
            subprocess.run([image], cwd=out, check=True, timeout=15)
            print('Win32', opt, 'proxy position, rotation and read order passed')


if __name__ == '__main__':
    main()
