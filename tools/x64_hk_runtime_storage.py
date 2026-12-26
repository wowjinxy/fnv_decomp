"""PC runtime byte storage and the three CB1270 memory moves."""

import re

from x64_hk_union_find import GROUPS, WORLD

STRING = 'src/havok/common/base/container/string/hkstring.cpp'
READER = 'src/havok/common/base/system/io/reader/buffered/hkbufferedstreamreader.cpp'
CONSTRAINT = WORLD + 'util/hkpworldconstraintutil.cpp'
HEADER = '#include "fnv_win32_hk_runtime_storage.h"\n'


# PC CB1280 tail-calls EC61C0. The return register is unused at these
# sites, including the duplicate monitor builds and actor array clears.
_FILL_UNITS = {
    'actor_o2_nood_variant.cpp', 'actor_o2_nood_variant_rtm_variant.cpp',
    'hkmonitorstreamanalyzer.cpp', 'hkmonitorstreamanalyzer_ehsc_noehsc_full_variant.cpp',
    'hkmonitorstreamanalyzer_ehsc_noehsc_variant.cpp', 'hkbsdsocket.cpp',
    'hkdataobjectnative.cpp', 'hkdataobjectutil.cpp', 'hkserializeutil_gs_ehsc_nogs_noehsc_variant.cpp',
    'hkpstorageextendedmeshshape_gs_ehsc_nogs_noehsc_variant.cpp', 'hkpconstraintdata.cpp',
    'hkpcontinuoussimulation.cpp', 'hkpcontinuoussimulation_ehsc_noehsc_variant.cpp',
    'hkpcontinuoussimulation_rtm_variant.cpp', 'hkpmultithreadedsimulation.cpp',
    'hkpmultithreadedsimulation_rtm_variant.cpp', 'hkpworldoperationutil.cpp',
    'hkpmoppcodegenerator.cpp', 'hkppoweredchainmapper.cpp',
}
_FILL_DECL = re.compile(
    r'^(?:extern "C" )?void\*? (?:__cdecl )?hkString_memSet\(void\*(?: \w+)?, *'
    r'int(?: \w+)?, *(?:unsigned )?int(?: \w+)?\)(?: throw\(\))?;\n', re.M)


def port_memory_fill(s, path):
    header = '#include "fnv_win32_hk_fill.h"\n'
    if path == STRING:
        return header + s
    if not path.startswith(('src/havok/', 'src/fallout/ai/')) or path.rsplit('/', 1)[-1] not in _FILL_UNITS:
        return s
    s, removed = _FILL_DECL.subn('', s)
    if not removed or any('hkString_memSet(' in line and not line.lstrip().startswith('hkString_memSet(')
                          for line in s.splitlines()):
        raise ValueError(f'{path}: recheck CB1280 declaration and result use')
    return header + s


JOBS = 'src/havok/common/base/thread/jobqueue/hkjobqueue.cpp'

# Counts of old declarations and verified PC CB1260 calls, respectively.
_COPY_COUNTS = {
    'src/havok/common/base/system/io/oarchive/hkoarchive.cpp': (1, 1),
    'src/havok/common/base/system/io/socket/bsd/hkbsdsocket.cpp': (1, 1),
    JOBS: (2, 5),
    'src/havok/common/serialize/version/hkversionutil.cpp': (1, 1),
    'src/havok/common/serialize/version/hkversionutil_ehsc_noehsc_variant.cpp': (1, 1),
    'src/havok/physics/internal/collide/mopp/builder/assembler/hkpmoppcodegenerator.cpp': (2, 2),
    'src/fallout/ai/actor_o2_variant.cpp': (1, 1),
    WORLD + 'hkpworld.cpp': (1, 1),
    WORLD + 'util/hkpworldoperationqueue.cpp': (1, 5),
    'src/staging/blk_00cc0000_o2.cpp': (1, 2),
    'src/staging/blk_00d80000_o2.cpp': (10, 12),
}


SEMAPHORE = 'src/havok/common/base/thread/semaphore/win32/hkwin32semaphore.cpp'
MT_SYSTEM = 'src/staging/blk_00ca0000_o2.cpp'


