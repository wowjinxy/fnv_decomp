"""Win32 CDD880 binding diagnostics use the shared error stream."""
import re

SKELETON = 'src/havok/animation/animation/rig/hkaskeletonutils.cpp'


def port_binding(s, path):
    if path != SKELETON:
        return s
    start = s.index('struct Msg\n')
    end = s.index('struct Track\n', start)
    if 'extern Logger* DAT_01268360;' not in s[start:end] or '// @fnv ' in s[start:end]:
        raise ValueError(path)
    s = s[:start] + '''#include "hkErrStream.h"
#include "hkError.h"
extern hkError* DAT_01268360;
''' + s[end:]
    a = s.index('// @fnv 0x00cdd880')
    b = s.index('\n}', a)
    body = s[a:b]

    def change(old, new, n=1):
        nonlocal body
        if body.count(old) != n:
            raise ValueError(f'recheck CDD880: {old}')
        body = body.replace(old, new)

    change('int buf[0x80];', 'alignas(16) char buf[512];', 4)
    change('Msg m;', 'hkErrStream m(buf, sizeof(buf));', 4)
    body, count = re.subn(r'(?m)^ +m\.(?:Init\(buf, 0x200\)|Done\(\));\n', '', body)
    if count != 8:
        raise ValueError(path)
    change('m.Add("No bone name for bone ", i).Fin();',
           'm.ProcessAndReturnValue_00cc01c0("No bone name for bone ").WriteInt(i);')
    change('m.Add("No match for track ", (int)uiTrackKey).Add();',
           'm.ProcessAndReturnValue_00cc01c0("No match for track ").ProcessAndReturnValue_00cc01c0('
           'reinterpret_cast<const char*>(uiTrackKey));')
    change('m.Add(', 'm.ProcessAndReturnValue_00cc01c0(', 2)
    change('DAT_01268360->Report(1,', 'DAT_01268360->message(hkError::MESSAGE_WARNING,', 4)
    checks = '''static_assert(offsetof(hkaSkeleton, m_bones) == 0x18 && sizeof(hkaBone) == 8);
static_assert(offsetof(Src, arr) == 0x1c && offsetof(Dst, out) == 0x10);
'''
    return s[:a] + checks + body + s[b:]
