"""Exercise the Win32 legacy class record with the production string and cursor methods."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_doors import SHARED


def run():
    version = method(source(SHARED + 'tesform.cpp'), 'unsigned char TESSaveLoadGame::GetCurrentVersion()')
    blocks = method(source(SHARED + 'tessaveloadgame.cpp'), 'bool TESSaveLoadGame::TESSaveLoadGame_UseSaveGameBlocks()')
    lists = (ROOT / 'src/bscore/bssimplelist.inl').read_text(encoding='latin1')
    lists = lists[lists.index('// @fnv 0x0096a2d0'):lists.index('template class BSSimpleList<InventoryStackRecord*>')]
    strings = (ROOT / 'src/bscore/bsstring.cpp').read_text(encoding='latin1')
    code = r'''
#include <cassert>
#include <climits>
#include <cstring>
#include <string>
#include "BSStringT.h"
#include "TESClassData.h"
#include "fnv_native_legacy_stream.inl"
''' + lists + strings[strings.index('unsigned int __cdecl BSMAX'):strings.index('struct FUN_00403a00_class')] + r'''
TESSaveLoadGame* g_TESSaveLoadGame;
TESSaveLoadGame::TESSaveLoadGame() {}
TESSaveLoadGame::~TESSaveLoadGame() {}
''' + version + '\n' + blocks + r'''

// The compiled game unit checks the offsets on the full multiple-inheritance class.
struct TESClass {
    BSStringT<char> m_kName, FullNameComponent;
    TESClassData data;
    unsigned short LegacyClassSize() const;
    void SaveLegacyClass();
    void LoadLegacyClass();
};
#include "fnv_class_save.inl"

void check(unsigned n, unsigned m)
{
    TESClass from, to;
    std::string name(n, 'N'), path(m, 'T');
    from.m_kName.Set(name.c_str());
    from.FullNameComponent.Set(path.c_str());
    to.m_kName.Set("old name");
    to.FullNameComponent.Set("old path");
    for (unsigned i = 0; i < 28; ++i)
        reinterpret_cast<unsigned char*>(&from.data)[i] = i + 47;
    assert(from.LegacyClassSize() == static_cast<unsigned short>(30 + n + m));
    char wire[542];
    std::memset(wire, 0x34, sizeof(wire));
    char* start = wire + 1;
    auto& cursor = g_TESSaveLoadGame->m_pBuffer;
    cursor = start;
    from.SaveLegacyClass();
    const unsigned a = n & 255, b = m & 255;
    assert(cursor == start + 30 + a + b);
    assert(wire[0] == 0x34 && *cursor == 0x34);
    assert(std::memcmp(start, &from.data, 28) == 0);
    assert(static_cast<unsigned char>(start[28]) == a);
    assert(std::memcmp(start + 29, name.data(), a) == 0);
    assert(static_cast<unsigned char>(start[29 + a]) == b);
    assert(std::memcmp(start + 30 + a, path.data(), b) == 0);

    cursor = start;
    to.LoadLegacyClass();
    assert(cursor == start + 30 + a + b);
    assert(std::memcmp(&to.data, &from.data, 28) == 0);
    assert((a ? name.substr(0, a) : "old name") == to.m_kName.pString);
    assert((b ? path.substr(0, b) : "old path") == to.FullNameComponent.pString);
}

int main()
{
    TESSaveLoadGame stream;
    g_TESSaveLoadGame = &stream;
    TESSaveLoadGame other;
    for (unsigned v = 0; v < 256; ++v) {
        stream.m_cCurrentVersion = static_cast<unsigned char>(v);
        other.m_cCurrentVersion = v == 31 ? 0 : 31;
        assert(stream.GetCurrentVersion() == v);
        assert(other.GetCurrentVersion() == other.m_cCurrentVersion);
        // PC 00862110 reads the singleton even if 'this' differs.
        assert(other.TESSaveLoadGame_UseSaveGameBlocks() == (31 <= v && v < 90));
    }
    for (unsigned n : {0, 1, 255, 256, 257, 65535})
        for (unsigned m : {0, 1, 255, 256, 257})
            check(n, m);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-class-payload-') as tmp:
        cpp = Path(tmp) / 'player_class.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 class payload test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: 256 version values and 30 class payload cases passed')


if __name__ == '__main__':
    run()
