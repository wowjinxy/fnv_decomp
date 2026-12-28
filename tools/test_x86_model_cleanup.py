"""Check model deletion receiver, selected destructor, free order and flags."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_model_cleanup import WATER, CARAVAN, WATER_DTOR


def run():
    assert WATER_DTOR in source(WATER)
    methods = []
    for path in (WATER, CARAVAN):
        body = source(path[:-4] + '_o2_variant.cpp')
        methods.append(body[body.index('static_assert'):])
    check('model_cleanup', r'''
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <initializer_list>
#include "fnv_win32_model_cleanup.h"

static void* expected;
static int order, frees;
void __cdecl operator delete(void* p) noexcept {
    if (p == expected) {
        assert(order % 100 == 21);
        ++frees;
    }
    free(p);
}
struct TESBoundObject {
    virtual ~TESBoundObject() { assert(this == expected); order = 10*order + 1; }
    char rest[44];
};
struct TESFullName { virtual ~TESFullName() {} char pad[8]; };
struct TESModel {
    virtual ~TESModel() { order = 10*order + 2; }
};
struct TESModelTextureSwap : TESModel {};
struct BGSPlaceableWater : TESBoundObject, TESModel {
    ~BGSPlaceableWater() override;
};
struct TESCaravanCard : TESBoundObject, TESFullName, TESModelTextureSwap {
    char pad[0x9c-0x40], faceTexture[12], backTexture[12];
    ~TESCaravanCard() override { order = 3; }
};
struct TESCaravanMoney : TESBoundObject, TESFullName, TESModelTextureSwap {
    char pad[0x8c-0x40], anteModels[64];
    ~TESCaravanMoney() override { order = 4; }
};
''' + WATER_DTOR + '\n'.join(methods) + r'''
template<class T, class Model, class Entry>
void exercise(unsigned offset, int sequence) {
    for (unsigned flags : {0u,1u,2u,3u,0x80000000u,0xffffffffu}) {
        expected = malloc(sizeof(T));
        assert(expected);
        T* form = ::new(expected) T;
        order = frees = 0;
        auto* part = static_cast<Model*>(form);
        assert((char*)part == (char*)expected + offset);
        assert(reinterpret_cast<Entry*>(part)->destroy(flags) == expected);
        assert(order == sequence && frees == int(flags & 1));
        if (!(flags & 1)) free(expected);
        expected = nullptr;
    }
}
int main() {
    exercise<BGSPlaceableWater,TESModel,WaterModelEntry>(0x30,21);
    exercise<TESCaravanCard,TESModelTextureSwap,CardModelEntry>(0x3c,321);
    exercise<TESCaravanMoney,TESModelTextureSwap,MoneyModelEntry>(0x3c,421);
}
''')


if __name__ == '__main__':
    run()
