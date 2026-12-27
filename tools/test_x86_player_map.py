"""Run both generated Win32 player map loops with identity ID stream fixtures."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_doors import AI


def run():
    size = source(AI + 'playercharacter.cpp')
    save = source(AI + 'playercharacter_rtti2_variant.cpp')
    pos = save.index('unsigned short mapCount = (unsigned short)unk854.')
    loop = save[pos:save.index('\n        }', pos)]
    pos = size.index('group += unk854.')
    add = size[pos:size.index(';', pos) + 1]
    pos = size.index('sub854.RemoveAll();')
    read = size[pos:size.index('\n        }', pos)]
    code = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include "fnv_player_save_map.h"
#include "NiTMapStorage.inl"

void* _NiMalloc_00aa1070(unsigned n) { return std::malloc(n); }
void _NiFree_00aa10f0(void* p) { std::free(p); }

unsigned char bytes[32];
unsigned used;
void TESForm_SaveGameDataOLD(void* p, unsigned n) {
    assert((used == 0 && n == 2) || (used % 5 == 1 && n == 1));
    std::memcpy(bytes + used, p, n);
    used += n;
}
void ForwardToSaveLoadGame(void* p, unsigned n) {
    assert(used % 5 == 2 && n == 4);
    std::memcpy(bytes + used, p, n);
    used += n;
}

const unsigned char* input;
void ReadData(void* p, unsigned n) {
    assert((used == 0 && n == 2) || (used % 5 == 1 && n == 1));
    std::memcpy(p, input + used, n);
    used += n;
}
void ReadRef(void* p, unsigned n) {
    assert(used % 5 == 2 && n == 4);
    std::memcpy(p, input + used, n);
    used += n;
}
template<unsigned N>
void load(FnvPlayerSaveMap& sub854, const unsigned char (&record)[N]) {
    used = 0;
    input = record;
    ''' + read + r'''
    assert(used == N);
}
static void check(FnvPlayerSaveMap& unk854, const unsigned char* expected, unsigned length)
{
    unsigned short group = 2;
    used = 0;
    std::memset(bytes, 0x5a, sizeof(bytes));
    ''' + add + '\n    ' + loop + r'''
    assert(group == length && used == length && bytes[length] == 0x5a);
    assert(std::memcmp(bytes, expected, length) == 0);
}
int main()
{
    FnvPlayerSaveMap map(4);
    const unsigned char empty[] = {0, 0};
    check(map, empty, sizeof(empty));
    map.SetAt(3, 255);
    map.SetAt(1, 1);
    map.SetAt(0x87654321, 128);
    map.SetAt(1, 0);
    const unsigned char expected[] = {3, 0, 0x21, 0x43, 0x65, 0x87, 128,
                                      1, 0, 0, 0, 0, 3, 0, 0, 0, 255};
    check(map, expected, sizeof(expected));
    check(map, expected, sizeof(expected));
    load(map, expected);
    unsigned char value;
    assert(map.m_kItemCount.m_uiCount == 3);
    assert(map.GetAt(0x87654321, value) && value == 128);
    assert(map.GetAt(1, value) && value == 0);
    assert(map.GetAt(3, value) && value == 255);
    const unsigned char repeated[] = {3, 0, 1, 0, 0, 0, 7,
                                     0, 0, 0, 0, 12, 1, 0, 0, 0, 254};
    load(map, repeated);
    assert(map.m_kItemCount.m_uiCount == 1);
    assert(!map.GetAt(0, value) && !map.GetAt(3, value));
    assert(map.GetAt(1, value) && value == 254);
    load(map, empty);
    check(map, empty, sizeof(empty));
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-player-map-') as tmp:
        cpp = Path(tmp) / 'player_map.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 player map test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: player map size, write, reload, zero ID and duplicate key passed')


if __name__ == '__main__':
    run()
