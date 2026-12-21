#!/usr/bin/env python3
"""Exercise Win32 media attenuation and the worker's millibel conversion without a playback device."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import native, section


def run():
    media = 'src/fallout/audio/falloutaudiomedia.cpp'
    renderer = 'src/fallout_shared/renderer.cpp'
    audio = 'src/bsaudio/bsaudio.cpp'
    settings = 'tools/x64/fnv_settings.cpp'
    worker = native('src/staging/blk_00820000_od.cpp')
    prefix = 'audio3->put_Volume('
    start = worker.index(prefix + 'volumeA') + len(prefix)
    end = worker.index(');', start)
    bodies = [
        section(settings, 'Setting::Setting(const char* key, float value)', end='\n'),
        section(settings, 'Setting::~Setting()'),
        section(settings, 'float* Setting::Float()', end='}'),
        section('src/fallout_shared/tes.cpp', 'BSAudio* DAT_011f6d98;', last='BSAudio* BSAudio::QInstance()'),
        section(audio, 'float BSAudio::GetMasterVolume()'),
        section(audio, 'float BSAudio::GetMusicVolume()'),
        section(audio, 'float BSAudio::GetMusicVolume_00ad7ab0()'),
        section(renderer, 'float __cdecl powf_004dd150(float _X, float _Y)'),
        section(renderer, 'float pow_004dd130(float _X, float _Y)'),
        section(media, 'float __cdecl Falloutaudiomedia_ForwardCall_0082fff0(float value)'),
        section(media, 'float log_0082ffd0(float _X)'),
        section(media, 'float __cdecl ComputeAttenuatedVolume(int aeMediaType, float attenuation)'),
        section('src/staging/blk_00ae0000_od.cpp', 'struct AudioAttenuation',
                last='void AudioAttenuation::SetAttenuationValues('),
    ]
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    with TemporaryDirectory(prefix='fnv-media-volume-') as temp:
        out = Path(temp)
        env.update(TEMP=temp, TMP=temp)
        (out / 'media_volume_bodies.inl').write_text('\n'.join(bodies), encoding='latin1')
        (out / 'worker_millibels.inl').write_text('return ' + worker[start:end] + ';\n', encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = out / 'media_volume.exe'
            subprocess.run([
                cl, '/nologo', '/MT', '/std:c++17', '/EHsc', '/UNDEBUG', '/FIintrin.h', opt,
                '/I' + temp, '/I' + str(ROOT / 'include'), '/I' + str(runtime),
                str(runtime / 'media_volume_smoke.cpp'), '/Fe:' + str(image),
                '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 media volume test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: media routing, bounds, worker millibels and five attenuation fields passed')


if __name__ == '__main__':
    run()
