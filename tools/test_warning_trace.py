"""Check silent Win32 warnings and the optional context trace at both optimization levels."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image


def main():
    compiler, env = find_msvc('x86')
    with TemporaryDirectory(prefix='warning-') as directory:
        for optimize in ('/Od', '/O2'):
            for enabled in (0, 1):
                exe = Path(directory) / f'warnings-{optimize[1:]}-{enabled}.exe'
                subprocess.run([compiler, '/nologo', '/EHsc', '/MT', optimize,
                                f'/DFNV_TRACE_WARNINGS={enabled}', str(ROOT / 'tools/x64/warning_smoke.cpp'),
                                '/Fe' + str(exe)], cwd=directory, env=env, check=True)
                subprocess.run([exe], cwd=directory, check=True, timeout=15)
                release_image(exe)
                print(f'Win32 {optimize} trace={enabled}: passed')


if __name__ == '__main__':
    main()
