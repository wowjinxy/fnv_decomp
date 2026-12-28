"""Win32 trap listener: separate TES and bhk deleting entries."""
from hashlib import sha256
from x86_doors import block, edit

TRAP = 'src/fallout_shared/havok/testraplistener'
ENTITY = 'src/staging/blk_00540000_od.cpp'
ZONE = 'src/staging/blk_00620000_od.cpp'
ENTRIES = '''#include "TESTrapListener.h"
#include <stddef.h>
static_assert(sizeof(BGSZoneTargetListener) == 8 && sizeof(bhkEntityListener) == 0x14);
static_assert(sizeof(bhkTrapListener) == 0x18 && sizeof(TESTrapListener) == 0x24);
static_assert(offsetof(TESTrapListener, count) == 0x20);

namespace FnvTrap {
struct TesPhantom { void* destroy(unsigned); };
struct TesEntity { void* destroy(unsigned); };
struct PhysicsPhantom { void* destroy(unsigned); };
// 62E3A0, 62E3B0: both enter 62D870, passing the flags untouched.
void* TesPhantom::destroy(unsigned flags) {
    return reinterpret_cast<TESTrapListener*>(reinterpret_cast<char*>(this) - 0x1c)->FUN_0062d870(flags);
}
void* TesEntity::destroy(unsigned flags) {
    return reinterpret_cast<TESTrapListener*>(reinterpret_cast<char*>(this) - 8)->FUN_0062d870(flags);
}
// 62E3C0: bhkTrapListener on its own has no zone prefix.
void* PhysicsPhantom::destroy(unsigned flags) {
    return reinterpret_cast<bhkTrapListener*>(reinterpret_cast<char*>(this) - 0x14)->DestroyIfFlagged(flags);
}
}
'''

# 4EE840 -> 4EE920, 45CEC0. Detach before dropping the reference;
# the embedded head is not heap storage. 554650 restores the entity table.
RELEASE = '''
extern "C" int DAT_0102f13c;
void FnvTrap::Reference::clear() {
    while (next) {
        auto following = next->next;
        next->next = nullptr;
        if (next->item)
            next->item->DecRefCount();
        next->item = nullptr;
        ::operator delete(next);
        next = following;
    }
    if (item)
        item->DecRefCount();
    item = nullptr;
}

void FnvTrap::Entity::cleanup() {
    refs.clear();
    reinterpret_cast<FUN_00554650_Class*>(this)->UpdateState_00554650();
}
'''

TRIGGER = '''
// 62D990 -> 726070 reads the next link at +4.
FUN_0062d990_Class* FUN_0062d990_Class::FUN_0062d990() {
    return next;
}
// 62D8A0: restore the three tables before walking any lists.
void TESTrapListener::FUN_0062d8a0() {
    auto slots = reinterpret_cast<int**>(this);
    slots[0] = &DAT_0104e37c;
    slots[2] = &DAT_0104e350;
    slots[7] = &DAT_0104e338;
    reinterpret_cast<FUN_0062d920_cls*>(this)->TESTrapListener_EmptyTriggerList();
    bhkTrapListener::FUN_0062d760();
    reinterpret_cast<FUN_00620110_Class*>(this)->UpdateState_00620110();
}
'''

PHYSICS = '''
void bhkTrapListener::FUN_0062d760() {
    reinterpret_cast<FUN_0062d740_shell*>(static_cast<hkpPhantomListener*>(this))->UpdateFields_0062d740();
    reinterpret_cast<FnvTrap::Entity*>(this)->cleanup();
}
'''


def trap_delete(text, path):
    if path == TRAP + '_o2_variant.cpp':
        if sha256(text.encode()).hexdigest() != 'e474eeeddde9d2aeb3917719fbb07072bb17ff6b8191e52733bbb977b91fae8c':
            raise ValueError('Recheck the three trap listener deleting adjustments')
        return ENTRIES
    if path == TRAP + '.cpp':
        text = edit(text, 'void bhkTrapListener::FUN_0062d760()\n{}', '')
        return '#include "fnv_win32_trap_delete.h"\n' + block(
            text, 'struct EmptyBase_b4781\n', 'struct EventCaller_62c5a0\n', PHYSICS)
    if path == ENTITY:
        text = edit(text, '    *(char**)((char*)this) = "pFU";',
                    '    *reinterpret_cast<int**>(this) = &DAT_0102f13c;')
        text = block(text, 'struct S_005545f0_Base\n', 'struct VObj\n', RELEASE)
        text = edit(text, '    void FUN_005545f0();\n', '')
        text = edit(text, '    FUN_005545f0();', '    reinterpret_cast<FnvTrap::Entity*>(this)->cleanup();')
        return '#include "fnv_win32_trap_delete.h"\nextern "C" int DAT_0102f13c;\n' + text
    if path == ZONE:
        text = block(text, 'struct DecompBase0\n', 'struct FUN_0062d990_Class\n', '')
        text = edit(text, '    FUN_0062d990_Class* __thiscall FUN_0062d990();',
                    '    void* payload;\n    FUN_0062d990_Class* next;\n    FUN_0062d990_Class* __thiscall FUN_0062d990();')
        text = block(text, 'struct FUN_00620230_DeleteView\n', '// Deletes every node in the firstZone',
                     '''ContNode_620* ContNode_620::FUN_00726070() {
    return *reinterpret_cast<ContNode_620**>(reinterpret_cast<char*>(this) + 4);
}
BSSimpleList<int*>* FUN_00620180_Class::ZoneEntry_QNextEntry() {
    return reinterpret_cast<BSSimpleList<int*>*>(reinterpret_cast<ContOwner_620*>(this)->ZoneEntry_QNextEntry());
}
''')
        text = edit(text, 'delete reinterpret_cast<FUN_00620230_DeleteView*>(current);',
                    'reinterpret_cast<FUN_00620230_Class*>(current)->FUN_00620230(1);')
        return '#include "TESTrapListener.h"\n' + text + TRIGGER
    return text
