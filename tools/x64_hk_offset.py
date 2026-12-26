"""Win32 offset-only sink used by the platform writer for reflection data."""
from x64_hk_layout import COMMON, PLATFORM

OFFSET = COMMON + 'base/system/io/writer/offsetonly/hkoffsetonlystreamwriter.cpp'


def port_hk_offset(source, path):
    if path == OFFSET:
        expected = ('e02ef0', 'e02e70', 'e02e90', 'e02f10', 'e02f20', 'e02ee0')
        if [x for x in source.splitlines() if x.startswith('// @fnv ')] != [
                '// @fnv 0x00' + a for a in expected]:
            raise ValueError('Review offset writer routines')
        return '#include "fnv_win32_hk_offset_writer.inl"\n'
    if path != PLATFORM:
        return source

    def change(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError('Review platform writer: ' + old)
        source = source.replace(old, new)

    source = '#include "fnv_win32_hk_offset_writer.h"\n#include "fnv_win32_hk_relocation.h"\n' + source
    change(source[source.index('struct E02A80Local\n'):source.index('struct E02A80_cls\n')], '')
    change('    E02A80Local a;', '    hkOffsetOnlyStreamWriter a;')
    change('        a.Seek(e->unk20(), 0);', '        a.seek(e->unk20(), hkStreamWriter::STREAM_SET);')
    change(source[source.index('        E02A80Box box;'):source.index('        unk08->unk0C(b,')],
           '        FnvHkRelocationFrame box;\n        fnvHkInitRelocations(&box);\n')
    change('        box.Finish();', '        fnvHkReleaseRelocations(&box);')
    change(source[source.index('struct E02A80Arg\n'):source.index('struct E02A80_cls\n')], '')
    if source.count('E02A80Arg* writer') != 2:
        raise ValueError('Review platform stream type')
    source = source.replace('E02A80Arg* writer', 'hkStreamWriter* writer')
    change('    E02A80Arg* e;', '    hkStreamWriter* e;')
    change('e->unk20()', 'e->tell()')
    change('e = reinterpret_cast<E02A80Arg*>(&a);', 'e = &a;')
    change('    char* p = e->unk0C(&klass);\n    return *p == 0;', '    return !e->isOk();')
    change('extern const char str_010d66fc[];', '#include "hkClass.h"')
    change('    const char* Name();', '')
    change('pResolvedHelper->Name(), str_010d66fc',
           'reinterpret_cast<const hkClass*>(pResolvedHelper)->getName(), "hkClass"')
    change('// Resolves a helper, optionally seeks and builds a box via the iface, then calls unk0C and returns whether the result string is empty.',
           '// For converted hkClass, collect real fixups with a counting stream after emitting the converted data.')
    return source
