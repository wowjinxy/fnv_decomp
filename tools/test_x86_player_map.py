"""Run the generated Win32 player map loops with the actual numeric and raw streams."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x64_sources import prepare_selected_tree
from x86_doors import AI, SHARED


def run():
    size = source(AI + 'playercharacter.cpp')
    save = source(AI + 'playercharacter_rtti2_variant.cpp')
    pos = save.index('unsigned short mapCount = (unsigned short)unk854.')
    loop = save[pos:save.index('\n        }', pos)]
    pos = size.index('group += unk854.')
    add = size[pos:size.index(';', pos) + 1]
    pos = size.index('sub854.RemoveAll();')
    read = size[pos:size.index('\n        }', pos)]
    manager = source(SHARED + 'tessaveloadgame.cpp')
    create = manager[manager.index('    a78 = new Array('):manager.index('    ourMemset(&unk98')]
    destroy = manager[manager.index('    if (field78)'):manager.index('    if (field1c4)')]
    transfers = '\n'.join(method(manager, 'void TESForm::' + op + 'GameDataOLD(')
                          for op in ('Save', 'Load'))
    transfers += '\n' + method(source(SHARED + 'tesform.cpp'), 'bool TESForm::LoadNumericID(')
    transfers += '\n' + method(source('src/staging/blk_00480000_od.cpp'), 'void TESForm::SaveNumericID(')
    lists = (ROOT / 'src/bscore/bssimplelist.inl').read_text(encoding='latin1')
    lists = lists[lists.index('// @fnv 0x0096a2d0'):lists.index('template class BSSimpleList<InventoryStackRecord*>')]
    code = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include "fnv_player_save_map.h"
#include "NiTMapStorage.inl"
#include "fnv_native_legacy_stream.inl"
''' + lists + r'''
TESSaveLoadGame* g_TESSaveLoadGame;
TESSaveLoadGame::TESSaveLoadGame() {}
TESSaveLoadGame::~TESSaveLoadGame() {}
struct TESDataHandler { bool FormIDExists(unsigned); } handler;
TESDataHandler* g_dataHandler = &handler;
#include "fnv_x86_form_id.inl"
#include "fnv_numeric_array.inl"
#include "fnv_numeric_stream.inl"
struct TESForm {
    void SaveNumericID(void*, unsigned);
    bool LoadNumericID(void*, unsigned);
    void SaveGameDataOLD(void*, unsigned);
    void LoadGameDataOLD(void*, unsigned);
    template<unsigned N> void load(FnvPlayerSaveMap&, const unsigned char (&)[N]);
    void check(FnvPlayerSaveMap&, const unsigned char*, unsigned);
};
''' + transfers + r'''

unsigned char bytes[32];
char* begin;
template<unsigned N>
void TESForm::load(FnvPlayerSaveMap& sub854, const unsigned char (&record)[N]) {
    char input[N];
    std::memcpy(input, record, N);
    begin = g_TESSaveLoadGame->m_pBuffer = input;
    ''' + read + r'''
    assert(g_TESSaveLoadGame->m_pBuffer == input + N);
}
void TESForm::check(FnvPlayerSaveMap& unk854, const unsigned char* expected, unsigned length)
{
    unsigned short group = 2;
    begin = g_TESSaveLoadGame->m_pBuffer = reinterpret_cast<char*>(bytes);
    std::memset(bytes, 0x5a, sizeof(bytes));
    ''' + add + '\n    ' + loop + r'''
    assert(group == length && g_TESSaveLoadGame->m_pBuffer == begin + length && bytes[length] == 0x5a);
    assert(std::memcmp(bytes, expected, length) == 0);
}
int main()
{
    TESSaveLoadGame stream;
    g_TESSaveLoadGame = &stream;
    stream.m_bUseNumericIDArray = false;
    TESForm form;
    FnvPlayerSaveMap map(4);
    const unsigned char empty[] = {0, 0};
    form.check(map, empty, sizeof(empty));
    map.SetAt(3, 255);
    map.SetAt(1, 1);
    map.SetAt(0x87654321, 128);
    map.SetAt(1, 0);
    const unsigned char expected[] = {3, 0, 0x21, 0x43, 0x65, 0x87, 128,
                                      1, 0, 0, 0, 0, 3, 0, 0, 0, 255};
    form.check(map, expected, sizeof(expected));
    form.check(map, expected, sizeof(expected));
    form.load(map, expected);
    unsigned char value;
    assert(map.m_kItemCount.m_uiCount == 3);
    assert(map.GetAt(0x87654321, value) && value == 128);
    assert(map.GetAt(1, value) && value == 0);
    assert(map.GetAt(3, value) && value == 255);
    const unsigned char repeated[] = {3, 0, 1, 0, 0, 0, 7,
                                     0, 0, 0, 0, 12, 1, 0, 0, 0, 254};
    form.load(map, repeated);
    assert(map.m_kItemCount.m_uiCount == 1);
    assert(!map.GetAt(0, value) && !map.GetAt(3, value));
    assert(map.GetAt(1, value) && value == 254);
    form.load(map, empty);
    form.check(map, empty, sizeof(empty));
    using Array = NumericIdStorage;
    Array *a78, *a7c;
''' + create + r'''
    stream.m_pNumericIDArray = a78;
    stream.m_pWorldSpaceIDArray = a7c;
    Array& ids = *a78;
    stream.m_bUseNumericIDArray = true;
    assert(a78 != a7c && ids.m_uiMaxSize == 100 && ids.m_uiGrowBy == 50);
    assert(ids.m_pBase[0] == 0 && a7c->m_pBase[0] == 0);
    assert(a7c->m_uiMaxSize == 5 && a7c->m_uiGrowBy == 1 && a7c->m_uiSize == 1);
    assert(ids.m_uiSize == 1 && ids.m_uiESize == 0);
    map.SetAt(0x01000421, 127);
    map.SetAt(0xff000003, 99);
    const unsigned char indexed[] = {2, 0, 1, 0, 0, 0, 127, 3, 0, 0, 255, 99};
    form.check(map, indexed, sizeof(indexed));
    form.check(map, indexed, sizeof(indexed));
    assert(ids.m_uiSize == 2 && ids.m_pBase[1] == 0x01000421);
    form.load(map, indexed);
    assert(map.GetAt(0x01000421, value) && value == 127);
    assert(map.GetAt(0xff000003, value) && value == 99);
    assert(stream.AddNumericIDToArray(0xff000000) == 0xff000000);
    assert(stream.AddNumericIDToArray(0xfeffffff) == 2);
    for (unsigned i = 3; i <= 100; ++i)
        assert(stream.AddNumericIDToArray(i + 500) == i);
    assert(ids.m_uiMaxSize == 150 && ids.m_uiSize == 101 && ids.m_uiESize == 100);
    assert(ids.m_pBase[101] == 0 && ids.m_pBase[149] == 0);
    assert(stream.GetNumericIDFromArray(100) == 600);
    // The PC accepts equality. Only exercise it with allocated spare space.
    ids.m_pBase[101] = 54321;
    assert(stream.GetNumericIDFromArray(101) == 54321);
    assert(stream.GetNumericIDFromArray(102) == 0);
    ids.m_pBase[101] = 0;
    unsigned words[] = {0, 102, 1, 0xffffffff};
    unsigned out[5] = {};
    stream.m_pBuffer = reinterpret_cast<char*>(words);
    assert(form.LoadNumericID(out, 16));
    assert(!out[0] && !out[1] && out[2] == 0x01000421 && out[3] == 0xffffffff);
    assert(stream.m_pBuffer == reinterpret_cast<char*>(words + 4));
    words[1] = 2;
    for (unsigned n = 0; n <= 16; ++n) {
        stream.m_pBuffer = reinterpret_cast<char*>(words);
        std::memset(out, 0x73, sizeof(out));
        assert(!form.LoadNumericID(out, n));
        assert(stream.m_pBuffer == reinterpret_cast<char*>(words) + n);
        assert(reinterpret_cast<unsigned char*>(out)[n] == 0x73);
        assert(!std::memcmp(out + n / 4, words + n / 4, n % 4));
        stream.m_pBuffer = reinterpret_cast<char*>(bytes + 1);
        std::memset(bytes, 0x55, sizeof(bytes));
        form.SaveNumericID(out, n);
        assert(stream.m_pBuffer == reinterpret_cast<char*>(bytes + 1 + (n / 4) * 4));
        assert(!std::memcmp(bytes + 1, words, (n / 4) * 4));
        assert(bytes[1 + (n / 4) * 4] == 0x55);
    }
    ids.SetAt(2, 0);
    assert(ids.m_uiESize == 99);
    ids.SetSize(3);
    assert(ids.m_uiMaxSize == 3 && ids.m_uiSize == 3 && ids.m_uiESize == 1);
    ids.SetSize(0);
    assert(!ids.m_pBase && !ids.m_uiSize && !ids.m_uiESize);
    assert(stream.AddWorldSpaceIDToArray(0) == 0);
    assert(stream.AddWorldSpaceIDToArray(0xff000003) == 1);
    assert(stream.AddWorldSpaceIDToArray(0xff000003) == 1);
    assert(stream.GetWorldSpaceIDFromArray(1) == 0xff000003);
    assert(stream.GetWorldSpaceIDFromArray(0xffff) == 0);
    a7c->m_pBase[2] = 0x778899;
    assert(stream.GetWorldSpaceIDFromArray(2) == 0x778899);
    assert(stream.GetWorldSpaceIDFromArray(3) == 0);
    auto old = a7c->m_pBase;
    a7c->ClearSaveIDs();
    assert(a7c->m_pBase == old && a7c->m_uiMaxSize == 5);
    assert(!a7c->m_uiSize && !a7c->m_uiESize && !old[0] && !old[1] && old[2] == 0x778899);
    a7c->ClearSaveIDs();
    a7c->SetAtGrow(0, 0);
    a7c->SetAtGrow(1, 0xffffffff);
    assert(a7c->m_uiSize == 2 && a7c->m_uiESize == 1 && a7c->m_pBase == old);
    for (unsigned i = 2; i <= 5; ++i)
        assert(stream.AddWorldSpaceIDToArray(1000 + i) == i);
    assert(a7c->m_uiMaxSize == 6 && a7c->m_uiESize == 5);
    assert(stream.GetWorldSpaceIDFromArray(5) == 1005);
    assert(stream.GetWorldSpaceIDFromArray(1) == 0xffffffff && !ids.m_uiSize);
    a7c->SetSize(65537);
    a7c->SetAt(65535, 0x12345678);
    assert(stream.GetWorldSpaceIDFromArray(65535) == 0x12345678);
    assert(stream.AddWorldSpaceIDToArray(0x12345678) == 65535);
    assert(stream.AddWorldSpaceIDToArray(0x12345679) == 0);
    assert(a7c->m_uiSize == 65537 && a7c->m_pBase[65536] == 0x12345679);
    Array* field78 = stream.m_pNumericIDArray;
    Array* field7c = stream.m_pWorldSpaceIDArray;
''' + destroy + r'''
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-player-map-') as tmp:
        generated = Path(tmp) / 'generated'
        prepare_selected_tree(ROOT, generated, [], 'x86')
        allocator = compile_allocator(cl, env, Path(tmp), generated)
        cpp = Path(tmp) / 'player_map.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(generated / 'include'),
                            str(allocator), '/Zc:sizedDealloc-',
                            str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 player map test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: player map, numeric and world-space tables, growth, loss and boundaries passed')


if __name__ == '__main__':
    run()
