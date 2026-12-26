"""Win32 relocation storage and cleanup, retaining each caller's record types."""
from x64_hk_pack import BINARY, PACK
from x64_hk_layout import COMMON, COPY
from x64_hk_resources import PRIMARY
from x64_hk_binary_names import port_binary_names

RELOCATION = COMMON + 'serialize/serialize/hkrelocationinfo.cpp'
OBJECT_IO = COMMON + 'visualize/serialize/hkobjectserialize.cpp'


def port_relocations(source, path):
    if path not in (BINARY, PACK, PRIMARY, RELOCATION, COPY, OBJECT_IO):
        return source

    def change(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review relocation in {path}: {old}')
        source = source.replace(old, new)

    def check(name, *fields):
        start = source.index('struct ' + name + '\n')
        end = source.index('\n};', start) + 3
        checks = [f'static_assert(sizeof({name}) == 52);']
        checks.extend(f'static_assert(offsetof({name}, {member}) == {offset});'
                      for offset, member in fields)
        change(source[start:end], source[start:end] + '\n' + '\n'.join(checks))

    if path == RELOCATION:
        if [x for x in source.splitlines() if x.startswith('// @fnv ')] != [
                '// @fnv 0x00e028e0', '// @fnv 0x00e029d0']:
            raise ValueError('Review added relocation functions')
        return '#include "fnv_win32_hk_relocation.inl"\n'

    source = '#include "fnv_win32_hk_relocation.h"\n' + source
    if path == PRIMARY:
        # E2F1E6 calls D877D0, not E028E0: this is a borrowed-key table.
        change('struct S_00e028e0_Base\n{\n    ~S_00e028e0_Base();\n};', '')
        change('S_00e028e0_Base m_base;', 'FnvHkStringMap m_base;')
        change('m_base.~S_00e028e0_Base();',
               'static_assert(offsetof(FUN_00e2f1e0_class, m_base) == 4);\n    m_base.release();')
    elif path == BINARY:
        start = source.index('struct FUN_00dbd870\n')
        end = source.index('struct FUN_00dbc6f0_cls_callee', start)
        source = source[:start] + '''// @fnv 0x00dbd870
void fnvHkInitRelocations(void* frame)
{
    FnvHkRelocationFrame initial = {};
    for (auto& lane : initial.lanes)
        lane.capacity = 0x80000000u;
    std::memcpy(frame, &initial, sizeof(initial));
}

''' + source[end:]
        source = '#include <cstring>\n' + source
        change('    void FUN_00e028e0();', '', 4)
        for name in ('Dbc860Frame', 'SectionContext', 'Entry52'):
            check(name, (12, 'second'), (24, 'third'), (36, 'fourth'), (48, 'trailing'))
        check('Work', (12, 'a2'), (24, 'a3'), (36, 'a4'), (48, 'extra'))
        # The serialized finish record takes 12 bytes. Its in-memory
        # relocation is an 8-byte pair, as in E028E0's third release.
        change('Vec<Record12> a3;', 'Arr8 a3;')
        for receiver in ('f', 'context', 'p[i]', 'work'):
            change(receiver + '.FUN_00e028e0();', 'fnvHkReleaseRelocations(&' + receiver + ');')
        source = port_binary_names(source)
    elif path == PACK:
        change('    void __thiscall FUN_00dbd870();\n    void __thiscall FUN_00e028e0();', '')
        check('BufObjE150', (12, 'm_data'), (16, 'm_uiItemCount'), (48, 'unk30'))
        change('buf.FUN_00dbd870();', 'fnvHkInitRelocations(&buf);')
        change('buf.FUN_00e028e0();', 'fnvHkReleaseRelocations(&buf);')
    elif path == COPY:
        change('    void FUN_00e028e0();', '')
        change('        FUN_00e028e0();', '        fnvHkReleaseRelocations(this);')
        check('Relocations', (12, 'imports'), (24, 'exports'), (36, 'global'), (48, 'extra'))
    else:
        change('struct ObjectWriteArrInt\n{\n    int* m_data;', 'struct ObjectWriteArrInt\n{\n    Entry8* m_data;')
        change('    void FUN_00e028e0();', '')
        check('ObjectWriteW', (12, 'm_a1'), (24, 'm_a2'), (36, 'm_a3'), (48, 'm_30'))
        change('w.FUN_00e028e0();', 'fnvHkReleaseRelocations(&w);')
        change('hkMemoryAllocator& alloc = GetAudioAllocator(hkMemoryRouter_getInstance());',
               'static_assert(sizeof(ObjectWriteTri) == 16 && sizeof(ObjectWriteItem) == 24);\n'
               '    hkMemoryAllocator& alloc = hkMemoryRouter::getInstance().heap();')
        change('hkArrayUtil__reserve(&alloc, out, need < iDoubled ? iDoubled : need, 0x18);',
               'hkArrayUtil::_reserve(alloc, out, need < iDoubled ? iDoubled : need, 0x18);')
        change('hkMemoryRouter* router = &hkMemoryRouter_getInstance();',
               'hkMemoryRouter* router = &hkMemoryRouter::getInstance();')
        change('ResizeAudioStream(router->m_heap, out, 0x18);',
               'hkArrayUtil::_reserveMore(router->heap(), out, 0x18);')
        change('hkMemoryAllocator& allocY = GetAudioAllocator(hkMemoryRouter_getInstance());',
               'hkMemoryAllocator& allocY = hkMemoryRouter::getInstance().heap();')
    return source
