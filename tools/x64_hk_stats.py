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
    # The compiler generates the scalar deleting destructor for the actual
    # class. Reject any additional mapped operations before replacing views.
    methods = [int(line.split()[2], 16) for line in source.splitlines() if line.startswith('// @fnv ')]
    if sorted(methods) != [0xddeff0, 0xddf020, 0xddf170, 0xddf240, 0xddf2a0, 0xddf370, 0xddf420,
                           0xddf4d0, 0xddf5a0, 0xddf640, 0xddf680, 0xddf970, 0xddfa10, 0xddfab0, 0xddfb40]:
        raise ValueError('Check stream collector methods: ' + str(methods))
    source = source[:source.index('inline void* operator new(size_t, void* p)')]
    cut('struct VirtualBase\n', 'union Swap16', '''#include "fnv_win32_hk_stats.h"
#include "fnv_win32_hk_pack.h"
using hkArrayCharLocalForm = FnvHkStats::Commands;
''')
    cut('struct Record\n', '// Copies n bytes', 'using Obj = FnvHkStats::Collector;\n')
    change('Record* pRecord = (Record*)', 'FnvHkStats::Command* pRecord = (FnvHkStats::Command*)')
    change('void Obj::hkStreamStatisticsCollector_setDataByCopying',
           'void FnvHkStats::Collector::hkStreamStatisticsCollector_setDataByCopying')
    cut('namespace fnv_00ddfb40 {', '// @fnv 0x00ddf370')
    change('hkMemoryRouter* pAudioMgr = audio();', 'auto& heap = hkMemoryRouter::getInstance().heap();')
    change('ResizeAudioStream(pAudioMgr->m_heap, stream, 1)', 'hkArrayUtil::_reserveMore(heap, stream, 1)')
    return source + '#include "fnv_win32_hk_statistics.inl"\n#include "fnv_win32_hk_stat_stream.inl"\n'
