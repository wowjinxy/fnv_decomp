"""Reconstruct native storage and startup order for the generated PC CRT callbacks."""

from functools import lru_cache
import json
from pathlib import Path
import re
from x64_startup_objects import drop_functions
from x64_animation_keys import bindings

ROOT = Path(__file__).resolve().parents[1]
GENERATED = 'src/generated/'
RATIO = GENERATED + 'crt_callback_float_ratio.cpp'
RECIPROCAL = GENERATED + 'crt_callback_float_reciprocal.cpp'
SCALE = GENERATED + 'crt_callback_float_scale.cpp'
CALL = GENERATED + 'float_call_initializers.cpp'
STATUS = GENERATED + 'crt_callback_status.cpp'
NUMERIC = (RATIO, RECIPROCAL, SCALE, CALL)

# Shared double operands, in original_callback_initializers.h declaration order.
# The PC uses x87 double operands, but writes each result to float storage.
DOUBLES = ('0.5', '2.0', '69.9912567138671875', '-9.81000041961669921875', '15.0', '7.0', '0.25')
PI = '3.1415927410125732421875f'
SCALE_INPUTS = {1: PI, 2: PI, 4: '10.f', 5: '16.f', 6: '32.f', 7: PI}
SQRT_INPUT = '0.959065973758697509765625f'
SQRT_FACTOR = '1.00031101703643798828125f'

# PC .rdata 00fdf4c8..010104b0 lists these callbacks in ascending function VA
# order, interleaved with other CRT families. Preserve source names and real
# callbacks rather than replacing their writable outputs with constants.
RECORD = re.compile(
    r'^// @fnv (0x[0-9a-fA-F]+)\n(?:^//[^\n]*\n)*'
    r'void (InitializeRuntime(?:Float\w+|CallbackStatus\d+))\(\)\s*\{\s*'
    r'(\w+) =\s*([^;]+);\s*\}', re.M)


def records(path):
    source = (ROOT / path).read_text(encoding='latin1')
    for va, function, target, expression in RECORD.findall(source):
        yield int(va, 16), function, target, ' '.join(expression.split())


# The generated sources now own the zero-initialized callback destinations.
# A native startup table must call those functions, not define their storage
# again in either the function's own TU or the TU containing that table.
STORAGE_MARKER = "// ---- data these initializers set at startup: zero until they run, as in the original's .bss ----"
STORAGE_RECORD = re.compile(r'(float|int) (\w+);  // (0x[0-9a-fA-F]+)')


@lru_cache(maxsize=1)
def verify_output_storage():
    units = json.loads((ROOT / 'build/units.json').read_bytes())['units']
    owners, addresses = {}, {}
    for path in (*NUMERIC, STATUS):
        matching = [unit['symbols'] for unit in units if unit['source'] == path]
        if len(matching) != 1:
            raise ValueError('Expected one generated CRT owner TU: ' + path)
        source = (ROOT / path).read_text(encoding='latin1')
        body, marker, storage = source.partition(STORAGE_MARKER + '\n')
        if not marker or STORAGE_MARKER in storage:
            raise ValueError('Missing or ambiguous generated CRT storage block: ' + path)
        expected = {dest for _, _, dest, _ in RECORD.findall(body)}
        actual = set()
        kind, decoration = ('int', 'H') if path == STATUS else ('float', 'M')
        for line in storage.splitlines():
            match = STORAGE_RECORD.fullmatch(line)
            if not match or match[1] != kind:
                raise ValueError('Unexpected generated CRT definition: ' + path + ': ' + line)
            name, address = match[2], int(match[3], 16)
            symbol = '?' + name + '@@3' + decoration + 'A'
            bound = matching[0].get(symbol)
            if bound is None or int(bound, 16) != address:
                raise ValueError('Generated CRT address disagrees with manifest: ' + name)
            if name in owners or address in addresses:
                raise ValueError('Duplicate generated CRT storage: ' + name)
            owners[name] = path
            addresses[address] = name
            actual.add(name)
        if expected != actual:
            raise ValueError('Generated CRT storage does not match callback targets: ' + path)


@lru_cache(maxsize=1)
def arithmetic():
    """Identify the literal pools by their verified uses, never by an ID range."""
    inputs, outputs, callbacks = {}, set(), []

    def bind(name, literal):
        if inputs.setdefault(name, literal) != literal:
            raise ValueError('Conflicting CRT literal: ' + name)

    for address, name, dest, expr in sorted(r for path in NUMERIC for r in records(path)):
        if dest in outputs or dest in inputs:
            raise ValueError('Duplicate numeric initializer: ' + dest)
        if m := re.fullmatch(r'(runtimeInitializationFloat\d+) \* runtimeInitializationDouble(\d+)', expr):
            # 0106c2c0 is also used in the 16*15 and 1/16 callbacks.
            bind(m[1], '16.f' if m[1] == 'runtimeInitializationFloat1615' else SCALE_INPUTS[int(m[2])])
        elif m := re.fullmatch(r'runtimeInitializationDouble3 / (runtimeInitializationFloat\d+)', expr):
            bind(m[1], '10.f')
        elif m := re.fullmatch(r'kRuntimeInitializerUnit / (runtimeInitializationFloat\d+)', expr):
            if m[1] not in outputs:
                bind(m[1], '16.f')
        elif m := re.fullmatch(r'(fnvFloat_\w+) / sqrt_004019b0\((fnvFloat_\w+)\)', expr):
            bind(m[1], SQRT_FACTOR)
            bind(m[2], SQRT_INPUT)
        elif m := re.fullmatch(r'\(fnvDouble_01011598 / \(sqrt_004019b0\((fnvFloat_\w+)\) \* \1\)\) \* (fnvFloat_\w+)', expr):
            bind(m[1], SQRT_INPUT)
            bind(m[2], SQRT_FACTOR)
        else:
            raise ValueError('Unknown numeric callback: ' + expr)
        outputs.add(dest)
        callbacks.append((address, name))
    if len(inputs) != 2353 or len(outputs) != 4001 or inputs.keys() & outputs:
        raise ValueError('PC numeric initializer coverage changed')
    return inputs, outputs, callbacks


