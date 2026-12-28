"""Use the mapped PC BSStringT<char> operations from the Win32 menu callers."""
from x86_curve_owners import definition
from x86_doors import edit

DEBUG = 'src/bsmenu/debugtext_ob1_variant.cpp'
TILE = 'src/bsmenu/tile_ob1_variant.cpp'
FONT = 'src/bsmenu/font.cpp'
STATS = 'src/fallout/interface/menus/statsmenu.cpp'
TERMINAL = 'src/fallout_shared/bgsterminal.cpp'
EXTRA = 'src/fallout_shared/extradataobjects.cpp'

# All callers include BSStringT.h. Keep the out-of-line specializations
# with the mapped functions in StatsMenu, BGSTerminal and ExtraDataObjects.
LOCAL = {
    DEBUG: 'template <> inline int BSStringT<char>::StrCmp(',
    TILE: 'template <> inline bool BSStringT<char>::Set(const BSStringT<char>&',
    FONT: 'template <class T> inline BSStringT<T>& BSStringT<T>::operator+=(',
}


def menu_strings(text, path):
    if path in LOCAL:
        old = definition(text, LOCAL[path])
        text = edit(text, old, '')
    if path == DEBUG:
        # 00408A80 already dispatches to 00404DC0 / 00408B20 with null ordering.
        return edit(text, '''int CompareInsensitive(const char*,const char*);
int CompareSensitive(const char*,const char*);''', '')
    if path == TILE:
        # 00438470 copies Length()+1 bytes or frees the destination on
        # zero length. It does not rescan with Set(const char*, 0).
        return text
    if path == STATS:
        # 00404820 -> 00401460 -> 00EC44D0 copies the appended terminator.
        text = edit(text, '''namespace fnv_00404820 {
void* __cdecl memcpy(void*, const void*, size_t);
}''', '#include <string.h>')
        return edit(text, 'fnv_00404820::memcpy(', '::memcpy(')
    if path == FONT:
        # Four local views of 004037F0: 0044A670 measures a non-null
        # source, 00403940 chooses the larger unsigned capacity.
        text = edit(text, 'unsigned int LayoutLength(const char*);', '', 5)
        text = edit(text, 'unsigned int LayoutCapacity(unsigned int,unsigned int);', '', 4)
        text = edit(text, 'LayoutLength(apString)', '::FontStringRuntimeLength(apString)', 3)
        text = edit(text, 'LayoutLength(source)', '::FontStringRuntimeLength(source)')
        text = edit(text, 'LayoutCapacity(size,aiMaxLen)', '::BSMAX(size,aiMaxLen)', 3)
        text = edit(text, 'LayoutCapacity(size,minimum)', '::BSMAX(size,minimum)')
        text = edit(text, 'void* LayoutCopy(void*,const void*,unsigned int);',
                    'inline void* LayoutCopy(void* d,const void* s,unsigned int n) { return ::memcpy(d,s,n); }')
        return '#include <string.h>\nunsigned int __cdecl BSMAX(unsigned int,unsigned int);\n' + text
    return text
