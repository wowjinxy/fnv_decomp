"""Exercise the Win32 package queries against controlled actor and cell services."""
from test_x86_actor_stop import source
from test_x86_pair_map import check


def run():
    package = source('src/fallout_shared/package.cpp')
    assert package.count('#include "fnv_win32_package_location.inl"') == 1
    assert 'class xPkg\n' not in package and 'namespace fnv_00675c20 {' not in package
    check('package_location', r'''
#include <cassert>
#include <cstddef>
#include <cstring>

struct NiPoint3 {
    float x, y, z;
    static const NiPoint3 ZERO;
};
const NiPoint3 NiPoint3::ZERO{};
struct TESForm {};
struct TESWorldSpace : TESForm {};
struct TESObjectREFR;
struct TESObjectCELL : TESForm {
    TESWorldSpace* world{};
    TESObjectREFR* first{};
    bool interior{};
    TESWorldSpace* GetParentWorldSpace() { return world; }
    TESObjectREFR* GetFirstRefr() { return first; }
    bool IsCellInterior() { return interior; }
    int GetCellGridX() { assert(!interior); return -3; }
    int GetCellGridY() { assert(!interior); return 7; }
};
struct TESObjectREFR : TESForm {
    TESObjectCELL* cell{};
    NiPoint3 pos{};
    const NiPoint3* GetPos() const { return &pos; }
    TESObjectCELL* GetParentCell() { return cell; }
    TESWorldSpace* GetParentWorldSpace() { return cell ? cell->world : nullptr; }
};
struct TESPackage;
struct BaseProcess {
    TESPackage* package{};
    TESObjectREFR* target{};
    int queries{};
    TESPackage* GetOneTimePackage() { return package; }
    TESObjectREFR* GetActiveCombatTarget() { ++queries; return target; }
};
struct Extra {
    bool present{};
    bool GetPackageStartLocation() { return present; }
};
struct MobileObject : TESObjectREFR {
    char padding[0x68 - sizeof(TESObjectREFR)]{};
    BaseProcess* pCurrentProcess{};
    TESObjectREFR* linked{};
    int calls{}, refreshed{};
    Extra start;
    TESWorldSpace* world{};
    TESObjectCELL* interior{};
    NiPoint3 coord{51,52,53};
    TESObjectREFR* GetLinkedRef() { ++calls; return linked; }
    TESWorldSpace* GetPackageStartLocationWorld() { return world; }
    TESObjectCELL* GetPackageStartLocationInteriorCell() { return interior; }
    const NiPoint3* GetPackageStartLocationCoord() { return &coord; }
    Extra* GetExtraData() { return &start; }
    void ProcessAnimation() { ++refreshed; start.present = true; coord = pos; }
    TESForm* Unk_A5() { return world; }
    TESForm* Unk_A6() { return interior; }
    NiPoint3 GetEditorPosition() { return {71,72,73}; }
    const char* GetName() { return "actor"; }
};
struct TESPackage {
    struct LocationData {
        unsigned char locationType{};
        unsigned radius{};
        union { TESForm* form; TESObjectREFR* refr; } object{};
    };
    char pad[0x2c]{};
    LocationData* pPackLoc{};
    TESWorldSpace* GetPackageWorldSpace(MobileObject*);
    TESObjectCELL* GetPackageLocationCell(MobileObject*);
    const NiPoint3 GetPackageLocationPosition(MobileObject*);
};
static int warnings;
int Warning(const char* message, const char* name) {
    assert(strstr(message,"AI: %s is assigned") && !strcmp(name,"actor"));
    ++warnings;
    return 0;
}
#include "fnv_win32_package_location.inl"
int main() {
    TESPackage pkg{}, other{};
    TESPackage::LocationData loc{};
    TESWorldSpace here, there;
    TESObjectCELL local, remote;
    local.world=&here;
    remote.world=&there;
    MobileObject actor{};
    actor.pos={1,2,3}; actor.cell=&local;
    TESObjectREFR target{};
    target.pos={21,22,23}; target.cell=&remote;
    auto expect = [&](MobileObject* a, TESWorldSpace* w, TESObjectCELL* c, NiPoint3 p) {
        assert(pkg.GetPackageWorldSpace(a)==w);
        assert(pkg.GetPackageLocationCell(a)==c);
        auto result = pkg.GetPackageLocationPosition(a);
        assert(result.x==p.x && result.y==p.y && result.z==p.z);
    };
    expect(nullptr, nullptr, nullptr, {});
    expect(&actor, &here, &local, actor.pos);
    assert(actor.refreshed==2);
    pkg.pPackLoc=&loc;
    loc.locationType=2;
    actor.world=&there; actor.interior=&remote; actor.coord={11,12,13};
    expect(&actor,&there,&remote,actor.coord);
    assert(actor.refreshed==2);
    actor.start.present=false;
    expect(&actor,&there,&remote,actor.pos);
    assert(actor.refreshed==3);
    loc.locationType=3;
    expect(&actor,&there,&remote,{71,72,73});
    loc.locationType=0;
    expect(&actor,&here,&local,{71,72,73});
    assert(warnings==1);
    loc.object.refr=&target;
    expect(nullptr,&there,&remote,target.pos);
    loc.locationType=1;
    loc.object.form=&remote;
    expect(nullptr,&there,&remote,{-12288,28672,0});
    remote.interior=true;
    expect(nullptr,&there,&remote,{});
    remote.first=&target;
    expect(nullptr,&there,&remote,target.pos);
    loc.locationType=6;
    expect(&actor,&here,&local,{71,72,73});
    assert(warnings==2 && actor.calls==3);
    actor.linked=&target;
    expect(&actor,&there,&remote,target.pos);
    assert(actor.calls==9);
    for (unsigned char kind=4; kind<=5; ++kind) {
        loc.locationType=kind;
        BaseProcess process{};
        actor.pCurrentProcess=nullptr;
        expect(&actor,nullptr,nullptr,{});
        actor.pCurrentProcess=&process;
        process.package=&other;
        expect(&actor,nullptr,nullptr,{});
        assert(!process.queries);
        process.package=&pkg;
        expect(&actor,&here,&local,actor.pos);
        process.target=&target;
        expect(&actor,&there,&remote,target.pos);
        assert(process.queries==6);
    }
    actor.pCurrentProcess=nullptr;
    for (int kind=0;kind<=255;++kind) {
        loc.locationType=static_cast<unsigned char>(kind);
        loc.object.form=nullptr;
        if (!kind) loc.object.refr=nullptr;
        expect(nullptr,nullptr,nullptr,{});
        if (kind>6) expect(&actor,nullptr,nullptr,{});
    }
    assert(warnings==2 && actor.refreshed==3);
}
''')


if __name__ == '__main__':
    run()
