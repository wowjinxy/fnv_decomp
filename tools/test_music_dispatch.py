#!/usr/bin/env python3
"""Exercise the native PlayMusic script command and music record dispatch without playback."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section


def run():
    media = 'src/fallout/audio/falloutaudiomedia.cpp'
    bodies = [
        section(media, 'bool BGSMusicType::GetLooping()'),
        section(media, 'float BGSMusicType::GetAttenuation()'),
        section(media, 'void FalloutAudioMedia::PlayMedia(BGSMusicType*'),
        section('src/fallout_shared/tesscriptfunctions.cpp', 'bool Script::EvaluateScriptCallback('),
    ]
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    source = runtime / 'music_dispatch_smoke.cpp'
    with TemporaryDirectory(prefix='fnv-music-call-') as temp:
        out = Path(temp)
        env.update(TEMP=temp, TMP=temp)
        prepare_headers(out, runtime, source.name)
        (out / 'music_dispatch.inl').write_text('\n'.join(bodies), encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = out / 'music_call.exe'
            subprocess.run([
                cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', opt,
                '/FI' + str(runtime / 'fnv_x64.h'), '/I' + temp, '/I' + str(runtime),
                str(source), '/Fe:' + str(image), '/link', '/MANIFEST:EMBED', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 music dispatch test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: script extraction, music flags, signed zero and dispatch order passed')


if __name__ == '__main__':
    run()
