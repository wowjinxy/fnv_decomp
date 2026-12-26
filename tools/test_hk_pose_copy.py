"""Check both Win32 pose setters against the actual CB1260 implementation."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_vector_checks import release_image
from x64_hk_runtime_storage import STRING
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    pose = 'src/staging/blk_00cc0000_o2.cpp'
    with TemporaryDirectory(prefix='hk-pose-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        prepare_selected_tree(ROOT, src, [STRING, pose], 'x86')
        strings = (src / STRING).read_text(encoding='latin1')
        code = function(strings, '// @fnv 0x00cb1260')
        methods = (src / pose).read_text(encoding='latin1')
        for marker in ('0x00cd9f10', '0x00cd9f60'):
            code += function(methods, '// @fnv ' + marker)
        (temp / 'pose.inl').write_text(code, encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/MT', '/EHsc', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'),
                            str(ROOT / 'tools/x64/hk_pose_copy_smoke.cpp'), '/Fe:' + str(exe)],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'local and model pose copies, flags and overlap passed')


if __name__ == '__main__':
    main()
