"""Win32 hkFreeList and the embedded class table in hkFreeListAllocator."""
from x64_hk_tracer import FREELIST, FREE_ALLOC

HEADER = 'include/hkFreeListAllocator.h'
STAGE = 'src/staging/blk_00dc0000_o2.cpp'
LARGE = FREELIST.replace('hkfreelist.cpp', 'hklargeblockallocator.cpp')


def port_free_lists(source, path):
    def change(old, new='', count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} occurrences of {old!r}, found {source.count(old)}')
        source = source.replace(old, new)

    def cut(start, end, new=''):
        pos = source.index(start)
        change(source[pos:source.index(end, pos)], new)

    if path == HEADER:
        cut('class hkFreeListW;', 'class HkFLA_Stats;')
        cut('typedef void (__cdecl* hkMemoryWalkCallback)', '// pdb: class hkFreeListAllocator,',
            '#include "fnv_win32_hk_freelist.h"\n')
        cut('    struct FreeList\n', '    virtual ~hkFreeListAllocator();')
        change('    void _deleteFreeList(FreeList* freeList);\n')
        cut('    FreeList* _newFreeList(', '    union\n')
        cut('    union\n    {\n        hkFreeListW* m_pFreeBlockLists', '    union { int unkA94;',
            '    FnvHkFreeLists pools;\n')
        # CD0A60 places the next object at AB8h. The Xbox-only A9Ch
        # field overlaps its vptr; D5FEB0 uses the cursor at A98h.
        change('size 0xaa0, bases:', 'size 0xa9c (PC), bases:')
        cut('    int m_incrementalFreeListIndex;', '};')
        return source + '''
static_assert(sizeof(hkFreeListAllocator) == 0xa9c && offsetof(hkFreeListAllocator, m_cs) == 4 &&
              offsetof(hkFreeListAllocator, m_server) == 0x28 && offsetof(hkFreeListAllocator, m_e8) == 0xe8 &&
              offsetof(hkFreeListAllocator, pools) == 0xec && offsetof(hkFreeListAllocator, m_a94) == 0xa94 &&
              offsetof(hkFreeListAllocator, m_iCur) == 0xa98);
'''
    if path == STAGE:
        cut('// Constructor for the object handled by FUN_00dd7110.', 'struct FUN_00dd8bc0_Node')
    elif path == LARGE:
        cut('struct FUN_00dd74b0_cls\n', '// @fnv 0x00dd8a80')
    elif path == FREELIST:
        cut('// include/hkFreeList.h is absent.', '// @fnv 0x00dd7280',
            '#include "fnv_win32_hk_freelist.inl"\n')
        cut('struct FreeListStatistics\n', '// Fills the statistics record')
    elif path == FREE_ALLOC:
        cut('// Calls FUN_00dd7200 on p,', 'struct FUN_00d5f910_elem')
        change(source[source.index('extern "C" void __debugbreak();'):])
        cut('struct Sub4\n', 'struct Sub28\n',
            'extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void*, unsigned long);\n')
        change('reinterpret_cast<Sub4*>(&m_cs)->hkCriticalSection_ctor(0xfa0);',
               'InitializeCriticalSectionAndSpinCount(&m_cs, 0xfa0);')
        cut('    FreeList* pItems = m_lastFreeList;', '    return this;', '''    pools.reset();
    m_a98 = m_1c = m_20 = 0;
    hkFreeListAllocator::setMemorySoftLimit(0x7fffffff);
    pools.populate(reinterpret_cast<hkFreeListAllocatorServer*>(m_server));
''')
        change('FreeList* end = m_lastFreeList + 41;', 'hkFreeList* end = pools.storage + 41;')
        change('m_tab[', 'pools.table[', 3)

        # D5FEB0 and D5FBB0 use the same Win32 lock imports as D5FAC0.
        cut('extern void(__stdcall* DAT_00fdf05c)', '// @fnv 0x00d5feb0')
        cut('extern void(__stdcall* DAT_00fdf05c)', '// @fnv 0x00d5fbb0')
        change('DAT_00fdf05c(', 'EnterCriticalSection(', 2)
        change('DAT_00fdf100(', 'LeaveCriticalSection(', 2)
        change('d5f::Block* b = reinterpret_cast<d5f::Block*>(m_apBlocks[iIndex]);',
               'auto* b = pools.lists[iIndex];')
        change('b->incrementalFindGarbage(numBlocks, &got).m_kPointB', 'b->incrementalFindGarbage(numBlocks, got)')
        change('b->m_28', 'b->m_numFreeElements', 2)
        change('b->m_iWordAt04', 'b->m_elementSize')
        change('iIndex >= m_iArrayLength', 'iIndex >= pools.count')
        change('MemoryPoolW* pkPool = reinterpret_cast<MemoryPoolW*>(m_apkPools[i]);',
               'auto* pkPool = pools.lists[i];')
        change('pkPool->m_iBlockCount', 'pkPool->m_numFreeElements', 2)
        change('pkPool->m_uiFreeCount', 'pkPool->m_blockSize', 2)
        change('pkPool->m_iBlockSize', 'pkPool->m_elementSize')
        change('m_iPoolCount', 'pools.count')

        cut('struct SizeClassPool\n', 'void __cdecl hkSetOutOfMemoryState')
        change('SizeClassPool* pool = m_ec[', 'auto* pool = pools.table[')
        change('void* node = pool->m_00;', 'auto* node = pool->m_free;')
        change('node = *(void**)node;', 'node = node->m_next;')
        for old, new in [('00', 'free'), ('04', 'elementSize'), ('20', 'top'),
                         ('24', 'blockEnd'), ('28', 'numFreeElements')]:
            change('pool->m_' + old, 'pool->m_' + new, source.count('pool->m_' + old))
        cut('// One unused element of a size class.', '// Allocator used for requests')
        change('hkPoolBucket* b = this->m_class[', 'auto* b = pools.table[')
        change('hkPoolNode* node = b->freeHead;', 'auto* node = b->m_free;')
        change('b->freeHead = node->next;', 'b->m_free = node->m_next;')
        for old, new in [('count', 'm_numFreeElements'), ('elemSize', 'm_elementSize'),
                         ('bumpEnd', 'm_blockEnd'), ('bump', 'm_top')]:
            change('b->' + old, 'b->' + new, source.count('b->' + old))

        cut('struct hkFreeListBlock\n', 'struct hkMemoryAllocatorW\n', 'using hkFreeListBlock = hkFreeList::Block;\n')
        change('m_pFreeLists', 'pools.lists', 4)
        change('m_iFreeListCount', 'pools.count', 7)
        change('hkFreeListW*', 'hkFreeList*', 4)
        change('_deleteFreeList(reinterpret_cast<FreeList*>(entry));', 'pools.release(entry);')
        cut('struct ItemObj\n', '// Locks m_cs, sets *p')
        change('unsigned char ok;\n        reinterpret_cast<ItemObj*>(m_apBlocks[i])->FUN_00dd7140_q(&ok);',
               'bool ok;\n        pools.lists[i]->ValidateFreeList(&ok);')
        cut('struct FUN_00d5fac0_item\n', 'struct FUN_00d5fac0_sub\n')
        change('FUN_00d5fac0_item* p = reinterpret_cast<FUN_00d5fac0_item*>(m_apBlocks[i]);',
               'auto* p = pools.lists[i];')
        change('p->m_28', 'p->m_numFreeElements', 2)
        change('p->m_04', 'p->m_elementSize')
        change('p->m_10', 'p->m_freeBlocks')
        change('m_uiItemCount', 'pools.count', 3)
        cut('struct HkFLA_Elem\n', 'struct HkFLA_Poly\n')
        change('HkFLA_Elem* e = reinterpret_cast<HkFLA_Elem*>(m_pElems[i]);', 'auto* e = pools.lists[i];')
        change('HkFLA_Out s = {0, 0, 0, 0, 0, 0};', 'FreeListStatistics s{};')
        change('e->f00 != 0 || e->f20 < e->f24', 'e->m_free || e->m_top < e->m_blockEnd')
        change('uiValue = e->f04;', 'uiValue = e->m_elementSize;')
        change('totalArea += s.f0c;', 'totalArea += s.m_iStart;')
        change('totalSize += s.f04;', 'totalSize += s.m_iSpan;')
        change('stTotals.f00 += s.f00;', 'stTotals.f00 += s.m_iTotal;')
    return source
