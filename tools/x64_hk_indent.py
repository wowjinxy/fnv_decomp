"""Connect E0EF06 to the actual E108B0 debug-buffer constructor on Win32."""
from x64_hk_grow_ptrs import MONITOR

ARRAY = 'src/havok/common/base/container/array/hkarrayutil.cpp'
VARIANTS = (MONITOR+'.cpp', MONITOR+'_ehsc_noehsc_full_variant.cpp', MONITOR+'_ehsc_noehsc_variant.cpp')
HEADER = '#include "fnv_win32_hk_monitor_indent.h"\n'


def port_indent(s, path):
    if path == ARRAY:
        start = s.index('struct FUN_00e108b0_cls\n')
        end = s.index('\n}', s.index('FUN_00e108b0_cls::InitializeStringBuffer()', start)) + 2
        if 'hkArrayUtil__reserve(alloc, this, newCap, 1);' not in s[start:end] or 'm_len++;' not in s[start:end]:
            raise ValueError('recheck E108B0')
        return HEADER + s[:start] + '''// @fnv 0x00e108b0
FUN_00e108b0::FUN_00e108b0() : data(nullptr), size(0), capacity(int(0x80000000u))
{
    hkArrayUtil::_reserve(hkMemoryRouter::getInstance().debug(), this, 64, 1);
    append(0);
}''' + s[end:]
    if path not in VARIANTS:
        return s
    start = s.index('struct FUN_00e108b0\n')
    end = s.index('\n};', start) + 3
    if 'void append(char c)' not in s[start:end] or 'capacity & 0x3fffffff' not in s[start:end]:
        raise ValueError(f'{path}: recheck monitor layout')
    s = s[:start] + s[end:]
    # Early exit and normal exhaustion converge on E0F2B0. Retain the
    # explicit release, including the borrowed-buffer bit and masked size.
    start = s.index('    FUN_00e108b0 indent;')
    decl = s.rindex('\n', 0, start - 1) + 1
    early = s.index('                    cleanupAllocator = ', start)
    jump = s.index('                    goto cleanup;', early)
    final = s.index('    cleanupAllocator = ', jump)
    end = s.index('\n}', final)
    if ('* cleanupAllocator;' not in s[decl:start] or 'indent.size = 0;' not in s[early:jump] or
            'cleanup:\n' not in s[final:end] or 'indent.capacity & 0x3fffffff' not in s[final:end]):
        raise ValueError(f'{path}: recheck statistics cleanup')
    body = s[start:early] + s[jump:final]
    if body.count('hkOstream_printf(os,') != 10:
        raise ValueError(f'{path}: recheck CC0410 statistics output')
    body = body.replace('hkOstream_printf(os,', '::hkOstream_printf(static_cast<hkOstream*>(os),')
    return HEADER + s[:decl] + body + 'cleanup:\n    indent.clearAndFree();' + s[end:]
