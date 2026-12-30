"""PC rotation stream callbacks for slots 13-15 and 17; Euler keeps its own registry."""
from x86_blend_loaders import ANIM, check_functions
from x86_doors import edit
from x86_key_release import CRT, OWNER

KEY = ANIM + 'nirotkey.cpp'
VARIANT = OWNER.replace('_o2.cpp', '_o2_noehsc_variant.cpp')
ALLOCATOR = OWNER.replace('_o2.cpp', '_o2_ehsc_noehsc_variant.cpp')

BODIES = {
    OWNER: (
        ('a29640', 'extern "C" void NiColorA_LoadBinary();', 'struct SStream;'),
        ('a28720', 'struct FUN_00a28720_target {', 'extern "C" unsigned int DAT_011f366c;'),
        ('a28d40', 'struct Blk16 {', 'struct SpawnTarget'),
        ('a28ed0', 'namespace fnv_00a28ed0 {', 'typedef void (__cdecl *A291F0Func)'),
        ('a2bbf0', 'struct A2BBF0Quad {', 'namespace fnv_00a2bc60 {'),
        ('a2c300 a2c390 a2c490', 'struct S_a2c300_Stream {', 'struct ShapeValues {'),
        ('a2d690', 'namespace fnv_00a2d690 {', 'extern char* DAT_0109b220;'),
    ),
    VARIANT: (
        ('a2ab40 a2abc0', 'struct Elem20\n', '// @fnv 0x00a2ccd0'),
        ('a28f00', 'struct A28F00Elem\n', 'extern MemoryManager g_memoryManager;'),
        ('a290a0', 'struct A290A0Stream;', 'struct ColorKeyValue\n'),
        ('a2c420', 'namespace fnv_00a2c420 {', '#include "fnv_win32_tcb_float.h"'),
    ),
    ALLOCATOR: (('a2be60', 'struct ArrayElementA2BE60 {', None),),
}
GROUPS = (
    ((13, 17), 'Linear', 'Object_ProcessEntries_00a2abc0', 'Runtime_ProcessEntries_00a2d690',
     'Object_GetIndexedValue_00a2ab40', None),
    ((14,), 'Bezier', 'NiBezRotKey_CreateFromStream', 'NiBezRotKey_SaveToStream',
     'NiBezRotKey_CreateArray', 'CopyBlk36'),
    ((15,), 'TCB', 'NiTCBRotKey_CreateFromStream', 'NiTCBRotKey_SaveToStream',
     'Object_GetIndexedValue_00a2be60', 'NiTCBRotKey_Copy'),
)


def rotation_io(text, path):
    for addresses, begin, end in BODIES.get(path, ()):
        start = text.index(begin)
        stop = text.index(end, start + len(begin)) if end else len(text)
        check_functions(text[start:stop], addresses)
        text = edit(text, text[start:stop], '')
    if path == KEY:
        return text + '\n#include "fnv_win32_rotation_io.inl"\n'
    if path == CRT:
        for slots, key, *names in GROUPS:
            for op, name in zip(('Create', 'Save', 'Allocate', 'Copy'), names):
                if name is None:  # Keep the shared 20-byte copy.
                    continue
                text = edit(text, f'void __cdecl {name}();\n', '', len(slots))
                for slot in slots:
                    lhs = f'FnvKeys::registry.functions[FnvKeys::{op}][{slot}] = reinterpret_cast<FnvKeys::Callback>'
                    text = edit(text, lhs + f'(&{name});', lhs + f'(&FnvRotationIO::{op}<FnvRotationIO::{key}>);')
        return '#include "fnv_win32_rotation_io.h"\n' + text
    return text
