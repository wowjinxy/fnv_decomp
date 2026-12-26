"""Win32 pair lookup, sector ownership, and removal callback order."""
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_vector_checks import release_image
from x64_hk_pair import AGENT, ENTRIES, MACHINE
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-pair-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        prepare_selected_tree(ROOT, src, [AGENT, ENTRIES, MACHINE], 'x86')
        assert 'fnv_win32_hk_pair_remove.inl' in (src / AGENT).read_text(encoding='latin1')
        assert 'fnv_win32_hk_pair_lookup.inl' in (src / ENTRIES).read_text(encoding='latin1')
        lookup = function((src / MACHINE).read_text(encoding='latin1'), '// @fnv 0x00cfdd70')
        (temp / 'pair_lookup.inl').write_text(lookup)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'),
                            str(ROOT / 'tools/x64/hk_pair_smoke.cpp'), '/Fe:' + str(exe), '/link', '/OPT:REF'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'pair lookup, sector ownership and removal order passed')


if __name__ == '__main__':
    main()
