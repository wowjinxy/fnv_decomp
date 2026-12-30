"""Bind the PC step Boolean key callbacks to their actual Win32 signatures."""
from x86_doors import block, edit
from x86_key_release import CRT, OWNER

HEADER = '#include "fnv_win32_bool_keys.h"\n'
HANDLERS = {
    'Copy': 'NiStepBoolKey_Copy',
    'Allocate': 'AllocateArr8Array',
    'Interpolate': 'SelectByteByThreshold',
}


def bool_keys(text, path):
    if path == CRT:
        text = edit(text, 'void AllocateArr8Array();\n', '')
        for op, name in HANDLERS.items():
            text = edit(text, f'void __cdecl {name}();\n', '', 2 if op == 'Allocate' else 1)
            prefix = f'FnvKeys::registry.functions[FnvKeys::{op}][35] = reinterpret_cast<FnvKeys::Callback>'
            text = edit(text, prefix + f'(&{name});', prefix + f'(&::{name});')
        return HEADER + text
    if path != OWNER:
        return text
    text = block(text, 'struct FUN_00a2cc10_T', '// @fnv 0x00a2d1e0', '''// @fnv 0x00a2cc10
void __cdecl NiStepBoolKey_Copy(BoolKeyA291* dst, const BoolKeyA291* src)
{
    dst->time = src->time;
    dst->b = src->b;
}

''')
    text = block(text, 'struct FUN_00a2cc40_S', 'struct A2CC60Stream;', '''// @fnv 0x00a2cc40
void __cdecl SelectByteByThreshold(float ratio, const BoolKeyA291* first,
                                   const BoolKeyA291* second, unsigned char* result)
{
    *result = (ratio < 1.0f ? first : second)->b;
}

''')
    # Keep the nontrivial array destructor: MSVC emits the count cookie even
    # though deletion at 00A2A600 doesn't need to walk individual keys.
    return HEADER + edit(text, '// Allocates an array of count Arr8 objects',
                         'static_assert(sizeof(Arr8) == sizeof(BoolKeyA291));\n\n'
                         '// Allocates an array of count Arr8 objects')
