"""Check Win32 world listener lifecycle using the production allocator."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from test_aabb_index import function
from x64_hk_debugger import WORLD, CONTEXT
from x64_sources import prepare_selected_tree


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-context-') as folder:
        temp = Path(folder)
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = temp / 'sources'
            prepare_selected_tree(ROOT, src, [WORLD, CONTEXT], 'x86')
        world = (src / WORLD).read_text(encoding='latin1')
        assert 'fnv_win32_hk_world_listeners.inl' in world
        inc = src / 'include'
        context = (src / CONTEXT).read_text(encoding='latin1')
        assert 'fnv_win32_hk_context_worlds.inl' in context
        assert '::new (pNewElem) SnapshotConfig;' in context
        methods = function(world, 'template <typename T>\n__forceinline void hkArrayUtil::constructWithCopy(')
        methods += function(context, 'template <typename T> __forceinline void hkArrayBase<T>::removeAt(')
        methods += function(world, 'template <typename T>\n__forceinline void hkArrayBase<T>::_pushBack(')
        methods += function((inc / 'fnv_native_world_border.inl').read_text(encoding='latin1'),
                            'void hkpWorld::hkpWorld_addWorldDeletionListener(')
        methods += function((inc / 'fnv_native_world_callbacks.inl').read_text(encoding='latin1'),
                            'template<class Listener, class Arg>\nvoid NotifyWorld(')
        (temp / 'context_methods.inl').write_text(methods, encoding='latin1')
        config = world[world.index('struct HkRefPtr {'):world.index('struct MatchAllocator {')]
        config += world[world.index('#include "fnv_win32_hk_config_copy.h"'):]
        (temp / 'world_copy.inl').write_text(config, encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_context_smoke.cpp'),
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'locks, dispatch, owner changes, inspection and configuration lifetime passed')


if __name__ == '__main__':
    main()
