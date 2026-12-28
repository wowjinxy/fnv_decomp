#!/usr/bin/env python3
"""Run a strict x86 or x64 Windows link from the reconstructed game entry point."""

import argparse
from collections import Counter
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import COFF_MACHINES, ROOT, TARGET, TARGETS, find_msvc, is_amd64_coff, is_native_coff
from x64_frontier import Object, startup_frontier
from x64_link_symbols import startup_candidates


# Public Windows SDK imports. Third-party libraries must be supplied as native
# import/static libraries. The retail x86 DLLs cannot satisfy an AMD64 link.
SDK_LIBRARIES = (
    'kernel32.lib', 'user32.lib', 'gdi32.lib', 'advapi32.lib', 'shell32.lib',
    'comctl32.lib', 'comdlg32.lib', 'ole32.lib', 'oleaut32.lib', 'imm32.lib',
    'winmm.lib', 'version.lib', 'ws2_32.lib', 'wsock32.lib', 'wininet.lib', 'shlwapi.lib',
    'dbghelp.lib', 'psapi.lib', 'd3d9.lib', 'dinput8.lib', 'dxguid.lib', 'dsound.lib', 'xinput.lib',
)
DIAGNOSTIC = re.compile(r'\b(?:error|warning) (LNK\d+): (.*)')
UNRESOLVED = re.compile(r'\bunresolved external symbol (.+?)(?: referenced in function |$)')
MULTIPLE_DEFINITION = re.compile(r'^(.+?) already defined in (.+)')
STARTUP_FUNCTION = re.compile(r'\b(?:WinMain_0086a850|FnvCreateNativeMain|CreateMain@Receiver86|WinProc@fnv_0086a0a0)\b')
STARTUP_ADAPTER = re.compile(r'\b(?:FnvStartup::|TESMain_InitRenderer|Renderer_Init@fnv_004da670)'
                             r'|@FnvStartup@@|\bfnv_004da670::Renderer_Init\b')


def read_objects(report, manifest, arch='x64'):
    """Read a full recipe; a later successful retry may supply failed units."""
    if report['target'] != TARGETS[arch] or report['syntax_only']:
        raise ValueError(f'run a complete build_x64.py --arch {arch} object build first')
    sources = [unit['source'] for unit in manifest['units']]
    if sources != [row['source'] for row in report['results']]:
        raise ValueError('build report does not contain the full manifest in order')
    return [Path(row['object']) if not row['error'] and row['object'] else None for row in report['results']]


def validate_link_objects(objects, manifest, arch='x64'):
    absent = [unit['source'] for path, unit in zip(objects, manifest['units']) if path is None]
    if absent:
        raise ValueError(f'{len(absent)} units lack {arch} objects (first: {absent[0]}); include a successful --override report')
    for path in objects:
        if not is_native_coff(path, arch):
            raise ValueError(f'not a {arch} COFF object: {path}')


def overlay_objects(objects, manifest, report, arch='x64'):
    """Apply a partial build in order, requiring retries for any failed override."""
    if report['target'] != TARGETS[arch] or report['syntax_only']:
        raise ValueError(f'object override report must be a {arch} object build')
    paths = list(objects)
    seen = set()
    for row in report['results']:
        index = row['index'] - 1
        if index in seen or not 0 <= index < len(paths) or row['source'] != manifest['units'][index]['source']:
            raise ValueError(f'invalid object override: {row["source"]}')
        seen.add(index)
        if row['error']:
            # Do not silently fall back to an object built from older sources.
            # validate_link_objects rejects missing entries after all retries.
            paths[index] = None
            continue
        if not row['object']:
            raise ValueError(f'successful object override has no output: {row["source"]}')
        path = Path(row['object'])
        if not is_native_coff(path, arch):
            raise ValueError(f'not a {arch} COFF object: {path}')
        paths[index] = path
    return paths


def linkable_coff_bytes(path):
    """Compare MSVC output ignoring only timestamp and non-runtime metadata."""
    data = bytearray(path.read_bytes())
    signature, sections = struct.unpack_from('<HH', data)
    if (signature, sections) == (0, 0xffff):
        file_header, timestamp = 56, 8
        sections, symbols = struct.unpack_from('<II', data, 44)
    else:
        file_header, timestamp = 20, 4
        symbols, = struct.unpack_from('<I', data, 8)
        optional_header, = struct.unpack_from('<H', data, 16)
        if optional_header:
            return data
    end_of_headers = file_header + sections * 40
    if not end_of_headers <= symbols <= len(data):
        return data
    data[timestamp:timestamp + 4] = bytes(4)
    for header in range(file_header, end_of_headers, 40):
        name = data[header:header + 8].rstrip(b'\0')
        size, offset, relocation_offset, line_offset, relocations, lines, flags = struct.unpack_from(
            '<4I2HI', data, header + 16)
        if relocations or lines or relocation_offset or line_offset or not end_of_headers <= offset <= symbols - size:
            continue
        # MSVC embeds the output object name in CodeView and hashes that
        # metadata in .chks64. Verify this is the usual debug/checksum form;
        # section headers, directives, code/data and symbol records still match.
        if (name, flags) in ((b'.debug$S', 0x42100040), (b'.chks64', 0x00000a00)):
            data[offset:offset + size] = bytes(size)
    return data


def repeated_units(objects, manifest):
    """Drop only identical linkable objects built from the same native recipe."""
    groups = {}
    kept = []
    omitted = []
    for index, (path, unit) in enumerate(zip(objects, manifest['units']), start=1):
        key = (unit['source'], tuple(flag for flag in unit['flags'] if flag.startswith(('/D', '/U'))))
        earlier = groups.setdefault(key, [])
        if earlier:
            candidate = linkable_coff_bytes(path)
            match = next(((i, p) for i, p in earlier if linkable_coff_bytes(p) == candidate), None)
            if match is not None:
                omitted.append(dict(source=unit['source'], omitted_index=index, retained_index=match[0]))
                continue
        earlier.append((index, path))
        kept.append(path)
    return kept, omitted


def symbol_token(message):
    # MSVC often prints a human-readable declaration followed by its symbol.
    # Use the decorated name so overloads remain separate.
    if message.startswith('"'):
        suffix = re.search(r'\(([^()\s]+)\)\s*$', message)
        if suffix:
            return suffix[1]
    return message


def summarize(log):
    counts = Counter()
    unresolved = Counter()
    duplicates = Counter()
    startup = set()
    adapters = set()
    for line in log.splitlines():
        match = DIAGNOSTIC.search(line)
        if not match:
            continue
        code, detail = match.groups()
        counts[code] += 1
        match = UNRESOLVED.search(detail)
        if match:
            symbol = symbol_token(match[1])
            unresolved[symbol] += 1
            reference = detail.split(' referenced in function ', 1)
            if len(reference) == 2:
                if STARTUP_FUNCTION.search(reference[1]):
                    startup.add(symbol)
                if STARTUP_ADAPTER.search(reference[1]):
                    adapters.add(symbol)
        match = MULTIPLE_DEFINITION.search(detail)
        if match:
            duplicates[symbol_token(match[1])] += 1
    return dict(diagnostics=dict(sorted(counts.items())),
                unresolved=dict(sorted(unresolved.items())),
                duplicate_definitions=dict(sorted(duplicates.items())),
                startup_unresolved=sorted(startup),
                startup_adapter_unresolved=sorted(adapters))


