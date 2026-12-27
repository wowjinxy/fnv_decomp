"""One Win32 owner for the E0D640 thread report and its private helpers."""
import re

from x64_hk_indent import VARIANTS


def port_summary(s, path):
    if path not in VARIANTS:
        return s
    for start, address, check in (
            ('// @fnv 0x00e0c700', 'e0c700', 'reduceMainTree(node->children[i]'),
            ('struct S00e0d180_Node;', 'e0d180', 'mergeSubTree(dst, src, lvl,'),
            ('extern "C" void __cdecl reduceMainTree', 'e0d280', 'mergeSubTree(mainTree, subTree,'),
            ('struct Node_e0c8e0\n', 'e0c8e0', 'node->counts[7]'),
            ('struct SubObject\n', 'cc01a0', 'unk08->invoke(&value, 1);'),
            ('// @fnv 0x00e0c860', 'e0c860', 'node->m_children.GetLogicalSize()'),
            ('struct PrintArray\n', 'e0d2c0', 'line.FUN_00cc0630(&pad);')):
        i = s.index(start)
        j = s.index('\n}', s.index('// @fnv 0x00' + address, i)) + 2
        if check not in s[i:j] or s[i:j].count('// @fnv ') != 1:
            raise ValueError(f'{path}: check {address}')
        s = s[:i] + s[j:]
    # Only E0D180 calls the hint lookup. Its artificial wrapper has no
    # caller and invents a global for the owner passed in EDI.
    i = s.index('struct S00e0c690_entry')
    j = s.index('\n}', s.index('unsigned char __cdecl S00e0c690_Wrap', i)) + 2
    assert s[i:j].count('// @fnv ') == 1 and s.count('S00e0c690_Wrap') == 1
    assert '// @fnv 0x00e0c690' in s[i:j] and 'g_00e0c690_owner' in s[i:j]
    s = s[:i] + s[j:]
    if path == VARIANTS[-1]:
        return s
    merge = 'hkMonitorStreamAnalyzer_mergeTreesForCombinedThreadSummary'
    assert s.count(merge) == 2
    i = s.index('void __cdecl ' + merge + '(')
    s = s[:i] + s[s.index(';', i) + 1:]
    s = s.replace(merge + '(arr.m_data', 'FnvHkStats::mergeTrees(arr.m_data')
    assert merge not in s
    placement = 'inline void* operator new(size_t, void* p)\n{\n    return p;\n}'
    assert s.count(placement) == 1
    s = s.replace(placement, '')  # <new> provides placement construction.
    i = s.index('namespace fnv_00e0d640 {')
    end = '}  // namespace fnv_00e0d640'
    j = s.index(end, i) + len(end)
    if s[i:j].count('hkOstream_printf(&buf,') != 5 or s[i:j].count('// @fnv ') != 1:
        raise ValueError(f'{path}: check E0D640')
    s = s[:i] + s[j:]
    i = s.index('struct CfgObj\n')
    j = s.index('\n};', i) + 3
    s = s[:i] + 'using CfgObj = FnvHkStats::SummaryOptions;' + s[j:]
    if 'CfgObj* cfgp' in s:
        s = re.sub(r'\bcfgp\b', 'pCfg', s)
    for old, new in [('f04', 'column'), ('f08', 'indent'), ('f0c', 'depthStep'),
                     ('b10', 'partial'), ('b1a', 'tabs')]:
        assert s.count('pCfg->' + old) == 1
        s = s.replace('pCfg->' + old, 'pCfg->' + new)
    name = 'hkMonitorStreamAnalyzer_showCombinedThreadSummaryForSingleFrame'
    decl = 'void __cdecl ' + name + '(void* node, int numThreads, int numSpus, void* os, CfgObj* options);'
    call = name + '(arr.m_data[0], numThreads, numSpus, stream, pCfg);'
    assert s.count(decl) == s.count(call) == 1
    s = s.replace(decl, 'static_assert(offsetof(TimerObj, m_children)==48 && offsetof(TimerObj, m_name)==76);')
    s = s.replace(call, '''FnvHkStats::showFrame(arr.m_data[0],
                            numThreads, numSpus, static_cast<hkOstream*>(stream), pCfg);''')
    i = s.index('struct AggObj\n')
    j = s.index('struct AggArray\n', i)
    assert 'ext_init(parent, name, type)' in s[i:j] and 'ext_free(unk00)' in s[i:j]
    s = s[:i] + 'using AggObj = FnvHkStats::Node;\n' + s[j:]
    for marker, token in [('void __cdecl ext_merge(', 'ext_merge(sum->unk04,'),
                          ('void __cdecl ext_show(', 'ext_show(outstream,'),
                          ('// @fnv 0x00e0d880', 'hkMakeSumRecursive((int)dst, item);')]:
        i = s.index(marker)
        j = s.index('\n}', i) + 2
        assert token in s[i:j]
        s = s[:i] + s[j:]
    for var in ('sum', 'sum2'):
        s, n = re.subn(r'AggObj ' + var + r';\s+' + var + r'\.hkMonitorStreamAnalyzer_Node_ctor\(0, "Sum", 1\);',
                       f'AggObj {var}(nullptr, "Sum", 1);', s)
        assert n == 1
        s = s.replace(var + '.hkMonitorStreamAnalyzer_Node_dtor();', var + '.clearChildren();')
    s = s.replace('obj = obj->hkMonitorStreamAnalyzer_Node_ctor(0, "", 1);',
                  'obj = ::new (obj) AggObj(nullptr, "", 1);')
    s = s.replace('obj->hkMonitorStreamAnalyzer_Node_dtor();', 'obj->clearChildren();')
    s, n = re.subn(r'hkMakeSumRecursive\(([^,]+), ([^;]+)\);',
                   r'FnvHkStats::sumChildren(\1, reinterpret_cast<const AggObj*>(\2));', s)
    assert n == 3
    s, n = re.subn(r'hkWriteRec\(stream, ([^,]+), 0, (time|one)\);',
                   r'FnvHkStats::writeTree(static_cast<hkOstream*>(stream), reinterpret_cast<const AggObj*>(\1), 0, \2);', s)
    assert n == 3
    assert 'obj->hkMonitorStreamAnalyzer_Node_' not in s
    include = 'fnv_win32_hk_summary.inl' if path == VARIANTS[0] else 'fnv_win32_hk_summary.h'
    return f'#include <new>\n#include "{include}"\n' + s
