"""Run the native Win32 lock, access check and ownership routines."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_locks import BROAD, CHECK, DISABLE, LOCK, THREAD_ID, WORLD
from x64_sources import prepare_selected_tree


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path)
    opts = parser.parse_args()
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-locks-') as folder:
        temp = Path(folder)
        if opts.build:
            src = opts.build.resolve() / 'sources'
        else:
            src = temp / 'sources'
            prepare_selected_tree(ROOT, src, [BROAD, CHECK, DISABLE, LOCK, THREAD_ID, WORLD], 'x86')

        # Isolate the actual thread-check functions from unrelated staging code.
        def read(unit):
            return (src / unit).read_text(encoding='latin1')

        check = read(CHECK)
        impl = function(read(THREAD_ID), '// @fnv 0x00d87a40')
        for address in ('00c911d0', '00c911f0', '00c91210', '00c91230'):
            impl += function(read(WORLD), '// @fnv 0x' + address)
        impl += next(line for line in read(WORLD).splitlines()
                     if line.startswith('inline hkMultiThreadCheck::hkMultiThreadCheck()')) + '\n'
        impl += check[check.index('static FnvHkLock* checkLock'):check.index('struct FUN_00cf6d50_cls')]
        impl += check[check.index('inline hkCriticalSectionLock::hkCriticalSectionLock(void*'):check.index('struct CC9F10Shape')]
        impl += check[check.index('namespace fnv_00cf6d60 {'):check.index('}  // namespace fnv_00cf6d60') + 1]
        (temp / 'checks.inl').write_text(impl, encoding='latin1')
        # Instantiate the abstract base only for its lifecycle. Any collision
        # dispatch would invalidate this test, so fail on every pure slot.
        methods = [line.split(' = 0;')[0] + ' override { std::abort(); }'
                   for line in read('include/hkpBroadPhase.h').splitlines()
                   if line.strip().startswith('virtual ') and line.endswith(' = 0;')]
        assert len(methods) == 25
        (temp / 'collision_traps.inl').write_text('\n'.join(methods), encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_locks_smoke.cpp'),
                            *[str(src / unit) for unit in (LOCK, DISABLE, BROAD)],
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'locking, thread marks, reset, failed allocation and teardown passed')


if __name__ == '__main__':
    main()
