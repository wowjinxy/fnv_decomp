#!/usr/bin/env python3
"""Run the game's numeric CRT objects and check animation registration relocations."""

import argparse
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc, is_native_coff
from x64_animation_keys import ANIM, FLOAT, OWNER, STEP, bindings
from x64_frontier import Object
from x64_startup_crt import NUMERIC, STATUS, records


def expected(expr, known):
    # Results of the PC operations with the final store rounded to binary32.
    # These are independent of the literals emitted by the native port.
    if 'sqrt_004019b0' in expr:
        return 0xbf0852f1 if 'fnvDouble_' in expr else 0x3f82be63
    if expr.startswith('kRuntimeInitializerUnit /'):
        return 0x3e124dd2 if expr.split()[-1] in known else 0x3d800000
    if expr.startswith('runtimeInitializationDouble3 /'):
        return 0x40dff8d6
    if expr.startswith('runtimeInitializationFloat1615 * runtimeInitializationDouble1'):
        return 0x41000000
    return {1: 0x3fc90fdb, 2: 0x40c90fdb, 4: 0xc2c43334, 5: 0x43700000,
            6: 0x43600000, 7: 0x3f490fdb}[int(expr.split('Double')[-1])]


def test_source():
    values = {}
    for _, _, dest, expr in sorted(r for path in NUMERIC for r in records(path)):
        values[dest] = expected(expr, values)
    if len(values) != 4001:
        raise ValueError('Unexpected number of CRT outputs')
    table = ''.join(f'    {{ &{k}, 0x{v:08x}u, "{k}" }},\n' for k, v in values.items())
    return '''#include <cstdio>
#include <cstring>
#include "original_callback_initializers.h"
#include "original_float_call_initializers.h"
struct Result { const float* value; unsigned bits; const char* name; };
static const Result checks[] = {
''' + table + r'''};
int main() {
    for (const auto& result : checks) {
        unsigned bits;
        std::memcpy(&bits, result.value, sizeof(bits));
        if (bits != result.bits) {
            std::fprintf(stderr, "%s: %08x expected %08x\n", result.name, bits, result.bits);
            return 1;
        }
    }
    std::printf("%zu-bit: all %zu CRT outputs initialized before main.\n",
                sizeof(void*) * 8, sizeof(checks)/sizeof(*checks));
}
'''



def check_output_owners(arch, objects):
    """Verify the storage definitions in actual generated native COFF objects."""
    expected = {}
    for path in (*NUMERIC, STATUS):
        decoration = 'H' if path == STATUS else 'M'
        for _, _, dest, _ in records(path):
            symbol = '?' + dest + '@@3' + decoration + 'A'
            if symbol in expected:
                raise ValueError('Duplicate expected CRT output: ' + symbol)
            expected[symbol] = path
    actual = {}
    for path in (*NUMERIC, STATUS):
        if path not in objects or not is_native_coff(objects[path], arch):
            raise ValueError(f'Missing {arch} CRT object for {path}')
        for sym in Object(objects[path]).symbols:
            if sym and sym.storage == 2 and sym.section > 0 and sym.name in expected:
                if sym.name in actual:
                    raise ValueError(f'Duplicate {arch} CRT output: {sym.name}')
                actual[sym.name] = path
    if len(expected) != 10926 or actual != expected:
        wrong = [name for name, path in expected.items() if actual.get(name) != path]
        raise ValueError(f'Unexpected {arch} CRT storage owners: {wrong[:10]}')
    print(f'{arch}: checked one owner for all {len(actual)} generated CRT outputs.')


def check_registrations(arch, objects):
    """Verify actual MSVC relocations; this does not run the other 16 key modes."""
    def read(path):
        if path not in objects or not is_native_coff(objects[path], arch):
            raise ValueError(f'Missing {arch} object for {path}')
        return Object(objects[path])

    status = read(STATUS)
    callbacks = sorted(records(STATUS))
    groups, _ = bindings()
    stride = 4 if arch == 'x86' else 8
    tables = [s.section for s in status.symbols if s and s.name.startswith('?AnimationKeysCallbacks@')]
    if len(callbacks) != 6925 or len(tables) != 1:
        raise ValueError('Missing animation status table')
    entries = sorted(status.references(tables[0]), key=lambda pair: pair[0])
    if len(entries) != len(callbacks):
        raise ValueError('Incomplete animation initialization table')
    if not any(target.name.startswith('??__EinitializeAnimationKeys@')
               for i, section in enumerate(status.sections) if section and section[0] == b'.CRT$XCU'
               for _, target in status.references(i)):
        raise ValueError('Animation table has no CRT initializer')

    definitions = set()
    for path in (OWNER, FLOAT, STEP):
        obj = read(path)
        definitions.update(s.name for s in obj.symbols if s and s.storage == 2 and s.section > 0)
    required = set()
    for index, ((pos, stub), (_, name, output, expression)) in enumerate(zip(entries, callbacks)):
        if pos != index * stride or stub.name != f'?{name}@@YAXXZ' or stub.section <= 0:
            raise ValueError(f'Bad {arch} callback or pointer stride at {name}')
        fn, scope = groups[expression.removesuffix('()')]
        handler = '?' + fn + ('@' + scope if scope else '') + '@@YAHXZ'
        required.add(handler)
        targets = {s.name for _, s in status.references(stub.section) if s.storage == 2}
        if targets != {handler, f'?{output}@@3HA'}:
            raise ValueError(f'Bad references in {name}: {targets}')
    if len(required) != 21 or required - definitions:
        raise ValueError(f'Invalid animation registrations: {required - definitions}')

    sdm = read(ANIM + 'nianimationsdm.cpp')
    init = next(s for s in sdm.symbols if s and s.name == '?NiAnimationSDM_Init@@YAXXZ' and s.section > 0)
    targets = {s.name for _, s in sdm.references(init.section)}
    ptr = 'PA' if arch == 'x86' else 'PEA'
    if f'?CreateObject@NiFloatData@@SA{ptr}VNiObject@@XZ' not in targets:
        raise ValueError('NiAnimationSDM is missing the typed NiFloatData factory')
    print(f'{arch}: checked {len(entries)} callback relocations, {len(required)} handlers and NiFloatData.')


def run(arch, root, directory):
    cl, env = find_msvc(arch)
    build = root.resolve()
    report = json.loads((build / 'report.json').read_bytes())
    compiled = {row['source']: Path(row['object']) for row in report['results']
                if row['object'] and not row['error']}
    check_output_owners(arch, compiled)
    check_registrations(arch, compiled)
    objects = {path: compiled[path] for path in NUMERIC if path in compiled}
    if set(objects) != set(NUMERIC) or not all(is_native_coff(o, arch) for o in objects.values()):
        raise ValueError(f'{build} needs all native {arch} numeric objects')
    test = directory / (arch + '.cpp')
    test.write_text(test_source(), encoding='ascii')
    image = test.with_suffix('.exe')
    subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/W4', '/WX',
                    '/I' + str(build / 'sources/include'), str(test), *map(str, objects.values()),
                    '/Fe' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:' + arch],
                   cwd=directory, env=env, check=True)
    subprocess.run([str(image)], cwd=directory, env=env, check=True, timeout=30)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for a in ('x86', 'x64'):
        parser.add_argument('--' + a, type=Path, default=Path('out') / a)
    args = parser.parse_args()
    with TemporaryDirectory(prefix='fnv-crt-') as scratch:
        for a in ('x86', 'x64'):
            run(a, getattr(args, a), Path(scratch))
