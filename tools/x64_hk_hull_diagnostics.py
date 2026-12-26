"""Restore the three-operation hull messages, including the unsigned field."""

from x64_hk_writers import HULL
from x64_hk_text import STREAM

# Anchor on individual PC callers. The inline ClipHull check precedes D7A5A0.
MESSAGES = (
    ('00d756a0', 'obj + 0x1b4', '*reinterpret_cast<const unsigned*>(obj + 0x1b0)', True),
    ('00d76a20', 'data->unk1b4', 'data->unk1b0', True),
    ('00d78720', 'state->flag1b5', 'state->unk1b0', False),
    ('ClipHull::mustHaveIndex()', '!indexed', 'index', False),
    ('00d7caa0', '!m_hasIndices', 'm_uiUniqueId', False),
    ('00d7df60', '!hasIndices', 'errorValue', False),
    ('00d7e740', '!indexed', 'index', False),
    ('00d7f090', '!m_hasIndex', 'm_uiEdgeIndex', False),
    ('00d81340', '!m_1b5', 'm_1b0', False),
    ('00d83f30', '!flag1b5', 'diagnosticCode', False),
)

INSERTIONS = """
__declspec(nothrow) hkOstream& hkOstream::operator<<(const char* text) throw()
{
    return ProcessAndReturnValue_00cc01c0(text);
}

hkErrStream& hkErrStream::operator<<(const char* text) throw()
{
    ProcessAndReturnValue_00cc01c0(text);
    return *this;
}
"""

REPORT = r'''
static void reportHullState(unsigned value, bool mass)
{
    char text[512];
    hkErrStream stream(text, sizeof(text));
    hkOstream& output = stream;
    output << (mass ? "No mass properties available (" : "No index available (") << value << ")";
    if (DAT_01268360->message(3, mass ? 0x79f9d887 : 0x79f9d886, text,
                              ".\\GeometryProcessing\\ConvexHull\\hkgpConvexHull.cpp",
                              mass ? 0x14e : 0x148))
        __debugbreak();
}
'''


def port_hk_hull_diagnostics(source, path):
    if path == STREAM:
        return '#include "hkErrStream.h"\n' + source + INSERTIONS
    if path != HULL:
        return source

    anchor = 'extern ErrorReporter* DAT_01268360;\nvoid __debugbreak();'
    if source.count(anchor) != 1 or source.count('    void* m_1b0;') != 1:
        raise ValueError('Review hull diagnostic owner and field')
    source = source.replace(anchor, anchor + '\n' + REPORT)
    source = source.replace('    void* m_1b0;', '    unsigned int m_1b0;')

    for name, guard, field, mass in MESSAGES:
        marker = '// @fnv 0x' + name if name.startswith('00') else name
        start = source.index(marker)
        pos = source.index(guard, start)
        line = source[source.rindex('\n', start, pos) + 1:pos]
        indent = line[:len(line) - len(line.lstrip())]
        a = source.index('\n', pos)
        b = source.index('\n' + indent + '}', a)
        segment = source[a:b]
        if ('// @fnv' in source[start + len(marker):b] or 'if' not in line
                or segment.count('EvaluateValue_00cc02d0(') != 1
                or ('0x79f9d887' if mass else '0x79f9d886') not in segment
                or ('str_010d358c' if mass else 'str_010d3574') not in segment
                or ('obj + 0x1b0' if name == '00d756a0' else field) not in segment):
            raise ValueError(f'Review hull message {name}')
        source = (source[:a] + '\n' + indent + '    reportHullState(' + field + ', '
                  + ('true' if mass else 'false') + ');' + source[b:])
    return '#include "hkErrStream.h"\n' + source
