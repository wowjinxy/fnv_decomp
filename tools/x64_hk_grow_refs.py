"""Win32 C90940 calls with a real hkMemoryAllocator reference and a 12-byte array."""
import re

GROWTH = {
    'src/havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimationctor_gs_ehsc_nogs_noehsc_variant.cpp':
        ('alloc', 'Se31d50_ArrayBase<T>', 'T', 4),
    'src/havok/common/serialize/tagfile/binary/hkbinarytagfilewriter.cpp':
        ('heap', 'ScanReferences', 'ScanRecord', 24),
    'src/havok/common/visualize/process/hkinspectprocess_ehsc_noehsc_variant.cpp':
        ('heap', 'hkArrayBase<T>', 'T', 8),
    'src/havok/physics/utilities/constraint/chain/hkpconstraintchainutil_gs_ehsc_nogs_noehsc_variant.cpp':
        ('alloc', 'S5ba30_ArrayOps<T>', 'T', 4),
}


def port_grow_refs(s, path):
    if path == 'src/havok/common/serialize/version/hkversionpatchmanager.cpp':
        return patch_growth(s)
    if path not in GROWTH:
        return s
    allocator, array, elem, stride = GROWTH[path]
    # DBF52C deliberately keeps the temporary allocator; the others pass the heap.
    decl = r'^void (?:__cdecl )?ResizeAudioStream\(hkMemoryAllocator&(?: mem)?, void\*(?: array)?, int(?: sizeElem)?\);$'
    s, n = re.subn(decl, '', s, flags=re.M)
    call = f'ResizeAudioStream({allocator}, this, sizeof({elem}));'
    if n != 1 or s.count(call) != 1:
        raise ValueError(f'{path}: recheck allocator and array growth')
    size = 'size' if elem == 'ScanRecord' else 'm_iElementCount'
    capacity = 'capacity' if elem == 'ScanRecord' else 'm_iCapacityState'
    s = s.replace(call, f'''{{
            static_assert(sizeof({array})==12 && offsetof({array}, {size})==4 &&
                          offsetof({array}, {capacity})==8 && sizeof({elem})=={stride});
            ::hkArrayUtil::_reserveMore({allocator}, this, sizeof({elem}));
        }}''')
    return s if 'include/hkArray.h"' in s else '#include "hkArray.h"\n' + s


def patch_growth(s):
    # DBE710 owns additional free-list state after its array prefix.
    # The other five views also pass just the data/count/capacity header.
    calls = (
        ('reinterpret_cast<hkMemoryAllocator*>(r->m_heap), this, 8',
         '*reinterpret_cast<hkMemoryAllocator*>(r->m_heap), this, 8',
         'S_00dbe710', 'm_iElementCount', 'm_iCapacityState', 'm_data', 8),
        ('&alloc, this, sizeof(int)', 'alloc, this, sizeof(int)',
         'hkArrayBase<int>', 'm_iElementCount', 'm_iCapacityState', 'm_data', 4),
        ('(hkMemoryAllocator*)&oAppendAlloc, patchInfosOut, 4', 'oAppendAlloc, patchInfosOut, 4',
         'VecP', 'm_iArrayLength', 'm_iCapacity', 'm_pData', 4),
        ('pHolder->m_heap, this, sizeof(SortedEntry)',
         '*reinterpret_cast<hkMemoryAllocator*>(pHolder->m_heap), this, sizeof(SortedEntry)',
         'FUN_00dba4d0_cls', 'm_iArrayLength', 'm_uCapBits', 'm_pData', 16),
        ('reinterpret_cast<hkMemoryAllocator*>(pHolder->m_heap), pList, 4',
         '*reinterpret_cast<hkMemoryAllocator*>(pHolder->m_heap), pList, 4',
         'FUN_00db7ef0_list', 'm_uiItemCount', 'm_capFlags', 'm_data', 4),
        ('holder->m_heap, v, 4', '*reinterpret_cast<hkMemoryAllocator*>(holder->m_heap), v, 4',
         'ItemVec', 'm_uiItemCount', 'm_cap', 'm_data', 4),
    )
    s, count = re.subn(r'^(?:extern "C" |__declspec\(nothrow\) )?void (?:__cdecl )?ResizeAudioStream\([^;\n]+\);$',
                       '', s, flags=re.M)
    if count != len(calls):
        raise ValueError('recheck version patch growth declarations')
    for old, new, view, size, capacity, data, stride in calls:
        call = f'ResizeAudioStream({old});'
        if s.count(call) != 1:
            raise ValueError(call)
        s = s.replace(call, f'''{{
            static_assert(offsetof({view}, {data})==0 && sizeof(*{view}::{data})=={stride});
            static_assert(offsetof({view}, {size})==4 && offsetof({view}, {capacity})==8);
            ::hkArrayUtil::_reserveMore({new});
        }}''')
    return s
