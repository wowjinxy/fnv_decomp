"""Join the two PC insertAt overloads and their existing reserve/copy providers."""

from x64_hk_runtime_storage import CONSTRAINT
from x64_hk_union_find import GROUPS

RESERVE = 'src/staging/blk_00d00000_o2.cpp'
BACKWARD = 'src/havok/common/base/memory/util/hkmemutil.cpp'
HEADER = '#include "fnv_win32_hk_constraint_array.h"\n'


def port_constraint_array(s, path):
    def span(start, end, count, new=''):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a)
        assert s[a:b].count('// @fnv ') == count
        s = s[:a] + new + s[b:]

    if path == GROUPS:
        span('struct FUN_00d27f50_Obj {', '#include "fnv_win32_hk_union_find.inl"', 1)
        span('struct E48 { int a[12]; };', 'struct FUN_00d2acf0_base', 1,
             '#include "fnv_win32_hk_constraint_array.inl"\n\n')
    elif path == CONSTRAINT:
        span('struct __declspec(align(16)) ConstraintInternal\n', 'struct ConstraintPointer\n', 0)
    elif path == RESERVE:
        span('class Allocator\n', 'struct FUN_00d06c30_cls', 0)
        span('extern "C" void __cdecl hkSmallArrayUtil__reserve(',
             '    array->m_pData = newBuf;', 0, '''extern "C" void __cdecl hkSmallArrayUtil__reserve(void* raw, unsigned int numElem, unsigned int sizeElem)
{
    auto* array = static_cast<FUN_00d06c30_cls*>(raw);
    auto* newBuf = static_cast<char*>(hkMemoryRouter::getInstance().heap().blockAlloc(numElem * sizeElem));
    if (array->m_usElementCount)
        std::memmove(newBuf, array->m_pData, array->m_usElementCount * sizeElem);
    if (!(array->m_usCap & 0x8000))
        hkMemoryRouter::getInstance().heap().blockFree(array->m_pData, (array->m_usCap & 0x3fff) * sizeElem);
''')
        s = '#include <cstring>\n' + s
    elif path != BACKWARD:
        return s
    return HEADER + s
