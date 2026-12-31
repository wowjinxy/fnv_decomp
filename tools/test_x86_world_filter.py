"""Test the Win32 TES collision filter through its installed callback."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_world_walk import WORLD, SETTER
from x86_world_filter import REFERENCE, SETTINGS, GLOBALS, INTERFACE


def run():
    native = ROOT / 'tools/x64'
    filt = (native / 'fnv_win32_world_filter.inl').read_text()
    assert '#include "fnv_win32_world_filter.inl"' in source(REFERENCE)
    main, ui = source(GLOBALS), source(INTERFACE)
    for key in SETTINGS:
        assert 'g_' + key not in main and 'extern Setting g_' + key not in ui
    world = source(WORLD)
    add = world[world.index('struct UpdateParams\n'):world.index('struct FUN_00c85d20_Class\n')]
    # The null-world-object case still runs C66FF0's two packet writes.
    # Verify it directly instead of counting calls to a fake add routine.
    check('world_filter', '\n'.join((
        PRELUDE,
        method(source('src/fallout_shared/tescontainer.cpp'), 'bool TESContainer::IsValidContainerType('),
        method(source('src/fallout_shared/tesdatahandler.cpp'), 'bool TESObjectLIGH::GetCanCarry()'),
        method(source('src/bsmenu/tile3d.cpp'), 'inline void NiAVObject::SetBit(bool val,'),
        method(source(SETTER), 'void FnvWorldWalk::SetHandler('),
        add,
        'bool DAT_011afe58 = false;',
        'void AssignSystemGroup(Target*, UpdateData*) { std::abort(); }',
        'namespace FnvWorldWalk {',
        method((native / 'fnv_win32_world_handlers.inl').read_text(), 'void __cdecl Add('),
        '}',
        filt[filt.index('TESObjectREFR* TESObjectREFR_FindReferenceFor3D'):],
        MAIN,
    )))


PRELUDE = r'''
#include <cassert>
#include <cstdlib>
#include "fnv_win32_world_walk.h"
struct Setting { bool value; bool* Bool() { return &value; } };
Setting g_011ca394, g_011ca3ec;
struct TESContainer { static bool IsValidContainerType(unsigned char); };
struct TESBoundObject { unsigned type; int GetFormType() { return type; } };
struct TESObjectLIGH : TESBoundObject { unsigned pad[41]; unsigned flags; bool GetCanCarry(); };
struct TESObjectREFR {
    TESBoundObject* base;
    TESBoundObject* GetObjectReference() { return base; }
};
class NiAVObject {
public:
    unsigned m_uFlags;
    void SetBit(bool, unsigned int);
};
class NiCollisionObject {
public:
    unsigned pad[2];
    NiAVObject* m_pkSceneObject;
    unsigned flags;
    void* target;
};
static TESObjectREFR* found;
static unsigned searches;
static NiAVObject node;
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* p) {
    assert(p == &node);
    ++searches;
    return found;
}
namespace FnvWorldWalk { CollisionObjectCountCallback handlers[18]; }
static void other(NiCollisionObject*, CollisionObjectCountContext*) { std::abort(); }
'''

MAIN = r'''
int main() {
    using namespace FnvWorldWalk;
    static_assert(offsetof(TESObjectLIGH, flags) == 0xa8);
    static_assert(offsetof(ControlledObj, pTarget) == 0x10);
    static_assert(offsetof(UpdateData, iCount) == 0x14);
    for (auto& slot : handlers) slot = other;
    FnvStartup::InstallWorldActivationCallback();
    assert(handlers[0] == FilteredAddObject);
    for (int i = 1; i < 18; ++i) assert(handlers[i] == other);
    NiCollisionObject collision{};
    collision.m_pkSceneObject = &node;
    for (unsigned options = 0; options < 4; ++options)
    for (unsigned type = 0; type < 256; ++type)
    for (unsigned state = 0; state < 4; ++state) {
        g_011ca394.value = (options & 1) != 0;
        g_011ca3ec.value = (options & 2) != 0;
        TESObjectLIGH light{};
        light.type = type;
        light.flags = state == 3 ? 0xfffffffd : 0xffffffff;
        TESObjectREFR ref{state == 1 ? nullptr : &light};
        found = state == 0 ? nullptr : &ref;
        bool valid = false;
        const unsigned ids[] = {24,25,26,29,30,31,40,41,46,47,49,50,52,103,108,115,116};
        for (unsigned id : ids) valid |= type == id;
        const bool skip = (options & 1) ||
            ((options & 2) && state >= 2 && valid && !(type == 30 && state == 3));
        node.m_uFlags = 0x4000000f;
        searches = 0;
        CollisionObjectCountContext packet{};
        packet.bRecurse = true;
        packet.iCount = 0xab;
        packet.pAuxiliaryData = reinterpret_cast<void*>(8);
        packet.uiFilterFlags = 0x31245678;
        handlers[0](&collision, &packet);
        assert(searches == (options == 2));
        assert(node.m_uFlags == (skip ? 0x40000019 : 0x4000000f));
        assert(packet.bRecurse == !skip && packet.iCount == (skip ? 0xab : 0xaa));
        assert(reinterpret_cast<unsigned>(packet.pAuxiliaryData) == (skip ? 8 : 9));
        assert(packet.uiFilterFlags == 0x31245678 && !collision.target);
    }
}
'''


if __name__ == '__main__':
    run()
