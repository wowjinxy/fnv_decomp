"""Exercise actual listener entry points and lists with observed leaf destructors."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_trap_delete import TRAP, ENTITY, ZONE


def part(text, start, end):
    i = text.index(start)
    return text[i:text.index(end, i)]


def run():
    trap, entity, zone = map(source, (TRAP + '.cpp', ENTITY, ZONE))
    parts = [
        source(TRAP + '_o2_variant.cpp'),
        part(entity, 'struct FUN_00554650_Class\n', 'void __cdecl TESObjectCELL_SaveRenderFailureData'),
        part(entity, 'void FnvTrap::Reference::clear()', 'struct VObj\n'),
        part(trap, 'struct FUN_0062d740_shell\n', 'struct FUN_0062dee0_shell\n'),
        method(trap, 'void bhkTrapListener::FUN_0062d760()'),
        method(trap, 'void* TESTrapListener::FUN_0062d870('),
        method(trap, 'void* bhkTrapListener::DestroyIfFlagged('),
        part(zone, 'struct FUN_0062d9e0_shell\n', 'struct FUN_006317c0_Class'),
        part(zone, 'struct FUN_00620180_Class\n', 'struct FUN_00620130_Class'),
        part(zone, 'struct FUN_00620230_Class\n', 'struct FUN_0057b700_class'),
        part(zone, 'struct FUN_00620110_Class\n', 'struct FUN_006205a0_Class'),
        part(zone, 'struct FUN_0062d990_Class\n', 'class BasePrim_b9581'),
        part(zone, 'struct ContNode_620\n', '// Four-byte list payload;'),
        part(zone, 'struct ZoneTargetListenerView :', 'void TESTrapListener::FUN_0062d8a0()'),
        method(zone, 'void TESTrapListener::FUN_0062d8a0()')
    ]
    check('trap_delete', PREFIX + '\n'.join(parts) + TEST,
          ['include/' + h + '.h' for h in ('TESTrapListener', 'BGSZoneTargetListener', 'bhkTrapListener',
                                          'bhkEntityListener', 'hkpEntityListener', 'hkpPhantomListener')])


PREFIX = r'''
#include <cassert>
#include <cstdlib>
#include <intrin.h>
#include "fnv_win32_trap_delete.h"
#include "fnv_native_nirefobject.inl"
void NiMemObject::operator delete(void*, size_t) { abort(); }
int DAT_0104e3d0, DAT_0104d9e0;
extern "C" { int DAT_0104e37c, DAT_0104e350, DAT_0104e338, DAT_0102f13c; }
static void* freed[12];
static int countFree, countRelease;
void __cdecl operator delete(void* p) noexcept {
    assert(countFree < 12);
    freed[countFree++] = p; // retain backing storage to inspect the final fields
}
template<class T> class BSSimpleList;
'''

TEST = r'''
static unsigned* owner;
struct Probe : NiRefObject {
    int order;
    void DeleteThis() override {
        assert(owner[7] == unsigned(&DAT_0104e3d0));
        assert(!owner[8] && ++countRelease == order);
        assert(!reinterpret_cast<FnvTrap::Reference*>(owner+5)->next ||
               !reinterpret_cast<FnvTrap::Reference*>(owner+5)->next->next);
    }
};
void FUN_0062d9e0_shell::CallMemberAtOffset() {
    assert(owner[0] == unsigned(&DAT_0104e37c) && owner[2] == unsigned(&DAT_0104e350));
    assert(owner[7] == unsigned(&DAT_0104e338) && !countRelease);
}
void FUN_00620230_Class::FUN_0061fc50() {
    assert(owner[0] == unsigned(&DAT_0104d9e0) && owner[2] == unsigned(&DAT_0102f13c));
    assert(countRelease == 2 && !owner[5] && !owner[6]);
}
int main() {
    using namespace FnvTrap;
    for (unsigned flags=0; flags<4; ++flags) {
        unsigned bytes[10] = {0};
        bytes[9] = 0x12345678;
        owner = bytes;
        Probe a,b;
        a.order=2; b.order=1;
        a.IncRefCount(); b.IncRefCount();
        Reference tail{&b,nullptr}, first{nullptr,&tail};
        auto head = reinterpret_cast<Reference*>(owner+5);
        *head = {&a,&first};
        countFree=countRelease=0;
        if (flags & 2) {
            assert(reinterpret_cast<PhysicsPhantom*>(owner+7)->destroy(flags)==owner+2);
            assert(freed[0]==&first && freed[1]==&tail);
            if (flags & 1) assert(freed[2]==owner+2);
            assert(countFree==2+(flags&1));
        } else {
            FUN_0062d990_Class y{}, x{nullptr,&y};
            unsigned zone2[3]{}, zone1[3]{0,0,unsigned(zone2+1)};
            owner[8]=unsigned(&x); owner[1]=unsigned(zone1);
            auto ret = flags ? reinterpret_cast<TesPhantom*>(owner+7)->destroy(flags)
                             : reinterpret_cast<TesEntity*>(owner+2)->destroy(flags);
            assert(ret==owner && !owner[1] && !owner[8]);
            assert(freed[0]==&x && freed[1]==&y && freed[2]==&first && freed[3]==&tail);
            assert(freed[4]==zone1 && freed[5]==zone2 && countFree==6+flags);
            if (flags) assert(freed[6]==owner);
        }
        assert(countRelease==2 && !head->item && !head->next && bytes[9]==0x12345678);
    }
}
'''

if __name__ == '__main__':
    run()
