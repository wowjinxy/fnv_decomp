"""Exercise real Win32 process creation, listener transitions and destruction."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_support
from test_aabb_index import function, unit
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_debugger import WORLD, CONTEXT
from x64_sources import prepare_selected_tree
from x86_havok_listeners import DTOR, FILTER, TREE
from x86_island_viewer import SOURCES, POST, CLIP, CONTACT, TOI, CONSTRAINT
from x86_shape_display import SHAPE


def shape_methods(tree):
    text = (tree / SHAPE).read_text(encoding='latin1')

    def part(a, b):
        start = text.index(a)
        return text[start:text.index(b, start + len(a))]

    return '\n'.join([
        '#include <fnv_win32_hk_ptr_insert.inl>',
        '#include <fnv_win32_hk_world_listeners.inl>',
        '#include <fnv_win32_shape_viewer.inl>',
        part('using FnvPhysics::ViewerWorlds;', 'struct S_00c6d840_Pair'),
        part('struct FUN_00d655e0_Item', '#include "fnv_win32_shape_viewer.inl"'),
        part('struct Adjustor {', '// @fnv 0x00d661d0'),
        part('struct FUN_00d66160_cls', 'struct D66180PropertyValue'),
        part('namespace fnv_00d65750 {', '// Remove a displayed entity'),
        part('static_assert(offsetof(fnv_00d65750::Shell,', 'void hkpShapeDisplayViewer::EntityRemovedCallback'),
    ])


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='viewer-') as folder:
        temp = Path(folder)
        tree = temp / 'sources'
        prepare_selected_tree(ROOT, tree, [*SOURCES, TOI, CONSTRAINT, SHAPE], 'x86')
        inc = tree / 'include'
        assert '::postSimulationCallback(hkpWorld* raw)' in (tree / POST).read_text()
        assert 'hkClipEdgeAgainstPlanes(' in (tree / CLIP).read_text()
        worlds = (inc / 'fnv_win32_hk_context_worlds.inl').read_text()
        world = unit(WORLD)
        process = unit('src/havok/common/visualize/process/hkinspectprocess.cpp')
        methods = function(process, 'inline hkProcess::hkProcess(')
        methods += process[process.index('inline hkProcess::~hkProcess('):process.index('// @fnv 0x00ddb2f0')]
        methods += function(unit(FILTER), 'int __cdecl hkString_strCmp(const char* pcA,')
        methods += DTOR + ' {}\n'
        assert DTOR + ' {}' in unit(TREE)
        methods += function(world, 'template <typename T>\n__forceinline void hkArrayUtil::constructWithCopy(')
        methods += function(unit(CONTEXT), 'template <typename T> __forceinline void hkArrayBase<T>::removeAt(')
        methods += function(world, 'template <typename T>\n__forceinline void hkArrayBase<T>::_pushBack(')
        methods += function((inc / 'fnv_native_world_border.inl').read_text(),
                            'void hkpWorld::hkpWorld_addWorldPostSimulationListener(')
        methods += worlds[worlds.index('namespace FnvPhysics {'):worlds.index('// @fnv 0x00cd2530')] + '}\n'
        contact = (tree / CONTACT).read_text()
        methods += '#include "hkpContactPointViewer.h"\n'
        methods += contact[contact.index('#include "fnv_win32_contact_callbacks.inl"'):contact.index('extern "C"')]
        toi = (tree / TOI).read_text()
        methods += '#include <fnv_win32_toi_viewer.inl>\n'
        methods += toi[toi.index('class S00d68670_hkBool {'):]
        assert '#include "fnv_win32_constraint_viewer.inl"' in (tree / CONSTRAINT).read_text()
        methods += '\n#include <fnv_win32_constraint_viewer.inl>\n'
        methods += shape_methods(tree)
        (temp / 'methods.inl').write_text(methods, encoding='latin1')
        support = native_support(cl, env, temp, tree, reflection=False)
        support.append(compile_support(cl, env, temp, 'fnv_native_havok_process', (inc,), cxx=True,
                                       options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4100', '/O2', '/Gy')))
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(inc), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/island_viewer_smoke.cpp'),
                            str(ROOT / 'tools/x64/fnv_settings.cpp'),
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF', 'advapi32.lib'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'viewer dispatch and release passed')


if __name__ == '__main__':
    run()
