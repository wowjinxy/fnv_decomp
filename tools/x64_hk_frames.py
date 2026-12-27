"""Bind the Win32 monitor's frame capture and both report paths to one analyzer."""
from x64_hk_indent import VARIANTS


def port_frames(s, path):
    if path not in VARIANTS:
        return s
    primary = path == VARIANTS[0]

    def remove(start, addr, replacement=''):
        nonlocal s
        i = s.index(start)
        j = s.index('\n}', s.index('// @fnv 0x00' + addr, i)) + 2
        if s[i:j].count('// @fnv ') != 1:
            raise ValueError(f'{path}: recheck frame helper {addr}')
        s = s[:i] + replacement + s[j:]

    remove('struct Bins\n', 'e0c5e0')
    remove('struct S_e0ce00_Block\n', 'e0ce00')
    remove('class FUN_00e0c320_cls\n', 'e0c320')
    remove('// FUN_00e0ccf0 - a member', 'e0ccf0')
    if path != VARIANTS[2]:
        for addr in ('00e0f800', '00e0f710'):
            ns = 'namespace fnv_' + addr
            i = s.index(ns + ' {')
            end = '}  // ' + ns
            j = s.index(end, i) + len(end)
            assert s[i:j].count('// @fnv ') == 1 and 'hkMonitorStreamAnalyzer_resetNumThreads' in s[i:j]
            s = s[:i] + s[j:]
        # E0D100 was emitted twice, once via the synthetic CallCreate wrapper.
        i = s.index('namespace fnv_00e0d100 {')
        end = '}  // namespace fnv_00e0d100'
        j = s.index(end, i) + len(end)
        assert s[i:j].count('// @fnv ') == 1 and 'CallCreate(' in s[i:j]
        s = s[:i] + s[j:]
        remove('struct AccumNode\n', 'e0e630')
        remove('struct S00e0ee00_ChildrenLocalForm\n' if primary else
               'typedef hkArray<E0C860Node*> S00e0ee00_Children;', 'e0ee00')

    assert s.count('DAT_011bdd84') == 5
    s = s.replace('extern float DAT_011bdd84;', 'namespace FnvHkStats { extern float monitorFrameTime; }')
    s = s.replace('DAT_011bdd84', 'FnvHkStats::monitorFrameTime')
    i = s.index('void* __cdecl hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames(')
    j = s.index('\n};', s.index('struct FUN_00e0d0a0_s\n', i)) + 3
    assert '// @fnv ' not in s[i:j]
    s = s[:i] + ('#include "fnv_win32_hk_frames.inl"\n' if primary else '') + s[j:]

    start = 'void __cdecl hkMonitorStreamAnalyzer_writeStatisticsDetailsToTga(void* nodeList'
    if not primary:
        remove(start, 'e0f5e0')
        return s

    i = s.index('struct FUN_00e10630_cls\n')
    j = s.index('    Array_e10630 arr;', i)
    s = s[:i] + '''// @fnv 0x00e10630
void FnvHkStats::Analyzer::writeStatistics(int a1, int a2)
{
''' + s[j:]
    i = s.index('// @fnv 0x00e10630')
    j = s.index('\n}', i)
    t = s[i:j].replace('this->m_count04', 'threads.getSize()')
    t = t.replace('this->m_18, this->m_1c, a2, this->m_20', 'cpus, spus, a2, reinterpret_cast<int>(overview)')
    s = s[:i] + t + s[j:]
    i = s.index(start)
    j = s.index('struct TempArray830\n', i)
    s = s[:i] + '''struct PixelSource;
void __cdecl hkMonitorStreamAnalyzer_writeStatisticsDetailsToTga(int, PixelSource*, int, E0C150Stream*, int);
''' + s[j:]
    i = s.index('struct Owner830\n')
    j = s.index('    TempArray830 temp;', i)
    s = s[:i] + '''// @fnv 0x00e0f5e0
void FnvHkStats::Analyzer::drawThreadsToTga(void* input, int outStream)
{
''' + s[j:]
    i = s.index('struct TempArray830\n')
    j = s.index('\n}', s.index('// @fnv 0x00e0f5e0', i))
    t = s[i:j].replace('int iCount = count;', 'int iCount = threads.getSize();')
    t = t.replace('hkMemoryRouter_getInstance()->heap()', 'hkMemoryRouter::getInstance().heap()')
    t = t.replace('hkArrayUtil__reserve(&heap,', 'hkArrayUtil::_reserve(heap,')
    t = t.replace('FUN_00e0d0a0_s* p = (FUN_00e0d0a0_s*)temp.data[j];', 'Node* p = static_cast<Node*>(temp.data[j]);')
    t = t.replace('p->hkMonitorStreamAnalyzer_Node_dtor();', 'p->clearChildren();')
    t = t.replace('(&temp, input, this, outStream, 0);',
                  '(reinterpret_cast<int>(&temp), static_cast<PixelSource*>(input), '
                  'reinterpret_cast<int>(this), reinterpret_cast<E0C150Stream*>(outStream), 0);')
    s = s[:i] + t + s[j:]
    call = 'hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames(this, i, S_Flag())'
    assert s.count(call) == 2
    return s.replace(call, 'makeStatisticsTreeForMultipleFrames(this, i, false)')
