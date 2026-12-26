"""PC contact atom allocation, resizing and record-copy boundaries."""
from x64_hk_entry import CONTACT

DYNAMICS = 'src/havok/physics/dynamics/'
ATOM = DYNAMICS + 'constraint/atom/hkpconstraintatomutil.cpp'
DATA = DYNAMICS + 'constraint/contact/hkpsimplecontactconstraintdata.cpp'
MANAGER = DYNAMICS + 'collide/hkpsimpleconstraintcontactmgr.cpp'
COPY = 'src/staging/blk_00d80000_od_o2_nood_variant.cpp'
HEADER = '#include "fnv_win32_hk_atom.h"\n'


def port_contact_atom(s, path):
    def span(start, end, replacement='', count=0):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a)
        assert s[a:b].count('// @fnv ') == count, (path, start)
        s = s[:a] + replacement + s[b:]

    if path == ATOM:
        assert s.count('// @fnv ') == 3 and 'return size;' in s
        bucket = s[s.index('// @fnv 0x00d92440'):s.index('struct MyAlloc')]
        return ('#include "fnv_win32_hk_atom.inl"\n' +
                bucket[:bucket.index('\n}') + 2].replace('BucketSize(int size)', 'BucketSize(int size) throw()') + '\n')
    if path == COPY:
        closing = '}  // namespace fnv_00d925b0'
        span('namespace fnv_00d925b0 {', closing, '#include "fnv_win32_hk_atom_copy.inl"\n', 1)
        return s.replace(closing, '')
    if path == MANAGER:
        span('hkpSimpleContactConstraintAtom* __cdecl ShrinkBlockIfSparse(', ';\n', HEADER)
        s = s.replace('int __cdecl RoundUpToBucketSize(int iType) throw();', '')
        s = s.replace('void __cdecl ResizeAudioStream(void* mem, void* array, int sizeElem);', '')
        return s.replace('fnv_00cfd9f0::ResizeAudioStream(&kAlloc, this, sizeof(T));',
                         'hkArrayUtil::_reserveMore(kAlloc, this, sizeof(T));')
    if path == DATA:
        span('struct S_00d92690_Alloc\n', '// @fnv 0x00d92690',
             HEADER + '#include "hkMemoryRouter.h"\n#include "hkMemoryAllocator.h"\n#include "hkArray.h"\n')
        s = s.replace('bool* atomReallocated)', 'hkBool* atomReallocated)')
        s = s.replace('hkMemoryRouter_getInstance()->GetAllocator()->Free(',
                      'hkMemoryRouter::getInstance().heap().blockFree(')
        span('struct S_00d92fd0_Alloc :', 'struct S_00d92fd0_Arr\n')
        # D92FD0 and D93140 call C90940 with different element widths.
        s = s.replace('S_00d92690_Mgr* pMgr = hkMemoryRouter_getInstance();',
                      'auto& heap = hkMemoryRouter::getInstance().heap();')
        s = s.replace('ResizeAudioStream(pMgr->GetAllocator(), &arr, 4);', 'hkArrayUtil::_reserveMore(heap, &arr, 4);')
        s = s.replace('S_00d92690_Mgr* mgr = hkMemoryRouter_getInstance();',
                      'auto& heap = hkMemoryRouter::getInstance().heap();')
        s = s.replace('ResizeAudioStream(mgr->unk10, this, 1);', 'hkArrayUtil::_reserveMore(heap, this, 1);')
        s = s.replace('S_00d92fd0_Alloc* pAlloc = (S_00d92fd0_Alloc*)hkMemoryRouter_getInstance()->GetAllocator();',
                      'auto& heap = hkMemoryRouter::getInstance().heap();')
        s = s.replace('pAlloc->Free2(arr.data,', 'heap.bufFree(arr.data,')
        return '\n'.join(line for line in s.split('\n') if not line.startswith('void __cdecl ResizeAudioStream('))
    if path != CONTACT + 'hkpsavecontactpointsutil.cpp':
        return s

    span('extern "C" NodeG* hkpSimpleContactConstraintAtomUtil_allocateAtom(', ';\n')
    span('struct Big30\n', 'struct NodeF\n')
    span('struct NodeG\n', '    void addToConstraintInfo(CountInfoDce& infoOut) const',
         HEADER + 'static void addToConstraintInfo(const hkpSimpleContactConstraintAtom& atom, CountInfoDce& infoOut)')
    s = s.replace('    void addToConstraintInfo(CountInfoDce& infoOut) const', '')
    span('    DataEntryDce* entries()', 'struct S00dce180_Instance\n')
    s = s.replace('int size = m_04;', 'int size = atom.m_numContactPoints;')
    s = s.replace('c->m_3c->addToConstraintInfo(', 'addToConstraintInfo(*c->m_3c, ')
    s = s.replace('NodeG*', 'hkpSimpleContactConstraintAtom*')
    s = s.replace('pNodeG->m_02', 'pNodeG->m_sizeOfAllAtoms')
    s = s.replace('c->m_3c->m_02', 'c->m_3c->m_sizeOfAllAtoms')
    s = s.replace('c->m_3c->m_04', 'c->m_3c->m_numContactPoints')
    s = s.replace('static_assert(sizeof(Big30) == 32 && offsetof(NodeG, m_block) == 16);', '')
    s = s.replace('c->m_3c->m_block', 'c->m_3c->m_info').replace('sizeof(Big30)', '32')
    for target in ('kIter', 'pObj'):
        s = s.replace(target + '->m_0a', target + '->m_contactPointPropertiesStriding')
        s = s.replace(target + '->entries()', 'reinterpret_cast<DataEntryDce*>(FnvContactAtom::properties(' + target + '))')
    s = s.replace('extern "C" int RoundUpToBucketSize(int w);', '')
    return s.replace('extern "C" void hkString_memCpy(void*, const void*, int);',
                     'void* __cdecl hkString_memCpy(void*, const void*, unsigned int);')
