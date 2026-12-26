"""Exercise the Win32 binary packfile header generator with a recording sink."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_vector_checks import release_image
from x64_hk_pack import BINARY, PACK, STRINGS


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path, required=True)
    sources = parser.parse_args().build.resolve() / 'sources'
    cl, env = find_msvc('x86')
    strings, pack, binary = [(sources / name).read_text(encoding='latin1')
                             for name in (STRINGS, PACK, BINARY)]
    code = ''.join(function(strings, '// @fnv 0x00' + addr)
                   for addr in ('cb10b0', 'cb1260', 'cb1280', 'cb0f60'))
    code += function(pack, '// @fnv 0x00dbda20')
    code += binary[binary.index('struct Dbc860Triple'):binary.index('volatile int g_dbc860_value;')]
    with TemporaryDirectory(prefix='hk-pack-') as tmp:
        work = Path(tmp)
        (work / 'pack_methods.inl').write_text(code, encoding='latin1')
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + opt,
                            '/I' + tmp, '/I' + str(sources / 'include'),
                            str(ROOT / 'tools/x64/hk_pack_smoke.cpp'), '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', opt, 'packfile version, 64-byte header and initial fixups passed')


if __name__ == '__main__':
    main()
