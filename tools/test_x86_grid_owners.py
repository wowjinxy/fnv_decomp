"""Exercise the actual Win32 grid, cell and package methods with observers."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_grid_owners import GRID, OUTER, VARIANT, LOCATION, TELEPORT, PACKAGE, STAGING


def run():
    grid, outer, variant, loc, teleport, package, stage = map(
        source, (GRID, OUTER, VARIANT, LOCATION, TELEPORT, PACKAGE, STAGING))
    assert not any('FUN_006e1020_shell::BSSimpleArray_' in x for x in (outer, variant))
    assert 'bool CoordinateTriple::BGSWorldLocation_IsLocationLoaded()' not in teleport
    assert 'void ActorPackageContext::Clear()' not in stage
    methods = '\n'.join((
        method(grid, 'FUN_006e1020_shell* __thiscall FUN_006e1020_shell::BSSimpleArray_'),
        method(outer, 'FUN_006e1020_shell* __thiscall FUN_006e1020_shell::ProcessAndReturnValue_'),
        method(loc, 'TESObjectCELL* CoordinateTriple::BGSWorldLocation_GetCell()'),
        method(loc, 'bool CoordinateTriple::BGSWorldLocation_IsLocationLoaded()'),
        method(teleport, 'bool CombatUtilities_CanActorExistInSpace('),
        method(package, 'void ActorPackageContext::Clear()')))
    check('grid_owners', r'''
#include <cassert>
#include <cstring>
#include "fnv_win32_grid_array.h"
#include "fnv_win32_location_query.h"
#include "ActorPackageContext.h"
int DAT_0106cef8;
int _TruncateFloatToInt(float x) { return int(x); }
class TESForm { public: int type; int GetFormType() { return type; } };
class TESObjectCELL : public TESForm {} cell;
class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetCellAtGridPosition(int x, int y) {
        assert(x == -2 && y == 2);
        return &cell;
    }
};
class TESObjectREFR {
public:
    bool persistent;
    bool GetReferencePersistence() { return persistent; }
};
struct World {
    int checks;
    bool buffered;
    bool IsCellBuffered(TESObjectCELL* p, bool a) {
        assert(p == &cell && !a); ++checks; return buffered;
    }
} world, *g_TES = &world;
int deletes, dataDeletes, saveDeletes;
class ActorPackageData { public: ~ActorPackageData() { ++dataDeletes; } };
class TESPackage {
public:
    int refs;
    bool must;
    int Release() { assert(refs > 0); return --refs; }
    bool IsMustComplete() { return must; }
    ~TESPackage() { ++deletes; }
};
struct Player { TESPackage* pCurrentPackage; } player, *g_thePlayer=&player;
struct Save {
    bool loading;
    bool GetLoading() { return loading; }
    void DeleteForm(TESPackage* p) { ++saveDeletes; delete p; }
} save, *g_TESSaveLoadGame=&save;
''' + methods + r'''
int main() {
    struct Grid { FUN_006e1020_shell array; unsigned extra, guard; } g;
    memset(&g, 0xab, sizeof(g));
    auto* r=g.array.BSSimpleArray_PathingLOSGridCell_1024_BSSimpleArray_PathingLOSGridCell_1024();
    assert(r==&g.array && r->table==&DAT_0106cef8 && !r->cells && !r->capacity && !r->size);
    assert(g.extra==0xabababab);
    assert(g.array.ProcessAndReturnValue_006e0e80()==r && !g.extra && g.guard==0xabababab);
    TESObjectREFR actor{true};
    CoordinateTriple pos{};
    assert(CombatUtilities_CanActorExistInSpace(&actor, nullptr));
    actor.persistent=false;
    assert(!CombatUtilities_CanActorExistInSpace(&actor, &pos) && !world.checks);
    pos.pForm=&cell;
    cell.type=0x40;
    assert(!pos.BGSWorldLocation_IsLocationLoaded() && !world.checks);
    cell.type=0x39;
    assert(!pos.BGSWorldLocation_IsLocationLoaded() && world.checks==1);
    world.buffered=true;
    assert(CombatUtilities_CanActorExistInSpace(&actor, &pos) && world.checks==2);
    TESWorldSpace space; space.type=0x41;
    pos={-4097.9f, 8192, 0, &space};
    assert(pos.BGSWorldLocation_IsLocationLoaded() && world.checks==3);
    for (int i=0;i<4;i++) {
        ActorPackageContext ctx{};
        save.loading=i==1;
        auto* p=new TESPackage{i==2 ? 2 : 1,i!=3};
        ctx.pPackage=player.pCurrentPackage=p;
        ctx.pData=new ActorPackageData;
        ctx.iFlags=9;
        ctx.pTarget=&actor;
        ctx.Clear();
        assert(!ctx.pPackage && !ctx.pData && !ctx.pTarget && !ctx.iFlags && !player.pCurrentPackage);
        assert(ctx.m_fPackageValue==-1.0f && ctx.m_iPackageValue==-1);
        ctx.Clear();
        assert(dataDeletes==i+1 && saveDeletes==(i!=0));
        if(i>=2) { assert(p->refs==(i==2)); delete p; }
        assert(deletes==i+1);
    }
}
''')


if __name__ == '__main__':
    run()
