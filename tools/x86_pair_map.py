"""Bind Win32 64-bit collision keys and counters to the same Havok map."""
from x86_doors import block, edit

INSERT = 'src/havok/common/base/container/array/hkarrayutil.cpp'
LOOKUP = 'src/staging/blk_00ca0000_o2.cpp'
MAP = 'src/havok/unplaced/hkmap.cpp'
PAIR = 'src/havok/physics/dynamics/collide/filter/pair/hkppaircollisionfilter.cpp'
HEADER = '#include "fnv_win32_pair_map.h"\n'


def pair_map(text, path):
    if path == PAIR:
        first = 'extern hkMemoryRouter* hkMemoryRouter_getInstance();'
        last = 'typedef float hkReal;'
        section = text[text.index(first):text.index(last)]
        if section.count('// @fnv ') != 15:
            raise ValueError('Recheck pair filter ownership before the solver code')
        return block(text, first, last, '#include "fnv_win32_pair_filter.inl"\n\n')
    if path == INSERT:
        text = edit(text, 'typedef unsigned __int64 CB1BC0Key;', HEADER)
        return block(text, 'struct CB1BC0Pair\n', '// Grows the table if needed', '')
    if path == LOOKUP:
        text = block(text, 'struct ProbeMap64\n', '// Searches the probe map', HEADER)
        text = block(text, 'int ProbeMap64::', '    if (m_iPairCount > 0)',
                     '''int CB1BC0Map::FindKey(CB1BC0Key key) const
{
    typedef MapOps<CB1BC0Key> OPS;
''')
    if path == MAP:
        text = block(text, 'struct FUN_00cb1e40_arg_t\n', '// @fnv 0x00cb2030', HEADER + '''
#include "hkMemoryAllocator.h"

// @fnv 0x00cb1e40
void CB1BC0Map::ClearAndDeallocate(hkMemoryAllocator& heap)
{
    ProcessEntries_00cb1e00();
    if (!(m_iCapacityFlags & 0x80000000u))
        heap.blockFree(m_kPrimitiveElement, (unsigned(m_iPairCount) + 1) * sizeof(CB1BC0Pair));
}

''')
        text = edit(text, 'CB1BC0Map::ResizeToFit(CB1BC0Allocator&', 'CB1BC0Map::ResizeToFit(hkMemoryAllocator&')
        text = block(text, 'struct hkMapPairCB1E\n', '// @fnv 0x00cb1e00', '')
        text = edit(text, 'hkMapCB1E::ProcessEntries_00cb1e00', 'CB1BC0Map::ProcessEntries_00cb1e00')
        text = edit(text, 'm_kPrimitiveElement[i].m_key = -1;', 'm_kPrimitiveElement[i].key = -1;')
        text = block(text, 'class FUN_00cb2000_cls\n', 'struct hkMapPairCB18\n', '''// @fnv 0x00cb2000
int CB1BC0Map::RemoveKey(CB1BC0Key key)
{
    int index = FindKey(key);
    if (index > m_iPairCount)
        return 1;
    RemoveAt(index);
    return 0;
}

''')
        text = block(text, 'struct MapCB1C\n', '// Looks up a key', '')
        text = block(text, 'hkUint64CB1C MapCB1C::', '    typedef MapOpsCB1C OPS;',
                     'CB1BC0Key CB1BC0Map::FindValueForKey(CB1BC0Key key, CB1BC0Key def) const\n{\n')
        text = block(text, 'class hkMapBaseU64\n', '// Invalidates the entry', '')
        text = block(text, 'void hkMapBaseU64::', '    unsigned i = aiIndex;',
                     'void CB1BC0Map::RemoveAt(unsigned aiIndex)\n{\n')
        text = block(text, 'struct Allocator_cb1e\n', '// Reallocates the pair array', '')
        text = block(text, 'void MapBase_cb1e::', '    if (aiNewCapacity <= 8)',
                     'void CB1BC0Map::ResizeStorage(hkMemoryAllocator& alloc, int aiNewCapacity)\n{\n')
        text = edit(text, 'MapPair_cb1e', 'CB1BC0Pair', 4)
        text = edit(text, 'alloc.AllocateMemoryBlock(', 'alloc.blockAlloc(')
        text = edit(text, 'alloc.ReleaseBlock(', 'alloc.blockFree(')
    return text
