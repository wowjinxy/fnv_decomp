"""Restore the PC free-list allocator interface and its two owning layouts."""
import re

from x64_hk_free_lists import HEADER, FREE_ALLOC, FREELIST

SYSTEM = 'src/havok/common/base/memory/system/freelist/hkfreelistmemorysystem.cpp'
TEARDOWN = SYSTEM[:-4] + '_ehsc_noehsc_variant.cpp'
STATE = 'src/havok/common/base/debugutil/memoryexceptiontestingutil/hkmemoryexceptiontestingutil.cpp'

# Number of data and function declarations in the verified units, including
# alternate compiler units that carry the declarations without any calls.
STATE_UNITS = {
    'hkfreelistallocator.cpp': (0, 1),
    'hkpbvtreeagent_gs_ehsc_nogs_noehsc_variant.cpp': (0, 1),
    'hkpbvtreeagent_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': (0, 1),
    'hkpagentnnmachine_rtm_variant.cpp': (1, 0),
    'hkpcontinuoussimulation.cpp': (3, 0),
    'hkpcontinuoussimulation_ehsc_noehsc_variant.cpp': (2, 0),
    'hkpcontinuoussimulation_rtm_variant.cpp': (3, 0),
    'hkpsimulation.cpp': (4, 1),
    'hkpcpuagentsectorjob.cpp': (1, 0),
    'hkpmultithreadedsimulation.cpp': (1, 0),
    'hkpmultithreadedsimulation_rtm_variant.cpp': (1, 0),
    'hkpworldmemoryutil.cpp': (1, 1),
}


def memory_state(source, path):
    header = '#include "fnv_win32_hk_memory_state.h"\n'
    if path == STATE:
        if source.count('extern int DAT_01269200;') != 1:
            raise ValueError(path)
        source = source.replace('extern int DAT_01269200;', 'int hkOutOfMemoryState = 0;')
    else:
        expected = STATE_UNITS.get(path.rsplit('/', 1)[-1])
        if not expected or not path.startswith('src/havok/'):
            return source
        source, data = re.subn(r'(?m)^ *extern (?:"C" )?(?:unsigned int|int|DWORD) DAT_01269200;\n', '', source)
        source, methods = re.subn(r'(?m)^(?:extern (?:"C" )?)?void __cdecl hkSetOutOfMemoryState\(int(?: value)?\);\n', '', source)
        if expected != (data, methods):
            raise ValueError(f'{path}: check memory-state declarations')
    return header + source.replace('DAT_01269200', 'hkOutOfMemoryState')


