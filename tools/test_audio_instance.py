"""Win32 checks of the BS audio getter and the media timer read."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section


def run():
    cl, env = find_msvc('x86')
    bodies = [
        section('src/fallout_shared/tes.cpp', 'BSAudio* DAT_011f6d98;',
                last='BSAudio* BSAudio::QInstance()'),
        section('src/fallout/interface/forenderedmenu.cpp', 'unsigned int BSAudio::GetSynchTime()'),
    ]
    with TemporaryDirectory(prefix='audio-instance-') as folder:
        out = Path(folder)
        (out / 'audio_instance_bodies.inl').write_text('\n'.join(bodies), encoding='latin1')
        exe = out / 'audio_instance.exe'
        for opt in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/FIintrin.h', opt,
                            '/I' + str(out), '/I' + str(ROOT / 'include'),
                            str(ROOT / 'tools/x64/audio_instance_smoke.cpp'), '/Fe' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 audio test image')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: null, switch, timer bits, and clear passed')


if __name__ == '__main__':
    run()
