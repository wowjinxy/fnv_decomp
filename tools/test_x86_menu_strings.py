"""Exercise the mapped BSStringT owners, including the menu assignment path."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_menu_strings import LOCAL, FONT, DEBUG, TILE, STATS, TERMINAL, EXTRA


def run():
    for path, signature in LOCAL.items():
        assert signature not in source(path)
    core = source('src/bscore/bsstring.cpp')
    font = source(FONT)
    check('menu_strings', '\n'.join((
        r'''
#include <cassert>
#include <climits>
#include <cstring>
#include "BSStringT.h"
#include "fnv_string_compare.inl"
static_assert(sizeof(BSStringT<char>) == 8);
''',
        core[core.index('unsigned int __cdecl BSMAX'):core.index('template BSStringT<char>::BSStringT();')],
        definition(core, 'unsigned int __cdecl BSMAX(unsigned int auiFirst'),
        definition(font, 'inline unsigned int FontStringRuntimeLength'),
        definition(font, 'template <class T> __forceinline const T* BSStringT<T>::String'),
        definition(font, 'template <class T> __forceinline unsigned int BSStringT<T>::Length'),
        definition(source(DEBUG), 'template <> inline BSStringT<char>::operator const char*() const'),
        definition(source('src/bsmenu/tileimage_decl_variant.cpp'), 'inline unsigned int BSStringLength('),
        definition(source('src/effectsetting.cpp'), 'int __cdecl BSstrcmp(const char* apString1'),
        definition(source('src/gamebryo2.2/corelibs/nisystem/console/nisystem_copies_038.cpp'), 'int BSstricmp('),
        definition(source(STATS), 'template <> BSStringT<char>& BSStringT<char>::operator+='),
        definition(source(TERMINAL), 'template <> int BSStringT<char>::StrCmp'),
        definition(source(EXTRA), 'template <> bool BSStringT<char>::Set(const BSStringT<char>&'),
        definition(source(TILE), 'template <> inline BSStringT<char>& BSStringT<char>::operator=(const BSStringT<char>&'),
        definition(source(DEBUG), 'inline bool StringEquals('),
        r'''
int main() {
    BSStringT<char> a, b;
    assert(!a.StrCmp(nullptr, true) && a.StrCmp("", false) == -1);
    assert(&(a += nullptr) == &a && !a.String());
    a += "Pip";
    assert(a.StrCmp(nullptr, false) == 1 && StringEquals(a, "PIP"));
    assert(a.StrCmp("pip", false) == -1 && !a.StrCmp("Pip", false));
    a += "Boy";
    assert(a.Length() == 6 && !strcmp(a.String(), "PipBoy"));
    assert(b.Set("old", 12));
    char* buf = b.pString;
    assert(&(b = a) == &b && b.pString == buf && b.MaxLength() == 12);
    assert(!strcmp(b.String(), "PipBoy") && b.Length() == 6);
    b += " 3000";
    assert(b.pString == buf && !strcmp(b.String(), "PipBoy 3000"));
    assert(a.Set(b) && a.pString != b.pString && a.MaxLength() == 11);
    // The copy overload uses the stored length, even across an embedded NUL.
    b.pString[2] = 0;
    a.pString[4] = '?';
    assert(a.Set(b) && a.Length() == 11 && !memcmp(a.pString, b.pString, 12));
    assert(!b.Set(nullptr, 5) && b.String());
    assert(!a.Set(b) && !a.String() && !a.MaxLength() && !a.Length());
    b = b;
    assert(!b.String() && !b.MaxLength());
    static char large[65538];
    memset(large, 'x', sizeof(large)-1);
    assert(a.Set(large, 0) && a.sLen == 65535 && a.Length() == 65537);
    assert(b.Set(a) && b.Length() == 65537 && !memcmp(b.String(), large, sizeof(large)));
}
''')))


if __name__ == '__main__':
    run()
