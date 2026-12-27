#!/usr/bin/env python3
"""Exercise the Win32 BSSystem boundary with the native file/allocator objects."""

import json
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory

from build_native_modules import MODULE_BUILD, MODULES, probe
from build_x64 import ROOT, compile_unit, find_msvc
from link_x64 import compile_allocator, compile_archive_io, compile_support, is_native_image
from test_audio_core import selected_bodies


ARCHIVE = 'src/bssystem/archive.cpp'
FINDER = 'src/bssystem/filefinder.cpp'
SHADER = 'src/bsshader/bsshadermanager.cpp'


def fixture(sources):
    bodies = selected_bodies(sources, {
        ARCHIVE: ('unsigned int __cdecl LookupExtensionType(const char* apExt)',
                  'inline void ArchiveFile::LockArchive(', 'inline void ArchiveFile::UnlockArchive(',
                  '__forceinline void RenderCopyData(', 'unsigned int ArchiveFile::ReadAtOffset(',
                  'int __cdecl ArchiveManager_GetArchiveTypeFromFileName(const char* pcString)',
                  'bool Archive::InvalidateFile(', 'bool __cdecl InvalidateFileInArchives(',
                  'const char* __cdecl ArchiveManager_TrimFileName(const char* apFileName)',
                  'const char* Archive::Archive_GetFileString(',
                  'bool __cdecl ArchiveManager_GetRandomFileNameForDirectory('),
        FINDER: ('bool FileFinder::GetFileTime(', 'bool __cdecl FileFinder_GetFileTime_Thunk('),
        'src/bsshader/bsshader.cpp': ('void __cdecl BSShader::GetShaderPath(',),
    })
    archive = (sources / ARCHIVE).read_text(encoding='latin1')
    start = archive.index('struct ArchiveRead : Archive\n')
    bodies = archive[start:archive.index('// @fnv 0x00afb7a0', start)] + bodies
    manager = (sources / SHADER).read_text(encoding='latin1')
    start = manager.index('\nstruct ChunkHeader\n')
    return bodies + manager[start:manager.index('\nclass CleanupRef : public NiRefObject', start)]


def run(out):
    cl, env = find_msvc('x86')
    for directory in ('obj', 'logs'):
        (out / directory).mkdir()
    units = json.loads((ROOT / 'build/units.json').read_bytes())['units']
    zlib = [(i, unit) for i, unit in enumerate(units, 1)
            if unit['source'].startswith('third_party/zlib-1.2.1/')]
    sources = MODULE_BUILD / 'sources'
    (out / 'system_bodies.inl').write_text(fixture(sources), encoding='latin1')
    io = compile_archive_io(cl, env, out, sources)
    # Real production provider, never added to the eight-library baseline.
    side = probe(cl, env, MODULE_BUILD, MODULES, extra_objects=[io])
    errors = set(side['unresolved']) | set(side['duplicate_definitions'])
    for prefix in ('?FindArchiveOwner@FnvStartup@@', '?OpenGameFile@FnvStartup@@',
                   '?FileRead@NiFile@@', '?Seek@NiFile@@UAEXHH', '?FUN_00aa1570@',
                   '?NiFile_GetBuffer@ArchiveRead', '?NiFile_Seek@ArchiveRead', '?DAT_010a2484',
                   '?GetFileLocation@FileFinder@@', '?GetFile@FileFinder@@', '_g_fileFinder',
                   '?GetFileTime@FileFinder@@', '?InvalidateFileInArchives@@', '?Read@BSFile@@'):
        if any(name.startswith(prefix) for name in errors):
            raise RuntimeError(f'Unresolved or conflicting file binding: {prefix}')

    objects = [io, compile_allocator(cl, env, out, sources),
               compile_support(cl, env, out, 'zlib_memory'),
               compile_support(cl, env, out, 'fnv_native_oei_io', (sources / 'include',),
                               cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-'))]
    # The ordinary native build passes third-party C sources through unchanged.
    # Use the module's generated headers but leave that source tree untouched.
    vendor = out / 'sources'
    (vendor / 'include').mkdir(parents=True)
    shutil.copy2(sources / 'include/fnv_x64.h', vendor / 'include')
    shutil.copytree(ROOT / 'third_party/zlib-1.2.1', vendor / 'third_party/zlib-1.2.1')
    for index, unit in zlib:
        row = compile_unit(index, unit, cl, env, out, vendor, False, 'x86')
        if row['error']:
            raise RuntimeError(Path(row['log']).read_text(errors='replace'))
        objects.append(Path(row['object']))
    image = out / 'system-smoke.exe'
    includes = [out, sources / 'include', sources / 'src/bssystem', sources / 'src/bscore']
    subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/Zc:sizedDealloc-',
                    '/FI' + str(sources / 'include/fnv_x64.h'), *('/I' + str(p) for p in includes),
                    ROOT / 'tools/x64/system_modules_smoke.cpp', *objects, MODULE_BUILD / 'BSCore.lib',
                    MODULE_BUILD / 'BSMain.lib', '/Fe:' + str(image), '/link', '/INCREMENTAL:NO',
                    '/OPT:REF', '/MACHINE:X86', 'advapi32.lib', 'user32.lib'],
                   cwd=out, env=env, check=True)
    if not is_native_image(image, 'x86'):
        raise RuntimeError('Not a Win32 system test executable')
    subprocess.run([image], cwd=out, env=env, check=True, timeout=15)


if __name__ == '__main__':
    with TemporaryDirectory(prefix='system-test-', dir=MODULE_BUILD) as tmp:
        run(Path(tmp))
