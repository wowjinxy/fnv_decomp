"""Win32 C90940: checked typed allocator pointer callers and sibling views."""
import re

MONITOR = 'src/havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer'
INSPECT = 'src/havok/common/visualize/process/hkinspectprocess.cpp'
CHAIN = 'src/havok/physics/dynamics/constraint/chain/stiffspring/hkpstiffspringchaindata.cpp'
MOPP = 'src/havok/physics/internal/collide/mopp/builder/'
ASSEMBLER = MOPP + 'assembler/hkpmoppdefaultassembler.cpp'
CACHED = MOPP + 'mediator/cachedshape/hkpmoppcachedshapemediator.cpp'
DISPLAY = 'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer.cpp'
REGISTRY = 'src/staging/blk_00de0000_o2.cpp'
DECLS = {MONITOR+'.cpp': 3, MONITOR+'_ehsc_noehsc_full_variant.cpp': 3,
         INSPECT: 1, CHAIN: 1, ASSEMBLER: 5, CACHED: 1, DISPLAY: 2, REGISTRY: 2}


def port_grow_ptrs(s, path):
    if path not in DECLS:
        return s

    def route(old, allocator, array, stride, check, prefix=''):
        nonlocal s
        call = prefix + 'ResizeAudioStream(' + old + ');'
        if s.count(call) != 1:
            raise ValueError(f'{path}: recheck {call}')
        indent = re.search(r'^( *)' + re.escape(call), s, re.M).group(1)
        s = s.replace(call, '{\n' + indent + '    static_assert(' + check + ');\n' + indent +
                      f'    ::hkArrayUtil::_reserveMore({allocator}, {array}, {stride});\n' + indent + '}')

    decl = r'^(?:__declspec\(nothrow\) |extern "C" )?void (?:__cdecl )?ResizeAudioStream\([^;\n]*\)(?: throw\(\))?;$'
    def remove(m):
        if path.startswith(MONITOR) and m[0].startswith('void __cdecl ResizeAudioStream(hkMemoryAllocator* mem,'):
            return m[0]  # S00e0e4e0_push isn't emitted in either build.
        return ''
    s, count = re.subn(decl, remove, s, flags=re.M)
    if count != DECLS[path]:
        raise ValueError(f'{path}: recheck {count} declarations')
    if path.startswith(MONITOR):
        route('&alloc, this, sizeof(S_e0ce00_Block)', 'alloc', 'this', 'sizeof(S_e0ce00_Block)',
              'sizeof(S_e0ce00_Block)==36 && offsetof(S_e0ce00_Array, m_iCapacityState)==8')
        route('holder->m_heap, &arr, 4', '*holder->m_heap', '&arr', '4',
              'sizeof(*arr.m_data)==4 && offsetof(Array_e10630, m_iCapacityState)==8')
        # E0F04B / E0F083 / E0F145 / E0F17D: debug allocator, not heap.
        debug = 'debugHeap(r)' if path == MONITOR+'.cpp' else 'monitorDebugHeap(r)'
        first = '&debugHeap(r)' if path == MONITOR+'.cpp' else '(hkMemoryAllocator*)(&monitorDebugHeap(r))'
        route(first+', this, 1', debug, 'this', '1', 'offsetof(FUN_00e108b0, capacity)==8 && sizeof(*data)==1')
        route('r->heap(), this, 8', 'r->heap()', 'this', '8',
              'offsetof(S_e0d980_Arr, cap)==8 && sizeof(S_e0d980_Item)==8')
        route('&heap, this, 12', 'heap', 'this', '12',
              'offsetof(RecordArray, capacity)==8 && offsetof(RecordArray, local)==12 && sizeof(Record)==12')
        route('&allocator, this, sizeof(T)', 'allocator', 'this', 'sizeof(T)',
              'sizeof(T)==4 && offsetof(FrameTickArrayBase<T>, m_iCapacityState)==8')
    elif path == INSPECT:
        route('&alloc, this, sizeof(T)', 'alloc', 'this', 'sizeof(T)',
              'sizeof(T)==8 && offsetof(hkArrQLocalForm<T>, m_iCapacityState)==8')
    elif path == CHAIN:
        route('alloc->m_heap, this, sizeof(int)', '*alloc->m_heap', 'this', 'sizeof(int)',
              'sizeof(int)==4 && offsetof(hkInplaceIntArray32, m_kStorage)==12')
    elif path == CACHED:
        route('reinterpret_cast<hkMemoryAllocator*>(pGrow->m_heap), pList, 0x6c', '*pGrow->m_heap', 'pList',
              'sizeof(Entry_00dd5b00)', 'sizeof(Entry_00dd5b00)==108 && offsetof(Vec_00dd5b00, m_uCapFlags)==8')
    elif path == DISPLAY:
        route('holder->m_heap, list, 4', '*holder->m_heap', 'list', '4',
              'sizeof(*list->m_data)==4 && offsetof(SpawnList, m_capBits)==8')
        route('&reinterpret_cast<hkMemoryAllocator&>(router->heap()), &arr, 4', 'router->heap()', '&arr', '4',
              'sizeof(*arr.m_data)==4 && sizeof(arr)==12')
    elif path == REGISTRY:
        route('reinterpret_cast<hkMemoryAllocator*>(router->m_heap), &array, sizeof(T)', '*router->m_heap',
              '&array', 'sizeof(T)', 'sizeof(T)==8 && sizeof(array)==12')
        route('reinterpret_cast<hkMemoryAllocator*>(holder->m_heap), list, 4', '*holder->m_heap', 'list', '4',
              'sizeof(*list->data)==4 && offsetof(S00df2640_list, capBits)==8')
    elif path == ASSEMBLER:
        # E08320: both views append 8-byte pairs. Source and destination
        # have opposite parameter ordering in the two C++ overloads.
        route('h->m_heap, originalCommands, 8', '*h->m_heap', 'originalCommands', '8',
              'sizeof(Pair)==8 && sizeof(*originalCommands)==12')
        route('&heap, newCommands, sizeof(BvFixup)', 'reinterpret_cast<hkMemoryAllocator&>(heap)',
              'newCommands', 'sizeof(BvFixup)', 'sizeof(BvFixup)==8 && sizeof(*newCommands)==12')
        route('router.m_heap, (&self), sizeof(T)', '*router.m_heap', '&self', 'sizeof(T)',
              'sizeof(T)==4 && sizeof(self)==12')
        route('(hkMemoryAllocator*)s->m_heap, this, 4', '*s->m_heap', 'this', '4',
              'sizeof(*data)==4 && offsetof(P154Array, capacity)==8')
        route('(hkMemoryAllocator*)s->m_heap, this, 8', '*s->m_heap', 'this', '8',
              'sizeof(*data)==8 && offsetof(P154PairArray, capacity)==8')
        route('holder->m_heap, list, 8', '*holder->m_heap', 'list', '8',
              'sizeof(PairEntry)==8 && offsetof(PairList, m_capBits)==8', 'fnv_00e08240::')
        route('(void*)holder->m_heap, vector, 8', '*holder->m_heap', 'vector', '8',
              'sizeof(*vector->unk00)==8 && offsetof(S_00e08470_Vector, unk08)==8')
        route('router->m_heap, &entries, 8', '*router->m_heap', '&entries', '8',
              'sizeof(HelperEntry)==8 && offsetof(EntryArray, m_iCapacityState)==8')
    return '#include <cstddef>\n#include "hkArray.h"\n' + s
