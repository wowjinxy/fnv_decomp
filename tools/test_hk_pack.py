"""Exercise the Win32 binary packfile header generator with a recording sink."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_vector_checks import release_image
from x64_hk_pack import BINARY, PACK, STRINGS
from x64_hk_classes import INIT, REFLECTION


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path, required=True)
    sources = parser.parse_args().build.resolve() / 'sources'
    cl, env = find_msvc('x86')
    strings, pack, binary = [(sources / name).read_text(encoding='latin1')
                             for name in (STRINGS, PACK, BINARY)]
    init = (sources / INIT).read_text(encoding='latin1')
    reflection = (sources / REFLECTION).read_text(encoding='latin1')
    code = '#include <fnv_win32_hk_classes.inl>\n'
    code += function(reflection, '// @fnv 0x00d472a0')
    for addr, name in (('0126c698', 'hkPackfileSectionHeaderClass'), ('0126c6c8', 'hkPackfileHeaderClass')):
        start = init.index(f'static char g_{addr}_name[]')
        end = init.index(');', init.index(f'hkClass {name} = makePlainDescriptor(', start))
        code += init[start:end + 2] + '\n'
    code += ''.join(function(strings, '// @fnv 0x00' + addr)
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
