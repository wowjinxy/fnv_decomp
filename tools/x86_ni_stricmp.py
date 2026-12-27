"""Verified Win32 direct callers of NiSystem's 00AA1360 string comparison."""
import re

from x86_doors import edit

CORE = 'src/gamebryo2.2/corelibs/'
RENDER = CORE + 'niconsolerenderer/'
MAIN = CORE + 'nimain/'
HEADER = '#include "fnv_ni_stricmp.h"\n'

# Number of old prototypes and calls in each unit, including inline helpers.
USERS = {
    'src/fallout_shared/tesmodeltextureswap.cpp': (1, 1),
    CORE + 'nianimation/nicontrollersequence.cpp': (2, 3),
    RENDER + 'nid3dgpuprogramcache.cpp': (1, 3),
    RENDER + 'nid3dshaderconstantmap.cpp': (2, 3),
    RENDER + 'nid3dshaderprogramfactory.cpp': (2, 2),
    MAIN + 'nigpuprogramcache.cpp': (1, 4),
    MAIN + 'ninifimagereader.cpp': (1, 1),
    MAIN + 'nishaderconstantmap.cpp': (2, 2),
    MAIN + 'niskindata.cpp': (1, 1),
    MAIN + 'nitextureeffect.cpp': (1, 1),
    MAIN + 'nitexturingproperty.cpp': (1, 1),
    CORE + 'niparticle/nimeshparticlesystem.cpp': (1, 2),
    CORE + 'niparticle/nipsysemitterctlr.cpp': (1, 2),
    'src/staging/blk_00e60000_o2.cpp': (1, 3),
    'src/staging/blk_00ec0000_od.cpp': (1, 1),
}


def ni_stricmp(text, path):
    if path == CORE + 'nisystem/console/nisystem.cpp':
        return HEADER + text
    if path not in USERS:
        return text
    if path == RENDER + 'nid3dshaderconstantmap.cpp':
        # E82640's public argument remains a Win32 word. Both value loads
        # are actually string handles and the comparison only tests zero.
        text = edit(text, 'value = (int)entry->m_kKey.m_kHandle;\n'
                          '                result = FUN_00aa1360(name, value);',
                    'result = FUN_00aa1360(reinterpret_cast<const char*>(name), entry->m_kKey.m_kHandle);', 2)
        text = edit(text, '    int result;\n    int value;\n\n    count = unk26;',
                    '    int result;\n\n    count = unk26;')
    name = r'\b(?:_?NiStricmp|FUN_00aa1360)\('
    text, declarations = re.subn(
        r'(?m)^(?:extern (?:"C" )?|__declspec\(nothrow\) )?(?:unsigned )?int (?:__cdecl )?'
        + name + r'[^;\n]*\);\n', '', text)
    text, calls = re.subn(name, '::NiStricmp(', text)
    if (declarations, calls) != USERS[path]:
        raise ValueError(f'Check NiStricmp callers in {path}: {declarations}, {calls}')
    return HEADER + text
