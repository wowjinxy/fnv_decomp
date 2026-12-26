"""Win32 D2CC70: preserve the direction split for overlapping array shifts."""
from x64_hk_constraint_array import BACKWARD
from x64_hk_transformed import PROCESS

ALLOC = 'src/havok/common/base/memory/allocator/hkmemoryallocator.cpp'
STRING = 'src/staging/blk_00d60000_o2.cpp'
CONTINUOUS = 'src/havok/physics/dynamics/world/simulation/continuous/hkpcontinuoussimulation_ehsc_noehsc_variant.cpp'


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
    if path == BACKWARD:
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
