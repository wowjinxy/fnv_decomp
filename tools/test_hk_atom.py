"""Win32 contact atom storage, point streams and growth/shrink thresholds."""
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_atom import ATOM, COPY, DATA
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-atom-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        prepare_selected_tree(ROOT, src, [ATOM, COPY, DATA], 'x86')
        assert 'fnv_win32_hk_atom_copy.inl' in (src / COPY).read_text(encoding='latin1')
        expand = function((src / DATA).read_text(encoding='latin1'), '// @fnv 0x00d92690')
        (temp / 'expand.inl').write_text(expand)
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_atom_smoke.cpp'), str(src / ATOM),
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF', 'advapi32.lib'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'contact atom allocation, copy, expansion and shrink passed')


if __name__ == '__main__':
    main()
