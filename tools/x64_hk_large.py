"""Win32: join the large-block tree, free and top-chunk allocation paths."""
from x64_hk_free_lists import FREE_ALLOC, FREELIST, HEADER, LARGE, STAGE


def port_large(source, path):
    def change(old, new='', count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} occurrences of {old!r}')
        source = source.replace(old, new)

    def cut(start, end, new=''):
        pos = source.index(start)
        change(source[pos:source.index(end, pos)], new)

    if path == 'include/hkFreeListAllocatorServer.h':
        # DD7DE0 is the base deleting entry; DD8DF0 never deletes the embedded server.
        cut('// pdb: class hkFreeListAllocatorServer', '};', '''class hkFreeListAllocatorServer
{
public:
    virtual hkFreeListAllocatorServer* destroyServer(unsigned flags);
    virtual void* alloc_00dd84c0(unsigned int) = 0;
    virtual void Free(void*) = 0;
    virtual bool* IsChunkInPageList(bool*, char*) = 0;
    virtual unsigned getAllocatedSize(const void*, unsigned) const = 0;
    virtual unsigned getAllocatedSizeWithOverhead(const void*, unsigned) const = 0;
    virtual void* criticalAlloc(unsigned) = 0;
    virtual void criticalFree(void*, unsigned) = 0;

protected:
    ~hkFreeListAllocatorServer() = default;
''')
        return source + '\nstatic_assert(sizeof(hkFreeListAllocatorServer) == 4);\n'

    if path == HEADER:
        change('class HkFLA_Stats;\n')
        change('#include "hkFreeListAllocatorServer.h"', '#include "hkLargeBlockAllocator.h"')
        cut('    unsigned char m_server[0xC0];', '    FnvHkFreeLists pools;', '''    alignas(hkLargeBlockAllocator) unsigned char m_server[sizeof(hkLargeBlockAllocator)];
    hkLargeBlockAllocator& large() { return *reinterpret_cast<hkLargeBlockAllocator*>(m_server); }
''')
        change('offsetof(hkFreeListAllocator, m_e8)', 'offsetof(hkFreeListAllocator, m_server) + offsetof(hkLargeBlockAllocator, used)')
        return source

    if path == FREELIST:
        cut('struct B60Link\n', '// @fnv 0x00dd7380', '''// @fnv 0x00dd8b60
hkBool hkLargeBlockAllocator::AdvanceState(PageRange& range)
{
    if (!range.current)
        return false;
    range.current = reinterpret_cast<Chunk*>(reinterpret_cast<char*>(range.current) +
                                             (range.current->head & ~3u));
    if (range.current == range.footer)
    {
        Page* next = range.node->m_next;
        if (next == &m_kPage)
        {
            range.current = nullptr;
            return false;
        }
        range.node = next;
        range.current = next->m_10;
        range.footer = reinterpret_cast<Chunk*>(next->m_kRayEnd - sizeof(Chunk));
    }
    return true;
}

''')
        return source

    if path == STAGE[:-4] + '_rtm_variant.cpp':
        cut('struct AllocatorStatisticsDD8D\n', '// @fnv 0x00dd8d70')
        change('void __thiscall AllocatorStatisticsDD8D::hkLargeBlockAllocator_calculateStatistics(unsigned int* stats)',
               'void hkLargeBlockAllocator::calculateStatistics(HkFLA_Stats* stats)')
        change('''    stats[0] = ((FUN_00dd8c20_class*)this)->SumListValues();
    stats[1] = (unsigned int)m_c0;
    stats[3] = stats[0] - (unsigned int)m_c0;
    stats[5] = (unsigned int)((hkLargeBlockAllocator*)this)->findLargestBlockSize();
    stats[4] = 0;''', '''    stats->unk00 = pageBytes();
    stats->f04 = used;
    stats->f0c = stats->unk00 - used;
    stats->f14 = findLargestBlockSize();
    stats->f10 = 0;''')

    if path == FREE_ALLOC:
        cut('struct FUN_00d5fac0_sub\n', '// Locks m_lock, compacts the free lists')
        change('reinterpret_cast<FUN_00d5fac0_sub*>(m_server)->PurgeAndSelectBlock();',
               'large().PurgeAndSelectBlock();')
        cut('struct hkMemChunkW\n', '// Collects free-list nodes')
        change('hkLargeBlockIteratorW iter = reinterpret_cast<hkLargeBlockAllocatorW*>(m_server)->getIterator();',
               'auto iter = large().getIterator();')
        change('iter.isValid(); reinterpret_cast<hkLargeBlockAllocatorW*>(m_server)->AdvanceState(iter)',
               'iter.current; large().AdvanceState(iter)')
        change('iter.GetChunkPayload()', 'iter.current + 1')
        change('iter.GetLogicalSize(), iter.isInuse()', 'iter.current->head & ~3u, hkBool((iter.current->head & 2) != 0)')
        cut('struct HkFLA_Stats\n', '// Gathers aggregate statistics')
        change('reinterpret_cast<HkFLA_Sub*>(m_server)->hkLargeBlockAllocator_calculateStatistics(stats);',
               'large().calculateStatistics(stats);')
        cut('struct Sub28\n', 'extern char g_vtbl60270', '#include <new>\n')
        change('reinterpret_cast<Sub28*>(m_server)->Init(server);',
               '::new (m_server) hkLargeBlockAllocator(reinterpret_cast<MemoryProvider*>(server));')
        change('pools.populate(reinterpret_cast<hkFreeListAllocatorServer*>(m_server));', 'pools.populate(&large());')
        change('m_total - ', 'large().used - ', 2)
        change('self->m_e8', 'self->large().used')
        cut('struct QuitLargeBlockView\n', '// Frees each non-null free list')
        change('reinterpret_cast<QuitLargeBlockView*>(m_server)->ProcessAllItems();', 'large().ProcessAllItems();')
        cut('struct EmbeddedMember\n', '// Sets the vtable, calls cleanup')
        change('reinterpret_cast<EmbeddedMember*>(m_server)->hkLargeBlockAllocator_dtor();',
               'large().~hkLargeBlockAllocator();')
        return source

    if path.startswith(STAGE[:-4] + '_') and 'void SpawnedObject::_init_00dd7f10()' in source:
        # Five staging variants repeat the reset but never call it. The
        # allocator unit owns DD7F10 for both construction and page cleanup.
        start = source.index('extern int DAT_010d7c34;')
        end = source.index('\n}', source.index('void SpawnedObject::_init_00dd7f10()', start)) + 2
        change(source[start:end])
        return source

    if path == STAGE:
        cut('struct FUN_00dd8c20_class\n', 'extern "C" void __cdecl hkpConstraintConstructionKit_computeConstraintInfo', '''// @fnv 0x00dd8c20
unsigned hkLargeBlockAllocator::pageBytes() const
{
    unsigned total = 0;
    for (const Page* page = m_kPage.m_next; page != &m_kPage; page = page->m_next)
        total += page->unk0C;
    return total;
}

''')
        cut('extern int DAT_010d7c34;', 'namespace fnv_00dd8db0', '''// @fnv 0x00dd8d40
hkLargeBlockAllocator::hkLargeBlockAllocator(MemoryProvider* provider)
{
    m_kListener = nullptr;
    m_provider = provider;
    _init_00dd7f10();
}

''')
        return source

    if path == 'include/hkLargeBlockAllocator.h':
        change('class hkReferencedObject;', '''struct HkFLA_Stats
{
    unsigned unk00, f04, f08, f0c, f10, f14;
};
static_assert(sizeof(HkFLA_Stats) == 24);
class hkReferencedObject;''')
        cut('    struct PageRange\n', '    typedef void (__cdecl* BlockCallback)', '''    struct PageRange
    {
        Chunk* current;
        Page* node;
        Chunk* footer;
    };
    static_assert(sizeof(PageRange) == 12);
    hkBool AdvanceState(PageRange&);
    unsigned pageBytes() const;
    void calculateStatistics(HkFLA_Stats*);

''')
        cut('    virtual hkLargeBlockAllocator* vf00', '    void _init_00dd7f10', '''    explicit hkLargeBlockAllocator(MemoryProvider*);
    ~hkLargeBlockAllocator();
    hkLargeBlockAllocator* destroyServer(unsigned flags) override;
    void* alloc_00dd84c0(unsigned int bytes) override;
    void Free(void* mem) override;
    bool* IsChunkInPageList(bool* result, char* mem) override;
    unsigned getAllocatedSize(const void*, unsigned) const override;
    unsigned getAllocatedSizeWithOverhead(const void*, unsigned) const override;
    void* criticalAlloc(unsigned size) override;
    void criticalFree(void* block, unsigned size) override;
''')
        cut('    void* alloc_00dd84c0(unsigned int bytes);\n', '    // Havok 7.1')
        change('struct tchunk;\n')
        change('                tchunk* m_apChunkLists[32];\n')
        cut('    void _unlinkChunk(', '    void RemoveNode(TreeChunk*',
            '    void InsertChunk(Chunk* chunk, unsigned int size);\n')
        change('    unsigned int GetMaxChunkSize(void* tree, unsigned int size);\n')
        change('    void* AllocateBlock(int size);\n')
        cut('    int AllocSlow(', '    void* Allocate(unsigned int')
        change('    void _resizeSingleBlockServerPage(unsigned char* newSize, unsigned int size);\n')
        return source + '''
static_assert(sizeof(hkLargeBlockAllocator) == 0xc4 &&
              sizeof(hkLargeBlockAllocator::Chunk) == 16 && sizeof(hkLargeBlockAllocator::TreeChunk) == 32 &&
              offsetof(hkLargeBlockAllocator::TreeChunk, child) == 16 &&
              offsetof(hkLargeBlockAllocator::TreeChunk, index) == 28 &&
              offsetof(hkLargeBlockAllocator, m_bins) == 0x18 &&
              offsetof(hkLargeBlockAllocator, footprint) == 0xbc && offsetof(hkLargeBlockAllocator, used) == 0xc0);
'''
    if path != LARGE:
        return source
    change('r.key = 0;', 'r.current = nullptr;')
    change('r.key = n->key;', 'r.current = n->m_10;')
    change('r.size = n->size - 0x10;', 'r.footer = reinterpret_cast<Chunk*>(n->m_kRayEnd - sizeof(Chunk));')

    # The two size queries include a second, ignored argument. The returned
    # integer differs by exactly the header size, not by the caller's request.
    change('void* __stdcall hkLargeBlockAllocator_getAllocatedSize(void* mem, void* size)',
           'unsigned hkLargeBlockAllocator::getAllocatedSize(const void* mem, unsigned) const')
    change('reinterpret_cast<char*>(reinterpret_cast<size_t*>(mem)[-3] & 0xfffffffc) - 0x10',
           '(static_cast<const unsigned*>(mem)[-3] & ~3u) - sizeof(Chunk)')
    change('int __stdcall hkLargeBlockAllocator_getAllocatedSizeWithOverhead(int* mem, int size)',
           'unsigned hkLargeBlockAllocator::getAllocatedSizeWithOverhead(const void* mem, unsigned) const')
    change('(mem[-3] & 0xfffffffc)', 'static_cast<const unsigned*>(mem)[-3] & ~3u')
    change('vf01(uiAlignedSize)', 'alloc_00dd84c0(uiAlignedSize)')
    change('extern int DAT_010d7c34;\nextern int DAT_010d7c10;\n')
    change('void hkLargeBlockAllocator::hkLargeBlockAllocator_dtor()', 'hkLargeBlockAllocator::~hkLargeBlockAllocator()')
    change('    *(int**)this = &DAT_010d7c34;\n')
    change('    *(int**)this = &DAT_010d7c10;\n', '', 2)
    change('hkLargeBlockAllocator::EvaluateValue_00dd8df0(int arg)', 'hkLargeBlockAllocator::destroyServer(unsigned)')
    change('    hkLargeBlockAllocator_dtor();', '    this->~hkLargeBlockAllocator();')
    cut('inline hkLargeBlockAllocator::~hkLargeBlockAllocator()', 'namespace fnv_00dd7e00 {\n// FUN_', '''// @fnv 0x00dd7de0
hkFreeListAllocatorServer* hkFreeListAllocatorServer::destroyServer(unsigned flags)
{
    this->~hkFreeListAllocatorServer();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

''')

    # DD8310 walks the same size tree as DD8010/DD80D0. It is stdcall, not a member.
    cut('struct TreeChunk\n', '// @fnv 0x00dd8310')
    change('GetMaxChunkSize(TreeChunk*', 'GetMaxChunkSize(hkLargeBlockAllocator::TreeChunk*')
    change('apTreeChunk->m_pFirstNode', 'apTreeChunk->head')
    change('apTreeChunk->m_pChildAtom', 'apTreeChunk->child', 3)
    change('void* tree = m_treeBins[i];', 'auto* tree = m_bins[i];')
    change('int __cdecl hkLargeBlockAllocator__computeTreeIndex(unsigned int size);', '', 2)
    change('int __cdecl hkLargeBlockAllocator__bitToIndex(unsigned int bit);')
    change('int aiValue)\n{\n    unsigned int r = (unsigned int)(aiValue - 1);',
           'unsigned int aiValue)\n{\n    unsigned int r = aiValue - 1;')
    change('= hkLargeBlockAllocator__computeTreeIndex(', '= fnv_00dd7e00::hkLargeBlockAllocator__computeTreeIndex(', 3)
    change('// @fnv 0x00dd8350', '''namespace fnv_00dd7e00 {
unsigned int __cdecl hkLargeBlockAllocator__computeTreeIndex(unsigned int);
}

// @fnv 0x00dd8350''')
    cut('struct tchunk\n', '// Computes a bin index')
    change('InsertChunk(tchunk* x, int s)\n{',
           'InsertChunk(Chunk* chunk, unsigned int s)\n{\n    auto* x = static_cast<TreeChunk*>(chunk);')
    change('tchunk* pNext = pTree->fd;', 'Chunk* pNext = pTree->fd;')
    change('tchunk', 'TreeChunk', 4)
    change('m_apChunkLists[index]', 'm_bins[index]')
    change('_insertChunk(p, uiChunkSize);', 'InsertChunk(p, uiChunkSize);')
    for name in ('p', 'next', 'h', 'best'):
        call = '_unlinkChunk' if name in ('p', 'next') else 'RemoveNode'
        change(f'{call}({name});', f'RemoveNode(static_cast<TreeChunk*>({name}));')

    # DD8480 probes DD8180 first, then DD83C0 only with > 256 bytes to spare.
    cut('int __stdcall ProbeSmall(', '// @fnv 0x00dd8480')
    change('int hkLargeBlockAllocator::Allocate(int aiSize)', 'void* hkLargeBlockAllocator::Allocate(unsigned int aiSize)')
    change('int r = ProbeSmall(aiSize);', 'void* r = _allocLarge(aiSize);')
    change('return AllocSlow(aiSize);', 'return AllocateBlock(aiSize);')
    change('AllocateBlock(int aiSize)', 'AllocateBlock(unsigned int aiSize)')
    change('unkBC += aiSize;', 'footprint += aiSize;')
    change('unkC0 += aiSize - 0x10;', 'used += aiSize - 0x10;')
    change('unk14 -= aiSize;', 'm_14 -= aiSize;')
    change('int flags = unk14 | 1;', 'unsigned int flags = m_14 | 1;')
    # DD8400 returns hkBool via hidden storage; the collector discards it.
    change('_resizeSingleBlockServerPage(&b, ', '_resizeSingleBlockServerPage(')
    return source
