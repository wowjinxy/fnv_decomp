"""Win32 per-type report and the shared E10760 pointer sorter."""
from x64_hk_indent import VARIANTS

BORDER = 'src/havok/physics/dynamics/world/broadphaseborder/hkpbroadphaseborder.cpp'
COMPARE = 'src/staging/blk_00e00000_o2.cpp'


def port_by_type(s, path):
    def cut(start, marker, address, replacement=''):
        nonlocal s
        i = s.index(start)
        j = s.index('\n}', s.index(marker, i)) + 2
        old = s[i:j]
        if old.count('// @fnv ') != int(bool(address)) or (address and '// @fnv 0x00'+address not in old):
            raise ValueError(f'{path}: recheck {start}')
        s = s[:i] + replacement + s[j:]

    if path == BORDER:
        cut('template <typename T> inline void S_00e10760_swap', '// @fnv 0x00e10760', 'e10760',
            '#include "fnv_win32_hk_sort.h"')
        i = s.index('void __cdecl hkAlgorithm_quickSortRecursive_')
        j = s.index(';', i) + 1
        sort = s[i:j].split('(')[0].split()[-1]
        assert 'D0B630Entity**' in s[i:j] and s.count(sort) == 2
        s = (s[:i] + s[j:]).replace(sort+'(m_deferred,', 'fnvHkSortPointers(m_deferred,')
        cut('// @fnv 0x00d0b5d0', 'int __cdecl CompareByOffsetD4(', 'd0b5d0',
            '''// @fnv 0x00d0b5d0
int __cdecl CompareByOffsetD4(const void* a, const void* b)
{
    unsigned left, right;
    std::memcpy(&left, static_cast<const char*>(a) + 0xd4, sizeof(left));
    std::memcpy(&right, static_cast<const char*>(b) + 0xd4, sizeof(right));
    return left < right;
}''')
        return '#include <cstring>\n' + s
    if path == COMPARE:
        cut('struct FUN_00e10740_a\n', 'int __cdecl hkCompareInfosBySize(', 'e10740',
            '''// @fnv 0x00e10740
int __cdecl FnvHkStats::lessBySize(const ByType* a, const ByType* b)
{
    return a->total.values[1] < b->total.values[1];
}''')
        return '#include "fnv_win32_hk_by_type.h"\n' + s
    if path not in VARIANTS:
        return s
    cut('struct S_00e0bfe0_Item\n', '// @fnv 0x00e0bfe0', 'e0bfe0')
    # Three versions include an addressless driver with synthetic
    # volatile inputs. E10396/E10507 below are the actual PC callers.
    cut('struct ReportFlag\n', 'void reportCaller()', 'e0fc50')
    cut('struct FUN_00e0d000Total :', '// @fnv 0x00e0f880', 'e0f880')
    i = s.index('struct FUN_00e0d000Array\n')
    j = s.index('struct FUN_00e0d000\n', i)
    assert 'AllocatePair' in s[i:j] and '// @fnv' not in s[i:j]
    s = s[:i] + s[j:]
    if path == VARIANTS[-1]:
        return s
    start, end = 'namespace fnv_00e10930 {', '}  // namespace fnv_00e10930'
    i = s.index(start)
    j = s.index(end, i) + len(end)
    assert s[i:j].count('// @fnv ') == 1 and '// @fnv 0x00e10930' in s[i:j]
    s = s[:i] + s[j:]
    cut('struct TypeMap\n', 'void printStatisticsByType(void* outstream', '')
    for root in ('arr.m_data[0]', '&sum2'):
        old = f'printStatisticsByType(stream, {root}, 0.01f);'
        assert s.count(old) == 1
        s = s.replace(old, f'FnvHkStats::printByType(static_cast<hkOstream*>(stream), {root}, 0.01f);')
    include = 'fnv_win32_hk_by_type.inl' if path == VARIANTS[0] else 'fnv_win32_hk_by_type.h'
    return f'#include "{include}"\n' + s
