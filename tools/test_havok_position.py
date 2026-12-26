"""Run the Win32 position query with the generated proxy and slot-37 methods."""

import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from link_x64 import compile_support


def routine(path, start, signature=None):
    source = path.read_text(encoding='latin1')
    first = source.index(start)
    return source[first:source.index('\n}', source.index(signature or start, first)) + 2] + '\n'


def velocity_methods(build, scale):
    src = build / 'sources/src'
    root = Path(__file__).resolve().parents[1] / 'src'
    units = scale / 'sources/src/staging/blk_00440000_od.cpp'
    return ('\n#define FNV_TEST_VELOCITY\n#include "fnv_win32_havok_object.h"\n'
            '#include "fnv_win32_havok_component.inl"\n#include "NiPoint3.h"\n'
            + routine(units, 'void* __cdecl hkVector4_getZero()')
            + routine(units, 'float HK2NI(float afValue)')
            + routine(root / 'havok/physics/utilities/charactercontrol/statemachine/hkpcharactercontext.cpp',
                      'inline float hkSimdReal::getReal() const')
            + routine(root / 'bshavok/bhkconvert.h', 'NiPoint3& SetNiPoint3FromHkVector4(')
            + routine(src / 'staging/blk_00ca0000_o2.cpp', 'const char* FnvCharacter::ProxyPosition::linearVelocity()')
            + routine(src / 'fallout/ai/actor.cpp', 'struct HolderFUN\n{\n    void bhkCharacterProxy_GetLinearVelocity(',
                      'void HolderFUN::bhkCharacterProxy_GetLinearVelocity(')
            + routine(src / 'fallout/magic/bhkcharacterlistenerspell.cpp', 'struct Holder00807080\n',
                      'const char* Holder00807080::bhkCharacterProxy_GethkLinearVelocity('))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', required=True, type=Path)
    parser.add_argument('--shape-build', type=Path, help='also check the generated 00CAC980 getter')
    parser.add_argument('--object-build', type=Path, help='also check typed 00620B80 reads')
    parser.add_argument('--velocity-build', type=Path, help='check the generated velocity wrappers')
    parser.add_argument('--scale-build', type=Path, help='build containing 004587D0 and 00458B20')
    parser.add_argument('--box-build', type=Path, help='check box half-extents and collision-object velocity')
    parser.add_argument('--identity-build', type=Path, help='check the Win32 quaternion and getter')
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
    if args.velocity_build:
        body += velocity_methods(args.velocity_build, args.scale_build or args.velocity_build)
    if args.box_build:
        if not args.velocity_build:
            parser.error('--box-build requires --velocity-build')
        src = args.box_build / 'sources/src'
        high = src / 'fallout/ai/highprocess.cpp'
        collision = src / 'bshavok/bhkcollisionobject_h_unit_o2_variant.cpp'
        point = Path(__file__).resolve().parents[1] / 'src/gamebryo2.2/corelibs/nimain/nipoint3.cpp'
        body += '\n#define FNV_TEST_BOX\n#include "WeaponObject.h"\n'
        body += next(line for line in point.read_text().splitlines() if line.startswith('const NiPoint3 NiPoint3::ZERO')) + '\n'
        body += routine(high, 'static const hkVector4& __fastcall boxHalfExtents(')
        body += routine(high, 'struct S5620 {', 'NiPoint3 S5620::GetNiPoint3()')
        body += routine(collision, 'void* WeaponObject::GetTranslation(void* a1)')
    if args.identity_build:
        src = args.identity_build / 'sources/src'
        body += '\n#define FNV_TEST_IDENTITY\n#include "hkQuaternion.h"\n'
        body += '#include "fnv_win32_havok_identity.inl"\n#include "fnv_win32_havok_zero.h"\n'
        body += routine(src / 'staging/blk_00620000_od.cpp', 'const hkQuaternion& __cdecl FnvHavok::identityRotation()')
        body += routine(src / 'havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.cpp',
                        'inline const hkQuaternion& __cdecl hkQuaternion::GetIdentityTransform()')
        body += routine(src / 'staging/blk_00cc0000_o2.cpp', 'namespace fnv_00cc4500 {',
                        'FUN_00cc4500_cls* FUN_00cc4500_cls::hkAngularDashpotActionCinfo_hkAngularDashpotActionCinfo()')
        body += '}\n'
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
            print('Win32', opt, 'proxy position, rotation, vector assignment and shape info passed')


if __name__ == '__main__':
    main()
