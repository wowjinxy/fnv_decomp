"""Verified Win32 allocation-size calls and the collector's visited-object map."""
import re

from x64_hk_stats import STATS

# Call targets verified against D06F80, including the two agent-machine forms.
ARRAY_USERS = {
    'src/havok/common/geometryutilities/mesh/memory/hkmemorymeshshape.cpp',
    'src/havok/physics/collide/agent3/machine/hkpagentmachineutil.cpp',
    'src/havok/physics/collide/shape/compound/collection/list/hkplistshape.cpp',
    'src/havok/physics/collide/shape/compound/collection/simplemesh/hkpsimplemeshshape.cpp',
    'src/havok/physics/collide/shape/deprecated/convexpiecemesh/hkpconvexpiecemeshshape.cpp',
    'src/havok/physics/collide/shape/deprecated/mesh/hkpmeshshape.cpp',
    'src/havok/physics/collide/shape/misc/multiray/hkpmultirayshape.cpp',
    'src/havok/physics/dynamics/collide/hkpsimpleconstraintcontactmgr.cpp',
    'src/havok/physics/dynamics/phantom/hkpaabbphantom.cpp',
    'src/havok/physics/dynamics/phantom/hkpcachingshapephantom.cpp',
    'src/havok/physics/dynamics/phantom/hkpphantom.cpp',
    'src/havok/physics/dynamics/phantom/hkpsimpleshapephantom.cpp',
    'src/havok/physics/dynamics/world/hkpsimulationisland.cpp',
    'src/havok/physics/dynamics/world/hkpworld.cpp',
    'src/havok/physics/dynamics/world/simulation/continuous/hkpcontinuoussimulation.cpp',
    'src/havok/physics/vehicle/tyremarks/hkptyremarksinfo.cpp',
}
SIZE_HEADER = '#include "fnv_win32_hk_stat_size.h"\n'


def port_stat_size(source, path):
    def change(old, new='', count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} {old!r}, got {source.count(old)}')
        source = source.replace(old, new)

    def cut(first, last, replacement=''):
        start = source.index(first)
        change(source[start:source.index(last, start)], replacement)

    if path.endswith('/hkpworldobject.cpp'):
        cut('    const auto report = [&](const char* name, const auto& array, int stride)',
            '    const auto& bounds = m_kCollidable.m_boundingVolumeData;', '''    static_assert(sizeof(hkpLinkedCollidable::CollisionKeyEntry) == 8);
    static_assert(sizeof(WorldObjectProperty) == 16);
    FnvHkStats::reportWorldArray(collector, "CollAgtPtr", m_kCollidable.m_collisionEntries, sizeof(hkpLinkedCollidable::CollisionKeyEntry));
    FnvHkStats::reportWorldArray(collector, "Properties", m_properties);
''')
        for index, stride in (('Aabbs', 32), ('Keys', 4)):
            args = f'"ChildShapeAabbs", bounds.m_pChildShape{index}, count * {stride}, '
            change('collector->AddMemoryChunk(1, ' + args + f'count * {stride});',
                   'collector->addNormalChunk(' + args + '0);')
        source = '#include "fnv_win32_hk_world_stats.h"\n' + source
    if path in ARRAY_USERS:
        source, count = re.subn(
            r'^(?:unsigned int|int|void\*) (?:__cdecl )?hkStatisticsCollector_getAllocatedSize'
            r'\((?:const )?void\* p, (?:unsigned )?int size\)(?: throw\(\))?;', '', source, flags=re.M)
        if count != (2 if path.endswith('/hkpagentmachineutil.cpp') else 1):
            raise ValueError('Check allocation size declarations: ' + path)
        if path.endswith('/hkpworld.cpp'):
            change('int length, void* bounded);', 'int length, int bounded);')
            change('void* bounded = hkStatisticsCollector_getAllocatedSize',
                   'int bounded = hkStatisticsCollector_getAllocatedSize')
        source = SIZE_HEADER + source
    if path == STATS + 'hkstatisticscollector.cpp':
        cut('extern int DAT_0102e388;', 'class Handler\n', '#include "fnv_win32_hk_stat_base.inl"\n')
        cut('struct D06D50Class;', 'namespace fnv_00d06f80 {')
        change('int __cdecl hkStatisticsCollector_getAllocatedSize(int p, int size);')
        change('iResult = hkStatisticsCollector_getAllocatedSize(p, size);',
               'iResult = hkStatisticsCollector_getAllocatedSize(reinterpret_cast<const void*>(p), size);')
        change('}  // namespace fnv_00d06f80')
        change('namespace fnv_00d06f80 {')
        change('hkStatisticsCollector_getAllocatedSize(const char* p, int size)',
               'hkStatisticsCollector_getAllocatedSize(const void* p, int size)')
        change('hashes it through the allocator', 'queries its allocated byte count')
        change('hkMemoryRouter* __cdecl hkMemoryRouter_getInstance();')
        change('= hkMemoryRouter_getInstance();', '= &hkMemoryRouter::getInstance();', 3)
        change('void* __cdecl FUN_00ec44d0(void* dst, const void* src, unsigned int count);')
        change('FUN_00ec44d0(newData, array->m_pData,',
               'if (array->m_uCap) std::memmove(newData, array->m_pData,')
        # D06E60: seven-character fields, including padding.
        for addr, text in ((0x10cce5c, 'Object '), (0x10cce54, 'Normal '), (0x10cce4c, "Alloc'd"),
                           (0x10cce44, 'Array  '), (0x10cce3c, 'Other  '), (0x106f148, 'Unknown')):
            change(f'extern const char str_{addr:08x}[];')
            change(f'return str_{addr:08x};', f'return "{text}";')
        return SIZE_HEADER + '#include "fnv_win32_hk_classes.h"\n#include <cstring>\n' + source
    if path == 'include/hkStatisticsCollector.h':
        return '#include "fnv_win32_hk_stat_base.h"\n'
    if path == 'src/staging/blk_00d00000_o2.cpp':
        # D07070 is the compiler-generated deleting destructor of the abstract
        # collector. Keep the following D070B0 routine, not the old wrapper.
        cut('struct FUN_00d06f70_s\n', '// 0x00d070b0  bare ret')
    if 'hkStatisticsCollector.h"' in source:
        count = {
            'hkmemorymeshshape.cpp': 2, 'hkplistshape.cpp': 1, 'hkpmoppbvtreeshape.cpp': 2,
            'hkpconvexlistshape.cpp': 1, 'hkpconvexpiecemeshshape.cpp': 1, 'hkptransformshape.cpp': 1,
            'hkpentity.cpp': 1, 'hkpworldobject.cpp': 1, 'blk_00d80000_o2.cpp': 1,
        }.get(path.rsplit('/', 1)[-1], 0)
        if count:
            source, n = re.subn(r'collector->(?:beginObject|addChildObject)\(([^;\n]+), (?:0|nullptr)\);',
                                r'collector->addReferencedObject(\1, 0);', source)
            if n != count:
                raise ValueError('Check collector slot +0c: ' + path)
            source = source.replace('    // Slot 3 collects a referenced object; the shared declaration calls this slot beginObject.\n', '')
            for field in ('agentData->m_pCollisionAgent', 'm_childShapes.m_data[index]'):
                source = source.replace('reinterpret_cast<const hkClass*>(' + field + '), 0);', field + ', 0);')
    return source
