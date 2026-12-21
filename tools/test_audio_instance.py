"""Win32 checks of the audio singleton, sync timer callbacks and worker pause decision."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import native, section


def run():
    cl, env = find_msvc('x86')
    stage = 'src/staging/blk_00820000_od.cpp'
    worker = native(stage)
    timer = worker.index('BSAudio::QInstance()->IsSynchTimerPaused()')
    start = worker.rindex('else if (', 0, timer) + len('else if (')
    end = worker.index(')\n', timer)
    bodies = [
        section('src/fallout_shared/tes.cpp', 'BSAudio* DAT_011f6d98;',
                last='BSAudio* BSAudio::QInstance()'),
        section('src/fallout/interface/forenderedmenu.cpp', 'unsigned int BSAudio::GetSynchTime()'),
        section('src/fallout/audio/falloutaudiomedia.cpp', 'unsigned char DAT_011dd312;', end=';'),
        section(stage, 'bool BSAudioSyncTimer::IsPaused()'),
        section(stage, 'bool BSAudio::IsSynchTimerPaused()'),
        section('src/staging/blk_00ac0000_od.cpp', 'void BSAudio::PauseSynchTimer()'),
        section('src/bsaudio/bsaudio.cpp', 'void BSAudio::UnPauseSynchTimer()'),
    ]
    with TemporaryDirectory(prefix='audio-instance-') as folder:
        out = Path(folder)
        (out / 'audio_instance_bodies.inl').write_text('\n'.join(bodies), encoding='latin1')
        (out / 'audio_worker_pause.inl').write_text('return ' + worker[start:end] + ';\n', encoding='latin1')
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
            print(f'Win32 {opt}: singleton, sync timer flags, callback order and worker pause gate passed')


if __name__ == '__main__':
    run()
