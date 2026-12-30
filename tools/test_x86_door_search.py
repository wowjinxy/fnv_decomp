"""Real Win32 door search, cache, tasklets and path buffers; synthetic graph."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from test_x86_scrap_manager import support, OWNER


def run():
    search = source('src/fallout_shared/pathfinding/teleportdoorsearch.cpp')
    locations = source('src/fallout_shared/pathfinding/pathinglocation.cpp')
    for path in ('src/fallout_shared/doorlock.cpp', 'src/fallout_shared/pathfinding/pathfind.cpp',
                 'src/staging/blk_006c0000_od.cpp'):
        caller = source(path)
        assert 'FUN_006f33b0' not in caller and '.BuildNodePath(' in caller
    lock = source('tools/x64/fnv_native_actor_messages.inl')
    check('door_search', '\n'.join([
        support(source(OWNER)), PREFIX,
        method(locations, 'PathingLocation& PathingLocation::operator=('),
        method(locations, 'TESObjectCELL* PathingLocation::FUN_006dd4f0() const'),
        method(search, 'bool TeleportDoorSearch::HasReachedGoal('),
        method(search, 'TeleportDoorSearch::~TeleportDoorSearch()'),
        TEST,
    ]), headers=['include/' + name + '.h' for name in (
        'TeleportDoorSearch', 'PathingLocation', 'PathingPath', 'AStarSearch',
        'BSSimpleArray', 'MemoryManager', 'BSWin32TaskletData', 'LockPrimitive')],
          companions=[source('src/bssystem/console/bsconsoletaskletmanager.cpp') + '\n' +
                      '\n'.join(line for line in lock.splitlines() if line.startswith('LockPrimitive::'))],
          native_allocator=True)


PREFIX = r'''
#include "TeleportDoorSearch.h"
#include "fnv_win32_station_path.inl"
#include "fnv_win32_route_reserve.inl"
#include "fnv_win32_path_clear.inl"
#include "fnv_win32_door_astar.inl"
#include "fnv_win32_door_traversal.inl"
#include "fnv_win32_door_route.inl"
#include "fnv_win32_path_location.inl"
static int release(void* address, unsigned size, unsigned flags) {
    assert(address == expected[releases++]);
    return ::VirtualFree(address, size, flags);
}
class TESObjectCELL {} cells[128];
class TESObjectREFR {} doors[128];
struct PointerPairData { void* a; void* b; };
class TESWorldSpace {
public:
    PointerPairData data{};
    PointerPairData* GetWorldSpaceData() { return &data; }
    TESObjectCELL* GetCellFromKey(unsigned) { assert(false); return nullptr; }
} outside;
class PathingActorData {} locks;
PathingLocation::PathingLocation() = default;
PathingLocation::~PathingLocation() = default;
void PathingLocation::SaveGame(BGSSaveGameBuffer*) { assert(false); }
void PathingLocation::LoadGame(BGSLoadFormBuffer*) { assert(false); }
'''


TEST = r'''
static bool cycle;
static unsigned calls;
bool TeleportDoorSearch::CollectConnections(const Node* n, Connections* out) {
    assert(!out->iSize && !n->space.m_bIsWorldspace);
    ++calls;
    if (cycle && n->parent) {
        Node* prev = n->parent;
        out->Add(prev);
        return true;
    }
    if (n != first && n->space.m_pReferenceCell != &cells[1])
        return false;
    // Force two reallocations; only cell 1 leads to the goal.
    const unsigned begin = n == first ? 1 : 10;
    for (unsigned i = begin; i <= (n == first ? 9 : 10); ++i) {
        Node* next;
        assert(InsertOrUpdateNode(&cells[i], float(i), next) == ASTARNODE_CREATED);
        next->space = {false, nullptr, &cells[i]};
        next->via.pPathNodeDoor = &doors[i];
        next->via.m_kDestinationPosition.x = float(i + 20);
        next->via.m_kDestinationPosition.y = 42;
        next->via.m_kDestinationPosition.z = -1;
        next->fitness = i == 1 ? 0.25f : 1.0f;
        out->Add(next);
    }
    return true;
}
static void nodeChecks() {
    TeleportDoorSearch s;
    assert(!s.storage.header && s.storage.base == s.storage.cursor);
    assert(s.storage.limit - s.storage.base == 0x10000);
    assert(!s.count && s.priority == -1 && !s.first && !s.current && !s.best && !s.yielding);
    for (auto* p : s.buckets) assert(!p);
    for (auto* p : s.queue) assert(!p);
    assert(!s.DoorList.iSize && !s.DoorList.pBuffer);
    using Node = DoorAStar::Node;
    s.priority = 38;
    Node *a, *b, *result = nullptr;
    void* key = reinterpret_cast<void*>(0x2000);
    void* collision = reinterpret_cast<void*>(0x2000 + 2039);
    assert(s.InsertOrUpdateNode(key, 2, a) == ASTARNODE_CREATED);
    assert(s.InsertOrUpdateNode(collision, 2, b) == ASTARNODE_CREATED && a == b->bucketNext);
    s.Insert(a); s.Insert(b);
    assert(s.queue[1] == b && b->next == a && a->link == &b->next);
    assert(s.InsertOrUpdateNode(key, 2, result) == ASTARNODE_UNCHANGED && !result);
    assert(s.InsertOrUpdateNode(key, 1, result) == ASTARNODE_UPDATED && result == a);
    assert(!b->next && !a->next && !a->link && a->cost == 1);
    s.Insert(a);
    assert(s.Pop() == a && s.Pop() == b && !s.Pop());
    for (unsigned i = 2; i < 1024; ++i) {
        void* previous = s.storage.header;
        auto* node = s.storage.AllocateNode();
        assert(node && !node->parent && !node->key && !node->next && !node->bucketNext);
        assert(reinterpret_cast<void**>(s.storage.header)[1] == previous);
    }
    assert(s.storage.limit - s.storage.base == 0x20000);
}

static PathingLocation a, b;
int main() {
    auto& cache = ScrapHeapManager::Instance();
    nodeChecks();
    assert(cache.count == 1 && cache.totalSize == 0x20000);
    expected[0] = cache.entries[0].buffer;
    PathingPath path;
    a.Location.x = 123;
    b.Location.x = -321;
    b.pCell = &cells[10];
    path.Start.x = 10;
    {
        TeleportDoorSearch s;
        assert(!s.BuildNodePath(a,b,&path,0,0,nullptr,0));
        assert(!s.first && path.Start.x == 10);
        a.pWorldSpace = &outside;
        assert(!s.BuildNodePath(a,b,&path,2,0,nullptr,0));
        assert(!s.first && path.Start.x == 10);
        outside.data = {&a,&b};
        assert(s.BuildNodePath(a,b,&path,3,0,nullptr,0));
        assert(!calls && s.best == s.first && s.start.m_bIsWorldspace);
        assert(path.Spaces.iSize == 1 && !path.Doors.iSize);
    }
    a.pCell = &cells[0];
    a.pWorldSpace = nullptr;
    {
        TeleportDoorSearch s;
        assert(s.BuildNodePath(a,b,&path,2,120,&locks,3));
        assert(s.first->key == reinterpret_cast<unsigned>(a.pCell) && s.best == s.current);
        assert(s.StartLocation.pCell == a.pCell && s.pLockData == &locks && s.fMaxDist == 120);
        assert(s.DoorLockDisposition == 3 && s.Restrictions == 2 && !s.GoalNode && !s.yielding);
        assert(path.Spaces.iSize == 3 && path.Doors.iSize == 2);
        assert(path.Start.x == 123 && path.End.x == -321);
        assert(path.Spaces.pBuffer[0].m_pReferenceCell == a.pCell);
        assert(path.Spaces.pBuffer[1].m_pReferenceCell == &cells[1]);
        assert(path.Spaces.pBuffer[2].m_pReferenceCell == b.pCell);
        assert(path.Doors.pBuffer[0].pPathNodeDoor == &doors[1]);
        assert(path.Doors.pBuffer[1].pPathNodeDoor == &doors[10]);
        assert(path.Doors.pBuffer[1].m_kDestinationPosition.x == 30);
    }
    path.Spaces.SetReservedSize(16);
    path.Doors.SetReservedSize(8);
    b.pCell = nullptr;
    b.pWorldSpace = &outside;
    for (bool abort : {false, true}) {
        TeleportDoorSearch s;
        cycle = abort;
        assert(!s.BuildNodePath(a,b,&path,0,0,nullptr,0));
        assert(s.GoalNode && s.world == &outside && s.best->space.m_pReferenceCell == &cells[1]);
        assert(path.Spaces.iSize == 2 && path.Doors.iSize == 1);
        assert(path.Spaces.SimpleArrayStorage == 2 && path.Doors.SimpleArrayStorage == 1);
        assert(path.Doors.pBuffer[0].pPathNodeDoor == &doors[1]);
        assert(!s.CopyNodeListToArrays(nullptr,&path.Spaces,&path.Doors));
    }
    assert(cache.count == 1 && cache.entries[0].buffer == expected[0]);
    ScrapHeapManager_Shutdown();
    assert(releases == 1);
}
'''


if __name__ == '__main__':
    run()
