"""Exercise the actual Win32 formatting members, CRT calls and stack layout."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_string_format import CORE, HAVOK


def run():
    core = source(CORE)
    compiler = source('src/fallout_shared/tesscriptcompiler.cpp')
    assert 'offsetof(CStringArgument, m_uiLastLineNumber) == 0x1C' in compiler
    assert 'offsetof(CStringArgument, m_kScriptName) == 0xC' in compiler
    check('string_format', '\n'.join((
        r'''
#include <cassert>
#include <climits>
#include <cstring>
#include <cstdio>
#include "fnv_win32_string_format.h"
#include "BSStringT.h"
''',
        core[core.index('unsigned int __cdecl BSMAX'):core.index('template BSStringT<char>::BSStringT();')],
        method(core, 'unsigned int __cdecl BSMAX(unsigned int auiFirst'),
        method(core, 'int __cdecl BSvsprintf('),
        method(core, 'template <> int BSStringT<char>::VSPrintF('),
        method(core, 'template <> int __cdecl BSStringT<char>::PrintfString('),
        method(source(HAVOK), 'int __cdecl hkString_sprintf('),
        r'''
int main()
{
    static_assert(sizeof(BSStringT<char>) == 8);
    BSStringT<char> text;
    const char expected[] = "test: -7 FFFFFFFF 1.50 %";
    int count = text.PrintfString("%s: %d %08X %.2f %%", "test", -7, ~0u, 1.5f);
    assert(count == sizeof(expected) - 1 && !strcmp(text.pString, expected));
    assert(text.sLen == count);
    char* previous = text.pString;
    assert(text.PrintfString("%s", "ab") == 2);
    assert(text.pString == previous && !strcmp(text.pString, "ab"));
    assert(text.PrintfString("%cX", 0) == 2);
    assert(!text.pString && !text.sLen);
    assert(text.PrintfString("") == 0 && !text.pString);
    char input[1024];
    memset(input, 'z', 1023);
    input[1023] = 0;
    assert(text.PrintfString("%s", input) == 1023);
    assert(text.sLen == 1023 && !memcmp(text.pString, input, sizeof(input)));
    char dst[64] = {};
    assert(hkString_sprintf(dst, "%02d:%s", 3, "abc") == 6);
    assert(!strcmp(dst, "03:abc"));
}
''')))


if __name__ == '__main__':
    run()
