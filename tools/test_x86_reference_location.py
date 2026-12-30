"""Player-only fallback and position dispatch at 006DCD70 / 006DCE10."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    cpp = source('src/fallout_shared/pathfinding/pathinglocation.cpp')
    ctor = (ROOT / 'tools/x64/fnv_win32_reference_location.inl').read_text()
    check('reference_location', r'''
#include <cassert>
#include <cstddef>
struct TESObjectCELL {} cellA, cellB;
struct TESWorldSpace {} worldA, worldB;
struct NiPoint3 { int token; };
struct TES {
    char pad[0x34];
    TESObjectCELL* pInteriorCell;
    char pad2[0x50];
    TESWorldSpace* pWorldSpace;
} tes, *g_TES;
static unsigned calls;
struct TESObjectREFR {
    TESObjectCELL* cell;
    TESWorldSpace* world;
    TESObjectCELL* GetParentCell() { calls = 10*calls + 1; return cell; }
    TESWorldSpace* GetParentWorldSpace() { calls = 10*calls + 2; return world; }
    NiPoint3* GetPos() = delete;
    virtual NiPoint3* GetPos() const = 0;
};
struct PlayerCharacter : TESObjectREFR {
    mutable NiPoint3 point;
    NiPoint3* GetPos() const override { calls = 10*calls + 3; return &point; }
} player, actor, *_g_thePlayer;
struct PathingLocation {
    const NiPoint3* source;
    TESObjectCELL* cell;
    TESWorldSpace* world;
    PathingLocation(TESObjectREFR*);
    PathingLocation(const NiPoint3&, TESObjectREFR*);
    void SetLocationData(const NiPoint3& p, TESObjectCELL* c, TESWorldSpace* w) {
        source = &p; cell = c; world = w; calls = 10*calls + 4;
    }
};
''' + method(ctor, 'PathingLocation::PathingLocation(TESObjectREFR* ref)') + '\n' +
          method(cpp, 'PathingLocation::PathingLocation(const NiPoint3& aLocation, TESObjectREFR*') + r'''
int main()
{
    _g_thePlayer = &player;
    NiPoint3 supplied{};
    for (int mask = 0; mask < 32; ++mask)
    {
        auto* ref = mask & 1 ? &player : &actor;
        ref->cell = mask & 2 ? &cellA : nullptr;
        ref->world = mask & 4 ? &worldA : nullptr;
        tes.pInteriorCell = mask & 8 ? &cellB : nullptr;
        tes.pWorldSpace = mask & 16 ? &worldB : nullptr;
        const bool fallback = (mask & 7) == 1;
        g_TES = fallback ? &tes : nullptr;
        calls = 0;
        PathingLocation location(ref);
        assert(calls == 1234 && location.source == &ref->point);
        assert(location.cell == (fallback ? tes.pInteriorCell : ref->cell));
        assert(location.world == (fallback && !tes.pInteriorCell ? tes.pWorldSpace : ref->world));
        g_TES = nullptr;
        calls = 0;
        PathingLocation explicitPoint(supplied, ref);
        assert(explicitPoint.source == &supplied && explicitPoint.cell == ref->cell);
        assert(explicitPoint.world == ref->world && calls == 214);
    }
}
''')


if __name__ == '__main__':
    run()
