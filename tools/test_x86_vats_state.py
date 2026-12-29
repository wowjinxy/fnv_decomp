"""Win32 VATS: exercise real command cleanup, smart field lifetime and AP arithmetic."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_vats_state import AI


def run():
    vats = source(AI + 'combat/vats.cpp')
    stage = source('src/staging/blk_009c0000_od.cpp')
    hit = source(AI + 'combat/hitdata.cpp')
    camera = source('src/fallout_shared/bgscamerashot.cpp')
    lists = source('src/bscore/bssimplelist.cpp')
    routines = '\n'.join((
        lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):lists.index('// Initializes m_item from item')],
        method(lists, 'template <class T> T& BSSimpleList<T>::GetItem('),
        method(lists, 'template <class T> BSSimpleList<T>* BSSimpleList<T>::GetNext('),
        method(lists, 'template <class T> bool BSSimpleList<T>::IsEmpty('),
        method(lists, 'template <class T> void BSSimpleList<T>::RemoveHead('),
        method(lists, 'template <class T> void BSSimpleList<T>::RemoveAll('),
        method(lists, 'template <class T> BSSimpleList<T>::~BSSimpleList('),
        method(lists, 'template <> unsigned int BSSimpleList<VATSCommand*>::ItemsInList('),
        method(hit, 'VATSCommand::~VATSCommand('),
        method(stage, 'void* VATSCommand::ScalarDtor('),
        method(vats, 'void VATS::ProcessVATSCommands('),
        method(camera, 'void VATS::ResetCameraShot('),
        method(stage, 'VATS::VATS()'),
        method(stage, 'VATS::~VATS()'),
        method(source('src/fallout_shared/actionpoints.cpp'), 'float ActionPoints::GetActionPoints('),
        method(source(AI + 'actor.cpp'), 'void Actor::RestoreActionPoints('),
    ))
    check('vats_state', r'''
#include <cassert>
#include <new>
#include <cstring>
#include "ActorValue.h"
#include "VATSCommand.h"
#include "fnv_win32_vats_state.h"
#include "fnv_win32_action_points.h"

static unsigned step, drops, calls;
class NiRefObject {};
template<> NiPointer<NiRefObject>::NiPointer(NiRefObject* p) : m_pObject(p) {}
template<> NiPointer<NiRefObject>& NiPointer<NiRefObject>::operator=(NiRefObject* p) {
    assert(!p && !m_pObject);
    return *this;
}
template<> NiPointer<NiRefObject>::~NiPointer() {
    if (m_pObject) {
        assert(step == 7);
        ++drops;
    }
}
int xiShotIndex = 91;
VATS* watched;
class BGSCameraShot {} camera;
class ImageSpaceModifierInstance {};
ImageSpaceModifierInstance* mods[2];
void ImageSpaceModifierInstance_Stop(ImageSpaceModifierInstance* p) {
    assert(!watched->pCamera && !watched->pCameraList);
    assert(!watched->fCameraTimer && !watched->fCameraMinTimer);
    assert(step == 5 || step == 6);
    if (step == 6) assert(!watched->pImagespaceMod);
    assert(p == mods[step++ - 5]);
}
void FnvReleaseVATSCamera(BGSCameraShot* p) {
    assert(++step == 5 && p == &camera && watched->pCamera == p);
    assert(watched->commandList.IsEmpty());
}
void* releases[3];
void Deallocate(void* p) {
    assert(step >= 1 && step <= 3 && p == releases[step - 1]);
    assert(watched->commandList.m_item == releases[step <= 2 ? 1 : 2]);
    ++step;
}
struct FUN_00498910_shell {
    void Animation_SpecialIdleFree(bool a, bool b) {
        assert(++step == 1 && a && !b && watched->pMeleeAttack);
    }
} anim;
namespace FnvGame {
struct Rate {
    float value = 0.25f;
    float* Float() { ++calls; return &value; }
} Float1786;
}
class TESBoundObject {} weapon;
struct Record { TESBoundObject* pContainerObj; };
struct Process {
    int reads = 0;
    Record* first;
    Record* second;
    Record* GetActiveWeapon() { return reads++ ? second : first; }
};
class Actor {
public:
    bool player = true;
    Process* pCurrentProcess = nullptr;
    unsigned applied = 0;
    bool modified = false;
    float last = 0;
    FUN_00498910_shell* GetAnimation() const { return &anim; }
    bool IsPlayerRef() { return player; }
    float GetBaseActorValueFloat(ActorValue::Index which) {
        assert(which == 12 && modified);
        return 20;
    }
    void RestoreActorValue(int which, float v) {
        assert(which == 12 && modified);
        modified = false; last = v; ++applied;
    }
    void RestoreActionPoints(float);
} actor;
Actor* DAT_011f21f0 = &actor;
TESBoundObject* expected;
void ApplyPerkModifiers(int id, Actor* a, TESBoundObject* item, float* amount) {
    assert(id == 0x27 && a == &actor && item == expected && !a->modified);
    a->modified = true;
    *amount += 0.5f;
}
''' + routines + r'''
VATS DAT_011f2250;
int main() {
    auto& v = DAT_011f2250;
    assert(!xiShotIndex && !v.eMode && !v.bAiming && v.bFirstVatsAttack);
    assert(!v.pCamera && !v.pCameraList && !v.pFirstProjectile && !v.pLastProjectile);
    assert(!v.pUnEquipWeapon && !v.pUnEquipExtra && !v.iKillCount && !v.spVATSLight.m_pObject);
    assert(!v.pImagespaceMod && !v.pTransitionImagespaceMod && v.commandList.IsEmpty());
    actor.player = false;
    actor.RestoreActionPoints(1);
    actor.player = true;
    for (int mode = 1; mode <= 4; ++mode) {
        v.eMode = mode;
        actor.RestoreActionPoints(1);
        assert(!actor.applied && !calls && !v.commandList.ItemsInList());
    }
    v.eMode = 0;
    actor.RestoreActionPoints(2);
    assert(actor.applied == 1 && actor.last == 20);
    Process proc{};
    actor.pCurrentProcess = &proc;
    actor.RestoreActionPoints(0);
    assert(proc.reads == 1 && actor.last == 10);
    Record first{}, second{&weapon};
    proc = {0, &first, &second};
    expected = &weapon;
    actor.RestoreActionPoints(3);
    assert(proc.reads == 2 && actor.last == 25 && calls == 3 && actor.applied == 3);

    alignas(VATS) unsigned char raw[sizeof(VATS)];
    std::memset(raw, 1, sizeof(raw));
    xiShotIndex = 2;
    watched = new (raw) VATS;
    assert(!xiShotIndex && watched->bAiming && watched->bFirstVatsAttack);
    alignas(VATSCommand) unsigned char commands[2][sizeof(VATSCommand)];
    auto* one = new (commands[0]) VATSCommand{};
    auto* two = new (commands[1]) VATSCommand{};
    int hit = 0;
    one->m_pActionObject = reinterpret_cast<HitData*>(&hit);
    releases[0] = &hit; releases[1] = one; releases[2] = two;
    auto& head = watched->commandList;
    head.m_pkNext = new BSSimpleList<VATSCommand*>;
    head.m_pkNext->m_item = two;
    assert(head.ItemsInList() == 1 && !head.IsEmpty());
    head.m_item = one;
    assert(head.ItemsInList() == 2);
    watched->eMode = 4;
    watched->pMeleeAttack = reinterpret_cast<TESIdleForm*>(&hit);
    watched->pCameraList = reinterpret_cast<BSSimpleList<BGSCameraShot*>*>(&hit);
    watched->pCamera = &camera;
    watched->fCameraTimer = watched->fCameraMinTimer = 3.0f;
    ImageSpaceModifierInstance a, b;
    mods[0] = &a; mods[1] = &b;
    watched->pImagespaceMod = reinterpret_cast<ImageSpaceModifierInstanceForm*>(&a);
    watched->pTransitionImagespaceMod = reinterpret_cast<ImageSpaceModifierInstanceRB*>(&b);
    NiRefObject light;
    watched->spVATSLight.m_pObject = &light;
    watched->ResetCameraShot();
    assert(!watched->pMeleeAttack && !watched->pTransitionImagespaceMod);
    assert(!drops && step == 7 && watched->eMode == 4 && head.IsEmpty() && !head.ItemsInList());
    watched->~VATS();
    assert(drops == 1 && step == 7);
}
''', headers=('include/VATSCommand.h',))


if __name__ == '__main__':
    run()
