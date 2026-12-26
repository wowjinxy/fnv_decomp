"""Verified Win32 allocation-size calls and the collector's visited-object map."""
import re

from x64_hk_stats import COLLECTOR, STATS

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
        return SIZE_HEADER + source
    if path == STATS + 'hkstatisticscollector.cpp':
        change('int __cdecl hkStatisticsCollector_getAllocatedSize(void* p, int size);')
        change('extern "C" int __cdecl hkStatisticsCollector_getAllocatedSize(const char* p, int size);')
        change('int __cdecl hkStatisticsCollector_getAllocatedSize(int p, int size);')
        change('iResult = hkStatisticsCollector_getAllocatedSize(p, size);',
               'iResult = hkStatisticsCollector_getAllocatedSize(reinterpret_cast<const void*>(p), size);')
        change('}  // namespace fnv_00d06f80')
        change('namespace fnv_00d06f80 {')
        change('hkStatisticsCollector_getAllocatedSize(const char* p, int size)',
               'hkStatisticsCollector_getAllocatedSize(const void* p, int size)')
        change('hashes it through the allocator', 'queries its allocated byte count')
        change('hkMemoryRouter* __cdecl hkMemoryRouter_getInstance();')
        change('= hkMemoryRouter_getInstance();', '= &hkMemoryRouter::getInstance();', 4)
        change('(&hkMemoryRouter_getInstance()->heap())->', 'hkMemoryRouter::getInstance().heap().')
        change('void* __cdecl FUN_00ec44d0(void* dst, const void* src, unsigned int count);')
        change('FUN_00ec44d0(newData, array->m_pData,',
               'if (array->m_uCap) std::memmove(newData, array->m_pData,')
        cut('struct Tail\n', 'struct FUN_00d06d90_cls\n')
        change('return ((Tail*)r)->Process();', 'return GetObjectSize(static_cast<const hkClass*>(r));')
        cut('struct FUN_00d06e10_src\n', 'class FUN_00d06e10_cls')
        change('int len = ((FUN_00d06e10_src*)cls)->Read();',
               'int len = GetObjectSize(reinterpret_cast<const hkClass*>(cls));')
        # D06E60: seven-character fields, including padding.
        for addr, text in ((0x10cce5c, 'Object '), (0x10cce54, 'Normal '), (0x10cce4c, "Alloc'd"),
                           (0x10cce44, 'Array  '), (0x10cce3c, 'Other  '), (0x106f148, 'Unknown')):
            change(f'extern const char str_{addr:08x}[];')
            change(f'return str_{addr:08x};', f'return "{text}";')
        return SIZE_HEADER + '#include "fnv_win32_hk_classes.h"\n#include <cstring>\n' + source
    if path != COLLECTOR + '.cpp':
        return source

    # DDF170 and DDF240 share the same map as both recursive walks.
    change('    void EnsureCapacity(void* allocator, int zero);')
    change('    SpawnedHandle m_20;', '    FnvHkStats::Seen m_20;')
    cut('    SpawnedHandle* pHandle2 = &m_20;', '    pHandle->SetSizeAndGrow(0);', '    m_20.init();\n')
    cut('struct SpawnedSub\n', 'struct SpawnedRoot\n')
    change('    SpawnedSub m_sub;', '    FnvHkStats::Seen m_sub;')
    cut('    SpawnedSub* pSub = &m_sub;', '    hkMemoryRouter* pHolder2', '    m_sub.finish();\n')
    cut('struct Sub20_cls\n', 'typedef void(__thiscall* VSlot8)')
    change('    Sub20_cls m_20;', '    FnvHkStats::Seen m_20;')
    cut('struct Param1\n', 'struct FUN_00ddfab0_cls\n')
    change('    Sub20 m_20;', '    FnvHkStats::Seen m_20;')
    for start in ('    Sub20_cls* sub = &m_20;', '    if (m_20.LookupHashEntry(obj, 0) != 0)'):
        cut(start, '    if ((flags & 1) == 0)', '    if (!m_20.remember(obj))\n        return;\n')
    change('Param1* cls, int fieldName', 'const hkClass* cls, int fieldName', 2)
    change('cls->FUN_00d470d0()', 'GetObjectSize(cls)')
    change('hkStatisticsCollectorUtil_addClassContentsAll(obj, cls, this);',
           '::hkStatisticsCollectorUtil_addClassContentsAll(reinterpret_cast<void*>(obj), cls, this);', 2)
    for addr in ('ddf170', 'ddf240', 'ddfa10', 'ddfab0'):
        decl = 'struct FUN_00' + addr + '_cls'
        end = source.index('\n};', source.index(decl)) + 3
        field = 'm_sub' if addr == 'ddf240' else 'm_20'
        name = 'FUN_00' + addr + '_cls'
        check = f'\nstatic_assert(offsetof({name}, {field}) == 0x20 && sizeof({name}) == 0x2c);\n'
        source = source[:end] + check + source[end:]
    return '''#include <cstddef>
#include "fnv_win32_hk_seen.h"
#include "fnv_win32_hk_classes.h"
void __cdecl hkStatisticsCollectorUtil_addClassContentsAll(void*, const hkClass*, void*);
''' + source
