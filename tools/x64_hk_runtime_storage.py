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
    # Keep the job argument type used by external methods. Copy the payload
    # into the common slot, without treating either struct as the other.
    queue = queue.replace('S_00d05020_Queue', 'hkQueue128').replace('S_00d05020_Job* m_data;', 'S_00d056a0_Elem* m_data;')
    for index in ('m_pFirstNode', 'm_pTail++'):
        queue = queue.replace(f'm_data[{index}] = element;',
                              f'std::memcpy(&m_data[{index}], &element, sizeof(element));')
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
    return '#include <cstring>\n' + s + '''
static_assert(offsetof(Registry, buckets) == 0x2c);
static_assert(offsetof(S_00d05020_DynamicData, m_kQueues) == 0x2c);
static_assert(sizeof(Item) == 128);
'''


def port_memory_copy(s, path):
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
        s = _job_queue(s)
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
