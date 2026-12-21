#!/usr/bin/env python3
"""Exercise Win32 media resets and playback queries without starting audio or loading assets."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import native, section


def run():
    media = 'src/fallout/audio/falloutaudiomedia.cpp'
    worker = native('src/staging/blk_00820000_od.cpp')
    start = worker.index('    FalloutAudioMedia_MediaAccessEnter();\n    if (channel == 0 && id2 == DAT_011dd334)')
    end = worker.index('    if (events != 0)', start)
    # Take the actual channel/menu predicate before the independent audio timer
    # check. This keeps the worker gate executable without a simulated timer.
    gate_end = worker.index(' || BSAudio::QInstance()->IsSynchTimerPaused())')
    gate_start = worker.rindex('else if (', 0, gate_end) + len('else if (')
    lock = [
        section('src/generated/global_object_initializers.cpp', 'FalloutMediaLock g_011dd3d8;', end=';'),
        section(media, 'void __cdecl FalloutAudioMedia_MediaAccessEnter()'),
        section(media, 'void __cdecl FalloutAudioMedia_MediaAccessLeave()'),
    ]
    bodies = [
        section(media, 'char DAT_011dd0f0[260];', 'int DAT_011dd370;', end=';'),
        section('tools/x64/fnv_native_media_threads.cpp', 'int DAT_011dd36c = 0;', end=';'),
        section('src/fallout/misc/taskqueueinterface.cpp', 'void TaskQueueInterface::CopyStringToBuffer('),
        section('src/fallout/interface/menus/startmenu.cpp', 'void __cdecl FalloutAudioMedia_MediaClear()'),
        section('src/fallout/interface/menus/creditsmenu.cpp', 'void __cdecl FalloutAudio_SetMainMenuMusic('),
        section('src/fallout/audio/falloutradio.cpp', 'void FalloutAudioMedia_MediaSetRadio(unsigned char value)'),
        section(media, 'void __cdecl FalloutAudioMedia_MediaMenuPause()'),
        section(media, 'void __cdecl FalloutAudioMedia_MediaMenuUnPause()'),
        section(media, 'unsigned char FalloutAudioMedia::IsRadioPlaying()'),
        section(media, 'bool __cdecl FalloutAudioMedia_MediaIsPlaying('),
        section(media, 'unsigned int FalloutAudioMedia_MediaGetDuration('),
        section(media, 'unsigned int __cdecl FalloutAudioMedia_MediaGetSubDuration('),
        section(media, 'unsigned int __cdecl FalloutAudioMedia_MediaGetPosition('),
    ]
    cl, env = find_msvc('x86')
    support = ROOT / 'tools/x64'
    with TemporaryDirectory(prefix='fnv-media-') as temp:
        out = Path(temp)
        (out / 'media_lock.inl').write_text('\n'.join(lock), encoding='latin1')
        (out / 'media_state.inl').write_text('\n'.join(bodies), encoding='latin1')
        (out / 'worker_finish.inl').write_text(worker[start:end], encoding='latin1')
        (out / 'worker_pause.inl').write_text('return ' + worker[gate_start:gate_end] + ';\n', encoding='latin1')
        for optimization in ('/Od', '/O2'):
            image = out / ('media-' + optimization[1:] + '.exe')
            subprocess.run([
                cl, '/nologo', '/std:c++17', '/EHsc', '/MT', optimization,
                '/I' + str(out), '/I' + str(ROOT / 'include'),
                str(support / 'media_state_smoke.cpp'), '/Fe:' + str(image),
                '/link', '/MACHINE:X86', '/INCREMENTAL:NO',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 test image')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=10)


if __name__ == '__main__':
    run()
