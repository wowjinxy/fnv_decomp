"""Only the mapped Win32 NiTArray unit defines the explicit specializations."""
from x86_curve_owners import definition


MAIN = 'src/gamebryo2.2/corelibs/nimain/'
UNIT = MAIN + 'nitarray_h_unit'
VARIANTS = (UNIT + '_o2_nood_variant.cpp', UNIT + '_o2_variant.cpp')
DECLS = '#include "fnv_win32_scene_array.h"'


def nitarray_owner(text, path):
    if path == MAIN + 'nitarray.inl':
        # The generic template definitions must remain available to all
        # variants. Only the specialized bodies and effect method move.
        for anchor, end in (('004afc50', '// @fnv 0x0096ad30'), ('004bc2c0', '\n#endif')):
            start = text.index('// @fnv 0x' + anchor)
            stop = text.index(end, start)
            block = text[start:stop]
            if anchor == '004afc50':
                block = DECLS + '\n' + block
            text = (text[:start] + '#ifdef FNV_WIN32_NITARRAY_OWNER\n' + block +
                    '\n#endif // FNV_WIN32_NITARRAY_OWNER\n' + text[stop:])
    elif path == UNIT + '.cpp' or path in VARIANTS:
        include = '#include "nitarray.inl"'
        if text.count(include) != 1:
            raise ValueError('Recheck NiTArray unit ' + path)
        if path == UNIT + '.cpp':
            text = text.replace(include, '#define FNV_WIN32_NITARRAY_OWNER\n' + include +
                                '\n#undef FNV_WIN32_NITARRAY_OWNER')
        else:
            text = text.replace(include, include + '\n' + DECLS)
            if path == VARIANTS[0]:
                text = text.replace(definition(text, 'void NiTArray_UnitReference()'), '', 1)
    elif path in (MAIN + 'ninode.cpp', 'src/fallout/misc/garbagecollector.cpp'):
        include, = [line for line in text.splitlines() if line.endswith('/NiTArray.h"')]
        text = text.replace(include, include + '\n' + DECLS, 1)
    return text