def startup_table(callbacks, label):
    # Function pointers stay native-width on both targets. One initializer per
    # table avoids thousands of tiny, independently ordered C++ initializers.
    names = [name for _, name in sorted(callbacks)]
    declarations = ''.join(f'void {name}();\n' for name in names)
    calls = ''.join(f'    {name},\n' for name in names)
    return declarations + f'''
namespace {{
void (*const {label}Callbacks[])() = {{
{calls}}};
struct Initialize{label} {{
    Initialize{label}() {{
        for (auto callback : {label}Callbacks)
            callback();
    }}
}} initialize{label};
}}
'''


def numeric_storage():
    verify_output_storage()
    inputs, _, callbacks = arithmetic()
    return ''.join([
        '#include "original_float_call_initializers.h"\n',
        '#include <cmath>\n',
        'double FUN_00ec6054(double x) { return std::sqrt(x); }\n',
        'float ConvertDoubleResult(float x) { return static_cast<float>(FUN_00ec6054(x)); }\n',
        'float sqrt_004019b0(float x) { return ConvertDoubleResult(x); }\n',
        'double fnvDouble_01011598 = -0.5;\n',
        *(f'const double runtimeInitializationDouble{i} = {v};\n' for i, v in enumerate(DOUBLES, 1)),
        *(f'float {name} = {value};\n' for name, value in sorted(inputs.items())),
        startup_table(callbacks, 'Numeric')
    ])


def animation_callbacks(source):
    # 6925 distinct result locations but only 21 guarded registrations. The
    # first call for each pair returns one; later calls must run and return zero.
    targets, _ = bindings()
    declarations = []
    calls = []
    results = set()
    for name, namespace in targets.values():
        decl = f'int {name}();'
        declarations.append(f'namespace {namespace} {{ {decl} }}' if namespace else decl)
    for va, fn, dest, expression in records(STATUS):
        name, namespace = targets[expression.removesuffix('()')]
        if dest in results:
            raise ValueError('Duplicate callback status: ' + dest)
        results.add(dest)
        calls.append((va, fn))
    if len(calls) != 6925:
        raise ValueError('Animation initializer coverage changed')
    def rename(match):
        name, namespace = targets[match[0]]
        return f'{namespace}::{name}' if namespace else name
    source = re.sub(r'\bInitializeRuntimeCallbackGroup\d+\b', rename, source)
    return ('\n'.join(declarations) + '\n' + source + '\n' +
            startup_table(calls, 'AnimationKeys'))


def port_win32_string_calls(source, path):
    # The PC calls EC65A6 (strcpy_s) and EC7690 (strchr) directly.
    # These are C source spellings, not the leading-underscore COFF names.
    if path == 'src/staging/blk_00c40000_od.cpp':
        edits = (
            ('extern "C" char* __cdecl _strchr(const char*, int);', '#include <cstring>'),
            ('extern "C" int __cdecl _strcpy_s(char*, unsigned int, const char*);', ''),
            ("_strchr(path, ':')", "std::strchr(path, ':')"),
            ('_strcpy_s(apMainKey, 0x40, name);', 'strcpy_s(apMainKey, 0x40, name);'),
        )
    elif path == 'src/staging/blk_00a40000_o2.cpp':
        edits = (
            ('extern "C" unsigned int __cdecl _strcpy_s(char* dst, unsigned int size, const char* src);', ''),
            ('_strcpy_s(path, sizeof(path), kString->m_kHandle);',
             'strcpy_s(path, sizeof(path), kString->m_kHandle);'),
            ('_strcpy_s(m_pcName, uiLen, pcName);', 'strcpy_s(m_pcName, uiLen, pcName);'),
        )
    else:
        return source
    for old, new in edits:
        if source.count(old) != 1:
            raise ValueError(f'Review Win32 CRT call in {path}: {old}')
        source = source.replace(old, new)
    return source


def port_crt(source, path):
    if path in (*NUMERIC, STATUS):
        verify_output_storage()
    if path == STATUS:
        return animation_callbacks(source)
    if path == 'src/fallout_shared/bgsdehydration.cpp':
        return drop_functions(source, r'(?m)^float (?:ConvertDoubleResult|sqrt_004019b0)\(float value\)\s*\{')
    if path == SCALE:
        return source + '\n' + numeric_storage()
    if path.startswith('src/staging/blk_00c40000_od'):
        return source.replace('extern double runtimeInitializationDouble5;',
                              'extern const double runtimeInitializationDouble5;')
    return source
