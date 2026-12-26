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

    if path == 'src/havok/common/base/system/error/hkdefaulterror.cpp':
        cut('struct FUN_00626490_Class\n', 'struct S_00d2b3e0_Mgr\n',
            '#include "fnv_win32_hk_error_filter.inl"\n')
        cut('struct FUN_00d2b5b0_Class\n', 'struct Bool8\n')
        return source
    if path == STAGE + '00620000_od.cpp':
        cut('struct FUN_00626560_Class\n', 'struct FUN_00626660_Class\n')
        cut('struct FUN_00626630_Class\n', 'struct Holder\n')
        cut('struct S_006265c0_Q\n', 'struct C626680Element\n')
        cut('struct FUN_00626630\n', 'struct GameSettingStub\n')
        cut('struct TagA626\n', 'struct Node626930;')
        return '#include "fnv_win32_hk_error_keys.inl"\n' + source
    if path == 'src/havok/unplaced/havokstream.cpp':
        cut('struct FUN_006264d0\n', '// @fnv 0x00625650')
        change('((FUN_006264d0*)((char*)this + 0x14))->FUN_006264d1();',
               'reinterpret_cast<FnvHkErrorKeys*>(reinterpret_cast<char*>(this) + 0x14)->reset();')
        cut('struct FUN_00625bd0_class\n', 'extern int DAT_0104dfb4;',
            '// @fnv 0x00625bd0\nFnvHkErrorKeys::~FnvHkErrorKeys() = default;\n\n')
        cut('struct FUN_006264b0_Class\n', '// HavokError: shared header lacks the SetErrorCode')
        change('((FUN_006264b0_Class*)((char*)this + 0x14))->hkPointerMap_int_int_hkContainerHeapAllocator_remove(id);',
               'reinterpret_cast<FnvHkErrorKeys*>(reinterpret_cast<char*>(this) + 0x14)->enable(id);')
        change('((FUN_00626470_Class*)((char*)this + 0x14))->hkPointerMap_int_int_hkContainerHeapAllocator_insert(id, 1);',
               'reinterpret_cast<FnvHkErrorKeys*>(reinterpret_cast<char*>(this) + 0x14)->disable(id, 1);')
        cut('struct FUN_00626490_Class\n', '// HavokError: shared header lacks the isEnabled')
        change('FUN_00626490_Class m_sub;', 'FnvHkErrorKeys m_sub;')
        change('m_sub.hkPointerMap_int_int_hkContainerHeapAllocator_getWithDefault(b, 0)', 'm_sub.get(b, 0)')
        cut('class FUN_00625bd0\n', '// HavokError: shared header lacks FUN_00625bf0')
        change('FUN_00625bd0 m_kRef;\n};',
               'FnvHkErrorKeys m_kRef;\n};\nstatic_assert(offsetof(FUN_00625b40, m_kRef) == 0x14);')
        return '#include "fnv_win32_hk_error_keys.h"\n' + source
    if path == POINTER_MAP:
        cut('struct FUN_00cb1ac0_Obj\n', 'class FUN_00cb2000_cls\n')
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
