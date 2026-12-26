"""Win32 test of the generated CFE1D0 walker and real C66320 multiply."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from x64_hk_transformed import PROVIDER
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    quat = 'src/staging/blk_00c60000_od_o2_gf_nood_variant.cpp'
    with TemporaryDirectory(prefix='hk-transform-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        prepare_selected_tree(ROOT, src, [PROVIDER, quat], 'x86')
        q = (src / quat).read_text(encoding='latin1')
        start = q.index('static __forceinline __m128 cross3(')
        end = q.index('\n}', q.index('inline void hkVector4::setMul(', start))
        (temp / 'transform.inl').write_text(
            f'#include "{PROVIDER}"\n' + q[start:end+2], encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src), '/I' + str(src / 'include'),
                            str(ROOT / 'tools/x64/hk_transformed_smoke.cpp'), '/Fe:' + str(exe),
                            '/link', '/OPT:REF'], cwd=temp, env=env, check=True)
            try:
                subprocess.run([exe], cwd=temp, env=env, check=True, timeout=15)
            finally:
                release_image(exe)
            print('Win32', mode, 'identity, nested transforms, parent chain, flags and memory bounds passed')


if __name__ == '__main__':
    main()
