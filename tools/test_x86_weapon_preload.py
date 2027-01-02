"""Win32 form-preload boundaries with controlled ammo and task dispatch."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    tes = source('src/fallout_shared/tes.cpp')
    weap = source('src/fallout_shared/tesobjectweap.cpp')
    check('weapon_preload', '\n'.join([
        SETUP, method(tes, 'int TES_GetLODMult(TESForm*'),
        method(tes, 'int TES::GetModelResourceType(TESObject*'),
        method(weap, 'bool TESObjectWEAP::GetHasScope()'),
        method(weap, 'BGSProjectile* TESObjectWEAP::GetProjectileData(Actor*'),
        method(weap, 'void TESObjectWEAP::QueueResourceLoad(int priority'), TEST,
    ]))


SETUP = r'''
#include <cassert>
#include <string>
#include "IO_TASK_PRIORITY.h"
struct Actor {} owner;
struct QueuedFile {} parent;
struct TESForm {
    unsigned char type;
    int GetFormType() { return type; }
};
struct TESObject : TESForm {};
struct TES { static int GetModelResourceType(TESObject*); };
std::string visits;
struct BGSPreloadable {
    virtual void QueueResourceLoad(IO_TASK_PRIORITY, QueuedFile*) = 0;
};
struct BGSProjectile : BGSPreloadable {
    char tag;
    explicit BGSProjectile(char c) : tag(c) {}
    void QueueResourceLoad(IO_TASK_PRIORITY p, QueuedFile* q) override {
        assert(p == 5 && q == &parent);
        visits += tag;
    }
};
struct TESAmmo { struct { BGSProjectile* m_pProjectile; } NVdata; };
struct Model {
    char tag;
    int length;
    int GetModelLength() { return length; }
};
struct Loader {
    void ProcessModelRequest(Model* m, int p, QueuedFile* q, int lod, bool prep, bool add, bool face) {
        assert(q == &parent && p == 5 && prep && !add && !face);
        assert(lod == (m->tag == 's' ? 2 : 0));
        visits += m->tag;
    }
} loader, *g_modelLoader = &loader;

struct TESObjectWEAP : TESObject {
    struct { unsigned char cFlags; BGSProjectile* pProjectile; } data;
    Model ShellCasingModel{'c', 1}, ScopeModel{'s', 1};
    BGSPreloadable* pImpactDataSet;
    TESAmmo* ammo;
    Actor* expected;
    int lookups;
    TESAmmo* GetCurrentAmmo(Actor* holder) {
        assert(holder == expected);
        ++lookups;
        return ammo;
    }
    bool GetHasScope();
    BGSProjectile* GetProjectileData(Actor*);
    void QueueResourceLoad(int, QueuedFile*, bool);
};
'''

TEST = r'''
int main() {
    TESObjectWEAP w{};
    for (int i = 0; i < 256; ++i) {
        w.type = w.data.cFlags = static_cast<unsigned char>(i);
        assert(w.GetHasScope() == ((i & 4) != 0));
        int lod = 1;
        for (int code : {24,25,26,29,31,40,41,46,47,50,103,108,115,116})
            if (i == code) lod = 2;
        if (i == 42 || i == 43) lod = 3;
        assert(TES::GetModelResourceType(&w) == lod);
    }
    BGSProjectile fallback('f'), overrideShot('a'), impact('i');
    w.data.pProjectile = &fallback;
    w.type = 40;
    w.expected = &owner;
    assert(w.GetProjectileData(&owner) == &fallback);
    TESAmmo ammo{};
    w.ammo = &ammo;
    assert(w.GetProjectileData(&owner) == &fallback);
    ammo.NVdata.m_pProjectile = &overrideShot;
    assert(w.GetProjectileData(&owner) == &overrideShot);
    w.expected = nullptr;
    w.pImpactDataSet = &impact;
    w.QueueResourceLoad(5, &parent, false);
    assert(visits == "cai" && w.lookups == 5);
    visits.clear();
    w.ammo = nullptr;
    w.QueueResourceLoad(5, &parent, true);
    assert(visits == "csfi" && w.lookups == 7);
    visits.clear();
    w.data.cFlags = 0;
    w.data.pProjectile = nullptr;
    w.ShellCasingModel.length = 0;
    w.pImpactDataSet = nullptr;
    w.QueueResourceLoad(5, &parent, true);
    assert(visits.empty() && w.lookups == 8);
}
'''


if __name__ == '__main__':
    run()
