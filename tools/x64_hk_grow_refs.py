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