def compile_support(cl, env, out, name, includes=(), *, cxx=False, defines=(), options=()):
    source = ROOT / 'tools/x64' / (name + ('.cpp' if cxx else '.c'))
    target = out / (name + '.obj')
    result = subprocess.run([cl, '/c', '/nologo', '/MT', '/W4', '/WX', '/Fo' + str(target),
                             *(['/EHsc', '/Gy'] if cxx else []),
                             *('/D' + name for name in defines), *options,
                             *('/I' + str(path) for path in includes), str(source)],
                            cwd=out, env=env, stdin=subprocess.DEVNULL,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace')
    if result.returncode != 0 or not target.is_file() or not is_native_coff(target, env['VSCMD_ARG_TGT_ARCH']):
        raise RuntimeError(f'could not compile native support code {name}:\n{result.stdout}')
    return target


def compile_port_stubs(cl, env, out, sources):
    obj = compile_support(cl, env, out, 'fnv_win32_link_stubs', (sources / 'include',),
                          cxx=True, defines=('FNV_WIN32_LINK_PROBE',),
                          options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4100', '/O2'))
    # Record the actual decorated x86 function names, excluding compiler data.
    coff = Object(obj)
    names = sorted(s.name for s in coff.symbols if s and s.storage == 2 and s.section > 0
                   and coff.sections[s.section][3] & 0x20)
    if not names or any(not re.match(r'^\?\w+@Fnv(?:Startup|CellScene|ReferenceRuntime|Havok)@@YA', n)
                        for n in names):
        raise ValueError(f'unexpected Win32 port stub exports: {names}')
    return obj, names


def is_native_image(path, arch, *, dll=False):
    if not path.is_file():
        return False
    with path.open('rb') as image:
        dos = image.read(64)
        if len(dos) != 64 or dos[:2] != b'MZ':
            return False
        image.seek(struct.unpack_from('<I', dos, 60)[0])
        pe = image.read(26)
        if len(pe) != 26 or pe[:4] != b'PE\0\0':
            return False
        machine, _, _, _, _, size, flags, magic = struct.unpack_from('<HHIIIHHH', pe, 4)
        min_size, expected_magic = (96, 0x10b) if arch == 'x86' else (112, 0x20b)
        return (machine == COFF_MACHINES[arch] and size >= min_size and magic == expected_magic
                and bool(flags & 0x0002) and bool(flags & 0x2000) == dll)


def is_amd64_image(path, *, dll=False):
    return is_native_image(path, 'x64', dll=dll)


FFMPEG_COMPONENTS = ('avcodec', 'avformat', 'avutil', 'swscale', 'swresample')


def ffmpeg_sdk(prefix, arch='x64', *, cl=None, env=None):
    headers = prefix / 'include'
    libraries, runtimes = [], []
    for component in FFMPEG_COMPONENTS:
        header = headers / ('lib' + component) / (component + '.h')
        library = prefix / 'lib' / (component + '.lib')
        dlls = [path for path in (prefix / 'bin').glob(component + '-*.dll') if is_native_image(path, arch, dll=True)]
        if not header.is_file() or not library.is_file() or len(dlls) != 1:
            raise ValueError(f'--ffmpeg needs one {arch} shared SDK at {prefix} (missing or ambiguous {component})')
        libraries.append(library)
        runtimes.append(dlls[0])
    # SDK variants may link additional codec libraries (e.g. libx264). Only
    # stage imports provided by this SDK, never search PATH or copy system DLLs.
    if cl:
        bindir = (prefix / 'bin').resolve()
        seen = {dll.name.casefold() for dll in runtimes}
        pending = list(runtimes)
        while pending:
            imports = subprocess.run([str(Path(cl).with_name('dumpbin.exe')), '/nologo', '/dependents',
                                      str(pending.pop())], env=env, capture_output=True,
                                     check=True, text=True, errors='replace').stdout
            for name in re.findall(r'(?im)^[ \t]+([\w.+-]+\.dll)[ \t]*$', imports):
                dependency = bindir / name
                if name.casefold() in seen or not dependency.is_file():
                    continue
                if dependency.resolve().parent != bindir or not is_native_image(dependency, arch, dll=True):
                    raise ValueError(f'invalid {arch} FFmpeg dependency: {dependency}')
                seen.add(name.casefold())
                runtimes.append(dependency)
                pending.append(dependency)
    return headers, libraries, runtimes


def compile_movie(cl, env, out, ffmpeg):
    # Without the SDK the decoder remains a typed unresolved dependency;
    # no no-op implementation can turn a link probe into a launchable image.
    objects = [compile_support(cl, env, out, 'fnv_native_movie_' + unit, cxx=True, options=('/std:c++17',))
               for unit in ('player', 'present')]
    if ffmpeg:
        objects.append(compile_support(cl, env, out, 'fnv_native_movie_decode', cxx=True,
                                      options=('/std:c++17', '/external:I' + str(ffmpeg[0]), '/external:W0')))
    return objects


def run_movie_smoke(cl, env, out, movie, ffmpeg):
    arch = env['VSCMD_ARG_TGT_ARCH']
    device = compile_support(cl, env, out, 'fnv_d3d9_device', cxx=True)
    test = compile_support(cl, env, out, 'native_movie_smoke', cxx=True, options=('/std:c++17',))
    objects = [test, device, *compile_movie(cl, env, out, ffmpeg)]
    image = out / 'native-movie-smoke.exe'
    command = [str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:' + arch.upper(), '/INCREMENTAL:NO',
               '/SUBSYSTEM:CONSOLE', '/OUT:' + str(image), *map(str, objects), *map(str, ffmpeg[1]),
               'user32.lib', 'd3d9.lib', 'winmm.lib']
    result = subprocess.run(command, cwd=out, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                            text=True, errors='replace', timeout=45)
    (out / 'link.log').write_text(result.stdout, encoding='utf-8')
    if result.returncode or not is_native_image(image, arch):
        raise RuntimeError(f'movie smoke did not produce a {arch} image; see {out / "link.log"}')
    # Verify the exact runtime inputs without placing DLLs beside retail or
    # inheriting an unrelated copy from the user's PATH.
    with TemporaryDirectory(prefix='movie-runtime-', dir=out) as sandbox:
        isolated = Path(sandbox)
        shutil.copy2(image, isolated / image.name)
        for library in ffmpeg[2]:
            shutil.copy2(library, isolated / library.name)
        run = subprocess.run([str(isolated / image.name), str(movie)], cwd=isolated, timeout=35,
                             stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace')
    (out / 'smoke.log').write_text(run.stdout, encoding='utf-8')
    print(run.stdout, end='')
    if run.returncode:
        print(f'Movie smoke exited with code {run.returncode:#x}; see {out / "smoke.log"}')
    return int(run.returncode != 0)


def run_steam_lifecycle_smoke(cl, env, out):
    arch = env['VSCMD_ARG_TGT_ARCH']
    if any((out / name).exists() for name in ('steam_api64.dll', 'steam_api.dll')):
        raise RuntimeError('the Steam smoke needs an isolated --out without Steam runtime DLLs')
    api = compile_support(cl, env, out, 'fnv_native_steam', cxx=True)
    test = compile_support(cl, env, out, 'steam_lifecycle_smoke', cxx=True)
    image = out / 'steam-lifecycle-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:' + arch.upper(), '/SUBSYSTEM:CONSOLE',
                    '/OUT:' + str(image), str(api), str(test), 'kernel32.lib'], env=env, cwd=out, check=True)
    if not is_native_image(image, arch):
        raise RuntimeError(f'Steam lifecycle smoke is not a {arch} executable')
    return subprocess.run([str(image)], env=env, cwd=out).returncode


def run_system_utility_smoke(cl, env, out, objects, manifest, source_build):
    """Link the actual startup utility objects; no mock utility or imports."""
    if (out / 'steam_api64.dll').exists():
        raise RuntimeError('the system utility smoke needs an isolated --out without steam_api64.dll')
    sources = source_build / 'sources'
    names = {
        'src/bssystemutilities/bscachedrivesystemutility.cpp',
        'src/bssystemutilities/bsdiscbootsystemutility.cpp',
        'src/bssystemutilities/bsgamedatasystemutility.cpp',
        'src/bssystemutilities/bssavedatasystemutility.cpp',
        'src/bssystemutilities/bssysinfosystemutility.cpp',
        'src/bssystemutilities/bssystemutilitiesstrings.cpp',
        'src/bssystemutilities/bssystemutility.cpp',
        'src/bssystemutilities/console/bsawardssystemutility_console.cpp',
        'src/bssystemutilities/console/bsnetworksystemutility_console.cpp',
    }
    # Read the recipe's first checked build for each source above; each is a
    # concrete provider in the main link. Project-variant bodies are omitted.
    sources_by_name = {}
    for obj, unit in zip(objects, manifest['units']):
        if unit['source'] in names:
            sources_by_name.setdefault(unit['source'], obj)
    if set(sources_by_name) != names:
        raise RuntimeError('system-utility smoke is missing production objects')
    selected = [str(sources_by_name[name]) for name in sorted(names)]
    api = compile_support(cl, env, out, 'fnv_native_steam', cxx=True)
    content = compile_support(cl, env, out, 'fnv_native_content', (sources / 'include',), cxx=True)
    allocator = compile_allocator(cl, env, out, sources)
    test = compile_support(cl, env, out, 'system_utility_smoke', (sources / 'include',), cxx=True)
    image = out / 'system-utility-smoke.exe'
    result = subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:X64', '/SUBSYSTEM:CONSOLE',
                             '/OPT:REF', '/OUT:' + str(image), str(test), str(api), str(content), str(allocator),
                             *selected, 'kernel32.lib'], env=env, cwd=out, stdout=subprocess.PIPE,
                            stderr=subprocess.STDOUT, text=True, errors='replace')
    (out / 'link.log').write_text(result.stdout, encoding='utf-8')
    if result.returncode or not is_amd64_image(image):
        raise RuntimeError('system utility smoke did not produce an AMD64 executable; see ' + str(out / 'link.log'))
    return subprocess.run([str(image)], env=env, cwd=out, timeout=30).returncode