def _job_shutdown(s, path):
    def replace_region(first, last, addresses, code):
        nonlocal s
        a = s.index(first)
        b = s.index(last, a)
        if re.findall(r'// @fnv (\w+)', s[a:b]) != addresses:
            raise ValueError(f'recheck {path}: {first}')
        s = s[:a] + code + '\n' + s[b:]

    if path == SEMAPHORE:
        replace_region('struct FUN_00d04370_cls\n', '// @fnv 0x00d04370', [],
                       '#include "fnv_win32_hk_semaphore.h"')
        return s
    if path == MT_SYSTEM:
        replace_region('struct ResourceOne\n', 'struct FUN_00cbf2f0_class\n', [], '')
        s = s.replace('ResourceOne*', 'FnvJobQueueStorage*').replace('ResourceTwo* second;', 'hkReferencedObject* second;')
        replace_region('owned->ProcessEntries_00d055c0();', '        }\n        first = 0;', [],
                       '''owned->shutdown();
            hkMemoryRouter::getInstance().heap().blockFree(owned, sizeof(*owned));''')
        s = s.replace('second->FUN_00c905b0();', 'second->removeReference();')
        replace_region('struct CBF490Allocator\n', 'void __cdecl hkpListAgent_registerAgent(',
                       ['0x00cbf490'], '#include "fnv_win32_hk_job_setup.inl"')
    else:
        replace_region('struct S_00d056a0_Allocator\n', 'struct CallTarget\n', ['0x00d056a0'],
                       '''// @fnv 0x00d056a0
void hkQueue128::releaseStorage()
{
    if (m_pRayCursor)
        hkMemoryRouter::getInstance().heap().blockFree(m_data, m_pRayCursor * sizeof(*m_data));
}
''')
        s = s.replace('struct hkQueue128\n{', 'struct hkQueue128\n{\n    void releaseStorage();')
        end = '}  // namespace fnv_00d055c0'
        replace_region('namespace fnv_00d055c0 {', end, ['0x00d055c0'],
                       '#include "fnv_win32_hk_semaphore.h"\n#include "fnv_win32_hk_job_shutdown.inl"')
        s = s.replace(end, '')
    return '#include "fnv_win32_hk_job_storage.h"\n' + s


def _job_routes(s):
    # D04B0B, D04C66, D04DEF, D04F0A and D05090 all pass the address
    # of a job and the original, unadjusted queue receiver.
    a = s.index('class FUN_00d04890_cls\n')
    b = s.index('void __cdecl hkSemaphoreBusyWait_release(', a)
    if re.findall(r'// @fnv (\w+)', s[a:b]) != ['0x00d04890']:
        raise ValueError('recheck D04890 selector')
    s = s[:a] + '''// @fnv 0x00d04890
int FnvJobQueueStorage::selectQueue(const void* job) const
{
    const auto* bytes = static_cast<const unsigned char*>(job);
    for (int i = 0; i < routeCount; ++i) {
        const auto& route = routes[i];
        if (bytes[1] == route.type && bytes[0] == route.subtype)
            return route.queue;
    }
    return queueBase + bytes[1];
}

''' + s[b:]
    for decl, call, arg in (
        ('GetIndex(const Item& element)', 'GetIndex(job)', 'job'),
        ('LookupSpawnedEntry(void* element)', 'this->LookupSpawnedEntry(&localJob)', 'localJob'),
        ('FindIndex(Item* element)', 'FindIndex(&out.payload)', 'out.payload'),
        ('LookupSpawnedEntry(Item* element)', 'LookupSpawnedEntry(&item.payload)', 'item.payload'),
        ('LookupSpawnedEntry(const S_00d05020_Job& element)', 'LookupSpawnedEntry(jobInOut)', 'jobInOut'),
    ):
        prototype = '    int ' + decl + ';\n'
        if s.count(prototype) != 1 or s.count(call) != 1:
            raise ValueError(f'recheck D04890 caller: {call}')
        s = s.replace(prototype, '').replace(call, f'reinterpret_cast<const FnvJobQueueStorage*>(this)->selectQueue(&{arg})')
    return s


