"""Verify Win32 MagicItem secondary offsets and inverted automatic-cost bits."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_auto_calc import (ALCHEMY, FLAGS, INGREDIENT, READ, SETTERS, WRITE,
                           ALCHEMY_READ, READ_BODY, SET_BODY, WRITE_BODY, flag_writer)


def run():
    bodies = []
    for path, body in ((ALCHEMY, ALCHEMY_READ), (READ, READ_BODY), (WRITE, WRITE_BODY),
                       (SETTERS, SET_BODY), (FLAGS, flag_writer('Alchemy', '00402a20')),
                       (INGREDIENT, flag_writer('Ingredient', '00409aa0'))):
        assert source(path).count(body) == 1
        bodies.append(body)
    check('auto_calc', r'''
#include <cassert>
#include <cstring>
#include <initializer_list>
#include "fnv_win32_auto_calc.h"
// Storage only. The full AlchemyItem field offset is also asserted in the game build.
struct AlchemyItem {
    unsigned char pad[0xbc], unk0BC;
    bool AlchemyItem_IsFlagSet(int);
};
''' + ''.join(bodies) + r'''
using namespace FnvAutoCalc;
template<class T>
void writeTest(unsigned offset) {
    struct Test { T value; unsigned char guard[24]; } buffer;
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&buffer);
    for (int initial = 0; initial < 256; ++initial) {
        for (int enabled = 0; enabled < 2; ++enabled) {
            memset(bytes, 0xa5, sizeof(buffer));
            bytes[offset] = static_cast<unsigned char>(initial);
            for (int n = 0; n < 2; ++n)
                buffer.value.magic.setAutoCalc(enabled != 0);
            for (unsigned i = 0; i < sizeof(buffer); ++i)
                assert(bytes[i] == (i == offset ? ((initial & 0xfe) | !enabled) : 0xa5));
        }
    }
}
int main() {
    writeTest<Ingredient>(0xa0);
    writeTest<Alchemy>(0xbc);
    Alchemy a{};
    for (int flags = 0; flags < 256; ++flags) {
        a.flags = static_cast<unsigned char>(flags);
        assert(a.magic.isAutoCalc() == !(flags & 1));
        for (int mask : {1,2,4,128,256})
            assert(reinterpret_cast<AlchemyItem*>(&a)->AlchemyItem_IsFlagSet(mask) == !!(flags & mask));
    }
}
''')


if __name__ == '__main__':
    run()
