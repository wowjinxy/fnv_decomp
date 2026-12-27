"""Exercise native Win32 file operations and the screenshot's bitmap writes."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source


def operations():
    io = source('src/staging/blk_00ae0000_od.cpp')
    ctor = source('src/staging/blk_00b00000_od.cpp')
    shot = source('src/staging/blk_00860000_od.cpp')
    header = shot.index('struct SSBitmapHeader')
    start = shot.index('unsigned int uiOutPos = 0;', shot.index('BSSystemFile kFileLast'))
    end = shot.index('FormHeapFreeAndLog_00401030(pucBuffer);', start)
    return '\n'.join([
        method(ctor, 'BSSystemFile::BSSystemFile('),
        method(ctor, 'BSSystemFile::~BSSystemFile('),
        *(method(io, 'int BSSystemFile::' + op + '(')
          for op in ('OpenFile', 'DoFlush', 'DoRead', 'DoWrite')),
        method(io, 'void BSSystemFile::Close('),
        method(source('src/unmapped/getfilesizeex.cpp'), 'int BSSystemFile::DoGetSize('),
        method(source('src/unmapped/setfilepointerex.cpp'), 'int BSSystemFile::DoSeek('),
        method(source('src/fallout_shared/facegen/bsfacegenmodel.cpp'),
               'int BSSystemFile::GetFileSize('),
        shot[header:shot.index('};', header) + 2],
        'void Encode(BSSystemFile& kFileLast, unsigned uiWidth, unsigned uiHeightRes, '
        'unsigned uiBytesPerPixelOld, unsigned char* pucPixelsTmp, unsigned char* pucBuffer) {',
        shot[start:end], '}',
    ])


def run():
    cl, env = find_msvc('x86')
    support = ROOT / 'tools/x64'
    with TemporaryDirectory(prefix='fnv-system-file-') as tmp:
        out = Path(tmp)
        (out / 'system_bodies.inl').write_text(operations(), encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = out / ('file-' + mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + tmp, '/I' + str(support), str(support / 'system_file_smoke.cpp'),
                            '/Fe' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            assert is_native_image(exe, 'x86')
            case = out / mode
            case.mkdir()
            subprocess.run([str(exe)], cwd=case, check=True, timeout=20)
            release_image(exe)
            print(mode, 'Win32 file and bitmap checks passed')


if __name__ == '__main__':
    run()
