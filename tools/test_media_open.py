#!/usr/bin/env python3
"""Exercise the Win32 media-open path with no playback device or game files."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import native, section


def run(build):
    media = 'src/fallout/audio/falloutaudiomedia.cpp'
    source = (build / 'sources' / media).read_text(encoding='latin1') if build else native(media)
    start = source.index('// @fnv 0x008300c0')
    body = source[start:source.index('\n}', start) + 2]
    if 'FalloutAudioMedia::PlayMedia(' not in body:
        raise RuntimeError('Expected the shared PlayMedia definition at PC 008300C0')
    runtime = ROOT / 'tools/x64'
    audio = 'src/bsaudio/bsaudio.cpp'
    settings = 'tools/x64/fnv_settings.cpp'
    threads = 'tools/x64/fnv_native_media_threads.cpp'
    renderer = 'src/fallout_shared/renderer.cpp'
    support = [
        section(media, 'char DAT_011dd0f0[260];', 'int DAT_011dd370;', end=';'),
        section(threads, 'int DAT_011dd36c = 0;', end=';'),
        section(threads, 'std::atomic<int> nextTrack{1};', end=';'),
        section(threads, 'int FnvMedia::NextTrack()', end='}'),
        section('src/generated/global_object_initializers.cpp', 'FalloutMediaLock g_011dd3d8;', end=';'),
        section(media, 'void __cdecl FalloutAudioMedia_MediaAccessEnter()'),
        section(media, 'void __cdecl FalloutAudioMedia_MediaAccessLeave()'),
        section('src/fallout/misc/taskqueueinterface.cpp', 'void TaskQueueInterface::CopyStringToBuffer('),
        section('src/fallout/interface/menus/startmenu.cpp', 'void __cdecl FalloutAudioMedia_MediaClear()'),
        section('src/fallout_shared/tes.cpp', 'BSAudio* DAT_011f6d98;', last='BSAudio* BSAudio::QInstance()'),
        section('src/fallout/interface/forenderedmenu.cpp', 'unsigned int BSAudio::GetSynchTime()'),
        section(settings, 'Setting::Setting(const char* key, float value)', end='\n'),
        section(settings, 'Setting::~Setting()'),
        section(settings, 'float* Setting::Float()', end='}'),
        section(audio, 'float BSAudio::GetMasterVolume()'),
        section(audio, 'float BSAudio::GetMusicVolume()'),
        section(audio, 'float BSAudio::GetMusicVolume_00ad7ab0()'),
        section(renderer, 'float __cdecl powf_004dd150(float _X, float _Y)'),
        section(renderer, 'float pow_004dd130(float _X, float _Y)'),
        section(media, 'float __cdecl Falloutaudiomedia_ForwardCall_0082fff0(float value)'),
        section(media, 'float log_0082ffd0(float _X)'),
        section(media, 'float __cdecl ComputeAttenuatedVolume(int aeMediaType, float attenuation)'),
    ]
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-media-open-') as temp:
        out = Path(temp)
        env.update(TEMP=temp, TMP=temp)
        (out / 'media_open_support.inl').write_text('\n'.join(support), encoding='latin1')
        (out / 'media_open.inl').write_text(body, encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = out / 'media_open.exe'
            subprocess.run([
                cl, '/nologo', '/MT', '/std:c++17', '/EHsc', '/UNDEBUG', '/FIintrin.h', opt,
                '/I' + temp, '/I' + str(ROOT / 'include'), '/I' + str(runtime),
                str(runtime / 'media_open_smoke.cpp'), '/Fe:' + str(image),
                '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 media-open test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: media-open exclusions, file probe, priority and command order passed')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, help='Win32 object build containing generated sources')
    run(parser.parse_args().build)
