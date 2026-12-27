"""Isolated Win32 material setter/reader checks using the native overlay header."""
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from x64_sources import port_source


def run():
    path = 'include/NiMaterialProperty.h'
    native = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    # Replace the parent include only. The production compilation independently
    # checks the actual inherited layout with the same static_asserts.
    fixture = native.replace('#include "NiProperty.h"', '')
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-material-') as folder:
        out = Path(folder)
        color = 'include/NiColor.h'
        (out / 'NiColor.h').write_text(port_source((ROOT / color).read_text(encoding='latin1'),
                                                  color, 'x86'), encoding='latin1')
        (out / 'material_fixture.h').write_text(fixture, encoding='latin1')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + folder, '/I' + str(ROOT / 'include'),
                            str(ROOT / 'tools/x64/material_smoke.cpp'), '/Fe:' + str(image),
                            '/link', '/MACHINE:X86', '/INCREMENTAL:NO'], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise ValueError('expected Win32 image')
            subprocess.run([image], cwd=out, check=True, timeout=15)
            # A short-lived image mapping can outlast the process on Windows.
            for attempt in range(21):
                try:
                    image.unlink()
                    break
                except PermissionError:
                    if attempt == 20:
                        raise
                    time.sleep(0.1)


if __name__ == '__main__':
    run()
