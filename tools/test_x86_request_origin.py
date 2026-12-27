"""Check the Win32 observer's hide request and base movement fields in isolation."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_destination import AI, SHARED


def run():
    cl, env = find_msvc('x86')
    actor = source(AI + 'actor.cpp')
    mover = source(AI + 'movement/actormover.cpp')
    request = source(SHARED + 'pathingrequest.cpp')
    observer = source(AI + 'highprocess_rtti_variant.cpp')
    package = source(AI + 'spectatorpackage_od_variant.cpp')
    start = observer.index('            PathingRequestHide requestSlot13;')
    end = observer.index('            if (apActor->GetBlocked())', start)
    methods = '\n'.join([
        method(request, 'float PathingRequest::GetFloatAtOffset68()\n'),
        method(request, 'float PathingRequest::GetFloatAtOffset68() const'),
        method(request, 'void PathingRequest::SetCantOpenDoors('),
        method(request, 'void PathingRequest::SetCanSwim('),
        method(request, 'void PathingRequest::SetCanFly('),
        method(request, 'void PathingRequest::SetInitialPathHeading('),
        method(mover, 'void PathingRequest::FUN_006d3ae0('),
        method(mover, 'void PathingRequest::InitFromActor('),
        method(actor, 'bool Actor::Actor_SetPathfindingFlee('),
        method(package, 'NiPoint3 SpectatorPathView::GetEventCenter() const'),
        method(source('src/fallout_shared/tesobjecttree_h_unit.cpp'), 'void PathingRequest::SetCenterRadius('),
    ])
    with TemporaryDirectory(prefix='fnv-observe-') as tmp:
        cpp = Path(tmp) / 'observe.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <cstring>
#include <initializer_list>
#include "fnv_spectator_path.h"

struct Actor;
struct PathingRequest;
struct TESObjectREFR {};
struct PathingAvoidNodeArray {} nodes;
static int creates, drops, submits, accepted;
PathingAvoidNodeArray* SpectatorPathView::CreateAvoidNodeArray() {
    ++creates;
    return &nodes;
}
template<class T, unsigned N> struct BSSimpleArray {};
struct PathingLocation {
    NiPoint3 loc;
    TESObjectREFR* ref;
    unsigned char pad[24];
    PathingLocation() = default;
    explicit PathingLocation(TESObjectREFR* r) : ref(r) {}
    PathingLocation(const NiPoint3& p, TESObjectREFR* r) : loc(p), ref(r) {}
};
namespace fnv_006e29f0 {
struct FUN_006e29f0_sub {
    bool value;
    bool v10() { return value; }
};
}
namespace PackagePathing {
struct Base {
    struct Race { bool value; bool Flag() { return value; } } race;
};
}
struct ActorMover {
    bool result;
    bool SetGoal(const PathingRequest*);
};
struct Actor : TESObjectREFR {
    struct Base { char pad[48]; fnv_006e29f0::FUN_006e29f0_sub ability; } base;
    PackagePathing::Base other;
    float width, heading;
    bool swim, fly, creature;
    ActorMover* pActorMover;
    float GetPathingWidth() { return width; }
    bool DoesSwim_0087f350() { return swim; }
    bool DoesFly_0087f390() { return fly; }
    bool IsCreature() { return creature; }
    Base* GetActorBase() { assert(creature); return &base; }
    PackagePathing::Base* FUN_004181e0() { assert(creature); return &other; }
    float GetCurrentTargetDistance(bool b) { assert(!b); return heading; }
    bool Actor_SetPathfindingFlee(PathingRequest*);
};
struct PathingRequest {
    unsigned char header[12]{};
    PathingLocation Origin{}, Destination{};
    Actor* actor = nullptr;
    unsigned tail[2]{};
    float fActorRadius = 0, height = 321, delta = -6, fTargetRadius = 99;
    unsigned char mid[24]{};
    float fInitialPathHeading = 0;
    void* avoid = nullptr;
    bool bCantOpenDoors = true;
    unsigned char pad[4]{};
    bool bCanSwim = false, bCanFly = false, wait = false, bFirstTangentUsesHeading = false;
    unsigned char suffix[15]{};
    void SetActorLockData(Actor* a) { actor = a; }
    void SetAvoidNodeArray(BSSimpleArray<void*, 1024>* p) { avoid = p; }
    void SetCenterRadius(float);
    void SetCanSwim(bool);
    void SetCanFly(bool);
    void SetCantOpenDoors(bool);
    void SetInitialPathHeading(float);
    void InitFromActor(Actor*);
    float GetFloatAtOffset68();
    float GetFloatAtOffset68() const;
    void FUN_006d3ae0(float);
};
struct PathingRequestHide : PathingRequest {
    PathingLocation ThreatLocation;
    float fMinHideDistance;
    ~PathingRequestHide() { ++drops; }
};
static_assert(sizeof(PathingRequestHide) == 0xdc);
static_assert(offsetof(PathingRequest, fActorRadius) == 0x68);
static_assert(offsetof(PathingRequest, bFirstTangentUsesHeading) == 0xa0);
''' + methods + r'''
bool ActorMover::SetGoal(const PathingRequest* p) {
    ++submits;
    const auto* r = static_cast<const PathingRequestHide*>(p);
    assert(r->Origin.ref == r->actor && r->ThreatLocation.ref == r->actor);
    assert(r->ThreatLocation.loc.x == 1 && r->ThreatLocation.loc.y == -7 && r->ThreatLocation.loc.z == 3);
    assert(r->fMinHideDistance == 141.25f && r->fTargetRadius == 64.f);
    assert(r->avoid == &nodes && creates == submits && drops == submits - 1);
    assert(r->bCantOpenDoors == (!r->actor->creature || r->actor->other.race.value));
    return result;
}
void observe(Actor* apActor, SpectatorPathView* spectator) {
''' + observer[start:end] + r'''
    assert(drops == submits - 1);
    ++accepted;
}
int main() {
    ActorMover mover{};
    Actor a{};
    a.pActorMover = &mover;
    SpectatorPathView spectator{};
    spectator.distance = 13.25f;
    spectator.eventCenter.x = 1;
    spectator.eventCenter.y = -7;
    spectator.eventCenter.z = 3;
    int expected = 0;
    for (int mask = 0; mask < 64; ++mask) {
        a.width = mask + 4.125f;
        a.heading = mask - 1.75f;
        a.swim = (mask & 1) != 0;
        a.fly = (mask & 2) != 0;
        a.creature = (mask & 4) != 0;
        a.base.ability.value = (mask & 8) != 0;
        a.other.race.value = (mask & 16) != 0;
        mover.result = (mask & 32) != 0;
        PathingRequest r;
        r.InitFromActor(&a);
        assert(r.bCantOpenDoors == (!a.creature || a.base.ability.value));
        assert(r.bCanSwim == a.swim && r.bCanFly == a.fly && !r.wait);
        assert(r.fInitialPathHeading == a.heading && r.bFirstTangentUsesHeading);
        assert(r.height == 321 && r.delta == -6 && r.fTargetRadius == 99);
        float radius = static_cast<float>(a.width * 0.60000002384185791015625);
        assert(r.GetFloatAtOffset68() == radius);
        assert(static_cast<const PathingRequest&>(r).GetFloatAtOffset68() == radius);
        observe(&a, &spectator);
        expected += mover.result;
        assert(drops == mask + 1 && submits == drops && accepted == expected);
    }
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'),
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 observer check')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: 64 observer origin, hide, acceptance and cleanup cases passed')


if __name__ == '__main__':
    run()
