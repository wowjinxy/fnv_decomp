"""Exercise list entry and tile lifetimes across Win32 menu teardown."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_menu_detach import MAIN, UI, HEADER


def run():
    cl, env = find_msvc('x86')
    main = source(MAIN)
    definition, enable, disable = [l for l in main.splitlines() if 'FnvInterface::allowDetach' in l]
    body = method(source(UI + 'listbox_h_unit.cpp'), 'void FUN_007308e0::ListBox_ItemChange_RemoveAll()')
    assert 's_bAllowDetach' not in source(UI + 'fadermanager_object_decls.h')
    assert 'if (abForce || ::FnvInterface::allowDetach)' in source(UI + 'fadermanager.cpp')
    with TemporaryDirectory(prefix='fnv-detach-') as tmp:
        owner = Path(tmp) / 'owner.cpp'
        owner.write_text(HEADER + definition + '\nvoid enter() { ' + enable + ' }\nvoid leave() { ' + disable + ' }\n',
                         encoding='ascii')
        cpp = Path(tmp) / 'list.cpp'
        cpp.write_text(HEADER + r'''
#include <cassert>
void enter();
void leave();
int tiles, payloads, entries, nodes;
struct Tile {
    ~Tile() { ++tiles; }
    void Tile_Set(int, float, bool) { assert(false); }
};
int Tile_TextToTrait(const char*) { assert(false); return 0; }
struct ListItemData { ~ListItemData() { ++payloads; } };
template<class T> struct ListBoxItem {
    Tile* tile;
    T data;
    ~ListBoxItem() { ++entries; }
};
template<class T> struct BSSimpleList {
    T item;
    BSSimpleList* next;
    T GetItem() { return item; }
    BSSimpleList* GetNext() { return next; }
    void FUN_006ecd40(int value) { assert(!value); item = nullptr; }
    ~BSSimpleList() { assert(!item); ++nodes; }
};
using Entry = ListBoxItem<ListItemData*>;
using ListNodeCalls = BSSimpleList<Entry*>;
struct FUN_007308e0 {
    ListNodeCalls* m_pkNext;
    Entry* m_item;
    Tile *m_pListTile, *m_pSelectedTile;
    unsigned short m_usSelectedIndex;
    float m_fFirstListValue;
    bool owns;
    bool ListBox_unsigned_int_GetFlag(int bit) { assert(bit == 1); return owns; }
    void UpdateScrollPages() {}
    void ListBox_ItemChange_UpdateHighlightBoxPos() {}
    void ListBox_ItemChange_RemoveAll();
};
''' + body + r'''
int main() {
    for (int mode = 0; mode != 4; ++mode) {
        assert(!FnvInterface::allowDetach);
        tiles = payloads = entries = nodes = 0;
        Tile* a = new Tile;
        Tile* b = new Tile;
        auto* x = new ListItemData;
        auto* y = new ListItemData;
        FUN_007308e0 list{new ListNodeCalls{new Entry{b, y}, nullptr}, new Entry{a, x},
                          nullptr, a, 3, 4.0f, bool(mode & 2)};
        if (mode & 1) enter();
        list.ListBox_ItemChange_RemoveAll();
        list.ListBox_ItemChange_RemoveAll();
        assert(!list.m_pkNext && !list.m_item && !list.m_pSelectedTile);
        assert(!list.m_usSelectedIndex && !list.m_fFirstListValue);
        assert(entries == 2 && nodes == 1);
        assert(tiles == ((mode & 1) ? 0 : 2));
        assert(payloads == (list.owns ? 2 : 0));
        if (mode & 1) { delete a; delete b; leave(); }
        if (!list.owns) { delete x; delete y; }
        assert(tiles == 2 && payloads == 2 && !FnvInterface::allowDetach);
    }
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), str(owner), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 detach test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: cross-unit detach, linked and embedded ownership, repeat cleanup passed')


if __name__ == '__main__':
    run()