def run_zlib_smoke(cl, env, out, objects, manifest, support):
    # Link the exact object files used for the game link, not a system zlib.
    zlib = [obj for obj, unit in zip(objects, manifest['units'])
            if unit['source'].startswith('third_party/zlib-1.2.1/')]
    test = compile_support(cl, env, out, 'zlib_smoke', (ROOT / 'third_party/zlib-1.2.1',))
    image = out / 'zlib-smoke.exe'
    linker = Path(cl).with_name('link.exe')
    subprocess.run([str(linker), '/NOLOGO', '/MACHINE:X64', '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OUT:' + image.name, str(test), str(support), *map(str, zlib)],
                   cwd=out, env=env, check=True)
    if not is_amd64_image(image):
        raise RuntimeError('zlib round-trip did not link to an AMD64 executable')
    return subprocess.run([str(image)], cwd=out, check=False).returncode


def compile_archive_io(cl, env, out, sources):
    return compile_support(cl, env, out, 'fnv_native_archive_io', (
        sources / 'include', sources / 'src/bssystem', ROOT / 'third_party/zlib-1.2.1'),
        cxx=True, options=('/std:c++17', '/FI' + str(sources / 'include/fnv_x64.h'), '/Zc:sizedDealloc-', '/wd4201'))


def compile_global_new(cl, env, out, sources):
    # Only the game and its allocator test replace the host CRT operators.
    return compile_support(cl, env, out, 'fnv_native_global_new', (sources / 'include',),
                           cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-', '/O2'))


def compile_allocator(cl, env, out, sources):
    # Block and Frame deliberately pad Win32 fields to a 16-byte allocation boundary.
    padding = ('/wd4324',) if env['VSCMD_ARG_TGT_ARCH'] == 'x86' else ()
    return compile_support(cl, env, out, 'fnv_native_allocator', (sources / 'include',),
                           cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4201', '/O2', *padding))


def compile_havok_memory(cl, env, out, sources, *, smoke=False):
    units = ('fnv_native_havok_memory', 'fnv_native_havok_monitor', 'fnv_native_havok_system',
             'fnv_native_havok_ref', 'fnv_native_havok_services', 'fnv_native_havok_base', 'fnv_native_havok_files',
             'fnv_native_havok_registry', 'fnv_native_havok_types', 'fnv_native_havok_process',
             'fnv_native_havok_trace', 'fnv_native_havok_builders', 'fnv_native_havok_compat')
    if not smoke:
        units += ('fnv_native_havok_boot',)
    return [compile_support(cl, env, out, name, (sources / 'include',), cxx=True,
                            defines=('FNV_HAVOK_SMOKE',) if smoke else (),
                            options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4100', '/O2'))
            for name in units]


def compile_native_sdm(cl, env, out, sources):
    opts = ('/std:c++17', '/Zc:sizedDealloc-', '/O2')
    return [compile_support(cl, env, out, name, (sources / 'include',), cxx=True, options=opts)
            for name in ('fnv_native_sdm', 'fnv_native_oei_io')]


def compile_native_nistream(cl, env, out, sources, *, game=False):
    includes = sources / 'include'
    # The full Win32 game owns the out-of-line fixed-string copy at
    # 0048AF40. Standalone stream tests still need the header implementation.
    external_copy = game and env['VSCMD_ARG_TGT_ARCH'] == 'x86'
    return [compile_support(cl, env, out, name, (includes,), cxx=True,
                            defines=('FNV_X86_EXTERNAL_FIXED_COPY',) if external_copy else (),
                            options=('/std:c++17', '/FI' + str(ROOT / 'tools/x64/fnv_x64.h'),
                                     '/Zc:sizedDealloc-', '/O2', '/wd4099', '/wd4201'))
            for name in ('fnv_native_nistream', 'fnv_native_nistream_strings', 'fnv_native_extradata',
                         'fnv_native_nistream_load', 'fnv_native_bsstream', 'fnv_native_scene_stream',
                         'fnv_native_packed_collision')]


def compile_native_loading(cl, env, out, sources):
    includes = sources / 'include'
    return [compile_support(cl, env, out, name, (includes,), cxx=True,
                            options=('/std:c++17', '/FI' + str(includes / 'fnv_x64.h'),
                                     '/Zc:sizedDealloc-', '/O2', '/wd4099', '/wd4201'))
            for name in ('fnv_native_queued_files', 'fnv_native_world_loading', 'fnv_native_model_loader',
                         'fnv_native_queued_kf')]


def allocator_aliases(paths):
    # Bind only identical C++ object types. Same-address integers, pointers,
    # and x86 receiver layouts must receive their own ABI fixes in the callers.
    match = re.compile(r'^\?(?:g_memoryManager|_g_memoryManager|g_kMemoryManager|DAT_011f6238)'
                       r'@(?:[a-zA-Z0-9_]+@)*@3VMemoryManager@@A$')
    target = '?g_memoryManager@@3VMemoryManager@@A'
    names = {name.decode('ascii') for path in paths for name in set(re.findall(
        rb'\?(?:g_memoryManager|_g_memoryManager|g_kMemoryManager|DAT_011f6238)@[^\x00]{0,128}@@A(?=\x00)',
        path.read_bytes())) if match.fullmatch(name.decode('ascii', errors='ignore'))}
    return [f'/ALTERNATENAME:{name}={target}' for name in sorted(names - {target})]


def memory_sources(build, arch, *, require_grid=False):
    sources = build / 'sources'
    if not (sources / 'include/fnv_native_allocator.h').is_file():
        if arch == 'x86' or require_grid:
            raise ValueError('this test requires the generated native sources under --build')
        return ROOT  # Retain the standalone x64 allocator smoke.
    elif (build / 'report.json').is_file() and json.loads(
            (build / 'report.json').read_text(encoding='utf-8'))['target'] != TARGETS[arch]:
        raise ValueError('memory test build target does not match --arch')
    if require_grid and not all((sources / name).is_file() for name in (
            'include/fnv_world_grid.h', 'include/fnv_cell_placement.h', 'include/fnv_land_heights.h',
            'include/GridArray.h', 'src/fallout_shared/gridarray.cpp')):
        raise ValueError('refresh the native grid sources under --build')
    return sources


def run_allocator_smoke(cl, env, out, arch, build):
    sources = memory_sources(build, arch)
    allocator = compile_allocator(cl, env, out, sources)
    operators = compile_global_new(cl, env, out, sources)
    havok = compile_havok_memory(cl, env, out, sources, smoke=True)
    oei = compile_support(cl, env, out, 'fnv_native_oei_io', (sources / 'include',),
                          cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-'))
    test = compile_support(cl, env, out, 'allocator_smoke', (sources / 'include',),
                           cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4100', '/wd4201'))
    image = out / 'allocator-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:' + arch, '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OPT:REF', '/OUT:' + image.name, str(test), str(allocator), str(operators),
                    str(oei), *map(str, havok)],
                   cwd=out, env=env, check=True)
    if not is_native_image(image, arch):
        raise RuntimeError(f'allocator smoke did not link to a native {arch} executable')
    return subprocess.run([str(image)], cwd=out, check=False, timeout=60).returncode


def run_tes_storage_smoke(cl, env, out, arch, build):
    sources = memory_sources(build, arch, require_grid=True)
    allocator = compile_allocator(cl, env, out, sources)
    test = compile_support(cl, env, out, 'tes_storage_smoke', (sources / 'include', sources / 'src/fallout_shared'),
                           cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-'))
    image = out / 'tes-storage-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:' + arch, '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OPT:REF', '/OUT:' + image.name, str(test), str(allocator)],
                   cwd=out, env=env, check=True)
    if not is_native_image(image, arch):
        raise RuntimeError(f'TES storage smoke did not link to a native {arch} executable')
    return subprocess.run([str(image)], cwd=out, check=False, timeout=30).returncode


def run_sdm_smoke(cl, env, out, source_build):
    sources = source_build / 'sources'
    if not (sources / 'include/fnv_native_ni_allocator.h').is_file():
        raise ValueError('--native-sdm-smoke must point at a build with the native system overlay')
    so = compile_native_sdm(cl, env, out, sources)
    allocator = compile_allocator(cl, env, out, sources)
    test = compile_support(cl, env, out, 'sdm_smoke', (sources / 'include',),
                           cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-'))
    image = out / 'sdm-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:X64', '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OPT:REF', '/OUT:' + image.name, str(test), str(allocator), *map(str, so),
                    'user32.lib'],
                   cwd=out, env=env, check=True)
    if not is_amd64_image(image):
        raise RuntimeError('Gamebryo SDM smoke did not link to an AMD64 executable')
    return subprocess.run([str(image)], cwd=out, check=False, timeout=60).returncode


def run_archive_stream_smoke(cl, env, out, objects, manifest, stream_build, retail, reference):
    arch = env['VSCMD_ARG_TGT_ARCH']
    zlib = [obj for obj, unit in zip(objects, manifest['units'])
            if unit['source'].startswith('third_party/zlib-1.2.1/')]
    sources = stream_build / 'sources'
    includes = sources / 'include'
    if not (includes / 'fnv_native_archive_payload.inl').is_file():
        raise ValueError('--archive-stream-smoke must point at a build with the native stream overlay')

    linker = Path(cl).with_name('link.exe')
    options = ['/NOLOGO', '/MACHINE:' + arch, '/SUBSYSTEM:CONSOLE', '/INCREMENTAL:NO', '/OPT:REF']
    native_zlib = ROOT / 'third_party/zlib-1.2.1'
    native = compile_archive_io(cl, env, out, sources)
    allocator = compile_allocator(cl, env, out, sources)
    sdm = compile_native_sdm(cl, env, out, sources)
    nistream = compile_native_nistream(cl, env, out, sources)
    test = compile_support(cl, env, out, 'archive_stream_smoke', (includes, native_zlib),
                           cxx=True, options=('/std:c++17', '/FI' + str(ROOT / 'tools/x64/fnv_x64.h'),
                                              '/Zc:sizedDealloc-', '/wd4099', '/wd4201'))
    support = compile_support(cl, env, out, 'zlib_memory')
    image = out / 'archive-stream-smoke.exe'
    subprocess.run([str(linker), *options, '/OUT:' + image.name, str(test), str(support),
                    str(native), str(allocator), *map(str, (*nistream, *sdm, *zlib)), 'user32.lib'],
                   cwd=out, env=env, check=True)
    if not is_native_image(image, arch):
        raise RuntimeError(f'archive stream smoke did not link to a {arch} executable')
    with TemporaryDirectory(prefix='archive-stream-test-', dir=out) as scratch:
        result = subprocess.run([str(image)], cwd=scratch, check=False, timeout=60)
    if result.returncode or retail is None:
        return result.returncode
    subprocess.run([str(image), '--mount-startup', str(retail)], cwd=out, check=True, timeout=60)

    oracle = None
    if reference:
        lib = reference / 'out/Release'
        test = compile_support(cl, env, out, 'archive_stream_reference', (reference / 'x64-port/src',),
                               cxx=True, options=('/std:c++17', '/MD'))
        oracle = out / 'archive-stream-reference.exe'
        subprocess.run([str(linker), *options, '/OUT:' + oracle.name, str(test), str(lib / 'fnv64_core.lib'),
                        str(lib / 'fnv_zlib.lib')], cwd=out, env=env, check=True)
        if not is_amd64_image(oracle):
            raise RuntimeError('FNV64 oracle driver did not link to an AMD64 executable')

    cases = (
        ('Update.bsa', r'meshes\architecture\mccarran\mcmarranwallsdes\walllong.nif'),
        ('Fallout - Misc.bsa', r'menus\master_menu_file.txt'),
        ('DeadMoney - Sounds.bsa', r'sound\fx\npc\ghostpeople\realdeath\cr_ghostpeople_realdeath_01.wav'),
        ('Fallout - Textures.bsa', r'textures\clutter\reloadingbench\workbench.dds'),
    )
    for archive, entry in cases:
        got = subprocess.check_output([str(image), str(retail), archive, entry], cwd=out, text=True, timeout=60).strip()
        if oracle:
            expected = subprocess.check_output([str(oracle), str(retail / 'Data' / archive), entry],
                                               cwd=out, text=True, timeout=60).strip()
            if got.split('\t', 2)[-1] != expected:
                raise RuntimeError(f'FNV64 archive mismatch: {got}\nExpected: {expected}')
        print(got, flush=True)
    if oracle:
        print(f'FNV64 comparison passed: {len(cases)} retail sizes, hashes, and compression decisions.', flush=True)
    archive, entry = cases[0]
    types, root = subprocess.check_output([str(image), '--nif-types', str(retail), archive, entry],
                                          cwd=out, text=True, timeout=60).splitlines()
    bethesda, block_count, type_count, *_ = types.split('\t')
    print(f'Native retail NIF: Bethesda version {bethesda}, {block_count} blocks, {type_count} types.', flush=True)
    if oracle:
        expected_types, expected_root = subprocess.check_output(
            [str(oracle), str(retail / 'Data' / archive), entry, '--nif-types'],
            cwd=out, text=True, timeout=60).splitlines()
        if types != expected_types:
            raise RuntimeError(f'FNV64 NIF type table mismatch: {types}\nExpected: {expected_types}')
        if root != expected_root:
            raise RuntimeError(f'FNV64 NIF scene root mismatch: {root}\nExpected: {expected_root}')
        print('FNV64 comparison passed: every retail NIF class name and block type index.', flush=True)
        print('FNV64 comparison passed: BSFadeNode root index, name, flags, transform, controller, collision, and all four children.',
              flush=True)
    return 0


def run_d3d9_smoke(cl, env, out, device, arch):
    test = compile_support(cl, env, out, 'd3d9_smoke', (ROOT / 'include',), cxx=True)
    image = out / 'd3d9-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:' + arch, '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OUT:' + image.name, str(test), str(device), 'd3d9.lib', 'user32.lib'],
                   cwd=out, env=env, check=True)
    if not is_native_image(image, arch):
        raise RuntimeError(f'D3D9 smoke did not link to a native {arch} executable')
    return subprocess.run([str(image)], cwd=out, check=False, timeout=30).returncode


