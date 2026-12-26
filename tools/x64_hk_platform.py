"""Win32 platform writer, conversion cache, and layout visited table."""
from x64_hk_layout import PLATFORM, UTIL
from x64_hk_pack import PACK

LAYOUT = UTIL + 'hkstructurelayout.cpp'


def port_hk_platform(source, path):
    def change(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'{path}: expected one {old!r}')
        source = source.replace(old, new)

    def span(first, last, replacement=''):
        begin = source.index(first)
        change(source[begin:source.index(last, begin)], replacement)

    if path == PLATFORM:
        expected = ('e02a40', 'e02a70', 'e02c70', 'e02bb0', 'e02cb0', 'e02d40', 'e02de0', 'e02e40', 'e02a80')
        if [x for x in source.splitlines() if x.startswith('// @fnv ')] != [
                '// @fnv 0x00' + addr for addr in expected]:
            raise ValueError('Review platform writer methods')
        return '#include "fnv_win32_hk_platform.inl"\n'
    if path == PACK:
        span('struct FUN_00cb18f0_t\n', 'struct MapB8E150\n', '''#include "fnv_win32_hk_sections.h"
struct PackPointerMap : FUN_00cb18f0_t {
    void insert(void* key, int value) {
        FUN_00cb18f0_t::insert(hkMemoryRouter::getInstance().heap(), int(key), value);
    }
    int LookupHashEntry(int key, int missing) const {
        FUN_00cb1930_t view{reinterpret_cast<int*>(m_uiStandInValue), m_iValueAfterStandIn, m_iPairCount};
        return view.LookupHashEntry(key, missing);
    }
};
static_assert(sizeof(PackPointerMap) == 12);
''')
        start = source.index('struct MapB8E150\n')
        tail = source[start:]
        if tail.count('FUN_00cb18f0_t') != 6:
            raise ValueError('Review packfile pointer tables')
        source = source[:start] + tail.replace('FUN_00cb18f0_t', 'PackPointerMap').replace(
            'pMap->unk08', 'pMap->m_iPairCount').replace('map9cp->unk08', 'map9cp->m_iPairCount')
        span('extern int DAT_0102e388;\n\nstruct FUN_00dbdb10_buf', '// @fnv 0x00dbdb10',
             '#include "fnv_win32_hk_platform.h"\n\n')
        span('    FUN_00dbdb10_buf buf;', '\n}\n\nstruct DbFirst', '''    hkPlatformObjectWriter writer(fnvHkHostLayout);
    hkOffsetOnlyStreamWriter stream;
    writer.writeObject(&stream, pointer, static_cast<const hkClass*>(klass), reloc);''')
    if path == LAYOUT:
        span('struct FUN_00cb18f0_Obj\n', 'enum MemberKind\n',
             '#include "fnv_win32_hk_layout.h"\n#include "fnv_win32_hk_ptr_lookup.h"\n#include "hkClass.h"\n')
        span('struct LayoutOptions\n', 'extern "C" void _ReadWriteBarrier();')
        span('struct Arg2\n', 'struct Array\n')
        change('const LayoutOptions& rules, Arg2& classesDone', 'const StructureLayoutRules& rules, FUN_00cb18f0_t& classesDone')
        change('classesDone.hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_insert(i->unk10, (&topLevelClass), 0);',
               'classesDone.insert(*static_cast<hkMemoryAllocator*>(i->unk10), reinterpret_cast<int>(&topLevelClass), 0);')
        change('classesDone.IsMissing(tmp->FUN_00d86910())',
               'classesDone.FindSlot(reinterpret_cast<int>(tmp->FUN_00d86910())) > classesDone.m_iPairCount')
        source = source.replace('rules.pointerBytes', 'rules.m_ucBytesInPointer')
        change('rules.emptyBase', 'rules.m_bEmptyBaseClassOptimization')
        change('rules.reusePadding', 'rules.m_bReusePaddingOptimization')
        source += '''
// @fnv 0x00dc1bb0
void fnvHkComputeOffsets(const StructureLayoutRules& rules, hkClass* klass, FUN_00cb18f0_t& done, int recurse) {
    if (done.FindSlot(reinterpret_cast<int>(klass)) > done.m_iPairCount)
        retargetClassInplace(*reinterpret_cast<NodeListEx*>(klass), rules, done, recurse);
}
'''
    return source
