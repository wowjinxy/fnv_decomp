#!/usr/bin/env python3
"""Win32 Audio startup against BSMain and BSCore from build_native_modules.py."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_native_modules import MODULE_BUILD
from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_audio_core import selected_bodies
from test_pass_pool import section


PARTS = {
    'src/bsaudio/bsaudiomanager.cpp': (
        'void BSAudioManager::InitAudioVolumes(', 'int BSAudioManager::_BSAudioManager_AudioCacheSize(',
        'bool BSAudioManager::BSAudioManager_IsEnableAudioCache(', 'void BSAudioManager::BSAudioManager_SetCacheEnabled(',
        'void BSAudioManager::SetAudioCacheSizeInK(', 'float BSAudioManager::GetVolumeValue(',
        'BSAudioManagerThread::BSAudioManagerThread()', 'BSAudioManagerThread::~BSAudioManagerThread()',
        'bool BSAudioManager::HasMatchingEntry(', 'bool BSAudioManager::AddSlot(',
        'bool BSAudioManager::ClearPausedType('),
    'src/bsaudio/bsaudiomanager_ob1_variant.cpp': ('void BSAudioManager::BSAudioManager_Initialize(',),
}


def run(build, out):
    cl, env = find_msvc('x86')
    sources = build / 'sources'
    support = ROOT / 'tools/x64'
    # Keep this fixture separate from the strict whole-library probes.
    maximum = section('src/fallout_shared/magic/effectitem.cpp', 'int __cdecl BSMAX_00647b70(int iA, int iB)')
    threshold = section('src/staging/blk_00820000_od.cpp', '    syncLimitTmp = BSMAX_00647b70(', end=';')
    (out / 'audio_main_bodies.inl').write_text(selected_bodies(sources, PARTS) + '\n' + maximum, encoding='latin1')
    (out / 'audio_threshold.inl').write_text(threshold, encoding='latin1')
    image = out / 'audio-main.exe'
    subprocess.run([
        cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Zc:sizedDealloc-',
        '/I' + str(sources / 'include'), '/I' + str(sources / 'src/bsaudio'), '/I' + str(out),
        str(support / 'audio_main_smoke.cpp'), str(support / 'fnv_native_allocator.cpp'),
        str(support / 'fnv_native_global_new.cpp'), str(build / 'BSMain.lib'), str(build / 'BSCore.lib'),
        '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86', 'advapi32.lib',
    ], cwd=out, env=env, check=True)
    if not is_native_image(image, 'x86'):
        raise RuntimeError('Not a Win32 test executable')
    subprocess.run([image], cwd=out, env=env, check=True, timeout=20)


if __name__ == '__main__':
    with TemporaryDirectory(prefix='fnv-audio-main-') as temp:
        run(MODULE_BUILD, Path(temp))