def run_shader_startup_smoke(cl, env, out, device, packages, build):
    includes = build / 'sources/include'
    if not (includes / 'fnv_native_dx9_programs.inl').is_file():
        raise ValueError('--shader-startup-smoke needs an x64 shader-program overlay under --build')
    report = json.loads((build / 'report.json').read_text(encoding='utf-8'))
    if (build / 'retry.json').is_file():
        by_index = {entry['index']: entry for entry in report['results']}
        by_index.update({entry['index']: entry for entry in
                         json.loads((build / 'retry.json').read_text(encoding='utf-8'))['results']})
    else:
        by_index = {entry['index']: entry for entry in report['results']}
    program_objs = [Path(entry['object']) for entry in by_index.values()
                    if entry['source'] == 'src/nid3dvertexshader_h_unit.cpp' and not entry['error'] and entry['object']]
    if len(program_objs) != 1 or not is_amd64_coff(program_objs[0]):
        raise ValueError('build src/nid3dvertexshader_h_unit.cpp before running the shader startup smoke')
    test = compile_support(cl, env, out, 'shader_startup_smoke', (includes,), cxx=True)
    image = out / 'shader-startup-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:X64', '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OPT:REF', '/OUT:' + image.name,
                    str(test), str(device), str(program_objs[0]), 'd3d9.lib', 'user32.lib'],
                   cwd=out, env=env, check=True)
    if not is_amd64_image(image):
        raise RuntimeError('shader startup smoke did not link to an AMD64 executable')
    return subprocess.run([str(image), *map(str, packages)], cwd=out, check=False, timeout=45).returncode


