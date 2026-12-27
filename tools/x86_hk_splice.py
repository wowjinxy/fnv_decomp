"""Native Win32 Havok array insert/replace call chains."""
from x64_hk_binding import SKELETON
from x86_doors import block, edit

INSERT = 'src/havok/common/base/memory/system/freelist/hkfreelistmemorysystem.cpp'
SPLICE = 'src/staging/blk_00cc0000_o2.cpp'
DEBUGGER = 'src/havok/common/visualize/hkvisualdebugger.cpp'
ASSEMBLER = 'src/havok/physics/internal/collide/mopp/builder/assembler/hkpmoppdefaultassembler.cpp'
HEADER = '#include "fnv_win32_hk_splice.h"\n'


def replace_functions(s, first, after, addresses, new):
    start = s.index(first)
    section = s[start:s.index(after, start)]
    if [l for l in section.splitlines() if l.startswith('// @fnv ')] != [
            '// @fnv 0x00' + addr for addr in addresses.split()]:
        raise ValueError(first)
    return block(s, first, after, new)


def port_splice(s, path):
    if path == INSERT:
        return replace_functions(s, 'struct CallTarget_00cd1d80\n', 'struct SpawnedSub\n',
                                 'cd1e20', HEADER + '// @fnv 0x00cd1e20\n'
                                 'template struct HkSpliceArray<int>;\n')
    if path == SPLICE:
        s = replace_functions(s, 'struct FNVArray {', '// FUN_00cd3b00',
                              'cd1d80', '// CD1D80 is instantiated with CD1E20.\n')
        s = replace_functions(s, 'namespace fnv_00cde880 {', 'struct FUN_00cdea80_cls {',
                              'cde880 cde920 cde940', HEADER + '''
// CDE880 and CDE920: short elements, same stack cleanup as CD1D80/CD1E20.
template struct HkSpliceArray<short>;
// @fnv 0x00cde940
void ScanObj::insertOne(hkMemoryAllocator& heap, int pos, const short* value)
{
    insertRange(heap, pos, value, 1);
}
''')
        s = edit(s, 'hkArrayUtil__reserve(&alloc, this, newSize, sizeof(T));',
                 'hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));')
        s = edit(s, 'hkArrayUtil__reserve(&alloc, this, n, sizeof(T));',
                 'hkArrayUtil::_reserve(alloc, this, n, sizeof(T));')
        # The two CCE600 arrays both grow on the heap. Release through
        # bufFree, not blockFree, at CCE7DA and CCE80F.
        s = block(s, 'namespace CE6Memory {', 'struct CE6Array {', '')
        s = edit(s, 'CE6Memory::hkMemoryRouter_getInstance()->heap()',
                 'hkMemoryRouter::getInstance().heap()', 2)
        s = edit(s, 'void clear(S_00cc4b90_Alloc& alloc)', 'void clear(hkMemoryAllocator& alloc)')
        s = edit(s, 'reinterpret_cast<CE6Heap&>(alloc).Free(', 'alloc.bufFree(')
        s = edit(s, 'void reserve(S_00cc4b90_Alloc& heap,int n)', 'void reserve(hkMemoryAllocator& heap,int n)')
        return edit(s, 'CE6Memory::hkArrayUtil__reserve(&heap,this,', 'hkArrayUtil::_reserve(heap,this,')
    if path == SKELETON:
        s = block(s, 'struct HolderRec\n', '// @fnv 0x00cde3d0', HEADER +
                  'static_assert(offsetof(hkaSkeleton, m_parentIndices) == 0x0c);\n')
        s = block(s, '    short s = asStart;\n    int idx = (unsigned short)s;', '    return pabResult;', '''
    short current = asStart;
    while (current > 0 && current != asLimit)
    {
        obj->insertOne(hkMemoryRouter::getInstance().heap(), 0, &current);
        current = rec->m_parentIndices.m_data[current];
    }
    // CDE435 pushes the same stack slot last written in the loop.
    obj->insertOne(hkMemoryRouter::getInstance().heap(), 0, &current);
    *pabResult = current >= 0;
''')
        # CDFD7F also used HolderRec; heap +4 allocates the 0x30-byte atom.
        s = block(s, 'struct Allocator\n', 'struct Property\n', '')
        return block(s, '        AllocationService* service =', '\n    }',
                     '        return hkMemoryRouter::getInstance().heap().blockAlloc(bytes);')
    if path == DEBUGGER:
        s = edit(s, '    int m_i38;\n    int m_i3C;', '    const int* entries;\n    int size;')
        s = block(s, 'class SinkCD17\n', 'class FUN_00cd1710_C\n', HEADER +
                  'class SinkCD17 : public HkSpliceArray<int> {};\n'
                  'static_assert(offsetof(ItemCD17, entries) == 0x38 && offsetof(ItemCD17, size) == 0x3c);\n')
        s = block(s, '// For each entry with inventory data,', '// @fnv 0x00cd1710', '')
        return block(s, '            int iB = pItem->m_i3C;', '\n        }',
                     '            process->insertRange(hkMemoryRouter::getInstance().heap(), process->count,\n'
                     '                                 pItem->entries, pItem->size);')
    if path == ASSEMBLER:
        s = block(s, 'struct P154Array\n', '    void append(const int& v)', '''
struct P154Array : HkSpliceArray<int>
{
    P154Array() : HkSpliceArray<int>{nullptr, 0, 0x80000000u} {}
''')
        s = edit(s, '        Search(a, pos, src, n);', '        insertRange(*a, pos, src, n);')
        a, b = s.index('struct P154Array :'), s.index('struct P154Cost\n')
        arrays = edit(s[a:b], 'hkMemoryRouter_getInstance();', '&hkMemoryRouter::getInstance();', 4)
        return HEADER + s[:a] + arrays + s[b:]
    return s
