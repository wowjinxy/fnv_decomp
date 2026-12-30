"""Exercise the Win32 actor startup package dispatcher with observable neighbors."""
from test_x86_pair_map import check


def run():
    check('actor_package_init', r'''
#include <cassert>
#include <cfloat>
#include <string>
static std::string events;
struct TESForm {
    bool disabled;
    bool GetDisabled() const { return disabled; }
};
struct NiPoint3 { float x, y, z; };
struct Actor;
struct Loc { unsigned char locationType; };
struct Package {
    int type;
    Loc* pPackLoc;
    bool inRange;
    int GetPackType() { return type; }
    bool IsActorWithinPackageRadius(Actor*, bool a, float radius, bool b) {
        assert(!a && !b && radius == -1.0f); events += 'R'; return inRange;
    }
    int* GetPackageLocationCell(Actor*) { events += 'C'; return &type; }
    bool* GetPackageWorldSpace(Actor*) { events += 'W'; return &inRange; }
    NiPoint3 GetPackageLocationPosition(Actor*) { events += 'P'; return {1, 2, 3}; }
};
struct Process {
    Package* current;
    void ResetPackageState() { events += 'r'; }
    void SetMobileObjectState(Actor*, bool flag) { assert(!flag); events += 's'; }
    void CheckForNewPackage(Actor*, bool flag) { assert(!flag); events += 'n'; }
    Package* GetCurrentPackage() { events += 'g'; return current; }
};
namespace FnvStartup {
    bool flag;
    void* MainInstance() { return &flag; }
    bool MainActivationFlag(const void* p) { assert(p == &flag); return flag; }
}
struct TESObjectREFR : TESForm {
    Package* expected;
    static void SetParentCellAndWorldspace(TESObjectREFR* obj, int* c, bool* w) {
        assert(c == &obj->expected->type && w == &obj->expected->inRange);
        events += 'M';
    }
    void TESObjectREFR_SetAngleOnReferenceX(float angle) { assert(angle == FLT_MAX); events += 'A'; }
};
struct Actor : TESObjectREFR {
    Process* pCurrentProcess;
    Package* pInitialPackage;
    bool persistent;
    bool GetReferencePersistence() { return persistent; }
    void SetPos(NiPoint3* p) { assert(p->x == 1 && p->y == 2 && p->z == 3); events += 'S'; }
    void RefreshPackageState() { events += 'F'; }
    void Actor_InitPackageLocations(bool);
    void verify(bool initial, const char* sequence) {
        events.clear();
        Actor_InitPackageLocations(initial);
        assert(events == sequence);
    }
};
#include "fnv_win32_actor_package_init.inl"
int main() {
    Actor actor{};
    actor.disabled = true;
    actor.verify(false, "");
    actor.disabled = false;
    Process p{};
    actor.pCurrentProcess = &p;
    actor.verify(false, "rngF");
    Package saved{3}, current{2};
    p.current = &saved;
    FnvStartup::flag = true;
    actor.verify(true, "gF");
    assert(!actor.pInitialPackage);
    FnvStartup::flag = false;
    actor.persistent = true;
    actor.expected = &saved;
    actor.verify(false, "rsngRCWAPSMF");
    assert(actor.pInitialPackage == &saved);
    p.current = &current;
    actor.verify(false, "rsngF");
    actor.verify(true, "gRCWAPSMF");
    assert(actor.pInitialPackage == &saved);
    saved.inRange = true;
    actor.verify(true, "gRF");
    saved.inRange = false;
    saved.type = 13;
    actor.verify(true, "gRCWAF");
    saved.type = 3;
    Loc location{1};
    saved.pPackLoc = &location;
    actor.verify(true, "gRCWAF");
    location.locationType = 2;
    actor.verify(true, "gRCWAPSMF");
}
''')


if __name__ == '__main__':
    run()
