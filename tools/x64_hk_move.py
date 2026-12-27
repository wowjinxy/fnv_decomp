"""Win32 D2CC70: preserve the direction split for overlapping array shifts."""
import re
from x64_hk_constraint_array import BACKWARD
from x64_hk_transformed import PROCESS

ALLOC = 'src/havok/common/base/memory/allocator/hkmemoryallocator.cpp'
STRING = 'src/staging/blk_00d60000_o2.cpp'
CONTINUOUS = 'src/havok/physics/dynamics/world/simulation/continuous/hkpcontinuoussimulation_ehsc_noehsc_variant.cpp'

# Calls at D5ED26, DBA2D3, D2FD86, D308E8, D5A47B, DDEB20, E5C3DB
# (two object variants), CD1DE4, CDE8E2 and E4AB03. Counts include
# the uninstantiated SolArrayOps helper in the second tree variant.
TREE = 'src/havok/physics/collide/agent/compoundagent/bvtree/hkpbvtreeagent_gs_ehsc_nogs_noehsc_variant'
CHAIN = 'src/havok/physics/utilities/constraint/chain/hkpconstraintchainutil'
SHIFTS = {
    'src/havok/common/base/memory/allocator/solver/hksolverallocator.cpp': 1,
    'src/havok/common/serialize/version/hkversionpatchmanager.cpp': 1,
    TREE + '.cpp': 1,
    TREE + '_rtm_variant.cpp': 2,
    'src/havok/physics/collide/shape/convex/convexvertices/hkpconvexverticesshape.cpp': 1,
    'src/havok/physics/collide/util/welding/hkpmeshweldingutility.cpp': 1,
    CHAIN + '.cpp': 1,
    CHAIN + '_gs_ehsc_nogs_noehsc_variant.cpp': 1,
    'src/staging/blk_00cc0000_o2.cpp': 2,
    'src/staging/blk_00e40000_o2.cpp': 1,
}


def port_move(s, path):
    def change(old, new='', count=1):
        nonlocal s
        if s.count(old) != count:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    def state_check(symbol, getter, check, arg):
        nonlocal s
        start = s.index(f'extern hkMemoryAllocator::MemoryState {symbol};')
        end = s.index('\n}', s.index(f'__forceinline bool {check}(int id)', start)) + 2
        old = s[start:end]
        if f'return {symbol};' not in old or f'{getter}()==hkMemoryAllocator::MEMORY_STATE_OUT_OF_MEMORY;' not in old.replace(' ', ''):
            raise ValueError(f'{path}: check memory-state test {check}')
        change(old)
        change(f'{check}({arg})', '::hkSimulationOutOfMemory()')

    if path == CONTINUOUS:
        state_check('g_eOutOfMemoryState', 'hkGetOutOfMemoryState', 'hkMemoryStateIsOutOfMemory', '0x1a')
        return s
    if path in SHIFTS:
        pattern = r'^(?:extern (?:"C" )?)?void (?:__cdecl )?hkMemUtil_memMove\( *void\*\w*[^,\n]*, *const void\*[^,\n]*, *(?:unsigned|int)[^;\n]*\);$'
        s, count = re.subn(pattern, '', s, flags=re.M)
        if count != SHIFTS[path]:
            raise ValueError(f'{path}: recheck {count} array shift declarations')
        if path.startswith(TREE):
            # The inner wrapper shifts two addresses within one mutable array.
            s, count = re.subn(r'(__forceinline void move\(void\* d, *)const void\* p,', r'\1void* p,', s)
            if count != 1:
                raise ValueError(f'{path}: recheck SolArrayOps::move')
        change('hkMemUtil_memMove(', '::hkMemUtil_memMove(', SHIFTS[path])
    elif path == BACKWARD:
        change('void __cdecl hkMemUtil_memCpy_00d2caa0(void*, void*, unsigned int);')
        change('namespace fnv_00d2caa0 {\nvoid* __cdecl _memmove(void* dst, const void* src, unsigned int count);', '#include <cstring>')
        change('_memmove(dst, src, size);\n}\n}  // namespace fnv_00d2caa0', 'std::memmove(dst, src, size);\n}')
    elif path == ALLOC:
        change('void hkMemUtil_memCpy_00d2caa0(void* dest, void* src, unsigned int count);')
    elif path == STRING:
        change('void __cdecl hkMemUtil_memCpy_00d2caa0(void* pvDst, void* pvSrc, unsigned int uiNumBytes);')
        change('void __cdecl hkMemUtil_memCpy_00d2caa0(void* value1, unsigned int value2, unsigned int value3);')
        change('hkMemUtil_memCpy_00d2caa0(self->m_string.m_data + oldCount, aData, param3);',
               'hkMemUtil_memCpy_00d2caa0(self->m_string.m_data + oldCount, reinterpret_cast<void*>(aData), param3);')
    elif path == PROCESS:
        change('void __cdecl CopyByteRange(void* dst, const void* src, int Y6);')
        change('void __cdecl CopyByteRange(void* dst, const void* src, int nbytes);')
        change('MemoryUtilities::CopyByteRange(m_data + index + numtoinsert, m_data + index, numtomove * sizeof(T));',
               '::hkMemUtil_memMove(m_data + index + numtoinsert, m_data + index, numtomove * sizeof(T));', 2)
        state_check('g_eOutOfMemoryState', 'hkGetOutOfMemoryState', 'hkMemoryStateIsOutOfMemory', '18')
        state_check('Q140', 'Q118', 'Q93', '18')
        s = '#include "fnv_win32_hk_memory_state.h"\n' + s
    else:
        return s
    return '#include "fnv_win32_hk_move.h"\n' + s
