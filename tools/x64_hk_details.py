"""E106C3 uses the seven-argument E0FEC0 timer report, not a second global."""
from x64_hk_indent import VARIANTS


def port_details(s, path):
    if path not in VARIANTS:
        return s
    name = 'hkMonitorStreamAnalyzer_writeStatisticsDetails'
    i = s.index('void __cdecl ' + name + '(int outstream')
    j = s.index(';', i) + 1
    assert 'int showMultithreadedSummary' in s[i:j]
    s = s[:i] + s[j:]
    i = s.index('struct Array_e10630\n')
    j = s.index('\n}', s.index('// @fnv 0x00e10630', i)) + 2
    part = s[i:j]
    assert part.count('// @fnv ') == 1 and part.count(name+'(a1, &arr,') == 1
    if path != VARIANTS[0]:
        s = s[:i] + s[j:]
        if path == VARIANTS[1]:
            i = s.index('namespace fnv_00e0fec0 {')
            last = '}  // namespace fnv_00e0fec0'
            j = s.index(last, i) + len(last)
            assert s[i:j].count('// @fnv ') == 1 and s[i:j].count('hkOstream_printf(stream,') == 28
            s = s[:i] + s[j:]
        return s

    part = part.replace('void** m_data;', 'FnvHkStats::Node** m_data;')
    part = part.replace('hkMemoryRouter_getInstance()', '&hkMemoryRouter::getInstance()')
    part = part.replace('arr.m_data[arr.m_iElementCount++] = item;',
                        'arr.m_data[arr.m_iElementCount++] = static_cast<FnvHkStats::Node*>(item);')
    part = part.replace('((FUN_00e0d0a0_s*)item)->hkMonitorStreamAnalyzer_Node_dtor();',
                        'static_cast<FnvHkStats::Node*>(item)->clearChildren();')
    part = part.replace(name+'(a1, &arr,', 'fnv_00e0fec0::'+name+'(a1, &arr,')
    decl = '''static_assert(sizeof(Array_e10630)==12 && offsetof(Array_e10630, m_iElementCount)==4);
namespace fnv_00e0fec0 {
void __cdecl hkMonitorStreamAnalyzer_writeStatisticsDetails(int, void*, int, int, int, int, int);
}
'''
    part = part.replace('struct FUN_00e10630_cls', decl + 'struct FUN_00e10630_cls')
    s = s[:i] + part + s[j:]
    return bind_writer(s)


def bind_writer(s):
    i = s.index('namespace fnv_00e0fec0 {', s.index('// @fnv 0x00e10630'))
    j = s.index('}  // namespace fnv_00e0fec0', i)
    t = s[i:j]
    assert t.count('// @fnv ') == 1 and t.count('hkOstream_printf(stream,') == 28
    start = t.index('struct TimerObj;')
    end = t.index('using AggObj')
    t = t[:start] + '''using TimerObj = FnvHkStats::Node;
using ThreadObj = TimerObj;
using TimerArray = FnvHkStats::Nodes;
using ArrayArg = Array_e10630;
''' + t[end:]
    t = t[:t.index('static_assert(offsetof(TimerObj')] + t[t.index('struct ReportMetrics'):]
    t = t.replace('->m_children', '->children').replace('->m_uiFilterValue', '->values[0]')
    t = t.replace('->m_name', '->name')
    t = t.replace('void* stream = (void*)outstream;', 'auto* stream = reinterpret_cast<hkOstream*>(outstream);')
    t = t.replace('hkOstream_printf(stream,', '::hkOstream_printf(stream,')
    t = t.replace('static_cast<hkOstream*>(stream)', 'stream')
    t = t.replace('(hkMemoryRouter*)hkMemoryRouter_getInstance()', '&hkMemoryRouter::getInstance()')
    t = t.replace('fnv_00e0fec0::hkArrayUtil__reserve((hkMemoryAllocator*)heap,', 'hkArrayUtil::_reserve(*heap,')
    t = t.replace('fnv_zlib_memset(', 'std::memset(')
    t = t.replace('m_stack.m_next.m_storage =', 'm_stack.m_next =')
    t = t.replace('m_stack.m_next.m_storage)', 'm_stack.m_next.val())')
    assert t.count('std::memset(') == 3 and t.count('hkArrayUtil::_reserve(') == 1
    assert t.count('&hkMemoryRouter::getInstance()') == 6
    return '#include <cstring>\n' + s[:i] + t + s[j:]
