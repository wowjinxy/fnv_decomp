"""Win32 command stream and monitor trees. Each mapped method has one owner."""
from x64_hk_string_calls import MONITOR, STAGE, STATS

COLLECTOR = STATS + 'stream/hkstreamstatisticscollector'
TREE = COLLECTOR + '_ehsc_noehsc_variant.cpp'
NEW_NODE = STAGE + '00dc0000_o2_welding.cpp'


def port_hk_stats(source, path):
    def change(old, new='', count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} {old!r}, got {source.count(old)}')
        source = source.replace(old, new)

    def cut(first, last, replacement=''):
        start = source.index(first)
        change(source[start:source.index(last, start)], replacement)

    def only(address):
        if source.count('// @fnv ') != 1 or '// @fnv 0x00' + address not in source:
            raise ValueError('Check statistics unit ownership: ' + path)

    if path in (MONITOR + '.cpp', MONITOR + '_ehsc_noehsc_full_variant.cpp'):
        # Only the primary unit maps these two. Both used to emit them.
        for addr in ('e0d000', 'e0d0a0'):
            start = 'namespace fnv_00' + addr + ' {'
            end = '}  // namespace fnv_00' + addr
            body = source[source.index(start):source.index(end) + len(end)]
            if '// @fnv 0x00' + addr not in body:
                raise ValueError('Check analyzer node: ' + path)
            change(body)
        if path == MONITOR + '.cpp':
            source += '\n#include "fnv_win32_hk_node.inl"\n'
        return source
    if path == TREE:
        # The only mapped code in 1753 is makeTree; _newNode is owned by 2852.
        only('ddf740')
        return '#include "fnv_win32_hk_tree.inl"\n'
    if path == NEW_NODE:
        only('ddf070')
        cut('struct S_00ddecf0_Heap;', 'hkArrayBase<S00ddf070_StringPtr>* volatile',
            '#include "fnv_win32_hk_newnode.inl"\n')
        change('hkArrayBase<S00ddf070_StringPtr>', 'FnvHkStats::Names')
        change('S00ddf070_Node* volatile', 'FnvHkStats::Node* volatile', 2)
        change('g00ddf070_out = _newNode(', 'g00ddf070_out = FnvHkStats::add(')
        return source
    if path != COLLECTOR + '.cpp':
        return source
    cut('inline void* operator new(size_t, void* p)', 'extern int DAT_010d8040;',
        '#include "fnv_win32_hk_statistics.inl"\n\n')
    cut('struct FUN_00ddeff0\n', 'struct FUN_00ddf640_Cls')
    cut('struct BSAudio;\n', 'union Swap16', '''#include "fnv_win32_hk_stats.h"
#include "fnv_win32_hk_pack.h"
using hkArrayCharLocalForm = FnvHkStats::Commands;
''')
    cut('struct Record\n', '// Copies n bytes', 'using Obj = FnvHkStats::Collector;\n')
    change('Record* pRecord = (Record*)', 'FnvHkStats::Command* pRecord = (FnvHkStats::Command*)')
    change('Record* rec = (Record*)', 'FnvHkStats::Command* rec = (FnvHkStats::Command*)')
    change('void Obj::hkStreamStatisticsCollector_setDataByCopying',
           'void FnvHkStats::Collector::hkStreamStatisticsCollector_setDataByCopying')
    change('void __cdecl ResizeAudioStream(void* mem, void* array, int sizeElem);')
    change('hkMemoryRouter* pAudioMgr = audio();', 'auto& heap = hkMemoryRouter::getInstance().heap();')
    change('ResizeAudioStream(pAudioMgr->m_heap, stream, 1)', 'hkArrayUtil::_reserveMore(heap, stream, 1)')
    change('hkArrayUtil__reserve((hkMemoryAllocator*)&alloc,', 'hkArrayUtil::_reserve(alloc,')
    change('hkRouterDDF9::heap(hkRouterDDF9::hkMemoryRouter_getInstance())', 'hkMemoryRouter::getInstance().heap()', 2)
    change('audio()->', 'hkMemoryRouter::getInstance().', 2)
    cut('inline hkMemoryRouter* holderGet()', 'struct SpawnedHandle')
    change('holderGet()->', 'hkMemoryRouter::getInstance().')
    change('extern hkMemoryRouter* __cdecl hkMemoryRouter_getInstance();')
    change('hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() throw();', count=2)
    change('hkMemoryRouter* hkMemoryRouter_getInstance();')
    change('= hkMemoryRouter_getInstance();', '= &hkMemoryRouter::getInstance();', 5)
    return source
