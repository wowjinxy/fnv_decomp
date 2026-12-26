"""Test Win32 Havok text from the generated units against a recording writer."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_vector_checks import release_image
from x64_hk_text import MESH, PRINTF, STREAM, STRINGS


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path, required=True)
    sources = parser.parse_args().build.resolve() / 'sources'
    cl, env = find_msvc('x86')
    code = ''.join(function((sources / unit).read_text(encoding='latin1'), '// @fnv 0x00' + addr)
                   for unit, addr in ((STRINGS, 'cb10d0'), (STRINGS, 'cb0f50'), (STRINGS, 'cb0f60'), (STREAM, 'cc0080'),
                                      (STREAM, 'cc01c0'), (MESH, 'cc0280'), (PRINTF, 'cc0410')))
    with TemporaryDirectory(prefix='hk-text-') as tmp:
        work = Path(tmp)
        (work / 'hk_text_methods.inl').write_text(code, encoding='latin1')
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + opt,
                            '/I' + tmp, '/I' + str(sources / 'include'),
                            str(ROOT / 'tools/x64/hk_text_smoke.cpp'), '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', opt, 'integer, string dispatch and bounded formatting passed')


if __name__ == '__main__':
    main()
