"""Win32 pointer table reset and removal; preserve each typed caller's layout."""
from x64_hk_pack import POINTER_MAP

VIEW = 'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer'
SIM = 'src/havok/physics/dynamics/world/simulation/'
SER = 'src/havok/common/serialize/'
STAGE = 'src/staging/blk_'


def port_hk_reset(source, path):
    def change(old, new=''):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Check {path}: expected one {old!r}, got {source.count(old)}')
        source = source.replace(old, new)

    def cut(start, stop, new=''):
        pos = source.index(start)
        change(source[pos:source.index(stop, pos)], new)

    if path == POINTER_MAP:
        cut('struct FUN_00cb1a60_t\n', 'struct FUN_00cb1e40_arg_t')
        cut('struct hkMapOperatorsCB19\n', 'struct hkMapPairCB1E\n')
        return source
    if path in (VIEW + '.cpp', VIEW + '_gs_ehsc_nogs_noehsc_variant.cpp'):
        cut('struct FUN_00cb1a60_t\n', 'struct FUN_00d653e0_cls\n')
        change('FUN_00cb1a60_t sub54;', 'FUN_00cb18f0_t sub54;')
        change('void ResetEntries_Thunk();\n};',
               'void ResetEntries_Thunk();\n};\nstatic_assert(offsetof(FUN_00d653e0_cls, sub54) == 0x54);')
        if path == VIEW + '.cpp':
            change('sub54.ResetEntries();', 'sub54.clear();')
    elif path == SER + 'data/dict/hkdataobjectdict.cpp':
        cut('struct hkMapPairDC90\n', 'struct hkLinkDC90\n')
        change('int first = m_pHashFunction.m_kPrimitiveElement[it].val;',
               'int first = m_pHashFunction.valueAt(it);')
        change('&m_pHashFunction.m_kPrimitiveElement[it].val;', '&m_pHashFunction.valueAt(it);')
        cut('    int m_iThirdValue;\n    int m_10;\n    int m_14;\n    int m_18;\n    void ResetEntries();',
            '    void Reset();', '    FUN_00cb18f0_t keys;\n    int m_18;\n')
        change('reinterpret_cast<FUN_00dc8fc0_Class*>(reinterpret_cast<char*>(this) + 0xc)->ResetEntries();',
               'keys.clear();')
    elif path == SER + 'packfile/hkpackfiledata.cpp':
        change('    void ResetEntries();', '    void ResetEntries() { fnvHkClearKeys(data, capacity, lastIndex); }')
    elif path == SIM + 'continuous/hkpcontinuoussimulation_ehsc_noehsc_variant.cpp':
        change('void clear();\nvoid ClearAndRelease(hkMemoryAllocator&a);',
               'void clear() { fnvHkClearKeys(m_kPrimitiveElement, m_iCapacityFlags, m_iPairCount); }\n'
               'void ClearAndRelease(hkMemoryAllocator&a);')
    elif path == SIM + 'multithreaded/hkpmultithreadedsimulation.cpp':
        change('    void ResetEntries();', '    void ResetEntries() { fnvHkClearKeys(m_pData, m_04, m_iArrayLength); }')
    elif path == STAGE + '00dc0000_o2.cpp':
        cut('template <class K, class V, class O> class HashEntryTable\n',
            'extern "C" void __cdecl hkpConstraintConstructionKit_computeConstraintInfo')
        cut('struct D2B3D0Map\n', 'extern int DAT_010d8094;')
        return '#include "fnv_win32_hk_stat_reset.inl"\n' + source
    elif path == STAGE + '00d60000_o2.cpp':
        cut('class FUN_00ddf050_cls\n', 'class hkDisplayHandlerD633\n')
        change('FUN_00ddf050_cls m_pStreamWriter;', 'FnvHkStats::Collector m_pStreamWriter;')
        cut('    m_pStreamWriter.ClearContainer();', 'namespace fnv_00d63400 {', '''    auto& stream = m_pStreamWriter;
    stream.clearStream();
    stream.beginWalk(0);
    for (int i = 0; i < m_iValueAtOffset0C->m_numWorlds; ++i)
        stream.addReferencedObject("World", m_iValueAtOffset0C->m_ppWorlds[i], 0);
    stream.endWalk();
    if (stream.m14.m_iElementCount > 0 && stream.m14.m_data)
        m_pDisplayHandler->WriteOutput(stream.m14.m_data, stream.m14.m_iElementCount);
}
// step receives the process subobject, eight bytes into the viewer.
static_assert(offsetof(FUN_00d63370_class, m_pStreamWriter) == 0x20);
static_assert(offsetof(hkpPhysicsContext, m_ppWorlds) == 0x6c && offsetof(hkpPhysicsContext, m_numWorlds) == 0x70);

''')
        cut('namespace FUN_00ddf240 {\n// 0x00ddf240', 'namespace FUN_00d63340 {')
        change('FUN_00ddf240::StreamStatisticsCollectorState m_worldMemory;\n};',
               'FnvHkStats::Collector m_worldMemory;\n};\n'
               'static_assert(offsetof(hkpWorldMemoryViewer, m_worldMemory) == 0x28 && sizeof(hkpWorldMemoryViewer) == 0x54);')
        return '#include "fnv_win32_hk_stats.h"\n' + source
    else:
        return source
    return '#include "fnv_win32_hk_ptr_lookup.h"\n' + source