def run_renderer_targets_smoke(cl, env, out, build, device, arch):
    includes = build / 'sources/include'
    if not (includes / 'fnv_native_ni_targets.inl').is_file():
        raise ValueError('--renderer-targets-smoke needs a current native source overlay under --build')
    required = ('fnv_native_pixel_storage.inl', 'fnv_native_dx9_vertex_buffers.inl',
                'fnv_native_rendered_texture.inl')
    if any(not (includes / name).is_file() for name in required):
        raise ValueError('--renderer-targets-smoke needs the overlay with native texture and vertex-buffer objects')
    test = compile_support(cl, env, out, 'renderer_targets_smoke', (includes, ROOT / 'tools/x64'), cxx=True,
                           defines=('FNV64_TEXTURE_SMOKE',))
    image = out / 'renderer-targets-smoke.exe'
    result = subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:' + arch, '/SUBSYSTEM:CONSOLE',
                             '/INCREMENTAL:NO', '/OPT:REF', '/OUT:' + image.name, str(test), str(device),
                             'd3d9.lib', 'user32.lib'], cwd=out, env=env, text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if result.returncode:
        log = out / 'renderer-targets-smoke.link.log'
        log.write_text(result.stdout, encoding='utf-8')
        raise RuntimeError(f'render-target smoke link failed ({result.returncode}); see {log}')
    if not is_native_image(image, arch):
        raise RuntimeError(f'render-target smoke did not link to a native {arch} executable')
    return subprocess.run([str(image)], cwd=out, check=False, timeout=30).returncode


def run_profile_smoke(cl, env, out, profiles):
    test = compile_support(cl, env, out, 'profile_smoke', cxx=True)
    image = out / 'profile-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:X64', '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OUT:' + image.name, str(test), str(profiles), 'shell32.lib'],
                   cwd=out, env=env, check=True)
    if not is_amd64_image(image):
        raise RuntimeError('profile smoke did not link to an AMD64 executable')
    with TemporaryDirectory(prefix='profile-test-', dir=out) as scratch:
        return subprocess.run([str(image)], cwd=scratch, check=False, timeout=30).returncode


def run_settings_smoke(cl, env, out, build, arch, master):
    report = json.loads((build / 'report.json').read_text(encoding='utf-8'))
    required = {'src/bsmain/setting_h_unit.cpp', 'src/generated/setting_float_initializers.cpp'}
    units = {row['source']: Path(row['object']) for row in report['results']
             if row['source'] in required and not row['error'] and row.get('object')}
    if report['target'] != TARGETS[arch] or report['syntax_only'] or units.keys() != required:
        raise ValueError(f'--settings-smoke needs a {arch} build containing ' + ', '.join(sorted(required)))
    if not all(is_native_coff(obj, arch) for obj in units.values()):
        raise ValueError(f'expected {arch} settings objects')
    test = compile_support(cl, env, out, 'settings_smoke', (build / 'sources/include',), cxx=True,
                           options=('/std:c++17',))
    image = out / 'settings-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', f'/MACHINE:{arch}', '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OUT:' + image.name, str(test), *map(str, units.values()), 'advapi32.lib'],
                   cwd=out, env=env, check=True)
    if not is_native_image(image, arch):
        raise RuntimeError(f'settings smoke did not link to a {arch} executable')
    with TemporaryDirectory(prefix='settings-test-', dir=out) as scratch:
        command = [str(image)] + ([str(master)] if master else [])
        return subprocess.run(command, cwd=scratch, check=False, timeout=30).returncode


def run_file_finder_smoke(cl, env, out, data):
    test = compile_support(cl, env, out, 'file_finder_smoke', cxx=True)
    image = out / 'file-finder-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:X64', '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OUT:' + image.name, str(test)],
                   cwd=out, env=env, check=True)
    if not is_amd64_image(image):
        raise RuntimeError('file finder smoke did not link to an AMD64 executable')
    with TemporaryDirectory(prefix='files-test-', dir=out) as scratch:
        return subprocess.run([str(image), *([str(data)] if data else [])],
                              cwd=scratch, check=False, timeout=30).returncode


def run_bsa_hash_smoke(cl, env, out, archives):
    test = compile_support(cl, env, out, 'bsa_hash_smoke', cxx=True)
    image = out / 'bsa-hash-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:X64', '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OUT:' + image.name, str(test)], cwd=out, env=env, check=True)
    if not is_amd64_image(image):
        raise RuntimeError('BSA hash smoke did not link to an AMD64 executable')
    return subprocess.run([str(image), *map(str, archives)], cwd=out, check=False, timeout=60).returncode


def run_tes_metadata_smoke(cl, env, out, build, data, objects, manifest):
    arch = env['VSCMD_ARG_TGT_ARCH']
    sources = build / 'sources'
    includes = sources / 'include'
    if not (includes / 'fnv_native_file_streams.inl').is_file():
        raise ValueError('--tes-metadata-smoke needs a current native source overlay under --build')
    allocator = compile_allocator(cl, env, out, sources)
    oei = compile_support(cl, env, out, 'fnv_native_oei_io', (includes,), cxx=True,
                          options=('/std:c++17', '/Zc:sizedDealloc-'))
    zlib = [obj for obj, unit in zip(objects, manifest['units'])
            if unit['source'].startswith('third_party/zlib-1.2.1/')]
    support = compile_support(cl, env, out, 'zlib_memory')
    test = compile_support(cl, env, out, 'tes_metadata_smoke', (includes, ROOT / 'third_party/zlib-1.2.1'), cxx=True,
                           options=('/std:c++17', '/O2', '/Zc:sizedDealloc-', '/wd4099', '/wd4201',
                                    '/FI' + str(includes / 'fnv_x64.h')))
    image = out / 'tes-metadata-reader.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:' + arch, '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OPT:REF', '/OUT:' + image.name,
                    *map(str, (test, allocator, oei, support, *zlib))],
                   cwd=out, env=env, check=True)
    if not is_native_image(image, arch):
        raise RuntimeError(f'TES4 metadata smoke did not link to a {arch} executable')
    return subprocess.run([str(image), str(data)], cwd=out, check=False, timeout=30).returncode


def run_scene_projection_smoke(cl, env, out):
    test = compile_support(cl, env, out, 'scene_projection_smoke', (ROOT / 'include',), cxx=True)
    image = out / 'scene-projection-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:X64', '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OUT:' + image.name, str(test)], cwd=out, env=env, check=True)
    if not is_amd64_image(image):
        raise RuntimeError('scene projection smoke did not link to an AMD64 executable')
    return subprocess.run([str(image)], cwd=out, check=False, timeout=20).returncode


