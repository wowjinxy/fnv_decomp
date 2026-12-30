"""Test the Win32 world query and combat gravity cache across translation units."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_combat_gravity import INIT, READER, SHOT


def run():
    assert '#include "fnv_win32_combat_gravity.inl"' in source(INIT)
    assert 'kImpulse = *FnvCombat::Gravity(pkWorld);' in source(SHOT)
    scale = source('src/staging/blk_00440000_od.cpp')
    zero = source('tools/x64/fnv_win32_proxy_position.inl')
    check('combat_gravity', '\n'.join([r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include "fnv_win32_combat_gravity.inl"
''', next(line for line in zero.splitlines() if line.startswith('alignas(16) __m128 DAT_01267e30 =')),
        method(scale, 'void* __cdecl hkVector4_getZero()'),
        method(scale, 'float HK2NI(float afValue)'), r'''
float CombatUtilities_GetWorldGravity();
namespace {
    // Only the exterior wrapper and the object returned by its slot 37 are fixtures.
    struct alignas(16) Physics { int pad[4]; float lanes[4]; };
    Physics world = {{}, {2, 4, -9.5f, 17}}, other = {{}, {9, 8, 7, 6}};
    int calls;
    Physics* first;
    void* __fastcall readWorld(bhkWorld* self);
    using Query = decltype(&readWorld);
    Query slots[38];
    Query* table = slots;
    void* __fastcall readWorld(bhkWorld* self) {
        assert(self == reinterpret_cast<bhkWorld*>(&table));
        return ++calls % 3 == 1 ? first : &other;
    }
}
bhkWorld* __cdecl TESObjectCELL_ExteriorWorld() { return reinterpret_cast<bhkWorld*>(&table); }
int main() {
    slots[37] = readWorld;
    assert(CombatUtilities_GetWorldGravity() == 0);
    first = &world;
    const auto* vector = FnvCombat::Gravity(TESObjectCELL_ExteriorWorld());
    assert(calls == 3 && (const void*)vector == world.lanes);
    assert(!memcmp(vector, world.lanes, 16));
    NegateCharacterControllerValue();
    assert(calls == 6 && CombatUtilities_GetWorldGravity() == HK2NI(9.5f));
    world.lanes[2] = 2.5f;
    NegateCharacterControllerValue();
    assert(calls == 9 && CombatUtilities_GetWorldGravity() == -HK2NI(2.5f));
    first = nullptr;
    assert(FnvCombat::Gravity(TESObjectCELL_ExteriorWorld()) == hkVector4_getZero());
    NegateCharacterControllerValue();
    assert(calls == 15 && CombatUtilities_GetWorldGravity() == 0);
    assert(std::signbit(CombatUtilities_GetWorldGravity()));
}
''']), companions=['#include "fnv_win32_combat_gravity.h"\n' +
                   method(source(READER), 'float CombatUtilities_GetWorldGravity()')])


if __name__ == '__main__':
    run()