def _job_pool(s):
    """The constructor clears 16 queue headers before the separate reserve pass."""
    a = s.index('struct PoolTable\n')
    b = s.index('struct Slot16\n', a)
    table = s[a:b].replace('reinterpret_cast<S_00d056a0_Allocator*>(&hkMemoryRouter_getInstance()->heap())->AllocateMemoryBlock(nbytes)',
                           'hkMemoryRouter::getInstance().heap().blockAlloc(nbytes)')
    table = table[:table.index('    PoolEntry m_entries')] + '''    hkQueue128 m_entries[16]{};
    void reserveEntries()
    {
        for (auto& queue : m_entries)
            queue.hkQueue_struct_hkJobQueue_JobQueueEntry_setCapacity(0x80);
    }
''' + table[table.index('    int m_i16c;'):]
    s = s[:a] + table + s[b:]
    s = s.replace('''    for (int i = 0; i < 16; ++i)
    {
        (*m_pTable)[i].Init80(0x80);
    }''', '    m_pTable->reserveEntries();')
    # D04D80: the callback writes priority at ESP+10 and payload at ESP+20.
    # Two independent locals do not guarantee that relationship.
    a = s.index('struct JobOut\n')
    b = s.index('class Worker\n', a)
    if '// @fnv ' in s[a:b]:
        raise ValueError('recheck finishJob callback output')
    s = s[:a] + s[b:]
    for old, new in (
        ('ItemPool m_pools[1];', 'hkQueue128 m_pools[16];'),
        ('ItemPool& pool =', 'hkQueue128& pool ='),
        ('pool.Insert(job)', 'pool.enqueueInFront(job)'),
        ('pool.Insert2(job)', 'pool.enqueue(job)'),
        ('Worker*, PoolSet*, TraceArg*, int*', 'Worker*, PoolSet*, TraceArg*, LunaCallbackItem*'),
        ('JobOut out;\n    Item item;', 'alignas(16) LunaCallbackItem out;'),
        ('oldJob, &out.m_iResultCode', 'oldJob, &out'),
        ('FindIndex(&item)', 'FindIndex(&out.payload)'),
        ('out.m_iResultCode == 0', 'out.unk00 == 0'),
        ('m_pools[idx].Insert(item)', 'm_pools[idx].enqueueInFront(out.payload)'),
        ('m_pools[idx].Insert2(item)', 'm_pools[idx].enqueue(out.payload)'),
    ):
        if s.count(old) != 1:
            raise ValueError(f'recheck job pool use: {old}')
        s = s.replace(old, new)
    if 'Init80(' in s or 'heap().blockAlloc(nbytes)' not in table:
        raise ValueError('recheck job pool constructor')
    return s