def run_string_table_smoke(cl, env, out, arch, build):
    includes = build / 'sources/include'
    if not (includes / 'fnv_native_string_table.inl').is_file():
        raise ValueError('--string-table-smoke needs a current native build folder in --build')
    test = compile_support(cl, env, out, 'string_table_smoke', (includes,), cxx=True)
    image = out / 'string-table-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:' + arch, '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OUT:' + image.name, str(test)], cwd=out, env=env, check=True)
    if not is_native_image(image, arch):
        raise RuntimeError(f'fixed string table smoke did not link to a {arch} executable')
    return subprocess.run([str(image)], cwd=out, check=False, timeout=20).returncode


def run_memory_file_smoke(cl, env, out, build):
    report = json.loads((build / 'report.json').read_text(encoding='utf-8'))
    units = [row for row in report['results']
             if row['source'] == 'src/fallout/misc/memorymanagerfile.cpp' and not row['error']]
    if report['target'] != TARGET or report['syntax_only'] or len(units) != 1:
        raise ValueError('--memory-file-smoke needs an AMD64 build containing fallout/misc/memorymanagerfile.cpp')
    file_object = Path(units[0]['object'])
    if not is_amd64_coff(file_object):
        raise ValueError(f'not an AMD64 COFF object: {file_object}')
    test = compile_support(cl, env, out, 'memory_file_smoke', (build / 'sources/include',), cxx=True)
    image = out / 'memory-file-smoke.exe'
    subprocess.run([str(Path(cl).with_name('link.exe')), '/NOLOGO', '/MACHINE:X64', '/SUBSYSTEM:CONSOLE',
                    '/INCREMENTAL:NO', '/OPT:REF', '/OUT:' + image.name, str(test), str(file_object)],
                   cwd=out, env=env, check=True)
    if not is_amd64_image(image):
        raise RuntimeError('memory file smoke did not link to an AMD64 executable')
    with TemporaryDirectory(prefix='memory-file-test-', dir=out) as scratch:
        return subprocess.run([str(image)], cwd=scratch, check=False, timeout=20).returncode


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--arch', choices=TARGETS, default='x64')
    parser.add_argument('--build', type=Path,
                        help='Directory containing the full object build and report.json')
    parser.add_argument('--out', type=Path,
                        help='Directory for the link probe, response and diagnostics')
    parser.add_argument('--lib', type=Path, action='append', default=[], metavar='PATH',
                        help='Use an additional native import or static library')
    parser.add_argument('--ffmpeg', type=Path, metavar='SHARED_PREFIX',
                        help='Use a shared FFmpeg SDK matching the target for native Bink movies')
    parser.add_argument('--legacy-root', action='store_true',
                        help='Probe old pre-WinMain objects for comparison, without a CRT entry point')
    parser.add_argument('--decomp-probe', action='store_true',
                        help='Win32 diagnostics only: stub port adapters, write under decomp-probe/, publish no EXE')
    parser.add_argument('--override', type=Path, action='append', default=[], metavar='REPORT',
                        help='Use same-architecture objects from a partial build; later overrides take precedence')
    parser.add_argument('--startup-baseline', type=Path, metavar='STARTUP_SYMBOLS_JSON',
                        help='Compare the original startup candidates against all unresolved names')
    parser.add_argument('--frontier-depth', type=int, default=0, metavar='N',
                        help='Trace up to N layers of native COFF references from entry after the strict link')
    smoke = parser.add_mutually_exclusive_group()
    smoke.add_argument('--zlib-smoke', action='store_true',
                        help='Link and run just the isolated zlib round-trip instead of attempting the game link')
    smoke.add_argument('--d3d9-smoke', action='store_true',
                       help='Link and test the native renderer device phase on a hidden window')
    smoke.add_argument('--renderer-targets-smoke', action='store_true',
                       help='Test Gamebryo ownership and recreation of real DX9 implicit targets')
    smoke.add_argument('--shader-startup-smoke', type=Path, metavar='SHADERS_DIRECTORY',
                       help='Check retail .sdp packages and native DX9 render state on a hidden device')
    smoke.add_argument('--profile-smoke', action='store_true',
                       help='Test the native profile paths using an isolated temporary directory')
    smoke.add_argument('--settings-smoke', action='store_true',
                       help='Test native INI and game setting collections from --build')
    parser.add_argument('--settings-master', type=Path, metavar='FALLOUTNV_ESM',
                        help='Also verify integer, float and string overrides in the stock PC master, read-only')
    smoke.add_argument('--file-finder-smoke', action='store_true',
                       help='Exercise loose-file resolution with isolated search paths')
    smoke.add_argument('--archive-stream-smoke', type=Path, metavar='STREAM_BUILD',
                        help='Link and test native BSA streams using headers from a current stream build')
    smoke.add_argument('--bsa-hash-smoke', action='store_true',
                       help='Check the native BSA hash and lookup implementation')
    smoke.add_argument('--tes-metadata-smoke', type=Path, metavar='DATA_DIRECTORY',
                       help='Read stock master-file headers through the native BSFile stream')
    smoke.add_argument('--tes-storage-smoke', action='store_true',
                       help='Test TES pointer arrays, pools, cell maps and grid shifts using generated --build sources')
    smoke.add_argument('--scene-projection-smoke', action='store_true',
                       help='Verify projection math for native world and menu scene cameras')
    smoke.add_argument('--string-table-smoke', action='store_true',
                       help='Verify the native Gamebryo fixed string table with a test allocator')
    smoke.add_argument('--memory-file-smoke', action='store_true',
                       help='Verify the native memory report file in an isolated temporary directory')
    smoke.add_argument('--allocator-smoke', action='store_true',
                       help='Exercise the native heap, pools, and thread-local scratch buffers')
    smoke.add_argument('--native-sdm-smoke', type=Path, metavar='SDM_BUILD',
                       help='Exercise the Gamebryo SDM lifecycle and its serialized I/O worker')
    smoke.add_argument('--steam-lifecycle-smoke', action='store_true',
                       help='Exercise native Steam startup and callbacks against isolated fixture exports')
    smoke.add_argument('--system-utility-smoke', type=Path, metavar='NATIVE_BUILD',
                       help='Exercise production platform utility startup and teardown')
    smoke.add_argument('--movie-smoke', type=Path, metavar='BINK_FILE',
                       help='Decode a local Bink file and exercise native Direct3D movie playback')
    parser.add_argument('--bsa', type=Path, action='append', default=[], metavar='PATH',
                        help='Read and verify an original PC BSA index in the hash smoke test')
    parser.add_argument('--archive-discovery-data', type=Path, metavar='DATA_DIRECTORY',
                        help='Also check the official DLC archive names in a retail Data directory')
    parser.add_argument('--archive-stream-game', type=Path, metavar='GAME_DIRECTORY',
                        help='Read selected retail assets in the archive stream smoke')
    parser.add_argument('--archive-stream-reference', type=Path, metavar='FNV64_ROOT',
                        help='Compare retail payload results with a separately built FNV64 Release checkout')
    args = parser.parse_args()
    arch = args.arch
    args.build = args.build or ROOT / 'out' / arch
    args.out = args.out or ROOT / 'out' / (arch + '-link')
    if args.decomp_probe:
        if arch != 'x86' or args.legacy_root or any(v for k, v in vars(args).items() if k.endswith('_smoke')):
            parser.error('--decomp-probe requires a Win32 game link (--arch x86), not a smoke test')
        args.out = args.out / 'decomp-probe'
    if arch == 'x86':
        if args.legacy_root:
            parser.error('legacy-root requires x64')
        if args.archive_stream_reference:
            parser.error('--archive-stream-reference uses x64-only FNV64 libraries')
        for key, value in vars(args).items():
            if value and key.endswith('_smoke') and key not in (
                    'movie_smoke', 'steam_lifecycle_smoke', 'settings_smoke', 'tes_metadata_smoke',
                    'd3d9_smoke', 'renderer_targets_smoke', 'allocator_smoke', 'tes_storage_smoke',
                    'string_table_smoke', 'archive_stream_smoke'):
                parser.error(f'--{key.replace("_", "-")} currently requires x64')
    if os.name != 'nt':
        parser.error('the link probe requires Windows and Visual Studio C++ build tools')
    if args.frontier_depth < 0:
        parser.error('--frontier-depth cannot be negative')
    if args.bsa and not args.bsa_hash_smoke:
        parser.error('--bsa requires --bsa-hash-smoke')
    movie = args.movie_smoke.resolve() if args.movie_smoke else None
    if movie and (not args.ffmpeg or not movie.is_file() or movie.suffix.casefold() != '.bik'):
        parser.error('--movie-smoke requires --ffmpeg and an existing .bik file')
    data = args.archive_discovery_data.resolve() if args.archive_discovery_data else None
    if data and (not args.file_finder_smoke or not data.is_dir()):
        parser.error('--archive-discovery-data requires --file-finder-smoke and an existing Data directory')
    settings_master = args.settings_master.resolve() if args.settings_master else None
    if settings_master and (not args.settings_smoke or not settings_master.is_file()):
        parser.error('--settings-master requires --settings-smoke and an existing FalloutNV.esm')
    tes_data = args.tes_metadata_smoke.resolve() if args.tes_metadata_smoke else None
    if tes_data and any(not (tes_data / name).is_file() for name in
                        ('FalloutNV.esm', 'DeadMoney.esm', 'LonesomeRoad.esm')):
        parser.error('--tes-metadata-smoke requires stock FalloutNV, DeadMoney, and LonesomeRoad master files')
    game = args.archive_stream_game.resolve() if args.archive_stream_game else None
    reference = args.archive_stream_reference.resolve() if args.archive_stream_reference else None
    if game and (not args.archive_stream_smoke or not (game / 'Data/Update.bsa').is_file()):
        parser.error('--archive-stream-game requires --archive-stream-smoke and a retail game directory')
    if reference and (not game or not (reference / 'out/Release/fnv64_core.lib').is_file()):
        parser.error('--archive-stream-reference requires --archive-stream-game and an FNV64 Release build under out')
    archives = [path.resolve() for path in args.bsa]
    if any(not path.is_file() or path.suffix.casefold() != '.bsa' for path in archives):
        parser.error('--bsa must name an existing .bsa file')
    if args.shader_startup_smoke:
        packages = sorted(args.shader_startup_smoke.resolve().glob('shaderpackage[0-9][0-9][0-9].sdp'))
        if not packages:
            parser.error('--shader-startup-smoke needs a directory containing retail .sdp packages')
    try:
        if not (args.d3d9_smoke or args.renderer_targets_smoke or args.shader_startup_smoke or args.profile_smoke or args.settings_smoke or
                args.file_finder_smoke or args.bsa_hash_smoke or args.scene_projection_smoke or args.string_table_smoke
                or args.memory_file_smoke or args.allocator_smoke or args.tes_storage_smoke
                or args.native_sdm_smoke or args.steam_lifecycle_smoke
                or movie):
            report = json.loads((args.build / 'report.json').read_text(encoding='utf-8'))
            manifest = json.loads((ROOT / 'build/units.json').read_text(encoding='utf-8'))
            objects = read_objects(report, manifest, arch)
            for override in args.override:
                objects = overlay_objects(objects, manifest, json.loads(override.read_text(encoding='utf-8')), arch)
            validate_link_objects(objects, manifest, arch)
            baseline = json.loads(args.startup_baseline.read_text(encoding='utf-8')) if args.startup_baseline else None
        cl, env = find_msvc(arch)
        ffmpeg = ffmpeg_sdk(args.ffmpeg.resolve(), arch, cl=cl, env=env) if args.ffmpeg else None
    except (OSError, RuntimeError, ValueError, subprocess.CalledProcessError) as error:
        parser.error(str(error))
    out = args.out.resolve()
    if any(out.is_relative_to(ROOT / directory) for directory in ('src', 'include', 'third_party')):
        parser.error('--out must be outside the source directories')
    libraries = [path.resolve() for path in args.lib]
    if any(not path.is_file() or path.suffix.casefold() != '.lib' for path in libraries):
        parser.error('--lib must name an existing .lib file')
    out.mkdir(parents=True, exist_ok=True)
    try:
        if movie:
            return run_movie_smoke(cl, env, out, movie, ffmpeg)
        if tes_data:
            preferred = [path.resolve().parent for path in reversed(args.override)]
            preferred.append(args.build.resolve())
            build = next((path for path in preferred if (path / 'sources/include/fnv_native_tes_payload.h').is_file()),
                         args.build.resolve())
            return run_tes_metadata_smoke(cl, env, out, build, tes_data, objects, manifest)
        if args.steam_lifecycle_smoke:
            return run_steam_lifecycle_smoke(cl, env, out)
        if args.system_utility_smoke:
            return run_system_utility_smoke(cl, env, out, objects, manifest, args.system_utility_smoke.resolve())
        if args.native_sdm_smoke:
            return run_sdm_smoke(cl, env, out, args.native_sdm_smoke.resolve())
        if args.allocator_smoke:
            return run_allocator_smoke(cl, env, out, arch, args.build.resolve())
        if args.tes_storage_smoke:
            return run_tes_storage_smoke(cl, env, out, arch, args.build.resolve())
        if args.memory_file_smoke:
            return run_memory_file_smoke(cl, env, out, args.build.resolve())
        if args.string_table_smoke:
            return run_string_table_smoke(cl, env, out, arch, args.build.resolve())
        if args.scene_projection_smoke:
            return run_scene_projection_smoke(cl, env, out)
        if args.bsa_hash_smoke:
            return run_bsa_hash_smoke(cl, env, out, archives)
        if args.file_finder_smoke:
            return run_file_finder_smoke(cl, env, out, data)
        if args.archive_stream_smoke:
            return run_archive_stream_smoke(cl, env, out, objects, manifest, args.archive_stream_smoke.resolve(), game, reference)
        if args.settings_smoke:
            return run_settings_smoke(cl, env, out, args.build.resolve(), arch, settings_master)
        if args.profile_smoke:
            profiles = compile_support(cl, env, out, 'fnv_profile_paths', cxx=True)
            return run_profile_smoke(cl, env, out, profiles)
        if args.d3d9_smoke:
            device = compile_support(cl, env, out, 'fnv_d3d9_device', cxx=True)
            return run_d3d9_smoke(cl, env, out, device, arch)
        if args.renderer_targets_smoke:
            device = compile_support(cl, env, out, 'fnv_d3d9_device', cxx=True)
            return run_renderer_targets_smoke(cl, env, out, args.build.resolve(), device, arch)
        if args.shader_startup_smoke:
            device = compile_support(cl, env, out, 'fnv_d3d9_device', cxx=True)
            return run_shader_startup_smoke(cl, env, out, device, packages, args.build.resolve())
        support = compile_support(cl, env, out, 'zlib_memory')
        if args.zlib_smoke:
            return run_zlib_smoke(cl, env, out, objects, manifest, support)
        device = compile_support(cl, env, out, 'fnv_d3d9_device', cxx=True)
        profiles = compile_support(cl, env, out, 'fnv_profile_paths', cxx=True)
        controls = compile_support(cl, env, out, 'fnv_native_controls', (args.build.resolve() / 'sources/include',),
                                   cxx=True, options=('/std:c++17',))
        steam = compile_support(cl, env, out, 'fnv_native_steam', cxx=True)
        movie_objects = compile_movie(cl, env, out, ffmpeg)
        # A strict link with the migrated archive units needs their native
        # definitions and the overlay headers from that same build.
        archive_sources = [path.resolve().parent / 'sources' for path in reversed(args.override)]
        archive_sources.append(args.build.resolve() / 'sources')
        media_threads = compile_support(cl, env, out, 'fnv_native_media_threads',
                                        (archive_sources[0] / 'include',), cxx=True,
                                        options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4201'))
        content = compile_support(cl, env, out, 'fnv_native_content',
                                  (archive_sources[0] / 'include',), cxx=True)
        # A partial override can pull in the file finder declaration without
        # including archive_lookup.h. Use a single complete set of headers.
        archive_io = next((compile_archive_io(cl, env, out, path) for path in archive_sources
                           if (path / 'include/fnv_file_finder.inc').is_file()
                           and (path / 'src/bssystem/filefinder_filefinder_decls.h').is_file()
                           and (path / 'src/bssystem/archive_lookup.h').is_file()), None)
        if archive_io is None and any((path / 'include/fnv_file_finder.inc').is_file()
                                      for path in archive_sources):
            raise ValueError('No complete native archive header set; rebuild the BSSystem archive units')
        memory = next((path for path in archive_sources if (path / 'include/fnv_native_allocator.h').is_file()), None)
        allocator = compile_allocator(cl, env, out, memory) if memory else None
        operators = compile_global_new(cl, env, out, memory) if memory else None
        havok = next((compile_havok_memory(cl, env, out, path) for path in archive_sources
                      if (path / 'include/fnv_native_havok_memory.h').is_file()), [])
        sdm = next((compile_native_sdm(cl, env, out, path) for path in archive_sources
                    if (path / 'include/fnv_native_sdm.h').is_file()), [])
        nistream = next((compile_native_nistream(cl, env, out, path, game=True) for path in archive_sources
                         if (path / 'include/fnv_native_nistream.h').is_file()), [])
        loading = next((compile_native_loading(cl, env, out, path) for path in archive_sources
                        if (path / 'include/fnv_world_loading.h').is_file()), [])
        tile_sources = next((path for path in archive_sources if
                             (path / 'include/fnv_native_tile_lookup.h').is_file()), None)
        tile = [compile_support(cl, env, out, 'fnv_native_tile_lookup', (tile_sources / 'include',), cxx=True,
                                options=('/std:c++17', '/Zc:sizedDealloc-', '/O2', '/wd4099', '/wd4201'))] if tile_sources else []
        if args.decomp_probe:
            stub_object, stub_names = compile_port_stubs(cl, env, out, args.build.resolve() / 'sources')
    except (RuntimeError, ValueError, OSError, subprocess.SubprocessError) as error:
        parser.error(str(error))
    # The native WinMain uses the regular Windows CRT startup. For baseline
    # comparisons only, root the old object graph without making it runnable.
    entry = '?WinMain_0086a850@@YAHIIII@Z' if args.legacy_root else ('_WinMain@16' if arch == 'x86' else 'WinMain')
    options = ['/DLL', '/NOENTRY'] if args.legacy_root else ['/SUBSYSTEM:WINDOWS']
    image = out / ('entry-link-probe.dll' if args.legacy_root else f'FalloutNV-{arch}.exe')
    response = out / 'link.rsp'
    link_objects, omitted = repeated_units(objects, manifest)
    support_objects = [support, device, profiles, controls, media_threads, steam, content, *movie_objects]
    if archive_io is not None:
        support_objects.append(archive_io)
    if allocator is not None:
        support_objects.extend((allocator, operators))
    support_objects.extend(havok)
    support_objects.extend(sdm)
    support_objects.extend(nistream)
    support_objects.extend(loading)
    support_objects.extend(tile)
    if args.decomp_probe:
        support_objects.append(stub_object)
        image = out / 'decomp-probe.exe'
        print(f'Win32 diagnostic only: {len(stub_names)} temporary port stubs. No game EXE will be published.',
              flush=True)
    command = [
        '/NOLOGO', '/MACHINE:' + arch.upper(), *options, '/INCREMENTAL:NO',
        '/OPT:REF', '/OPT:NOICF', f'/INCLUDE:{entry}', f'/OUT:{image.name}',
        *(allocator_aliases(link_objects) if allocator else []),
        *(str(path) for path in (*link_objects, *support_objects)), *SDK_LIBRARIES,
        *(str(path) for path in libraries), *(str(path) for path in (ffmpeg[1] if ffmpeg else ())),
    ]
    # Keep each argument on its own line to stay below LINK's response-file
    # line length limit even when the checkout path is long.
    response.write_text('\n'.join(subprocess.list2cmdline([arg]) for arg in command) + '\n', encoding='utf-8-sig')
    print(f'Linking {len(link_objects)} {arch} objects with {entry} as the dependency root '
          f'({len(omitted)} equivalent repeats omitted)', flush=True)
    linked_image = None
    # LINK can create a partial output while it runs. Do not put that file at
    # the public output path or replace a previous success on a failed link.
    with TemporaryDirectory(prefix='link-work-', dir=out) as scratch:
        result = subprocess.run([str(Path(cl).with_name('link.exe')), '@' + str(response)], cwd=scratch, env=env,
                                stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                text=True, errors='replace')
        candidate = Path(scratch) / image.name
        link_ok = result.returncode == 0 and is_native_image(candidate, arch, dll=args.legacy_root)
        if link_ok and not args.decomp_probe:
            candidate.replace(image)
            linked_image = str(image)
    log = out / 'link.log'
    log.write_text(result.stdout, encoding='utf-8')
    summary = dict(target=TARGETS[arch], mode='baseline link probe' if args.legacy_root else 'strict Windows executable link',
                   build_report=str((args.build / 'report.json').resolve()),
                   override_reports=[str(path.resolve()) for path in args.override],
                   object_count=len(objects), link_input_object_count=len(link_objects),
                   repeated_units_omitted=omitted, root=entry,
                   ffmpeg_runtime=[str(path) for path in ffmpeg[2]] if ffmpeg else [],
                   return_code=result.returncode, native_support=list(map(str, support_objects)), image=linked_image,
                   **summarize(result.stdout))
    if args.decomp_probe:
        summary.update(mode='Win32 decomp link probe', port_stubs=stub_names, probe_linked=link_ok)
    (out / 'report.json').write_text(json.dumps(summary, indent=2) + '\n', encoding='utf-8')
    for filename, unresolved in (
        ('startup-symbols.json', summary['startup_unresolved']),
        ('startup-adapter-symbols.json', summary['startup_adapter_unresolved']),
    ):
        candidates = startup_candidates(unresolved, manifest)
        (out / filename).write_text(json.dumps(candidates, indent=2) + '\n', encoding='utf-8')
    if baseline is not None:
        comparison = compare_startup(baseline, summary)
        (out / 'startup-baseline-comparison.json').write_text(json.dumps(comparison, indent=2) + '\n', encoding='utf-8')
    if args.frontier_depth:
        frontier = startup_frontier([*link_objects, *support_objects], entry,
                                    summary['unresolved'], args.frontier_depth)
        (out / 'startup-frontier.json').write_text(json.dumps(frontier, indent=2) + '\n', encoding='utf-8')
        counts = Counter(stop['kind'] for stop in frontier['stops'])
        print(f'COFF frontier: {frontier["visited_sections"]} sections inspected, '
              f'{counts["unresolved by LINK"]} distinct unresolved names on those paths.')
    print(f'Link exit: {result.returncode}. {len(summary["unresolved"])} distinct unresolved symbols, '
          f'{len(summary["duplicate_definitions"])} distinct multiply defined symbols. '
          f'{len(summary["startup_unresolved"])} named in startup call-site diagnostics. Log: {log}')
    return int(not link_ok)


def compare_startup(baseline, report):
    """Name-level accounting, not a runtime or transitive-link guarantee."""
    known = [row for row in baseline if any(t['recipe_functions'] for t in row['recipe_targets'])]
    missing = report['unresolved']
    still_unresolved = [row for row in known if row['symbol'] in missing]
    return dict(baseline_candidates=len(known),
                no_longer_diagnosed=len(known) - len(still_unresolved),
                still_unresolved=still_unresolved)


if __name__ == '__main__':
    raise SystemExit(main())
