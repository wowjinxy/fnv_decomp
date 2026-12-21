"""Verify the native combat-location descriptors without opening any game files."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section


def run():
    cl, env = find_msvc('x86')
    table = section('src/fallout/ai/combat/combatproceduremove.cpp',
                    'const CombatLocationInfo g_combatLocationInfo[22]', end='\n};')
    with TemporaryDirectory(prefix='combat-location-') as tmp:
        out = Path(tmp)
        (out / 'locations.cpp').write_text('#include "CombatLocationInfo.h"\n' + table, encoding='ascii')
        for opt in ('/Od', '/O2'):
            exe = out / 'locations.exe'
            subprocess.run([cl, '/nologo', '/MT', '/std:c++17', '/W4', '/WX', opt,
                            '/I' + str(ROOT / 'include'), 'locations.cpp',
                            str(ROOT / 'tools/x64/combat_locations_smoke.cpp'), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a native Win32 image')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=10)
            print('Win32', opt, 'all 22 combat location flag records and radii passed')


if __name__ == '__main__':
    run()