def _job_queue(s):
    """D04A80, D04BD0, D04E80 and D05020 index the same 20-byte records."""
    def take(first, last):
        nonlocal s
        a = s.index(first)
        b = s.index(last, a)
        definition = s[a:b]
        if '// @fnv ' in definition:
            raise ValueError(f'unexpected function in {first}')
        s = s[:a] + s[b:]
        return definition

    entry = take('struct S_00d056a0_Elem\n', 'struct S_00d056a0\n')
    job = take('struct S_00d05020_Job\n', 'struct S_00d05020_Queue\n')
    queue = take('struct S_00d05020_Queue\n', 'struct S_00d05020_DynamicData\n')
    take('struct hkQueue128\n', '// Grows the underlying element array')
    take('struct Bucket\n', 'struct Registry\n')
    take('struct ItemPool\n', 'struct PoolSet\n')
    take('struct PoolEntry\n', 'struct PoolTable\n')
    # D057A0 and D057F0 are the out-of-line versions of the same two
    # inserts in D05020. Keep the typed payloads in the public signatures.
    a = s.index('struct D057A0Element\n')
    b = s.index('struct CallTarget\n', a)
    if re.findall(r'// @fnv (\w+)', s[a:b]) != ['0x00d057a0', '0x00d057f0']:
        raise ValueError('recheck job queue insert helpers')
    s = s[:a] + s[b:]
    # Keep the job argument type used by external methods. Copy the payload
    # into the common slot, without treating either struct as the other.
    queue = queue.replace('S_00d05020_Queue', 'hkQueue128').replace('S_00d05020_Job* m_data;', 'S_00d056a0_Elem* m_data;')
    for name, address in [('enqueueInFront', '00d057f0'), ('enqueue', '00d057a0')]:
        queue = queue.replace(f'    void {name}(const S_00d05020_Job& element)\n    {{',
                              f'    // @fnv 0x{address}\n    template<class Job>\n'
                              f'    void {name}(const Job& element)\n    {{\n'
                              '        static_assert(sizeof(Job) == sizeof(*m_data));')
    queue = queue.replace('m_data[m_pFirstNode] = element;',
                          'std::memcpy(&m_data[m_pFirstNode], &element, sizeof(element));')
    queue = queue.replace('m_data[m_pTail++] = element;',
                          'std::memcpy(&m_data[m_pTail], &element, sizeof(element));\n        ++m_pTail;')
    s = s.replace('struct Registry\n', entry + job + queue + '''static_assert(sizeof(hkQueue128) == 0x14);
static_assert(offsetof(hkQueue128, m_iNodeCount) == 0x10);
static_assert(sizeof(S_00d05020_Job) == 128);
struct Registry
''')
    s = s.replace('((Bucket*)((char*)data + 0x2c))', 'data->buckets')
    s = re.sub(r'\b(?:Bucket|S_00d05020_Queue)\b', 'hkQueue128', s)
    for old, new in (('unk04', 'm_pRayCursor'), ('unk08', 'm_pFirstNode'),
                     ('unk0C', 'm_pTail'), ('unk10', 'm_iNodeCount')):
        for name in ('bucket', 'queue'):
            s = s.replace(name + '->' + old, name + '->' + new)
    for index in ('m_pFirstNode', 'm_pTail'):
        s = s.replace(f'Item* destination = (Item*)(bucket->unk00 + bucket->{index} * 0x80)',
                      f'auto* destination = &bucket->m_data[bucket->{index}]')
        s = s.replace(f'*(Item*)((char*)queue->unk00 + (queue->{index} << 7)) = localJob;',
                      f'std::memcpy(&queue->m_data[queue->{index}], &localJob, sizeof(localJob));')
    s = s.replace('*destination = item.payload;', 'std::memcpy(destination, &item.payload, sizeof(item.payload));')
    s = _job_routes(_job_pool(s))
    return '#include <cstring>\n' + s + '''
static_assert(offsetof(Registry, buckets) == 0x2c);
static_assert(offsetof(S_00d05020_DynamicData, m_kQueues) == 0x2c);
static_assert(sizeof(Item) == 128);
static_assert(offsetof(PoolSet, m_pools) == 0x2c);
static_assert(offsetof(PoolTable, m_entries) == 0x2c);
static_assert(offsetof(PoolTable, m_i16c) == 0x16c && sizeof(PoolTable) == 0x170);
static_assert(offsetof(LunaCallbackItem, payload) == 0x10 && sizeof(LunaCallbackItem) == 0x90);
'''


def port_memory_copy(s, path):
    if path in (SEMAPHORE, MT_SYSTEM):
        s = _job_shutdown(s, path)
    header = '#include "fnv_win32_hk_copy.h"\n'
    if path == STRING:
        return header + s
    if path not in _COPY_COUNTS:
        return s
    if path == JOBS:
        # D056D0: heap alloc/free slots +4/+8, sizes in bytes (entry count << 7).
        a = s.index('template <typename T> inline T* hkAllocateChunk(')
        b = s.index('struct hkQueue128\n', a)
        if '// @fnv ' in s[a:b] or s.count('hkAllocateChunk<') != 1 or s.count('hkDeallocateChunk<') != 1:
            raise ValueError('recheck D056D0 allocation users')
        s = s[:a] + 'static_assert(sizeof(S_00d056a0_Elem) == 128);\n' + s[b:]
        s = s.replace('hkAllocateChunk<S_00d056a0_Elem>(aiMinCapacity);',
                      'static_cast<S_00d056a0_Elem*>(hkMemoryRouter::getInstance().heap().blockAlloc('
                      'aiMinCapacity * sizeof(S_00d056a0_Elem)));')
        s = s.replace('hkDeallocateChunk<S_00d056a0_Elem>(m_data, m_pRayCursor);',
                      'hkMemoryRouter::getInstance().heap().blockFree(m_data, m_pRayCursor * sizeof(S_00d056a0_Elem));')
        s = _job_shutdown(_job_queue(s), path)
    if path == 'src/staging/blk_00cc0000_o2.cpp':
        s = s.replace('void __cdecl AllocateFillBlock(void* dst, int value, unsigned int size);', '')
        s = s.replace('AllocateFillBlock(pose->m_pModelPose.m_data, *p, (unsigned int)(count * 3 * 16));',
                      'hkString_memCpy(pose->m_pModelPose.m_data, reinterpret_cast<const void*>(*p), count * 48u);')
    if path == 'src/staging/blk_00d80000_o2.cpp':
        s = s.replace('void D85440MemCpy(void* dst, const void* src, int nbytes);', '')
        s = s.replace('void __cdecl D85660MemCpy(void* pvDst, const void* pvSrc, int iNumBytes) throw();', '')
        s = s.replace('D85440MemCpy(', 'hkString_memCpy(').replace('D85660MemCpy(', 'hkString_memCpy(')
    s, n = re.subn(r'^(?:extern (?:"C" )?)?void\*? (?:__cdecl )?hkString_memCpy\(void\*[^;\n]+;\n',
                   '', s, flags=re.M)
    if (n, s.count('hkString_memCpy(')) != _COPY_COUNTS[path]:
        raise ValueError(f'{path}: recheck CB1260 copy sites and declarations')
    return header + s


