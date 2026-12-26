"""Test Win32 Havok text from the generated units against a recording writer."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_vector_checks import release_image
from x64_hk_text import MESH, PRINTF, STREAM, STRINGS
from x64_hk_writers import HULL, POINTER, SCALARS


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path, required=True)
    sources = parser.parse_args().build.resolve() / 'sources'
    cl, env = find_msvc('x86')
    methods = {
        STRINGS: ('cb10d0', 'cb0f50', 'cb0f60'),
        STREAM: ('cc0080', 'cc01c0'),
        MESH: ('cc0280',),
        PRINTF: ('cc0410',),
        POINTER: ('cc0120',),
        HULL: ('cc02d0',),
        SCALARS: ('cc0170', 'cc01e0', 'cc0230', 'cc0320', 'cc0370', 'cc03c0'),
    }
    code = ''
    for unit, addresses in methods.items():
        text = (sources / unit).read_text(encoding='latin1')
        if unit == SCALARS:
            code += text[text.index('struct CcScratch8 {'):text.index('// @fnv 0x00cc0230')]
        code += ''.join(function(text, '// @fnv 0x00' + addr) for addr in addresses)
    stream = (sources / STREAM).read_text(encoding='latin1')
    code += function(stream, '__declspec(nothrow) hkOstream& hkOstream::operator<<(')
    code += function(stream, 'hkErrStream& hkErrStream::operator<<(')
    hull = (sources / HULL).read_text(encoding='latin1')
    report = function(hull, 'static void reportHullState(')
    with TemporaryDirectory(prefix='hk-text-') as tmp:
        work = Path(tmp)
        (work / 'hk_text_methods.inl').write_text(code, encoding='latin1')
        (work / 'hk_report.inl').write_text(report, encoding='latin1')
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + opt,
                            '/I' + tmp, '/I' + str(sources / 'include'),
                            str(ROOT / 'tools/x64/hk_text_smoke.cpp'), '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', opt, 'scalar, pointer, string dispatch and bounded formatting passed')


if __name__ == '__main__':
    main()
