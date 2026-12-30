"""Win32 position-key stream callbacks: one layout for linear/step, two for splines."""
from x86_blend_loaders import ANIM, check_functions
from x86_doors import edit
from x86_key_release import CRT, MANAGER, OWNER

DATA = ANIM + 'niposdata.cpp'
LINEAR = ('A27760Data', 'CreateVertexRecords', 'Runtime_ApplyAnimationsToTarget',
          'Runtime_UpdateState_00a2a7b0', 'AllocateTempArray')
SLOTS = {
    7: LINEAR,
    8: ('BezierPositionKey', 'NiBezPosKey_CreateFromStream', 'NiBezPosKey_SaveToStream',
        'NiBezPosKey_Copy', 'AllocateElem64Array'),
    9: ('TCBPositionKey', 'AllocateElement76Array', 'NiTCBPosKey_SaveToStream',
        'CopyFloatBlock', 'AllocateBezierKeys'),
    11: LINEAR,
}

# Keep the neighboring callbacks and data in the staging unit. Check each
# removed group against the addresses now owned by the typed implementation.
BODIES = (
    ('a2bb60', 'extern "C" void __cdecl SaveKey(int, int);', '// @fnv 0x00a2cc10'),
    ('a2ae10', '// @fnv 0x00a2ae10', 'struct FUN_00a29a70 {'),
    ('a27430', 'struct Base_00a26eb0 {\n    void NiAnimationKey_LoadBinary(NiStream&);\n};\n'
     'struct FUN_00a27430_T', 'extern int DAT_011f3d20;'),
    ('a27040', 'struct TempArrayElement\n', 'extern MemoryManager g_memoryManager;'),
    ('a27450 a27b60', '// ApplyAnimToTarget: forwards two arguments', '// @fnv 0x00a27bd0'),
    ('a27c40 a281e0 a28260', 'struct DynamicMemoryAllocator {\n    void* Allocate(unsigned int auiSize);\n'
     '    void Free(void* apMem);\n};\n\nextern "C" DynamicMemoryAllocator DAT_011f6238;\n\nstruct Elem64 {',
     'typedef NiQuaternion* (NiQuaternion::*ReturningQuaternionSetter)'),
    ('a2a7b0 a2a8e0', 'struct CopyTail12 {', '// MemoryManager and NiPoint3 are declared above.'),
    ('a2af30', '// FNV candidate v2: AllocateBezierKeys', '    inline LocalVector3 LocalVector3::operator*'),
    ('a2b980 a2ba10 a2bb00', 'struct NiStreamImpl {', 'struct A2BBF0Quad {'),
    ('a2d470', 'struct FUN_00a2d470_Entry {', 'struct CloneableObj {'),
)


def position_io(text, path):
    if path == OWNER:
        for addresses, begin, end in BODIES:
            start = text.index(begin)
            old = text[start:text.index(end, start + len(begin))]
            check_functions(old, addresses)
            text = edit(text, old, '')
    if path == DATA:
        return text + '\n#include "fnv_win32_position_io.inl"\n'
    if path in (CRT, MANAGER):
        for slot in ((7, 8, 9) if path == CRT else (11,)):
            key, *names = SLOTS[slot]
            for op, old in zip(('Create', 'Save', 'Copy', 'Allocate'), names):
                linkage = 'extern "C" ' if slot == 9 else ''
                text = edit(text, f'{linkage}void __cdecl {old}();\n', '')
                lhs = f'FnvKeys::registry.functions[FnvKeys::{op}][{slot}] = reinterpret_cast<FnvKeys::Callback>'
                text = edit(text, lhs + f'(&{old});', lhs + f'(&FnvPositionIO::{op}<{key}>);')
        return '#include "fnv_win32_position_io.h"\n' + text
    return text