def port_runtime_storage(s, path):
    def change(old, new):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: expected one {old}')
        s = s.replace(old, new)

    if path == STRING:
        change('void* __cdecl FUN_00ec7230(char* a, const char* b, int c);', '')
        change('return FUN_00ec7230(a, b, c);', 'return memmove(a, b, c);')
    elif path == READER:
        change('extern "C" void __cdecl hkString_memMove(void*, const void*, int);', '')
    elif path == GROUPS:
        change('extern unsigned short DAT_010cb7a8;', '')
        change('(&DAT_010cb7a8)[flags & 7]', 'FnvConstraint::extraBytes[flags & 7]')
    elif path == CONSTRAINT:
        for decl in ('void __cdecl hkString_memMove(int a, int b, char* c);',
                     'void hkString_memMove(void*, const void*, int);',
                     'extern const hkUint16 DAT_010cb7a8[];',
                     'extern unsigned short DAT_010cb7a8[];',
                     'void hkArrayUtil__reserve(void*, ByteArray*, int, int);',
                     'void ResizeAudioStream(void*, ConstraintArray*, int);'):
            change(decl, '')
        change('DAT_010cb7a8[usedFlags & 7]', 'FnvConstraint::extraBytes[usedFlags & 7]')
        change('DAT_010cb7a8[combined & 7]', 'FnvConstraint::extraBytes[combined & 7]')
        change('hkArrayUtil__reserve(router->m_heap, &storage, newSize, 1);',
               'hkArrayUtil::_reserve(router->heap(), &storage, newSize, sizeof(*storage.data));')
        change('ResizeAudioStream(router->m_heap, &slaves, 4);',
               'hkArrayUtil::_reserveMore(router->heap(), &slaves, sizeof(*slaves.data));')
        change('    int cnt;\n    unsigned short sz;', '    char* runtime;\n    unsigned short sz;')
        change('if (pRec->cnt)', 'if (pRec->runtime)')
        change('int iTotal = pRec->sz + pRec->cnt;', 'char* tail = pRec->runtime + pRec->sz;')
        change('hkString_memMove(pRec->cnt, iTotal, pBuf->data + (pBuf->size - iTotal));',
               'hkString_memMove(pRec->runtime, tail, int((pBuf->data + pBuf->size) - tail));')
        change('pRec->cnt = 0;', 'pRec->runtime = nullptr;')
        change('pIter->cnt = pIter->cnt ? pIter->cnt + delta : 0;',
               'if (pIter->runtime) pIter->runtime += delta;')
        change('// @fnv 0x00d27820', '''static_assert(sizeof(S_00d27820_Rec) == 0x30);
static_assert(offsetof(S_00d27820_Rec, runtime) == 0x1c);
static_assert(offsetof(S_00d27820_Rec, sz) == 0x20);
static_assert(offsetof(S_00d27820_Rec, slot) == 0x22);
static_assert(offsetof(S_00d27820_Node, buf) == 0xc0);
// @fnv 0x00d27820''')
        change('// @fnv 0x00d27ac0', '''static_assert(sizeof(ConstraintPointer) == 4);
static_assert(sizeof(ConstraintInternal) == 0x30);
static_assert(offsetof(Entity, slaves) == 0xb4 && offsetof(Entity, runtime) == 0xc0);
// @fnv 0x00d27ac0''')
        s = ('#include "hkArray.h"\n'
             'const unsigned short FnvConstraint::extraBytes[8] = {0, 80, 208, 288, 80, 160, 288, 368};\n' + s)
    else:
        return s
    return HEADER + s