def port_free_owner(source, path):
    def change(old, new='', count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} occurrences of {old!r}')
        source = source.replace(old, new)

    def cut(start, end, new=''):
        pos = source.index(start)
        change(source[pos:source.index(end, pos)], new)

    if path in (SYSTEM, TEARDOWN):
        cut('struct FUN_00cd06c0_t\n', 'extern int DAT_010cacd0;')
        change('extern "C" unsigned int DAT_012686cc;', '#include "fnv_win32_hk_frame.h"')
        cut('struct S_00cd0a60_sub0b00\n', 'struct S_00cd0a60_sub0b0c\n')
        change('S_00cd0a60_sub0b00 m0b00;', 'FnvHkFreeListFrame m0b00;')
        change('    int unk04;\n    S_00cd0a60_sub8 m08;',
               '    hkMemoryAllocator* parent;\n    S_00cd0a60_sub8 m08;')
        change('    FUN_00cd0a60();', '''    FUN_00cd0a60();
    void setAllocator(hkMemoryAllocator*);''')
        if path == SYSTEM:
            change('unk04(0), m1c(&m08)', 'parent(nullptr), m1c(&m08)')
            cut('// Initializes unk04 to 0, links m1c', '// @fnv 0x00cd0a60', '''hkFreeListAllocator* hkPublishedFreeList = nullptr;

// @fnv 0x00cd06c0
void FUN_00cd0a60::setAllocator(hkMemoryAllocator* backing)
{
    parent = backing;
    m08.owner = backing;
}

''')
            cut('    unsigned int r = (unsigned int)&m1c;', '\n}', '    m0b00.publish(m1c);')
        else:
            change('*(volatile int*)&DAT_012686cc = 0;', 'hkPublishedFreeList = nullptr;')
        cut('struct S_00cd0a60_sub8\n', 'struct S_00cd0a60_VtBase\n',
            '#include "../../../../../../../include/hkFreeListAllocator.h"\n')
        change('S_00cd0a60_sub1c m1c;', 'hkFreeListAllocator m1c;')
        change('S_00cd0a60_sub8 m08;', 'hkSystemMemoryBlockServer m08;')
        if path == TEARDOWN:
            change('extern int DAT_010cad0c;\n')
            change('    void* m_08;\n    int unk0c, unk10, unk14, unk18;',
                   '    alignas(hkSystemMemoryBlockServer) unsigned char m_08[sizeof(hkSystemMemoryBlockServer)];')
            change('m_08 = &DAT_010cad0c;', 'reinterpret_cast<hkSystemMemoryBlockServer*>(m_08)->~hkSystemMemoryBlockServer();')
            change('void __fastcall hkFreeListAllocator_dtor(void* self);\n')
            cut('struct Mem1c_cd09d0\n', 'struct MemAB8_cd09d0\n')
            change('Mem1c_cd09d0 m_k1c;', 'hkFreeListAllocator m_k1c;')
            source += '''
static_assert(offsetof(Pool_cd09d0, m_k1c) == 0x1c && offsetof(Pool_cd09d0, m_kAB8) == 0xab8);
'''
        return source + '''
static_assert(offsetof(FUN_00cd0a60, parent) == 4 && offsetof(FUN_00cd0a60, m08) == 8 &&
              offsetof(FUN_00cd0a60, m1c) == 0x1c && offsetof(FUN_00cd0a60, m0b0c) == 0xb0c &&
              offsetof(FUN_00cd0a60, vt) == 0xab8 && offsetof(FUN_00cd0a60, m0b00) == 0xb00);
'''

    if path == HEADER:
        change('class hkFreeListNode;', 'class hkOstream;')
        cut('    virtual ~hkFreeListAllocator();', '    virtual void quit_00d5ff50();', '''    explicit hkFreeListAllocator(hkMemoryBlockServer*);
    ~hkFreeListAllocator() override;
    // PC D603E0 destroys this embedded subobject even when bit 0 is
    // set, but its enclosing memory system owns the storage.
    static void operator delete(void*) noexcept {}
    void* blockAlloc(int) override;
    void blockFree(void*, int) override;
    void* bufAlloc(int&) override;
    // Slots 4/5/8 are inherited: CBF1D0, CBF280, CBF260.
    void blockAllocBatch(void**, int, int) override;
    void blockFreeBatch(void**, int, int) override;
    bool canAllocTotal(int) override;
    void getMemoryStatistics(MemoryStatistics&) override;
    int getAllocatedSize(const void*, int) override;
    void resetPeakMemoryStatistics() override;
''')
        change('PrintStatistics(int);', 'PrintStatistics(hkOstream*);')
        cut('    void unused1();', '    union\n')
        change('hkMemoryAllocator* m_blockAllocator;', 'hkMemoryBlockServer* m_blockAllocator;')
        return source

    if path == FREELIST:
        # DD7B40 calls C85750; its first word is the TLS stack cursor.
        cut('struct StackAllocationCursor\n', 'template <class T> inline T* AllocateFreeListScratch',
            '#include "hkMemoryRouter.h"\n')
        change('StackAllocationCursor* pkStack = hkMemoryRouter_getInstance();',
               'auto& cursor = hkMemoryRouter::getInstance().m_stack.m_next;')
        change('T* pResult = (T*)pkStack->m_pcCur;', 'T* pResult = static_cast<T*>(cursor.val());')
        change('pkStack->m_pcCur = ', 'cursor = ')
        change('hkMemoryRouter_getInstance()->m_pcCur = (char*)p;', 'hkMemoryRouter::getInstance().m_stack.m_next = p;')
    if path != FREE_ALLOC:
        return memory_state(source, path)

    change('void __cdecl hkOstream_printf(int, const char*);',
           'void __cdecl hkOstream_printf(hkOstream*, const char*, ...);')
    change('::PrintStatistics(int c)', '::PrintStatistics(hkOstream* c)')
    cut('struct FUN_00d5f910_elem\n', 'extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection', '''// @fnv 0x00d5f910
// Slot 11 returns a size. The page-server fallback uses slot 4, not allocation.
int hkFreeListAllocator::getAllocatedSize(const void* p, int bytes)
{
    if (!bytes)
        return 0;
    if (bytes <= 0x280)
        if (auto* list = pools.table[(bytes + 15) >> 4])
            return list->m_elementSize;
    return large().getAllocatedSize(p, bytes);
}

''')
    cut('struct FreeListEntry\n', '// @fnv 0x00d5f9f0')
    change('::FreeBlocks(', '::blockFreeBatch(')
    change('StringListNode* list = reinterpret_cast<StringListNode*>(pools.table[(nbytes + 15) >> 4]);',
           'auto* list = pools.table[(nbytes + 15) >> 4];')
    change('FreeListEntry* head', 'auto* head')
    change('FreeListEntry* e = (FreeListEntry*)*p++;', 'auto* e = static_cast<hkFreeList::Element*>(*p++);')
    change('e->next = head;', 'e->m_next = head;')
    change('list->m_iFreeCount', 'list->m_numFreeElements', 4)
    change('list->m_iFirstIndex', 'list->m_elementSize')
    change('reinterpret_cast<LargeAlloc*>(m_server)->ReleaseBlock(blocks[i]);', 'large().Free(blocks[i]);')
    cut('// The shared class has no declaration', 'struct FUN_00d61f30_shell\n')
    cut('void hkFreeListAllocator::resetPeakMemoryStatistics_00d5f850()', '// @fnv 0x00d5f970', '''void hkFreeListAllocator::resetPeakMemoryStatistics()
{
    MemoryStatistics stats;
    getMemoryStatistics(stats);
    m_maxFree = stats.m_inUse;
}

''')
    change('void hkFreeListAllocator::blockAlloc_00d5f970(int nbytes)', 'void* hkFreeListAllocator::blockAlloc(int nbytes)')
    change('    bufAlloc(nbytes);', '    return bufAlloc(nbytes);')
    change('unsigned char hkFreeListAllocator::HasRoomFor(unsigned int limit)',
           'bool hkFreeListAllocator::canAllocTotal(int limit)')
    change('extern char g_vtbl60270[];\n')
    change('hkFreeListAllocator* hkFreeListAllocator::hkFreeListAllocator_00d60270(int server)',
           'hkFreeListAllocator::hkFreeListAllocator(hkMemoryBlockServer* server)')
    change('    *reinterpret_cast<void**>(this) = g_vtbl60270;\n')
    change('m_24 = server;', 'm_blockAllocator = server;')
    change('hkLargeBlockAllocator(reinterpret_cast<MemoryProvider*>(server))', 'hkLargeBlockAllocator(server)')
    change('    return this;\n')
    cut('struct SubAllocator\n', 'void __cdecl hkSetOutOfMemoryState')
    change('::blockAllocBatch_00d5fd70(', '::blockAllocBatch(')
    change('reinterpret_cast<SubAllocator*>(guard.owner->m_server)->v04(nbytes)', 'guard.owner->large().alloc_00dd84c0(nbytes)')
    cut('struct PoolFreeBlock\n', '// Returns apBlock')
    change('::blockFree_00d5f980(', '::blockFree(')
    change('PoolFreeList* pList = reinterpret_cast<PoolFreeList*>(pools.table[(nbytes + 0xf) >> 4]);',
           'auto* pList = pools.table[(nbytes + 0xf) >> 4];')
    change('pList->m_iArrayLength', 'pList->m_numFreeElements', 3)
    change('((PoolFreeBlock*)p)->m_pNext', 'static_cast<hkFreeList::Element*>(p)->m_next')
    change('pList->m_pHead', 'pList->m_free', 2)
    change('(PoolFreeBlock*)p;', 'static_cast<hkFreeList::Element*>(p);')
    change('pList->m_iBlockSize', 'pList->m_elementSize')
    change('reinterpret_cast<PoolFallbackAlloc*>(m_server)->Free(p);', 'large().Free(p);')

    cut('struct hkMemoryAllocatorW\n', '// Collects free-list nodes')
    change('reinterpret_cast<hkMemoryAllocatorW*>(m_blockAllocator)->AllocateMemoryBlock', 'm_blockAllocator->criticalAlloc')
    change('reinterpret_cast<hkMemoryAllocatorW*>(m_blockAllocator)->ReleaseBlock', 'm_blockAllocator->criticalFree')
    cut('struct HkFLA_Poly\n', '// Gathers aggregate statistics')
    change('reinterpret_cast<HkFLA_Poly*>(m_blockAllocator)->v6()', 'm_blockAllocator->remaining()')
    change('::getMemoryStatistics_00d5f750(HkFLA_Stats* stats)', '::getMemoryStatistics(MemoryStatistics& out)')
    change('large().calculateStatistics(stats);', '''HkFLA_Stats record;
    large().calculateStatistics(&record);
    auto* stats = &record;''')
    change('        stats->f10 = stats->f0c + iResult;', '''        stats->f10 = stats->f0c + iResult;
    out.m_allocated = stats->unk00;
    out.m_inUse = stats->f04;
    out.m_peakInUse = stats->f08;
    out.m_available = stats->f0c;
    out.m_totalAvailable = stats->f10;
    out.m_largestBlock = stats->f14;''')
    cut('// Allocator used for requests', '// Allocates a block of the requested size')
    change('::bufAlloc_00d5fca0(int* reqNumInOut)', '::bufAlloc(int& reqNumInOut)')
    change('*reqNumInOut', 'reqNumInOut', 2)
    change('reinterpret_cast<hkPoolLarge*>(this->m_server)->FUN_00dd8790_v1(size)', 'large().alloc_00dd84c0(size)')
    change('extern "C" int DAT_010d1464;\n')
    change('void hkFreeListAllocator::hkFreeListAllocator_dtor()', 'hkFreeListAllocator::~hkFreeListAllocator()')
    change('    *reinterpret_cast<void**>(this) = &DAT_010d1464;\n')
    change('    hkMemoryAllocator::~hkMemoryAllocator();\n')
    return memory_state(source, path)
