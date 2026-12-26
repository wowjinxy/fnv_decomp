"""Check Win32 world listener lifecycle using the production allocator."""
import argparse
import re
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
            prepare_selected_tree(ROOT, src, [WORLD, CONTEXT, 'src/staging/blk_00c60000_o2.cpp',
                                              'src/gamebryo2.2/corelibs/nimain/nistream.cpp'], 'x86')
        stream = (src / 'src/gamebryo2.2/corelibs/nimain/nistream.cpp').read_text(encoding='latin1')
        assert 'fnv_win32_hk_game_config.inl' in stream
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
        start = world.index('struct HkRefPtr {')
        config = world[start:world.index('extern "C" unsigned __int64 __rdtsc();', start)]
        config += world[world.index('#include "fnv_win32_hk_config_copy.h"'):
                        world.index('#include "fnv_win32_hk_collection.inl"')]
        (temp / 'world_copy.inl').write_text(config, encoding='latin1')
        stage = (src / 'src/staging/blk_00c60000_o2.cpp').read_text(encoding='latin1')
        owner = stage[stage.index('class C687B0Listener;'):stage.index('// @fnv 0x00c687b0')]
        # Only the isolated receiver needs a vtable. Trap any calls outside
        # the verified +94 getter; keep the production function body intact.
        owner, slots = re.subn(r'(virtual void VFunc\w+\(\));', r'\1 { assert(false); }', owner)
        assert slots == 0x94 // 4
        owner += function(stage, 'C687B0Listener* C687B0Owner::GetOrCreateListener(')
        (temp / 'game_owner.inl').write_text(owner, encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_context_smoke.cpp'),
                            str(ROOT / 'tools/x64/fnv_settings.cpp'),
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF', 'advapi32.lib'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'locks, dispatch, owner changes, inspection and configuration lifetime passed')


if __name__ == '__main__':
    main()
