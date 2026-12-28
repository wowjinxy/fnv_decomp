"""Win32 filter secondary interfaces. Each target tail-jumps to DFF470."""
from x86_doors import block, edit

GROUP = 'src/havok/physics/utilities/deprecated/h1group/hkpgroupcollisionfilter.cpp'
STAGE = 'src/staging/blk_00c60000_o2.cpp'
FILTER = 'src/staging/blk_00de0000_o2.cpp'
ENTRIES = {
    GROUP: [('00cbfc00', 3)],
    STAGE: [('00c66630', 1), ('00c66640', 2), ('00c66650', 3), ('00c66660', 4)],
    FILTER: [('00dff440', 1), ('00dff450', 2), ('00dff460', 4)],
}


def filter_entries(text, path):
    if path not in ENTRIES:
        return text
    if path == GROUP:
        begin = text.rindex('// sub ecx,0x10; jmp target')
        end = len(text)
    elif path == STAGE:
        begin = text.rindex('// sub ecx,8; jmp target', 0, text.index('virtual void FUN_00c66630();'))
        end = text.index('namespace fnv_00c70810 {', begin)
    else:
        begin = text.index('namespace fnv_00dff440 {')
        end = text.index('struct S00de9bd0_Edge', begin)
    region = text[begin:end]
    if region.count('// @fnv ') != len(ENTRIES[path]):
        raise ValueError('Review filter entry boundaries: ' + path)
    code = 'namespace fnv_00dff470 {\n'
    for address, slot in ENTRIES[path]:
        if '// @fnv 0x' + address not in region:
            raise ValueError(address)
        code += f'''// @fnv 0x{address}
FUN_00dff470_cls* SpawnedBase{slot}::Destroy_{address}(unsigned char flags)
{{
    return static_cast<FUN_00dff470_cls*>(this)->DestroySelf(flags);
}}
'''
    text = edit(text, region, code + '} // namespace fnv_00dff470\n\n')
    if path == FILTER:
        text = block(text, 'namespace fnv_00dff470 {\n\nhkMemoryRouter*',
                     '// @fnv 0x00dff470', 'namespace fnv_00dff470 {\n')
        text = edit(text, '    this->SpawnedBase4::~SpawnedBase4();',
                    '    const unsigned size = m_uSize;\n    this->SpawnedBase4::~SpawnedBase4();')
        text = edit(text, '''        hkMemoryRouter* pHolder = hkMemoryRouter_getInstance();
        hkMemoryAllocator* pAllocator = reinterpret_cast<hkMemoryAllocator*>(pHolder->m_heap);
        pAllocator->blockFree(this, m_uSize);''',
                    '        hkMemoryRouter::getInstance().heap().blockFree(this, size);')
    return '#include "fnv_win32_filter_entries.h"\n' + text
