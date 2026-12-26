"""Exercise the native Win32 position method with isolated water and cell inputs."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from x64_sources import port_source


def main():
    cl, env = find_msvc('x86')
    path = 'src/fallout/ai/mobileobject.h'
    source = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    start = source.index('NiPoint3* MobileObject::GetPos() const')
    with TemporaryDirectory(ignore_cleanup_errors=True) as folder:
        directory = Path(folder)
        (directory / 'position.inl').write_text(source[start:source.index('#endif', start)], encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = directory / ('position-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', opt,
                            '/I' + folder, '/I' + str(ROOT / 'include'),
                            str(ROOT / 'tools/x64/mobile_position_smoke.cpp'), '/Fe:' + str(image)],
                           cwd=folder, env=env, check=True)
            subprocess.run([image], cwd=folder, check=True, timeout=15)
            print('Win32', opt, 'mobile position checks passed')


if __name__ == '__main__':
    main()
