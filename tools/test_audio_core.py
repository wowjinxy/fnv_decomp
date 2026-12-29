#!/usr/bin/env python3
"""Exercise the Win32 audio/core boundary without linking unrelated playback code."""

import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_support, is_native_image
from x64_sources import prepare_selected_tree


# Like test_shader_pool, compile the actual bodies rather than simulated queries.
PARTS = {
    'src/bsaudio/bsaudiomanager.cpp': ('bool BSAudioManager::IsValid(', 'float BSAudioManager::BSAudioManager_GetVolume('),
    'src/bsaudio/bsaudiomanager_ob1_variant.cpp': (
        'bool BSAudioManager::IsPlaying(', 'int BSAudioManager::BSAudioManager_GetDuration(',
        'int BSAudioManager::BSAudioManager_GetSoundType(', 'static __forceinline float AudioRandomRange_adf080('),
    'src/bscore/bsmap_h_unit.cpp': (
        'bool BSUIntPointerMap::GetAt(', 'BSUIntPointerMap::Entry* BSUIntPointerMap::GetFirstPos(',
        'void BSUIntPointerMap::GetNext('),
    'src/bscore/bsrandom.cpp': (
        'MersenneTwister::MersenneTwister()', 'void MersenneTwister::BSRandom_Seed(',
        'unsigned int MersenneTwister::GetRandomUInt(unsigned', 'unsigned int MersenneTwister::GetRandomUInt()',
        'float MersenneTwister::Float('),
    'src/bscore/bsrandom.inl': ('MersenneTwister* MersenneTwister::GetRandomGenerator()',),
}


def check_layout_guards(cl, env, sources, out):
    # Only perturb a private test copy, never the source or the build tree.
    folder = sources / 'src/bsaudio'
    header = (folder / 'audio_sound_map.h').read_text(encoding='latin1')
    probe = out / 'invalid_audio_layout.cpp'
    for expected, wrong, diagnostic in (
        ('m_fFadeDuration) == 8', 'm_fFadeDuration) == 4', 'PC audio state fields'),
        ('SoundStateMap) == 0x64', 'SoundStateMap) == 0x74', 'Win32 sound map layout'),
        ('pPauseEntries) == 0x178', 'pPauseEntries) == 0x17c', 'Win32 audio startup layout'),
    ):
        if header.count(expected) != 1:
            raise RuntimeError(f'Missing generated layout check: {diagnostic}')
        probe.write_text(header.replace(expected, wrong), encoding='latin1')
        result = subprocess.run(
            [cl, '/nologo', '/std:c++17', '/Zs', '/I' + str(folder), '/I' + str(sources / 'include'), str(probe)],
            cwd=out, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace')
        if not result.returncode or not any('C2338' in line and diagnostic in line for line in result.stdout.splitlines()):
            raise RuntimeError(f'Expected assertion failure for {diagnostic}: {result.stdout}')
    print('Win32: all three deliberately incorrect audio offsets rejected', flush=True)


def selected_bodies(sources, parts):
    bodies = []
    for path, signatures in parts.items():
        text = (sources / path).read_text(encoding='latin1')
        for signature in signatures:
            marker = '\n' + signature
            if text.count(marker) != 1:
                raise ValueError(f'expected one {signature} in {path}')
            start = text.index(marker) + 1
            stop = text.index('\n}', start) + 2
            bodies.append(text[start:stop])
    return '\n'.join(bodies)


def run(cl, env, sources, out):
    check_layout_guards(cl, env, sources, out)
    (out / 'audio_core_bodies.inl').write_text(selected_bodies(sources, PARTS), encoding='latin1')
    test = compile_support(cl, env, out, 'audio_core_smoke',
                           (out, sources / 'include', sources / 'src/bsaudio', sources / 'src/bscore'),
                           cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4201', '/wd4099'))
    image = out / 'audio-core-smoke.exe'
    subprocess.run([cl, '/nologo', '/EHsc', '/MT', '/std:c++17', '/Zc:sizedDealloc-', '/I' + str(sources / 'include'),
                    str(ROOT / 'tools/x64/fnv_native_allocator.cpp'),
                    str(sources / 'src/bscore/console/bsthread_console.cpp'), str(test),
                    '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                   cwd=out, env=env, check=True)
    if not is_native_image(image, 'x86'):
        raise RuntimeError('Not a Win32 test executable')
    subprocess.run([image], cwd=out, env=env, check=True, timeout=12)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--sources', type=Path, help='Use a previously generated native Win32 tree')
    args = parser.parse_args()
    with TemporaryDirectory(prefix='fnv-audio-core-') as temp:
        out = Path(temp)
        if not args.sources:
            prepare_selected_tree(ROOT, out, [*PARTS, 'src/bscore/console/bsthread_console.cpp'], 'x86')
        run(*find_msvc('x86'), (args.sources or out).resolve(), out)
