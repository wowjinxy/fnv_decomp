"""Win32 path lookup and station route entry; isolate only the search at 006F34E0."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    unit = source('src/fallout_shared/pathfinding/pathinglocation.cpp')
    entry = source('src/fallout_shared/pathfinding/pathfind.cpp')
    route = method(entry, 'bool Pathing::FindRouteBetweenLocations(')
    check('path_location', r'''
#include <cassert>
#include <cstring>
#include "PathingLocation.h"
#include "fnv_win32_station_path.inl"
#include "fnv_win32_route_reserve.inl"
#include "fnv_win32_path_clear.inl"
class TESObjectCELL {} one, two;
class TESWorldSpace {
public:
    unsigned calls = 0;
    TESObjectCELL* GetCellFromKey(unsigned key) { ++calls; return key == 0xf1234567 ? &two : nullptr; }
} world;

PathingLocation::PathingLocation() = default;
PathingLocation::~PathingLocation() = default;
void PathingLocation::SaveGame(BGSSaveGameBuffer*) { assert(false); }
void PathingLocation::LoadGame(BGSLoadFormBuffer*) { assert(false); }
#include "fnv_win32_path_location.inl"
''' + method(unit, 'TESObjectCELL* PathingLocation::GetContainingCell()') + '\n' + method(
        unit, 'TESObjectCELL* PathingLocation::FUN_006dd4f0() const') + r'''
static int events;
static bool success;
static PathingLocation origin, destination;
class PathingActorData {} locks;
class Pathing {
public:
    enum TELEPORT_DOOR_PATH_RESTRICTION { interior = 2 };
    enum DOOR_LOCK_DISPOSITION { radio = 3 };
    static bool FindRouteBetweenLocations(const PathingLocation&, const PathingLocation&, PathingPath*,
        TELEPORT_DOOR_PATH_RESTRICTION, float, PathingActorData*, DOOR_LOCK_DISPOSITION);
};
struct AutoMemHelper {
    AutoMemHelper(int c, bool flag, const char*, int line) {
        assert(c == 45 && flag && line == 0x582 && events == 0);
        events = 1;
    }
    ~AutoMemHelper() { assert(events == 4); events = 5; }
};
struct TeleportDoorSearch {
    TeleportDoorSearch() { assert(events == 1); events = 2; }
    ~TeleportDoorSearch() { assert(events == 3); events = 4; }
    bool BuildNodePath(const PathingLocation& a, const PathingLocation& b, PathingPath* p,
                                        int restrictions, float dist, PathingActorData* actor, int disp) {
        assert(events == 2 && &a == &origin && &b == &destination && actor == &locks);
        assert(restrictions == 2 && disp == 3 && dist == 105.5f);
        assert(p->Spaces.pBuffer && p->Doors.pBuffer && !p->Spaces.iSize && !p->Doors.iSize);
        assert(p->Spaces.SimpleArrayStorage == 10 && p->Doors.SimpleArrayStorage == 10);
        p->Start.x = -12;
        p->End.z = -17;
        events = 3;
        return success;
    }
};
''' + route + r'''
int main()
{
    static_assert(sizeof(PathingLocation) == 0x28);
    origin.Location.x = 12; origin.Location.y = 7; origin.Location.z = -5;
    destination.Location.x = 9; destination.Location.y = 8; destination.Location.z = 17;
    const auto& loc = origin;
    auto checkCopy = [](NiPoint3 p) {
        assert(p.x == 12 && p.y == 7 && p.z == -5);
        p.x = 42;
    };
    checkCopy(origin.GetLocation());
    checkCopy(loc.GetLocation());
    checkCopy(loc.GetPoint());
    checkCopy(loc.FUN_005c3420());
    checkCopy(loc.GetLocation<NiPoint3>());
    checkCopy(loc.GetPoint<NiPoint3>());
    checkCopy(loc.FUN_005c3420<NiPoint3>());
    assert(origin.Location.x == 12);
    origin.pWorldSpace = nullptr;
    origin.pCell = nullptr;
    assert(!loc.FUN_006dd4f0() && !origin.GetContainingCell());
    origin.pCell = &one;
    origin.pWorldSpace = &world;
    origin.iCellKey = 0xf1234567;
    assert(origin.GetWorldspaceSimple() == &world && loc.FUN_00441110() == &world);
    assert(origin.GetParentWorldspace() == &world && loc.FUN_006dd4f0() == &one && !world.calls);
    origin.pCell = nullptr;
    assert(origin.GetContainingCell() == &two && world.calls == 1);
    origin.iCellKey = 0;
    assert(!loc.FUN_006dd4f0() && world.calls == 2);
    PathingPath path;
    for (int i = 0; i != 4; ++i)
    {
        events = 0;
        success = (i % 2) != 0;
        assert(Pathing::FindRouteBetweenLocations(origin, destination, &path, Pathing::interior,
                                               105.5f, &locks, Pathing::radio) == success);
        assert(events == 5);
        if (success) {
            assert(!std::memcmp(&path.Start, &origin.Location, sizeof(NiPoint3)));
            assert(!std::memcmp(&path.End, &destination.Location, sizeof(NiPoint3)));
        } else {
            assert(path.Start.x == -12 && path.End.z == -17);
        }
        path.Spaces.iSize = path.Doors.iSize = 1;
    }
}
''', headers=['include/PathingLocation.h', 'include/BSSimpleArray.h', 'include/PathingPath.h'],
          native_allocator=True)


if __name__ == '__main__':
    run()
