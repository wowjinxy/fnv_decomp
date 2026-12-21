// No actual world, renderer or navmesh data is needed to exercise the LOS map.
#include <cassert>
#include <cstdio>
#include <intrin.h>
#include <cmath>
#include <initializer_list>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NavMeshGrid.h"
#include "NavMeshTriangle.h"
#include "PathingLOSGrid.h"
#include "PathingGridArrays.inl"
#include "PathingLOSMap.h"
#include "NavMeshCollection.h"
#include "PathingNavMeshes.h"
#include "NiPointer.h"
#include "NiUIntMap.inl"
#include "fnv_native_nirefobject.inl"

// CPU-only inputs for the neighbor search. The world and geometry queries
// are fixtures; the append, ownership, filtering and Find loops are real.
struct SearchCell
{
    bool FUN_00425fd0() const { return true; }
    int FUN_0054ddd0() const { return 0; }
};
struct SearchPoint { bool overlaps = false; };
static bool DoBoundsOverlap(const SearchPoint* minimum, const SearchPoint*, const SearchPoint*, const SearchPoint*)
{
    return minimum->overlaps;
}
class NavMeshInfo
{
public:
    struct Neighbors
    {
        NavMeshInfo** pBuffer = nullptr;
        unsigned iSize = 0;
    } AdjacentNavMeshes, PreferredAdjacentNavMeshes;
    unsigned NavMeshID = 0;
    NavMeshPtr* handle = nullptr;
    bool ResolveNavMesh(NavMeshPtr& result)
    {
        if (handle)
            result = *handle;
        return handle != nullptr;
    }
};

// Isolate the other NavMesh virtuals, retaining the PC's +1c intrusive base,
// +0c ID and +40 triangle count so the real smart-pointer code adjusts this.
struct FormFixture
{
    virtual ~FormFixture() = default;
    unsigned pad[2];
    unsigned iFormID;
    unsigned remaining[3];
};
class NavMesh : public FormFixture, public NiRefObject
{
public:
    unsigned pad24[5];
    struct TriangleFixture
    {
        unsigned vptr;
        NavMeshTriangle* data;
        unsigned iSize;
        NavMeshTriangle& GetAt(int i) { return data[i]; }
    } Triangles;
    unsigned pad44[25];
    NavMeshGrid MeshGrid;
    unsigned padD0[13];
    unsigned int GetGridCellCount() const;
    BSSimpleArray<unsigned short>* GetTrianglesForGridCell(unsigned int index);
    unsigned int GetCellIndex(const NiPoint3& point);
    unsigned int CollectTriangleCells(unsigned short tri, BSSimpleArray<unsigned int>& out);
    NavMeshInfo* pNavMeshInfo = nullptr;
    NiPoint3 points[3];
    const NiPoint3& GetVertex_0068f0a0(unsigned short i) { return points[i]; }
    const NavMeshInfo* GetNavMeshInfo_0068efb0();
    SearchCell* cell = nullptr;
    bool overlaps = true;
    SearchCell* FUN_0059bb30() const { return cell; }
    bool GetBounds_006969e0(SearchPoint* minimum, SearchPoint*) const
    {
        minimum->overlaps = overlaps;
        return true;
    }
    NavMesh(unsigned id, unsigned size)
    {
        iFormID = id;
        Triangles.iSize = size;
        assert(reinterpret_cast<char*>(static_cast<NiRefObject*>(this)) - reinterpret_cast<char*>(this) == 0x1c);
        assert(offsetof(NavMesh, iFormID) == 0xc && offsetof(NavMesh, Triangles) == 0x38);
        assert(offsetof(NavMesh, MeshGrid) == 0xa8);
        assert(offsetof(NavMesh, pNavMeshInfo) == 0x104);
    }
};

class TESObjectCELL
{
public:
    NavMeshCollection* navMeshes = nullptr;
    NavMeshCollection* GetNavMeshArray();
    void SetNavMeshArray(NavMeshCollection* meshes);
};
struct TES
{
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pExteriorBuffer;
    NavMeshInfo* found = nullptr;
    TES* GetNavMeshInfoMap() { return this; }
    NavMeshInfo* FUN_00693d70(unsigned id) { return found && id == found->NavMeshID ? found : nullptr; }
};
static TES* g_TES;
struct
{
    unsigned count;
    unsigned GetUInt() const { return count; }
} g_011c3c90;

// Fixed input buffers stand in for a loaded world. Only the uint index
// and signed score arrays grow here; they use the production allocation path.
NavMeshGrid::NavMeshGrid() : iGridSize(0), GridData(nullptr) {}

class PathingLocation
{
public:
    NavMeshInfo* pNavMesh;
    unsigned short triangle;
    NiPoint3 Location;
    unsigned short GetShortValueAtOffset24() { return triangle; }
    bool ResolveNavMesh(NavMeshPtr& mesh) { return pNavMesh && pNavMesh->ResolveNavMesh(mesh); }
};

#include "los_bodies.inl"
#include "los_grid_bodies.inl"
#include "fnv_combat_array.inl"

static bool Visit(BSSimpleArray<NavMeshPtr>* apRetNavMeshes, SearchCell* centralCell)
{
    using CellResult = NavMesh;
    SearchPoint boxMin, boxMax;
#include "los_visit.inl"
}

struct PathInfoRecorder
{
    const NavMeshInfo* values[8]{};
    unsigned count = 0;
    void Add(const NavMeshInfo* entry)
    {
        assert(count < 8);
        values[count++] = entry;
    }
};

static void Merge(int pass, BSSimpleArray<NavMeshPtr>& DetailedPathMeshList,
                  PathInfoRecorder& DetailedPathInfoList)
{
#include "los_merge.inl"
}

static void CheckFindAndVisit()
{
    SearchCell interior, elsewhere;
    NavMeshPtr handles[9];
    NavMeshInfo records[9];
    for (unsigned i = 0; i < 9; ++i)
    {
        // Deliberate same form ID: equality compares actual object pointers.
        handles[i].m_pObject = new NavMesh(7, 1);
        handles[i]->IncRefCount();
        handles[i]->cell = &interior;
        handles[i]->pNavMeshInfo = &records[i];
        records[i].handle = &handles[i];
    }
    BSSimpleArray<NavMeshPtr> output;
    assert(!Visit(&output, &interior));
    assert(output.Find(handles[0], 0, NavMeshPtrEqual) == ~0u);
    output.AppendValue(handles[0]);
    output.AppendValue(handles[2]);
    output.AppendValue(handles[0]);
    assert(output.Find(handles[0], 1, NavMeshPtrEqual) == 2);
    assert(output.Find(handles[0], 3, NavMeshPtrEqual) == ~0u);
    assert(output.Find(handles[0], ~0u, NavMeshPtrEqual) == ~0u);
    assert(output.Find(handles[1], 0, NavMeshPtrEqual) == ~0u);
    assert(output.Find(handles[1], 0, [](const NavMeshPtr& entry, const NavMeshPtr& key) {
        return entry.GetPtr()->pNavMeshInfo == key.GetPtr()->pNavMeshInfo + 1;
    }) == 1);
    output.Clear(true);
    output.AppendValue(handles[0]);
    NavMeshInfo disabled;
    NavMeshInfo* adjacent[] = {&records[0], &records[1], nullptr, &records[2], &records[3],
                               &records[4], &records[5], &records[1], &disabled};
    NavMeshInfo* preferred[] = {&records[6], &records[7], &records[8]};
    NavMeshInfo* cycle[] = {&records[0]};
    records[0].AdjacentNavMeshes = {adjacent, 9};
    records[0].PreferredAdjacentNavMeshes = {preferred, 3};
    records[1].AdjacentNavMeshes = {cycle, 1};
    handles[6]->cell = &elsewhere;
    handles[7]->overlaps = false;
    assert(Visit(&output, &interior));
    assert(output.GetSize() == 7 && output.SimpleArrayStorage == 8);
    for (unsigned i = 0; i < 6; ++i)
        assert(output.GetAt(i) == handles[i]);
    assert(output.GetAt(6u) == handles[8]);
    output.Clear(true);
    for (const auto& handle : handles)
        assert(handle->GetRefCount() == 1);
}

static void CheckLoadedMeshes()
{
    TESObjectCELL firstCell, secondCell, emptyCell;
    TESObjectCELL* exterior[] = { &secondCell, nullptr, &emptyCell, &firstCell, &secondCell };
    TES world{ &emptyCell, exterior };
    g_TES = &world;
    g_011c3c90.count = 4;
    firstCell.SetNavMeshArray(new NavMeshCollection);
    secondCell.SetNavMeshArray(new NavMeshCollection);
    auto* first = firstCell.GetNavMeshArray();
    auto* second = secondCell.GetNavMeshArray();
    assert(!first->meshes.GetSize() && !first->GetNavMeshAt(0).GetPtr());
    NavMeshPtr a, b;
    a.m_pObject = new NavMesh(1, 2);
    b.m_pObject = new NavMesh(2, 3);
    a->IncRefCount();
    b->IncRefCount();
    first->meshes.AppendValue(a);
    first->meshes.AppendValue(b);
    second->meshes.AppendValue(b);
    assert(!first->GetNavMeshAt(2).GetPtr() && !first->GetNavMeshAt(~0u).GetPtr());
    assert(a->GetRefCount() == 2 && b->GetRefCount() == 3);
    NavMeshInfo infoA, infoB;
    a->pNavMeshInfo = &infoA;
    b->pNavMeshInfo = &infoB;
    {
        BSSimpleArray<NavMeshPtr> detailed;
        PathInfoRecorder info;
        detailed.AppendValue(b);
        info.Add(&infoB);
        world.pInteriorCell = nullptr;
        Merge(0, detailed, info);
        assert(detailed.GetSize() == 1 && info.count == 1);
        Merge(1, detailed, info);
        assert(detailed.GetSize() == 2 && detailed.GetAt(1u) == a);
        assert(info.count == 2 && info.values[0] == &infoB && info.values[1] == &infoA);
        assert(a->GetRefCount() == 3 && b->GetRefCount() == 4);
        world.pInteriorCell = &emptyCell;
    }
    {
        NavMeshPtr retained = first->GetNavMeshAt(1);
        assert(retained.GetPtr() == b.GetPtr() && b->GetRefCount() == 4);
    }
    BSSimpleArray<NavMeshPtr> found;
    using fnv_006d91d0::Pathing_GetAllLoadedNavmeshes;
    assert(Pathing_GetAllLoadedNavmeshes(&found) && !found.GetSize());
    world.pInteriorCell = &firstCell;
    assert(Pathing_GetAllLoadedNavmeshes(&found) && found.GetSize() == 2);
    assert(found.GetAt(0u).GetPtr() == a.GetPtr() && found.GetAt(1u).GetPtr() == b.GetPtr());
    world.pInteriorCell = nullptr;
    assert(Pathing_GetAllLoadedNavmeshes(&found) && found.GetSize() == 5);
    assert(found.GetAt(2u).GetPtr() == b.GetPtr() && found.GetAt(3u).GetPtr() == a.GetPtr());
    assert(found.GetAt(4u).GetPtr() == b.GetPtr());
    assert(a->GetRefCount() == 4 && b->GetRefCount() == 6);
    firstCell.SetNavMeshArray(first);
    firstCell.SetNavMeshArray(nullptr);
    secondCell.SetNavMeshArray(nullptr);
    assert(a->GetRefCount() == 3 && b->GetRefCount() == 4);
    found.Clear(true);
    assert(a->GetRefCount() == 1 && b->GetRefCount() == 1);
    g_TES = nullptr;
}

static void CheckScores()
{
    BSSimpleArray<NavMeshPtr> input(2);
    assert(input.iSize == 2 && !input.pBuffer[0].m_pObject && !input.pBuffer[1].m_pObject);
    auto* first = new NavMesh(100, 2);
    auto* second = new NavMesh(137, 3);  // identical bucket modulo 37
    input.pBuffer[0].m_pObject = first;
    input.pBuffer[1].m_pObject = second;
    first->IncRefCount();
    second->IncRefCount();

    NiPoint3 center;
    center.x = 7; center.y = -9; center.z = 11;
    auto* map = new PathingLOSMap(center, 35.25f);
    map->IncRefCount();
    assert(map->Center.x == 7 && map->Center.y == -9 && map->Center.z == 11 && map->fRadius == 35.25f);
    assert(!map->flag38 && !map->flag39 && !map->pTriangleScores && !map->iTotalTriangleCount);
    assert(!map->iTotalTrianglesSeen && !map->iTotalTrianglesUnseen && !map->NavMeshes.iSize);
    assert(map->NavMeshToOffsetMap.m_uiHashSize == 37);
    NavMeshPtr selected;
    unsigned short tri = 42;
    assert(!map->GetNavMeshAndTriangleForIndex(0, &selected, &tri) && tri == 42);
    assert(!map->GetUnseenNavMeshAndTriangle(&selected, &tri));
    assert(map->BuildNavMeshMap(input));
    assert(map->iTotalTriangleCount == 5 && first->GetRefCount() == 2 && second->GetRefCount() == 2);
    unsigned offset = 99;
    assert(!map->GetMapValue(174, offset) && offset == 99 && !map->HasNavMeshEntry(174));
    assert(map->GetMapValue(137, offset) && offset == 2 && map->HasNavMeshEntry(137));
    assert(map->GetMapValue(100, offset) && offset == 0 && map->HasNavMeshEntry(100));
    assert(map->GetTriangleScore(100) == map->pTriangleScores && !map->GetTriangleScore(174));
    assert(map->GetTriangleScore(137) == map->pTriangleScores + 2);
    for (unsigned i = 0; i < 5; ++i)
    {
        assert(map->pTriangleScores[i] == 0x7f);
        assert(map->GetNavMeshAndTriangleForIndex(i, &selected, &tri));
        assert(selected.m_pObject == (i < 2 ? first : second) && tri == (i < 2 ? i : i - 2));
    }
    assert(!map->GetUnseenNavMeshAndTriangle(&selected, &tri));
    map->pTriangleScores[0] = 5;
    map->pTriangleScores[2] = 0;
    map->pTriangleScores[4] = -3;
    assert(map->GetUnseenNavMeshAndTriangle(&selected, &tri) && selected.m_pObject == second && tri == 0);
    assert(map->GetLOSValue(137, 2) == -3 && map->GetLOSValue(137, 3) == 0x7f);
    assert(map->GetLOSValue(174, 0) == 0x7f);
    map->ClampNonPositiveTextChars();
    assert(map->GetLOSValue(100, 0) == 5 && !map->GetUnseenNavMeshAndTriangle(&selected, &tri));
    map->DecRefCount();
    assert(first->GetRefCount() == 1 && second->GetRefCount() == 2);
}

static void CheckGrowth()
{
    NavMeshPtr source;
    auto* mesh = new NavMesh(1, 0);
    mesh->IncRefCount();
    source.m_pObject = mesh;
    BSSimpleArray<NavMeshPtr> array;
    const NavMeshPtr& value = source;
    for (unsigned i = 0; i < 2049; ++i)
        assert(array.Add(value) == i);
    assert(array.SimpleArrayStorage == 3072 && mesh->GetRefCount() == 2050);
    for (unsigned i = 0; i < array.GetSize(); ++i)
        assert(array.GetAt(i).m_pObject == mesh);
    array.Clear(false);
    assert(!array.iSize && array.SimpleArrayStorage == 3072 && mesh->GetRefCount() == 1);
    array.AppendValue(source);
    assert(mesh->GetRefCount() == 2 && array.iSize == 1);
    array.Clear(true);
    assert(!array.iSize && !array.pBuffer && !array.SimpleArrayStorage && mesh->GetRefCount() == 1);
}

static void CheckDeletingDestructor(unsigned flags)
{
    NiPoint3 point;
    point.x = point.y = point.z = 0;
    auto* map = new PathingLOSMap(point, 0);
    map->NavMeshToOffsetMap.SetAt(1, 0);
    map->NavMeshToOffsetMap.SetAt(1, 1);
    map->pTriangleScores = new char[2];
    assert(map->GetTriangleScore(1) == map->pTriangleScores + 1);
    assert(map->NavMeshToOffsetMap.m_kItemCount.m_uiCount == 1);
    void* scores = map->pTriangleScores;
    void* buckets = map->NavMeshToOffsetMap.m_ppkHashTable;
    assert(FnvMemory::Size(scores) && FnvMemory::Size(buckets));
    assert(map->DestroyAndFree(flags) == map);
    assert(!FnvMemory::Size(scores) && !FnvMemory::Size(buckets));
    if (flags & 1)
        assert(!FnvMemory::Size(map));
    else
    {
        assert(FnvMemory::Size(map) >= sizeof(PathingLOSMap));
        NiMemObject::operator delete(map, sizeof(PathingLOSMap));
    }
}

static void CheckGridArrays()
{
    void* indices;
    {
        BSSimpleArray<unsigned int> out;
        for (unsigned int i = 0; i < 2049; ++i)
        {
            assert(out.Add(i) == i);
            if (i == 0) assert(out.SimpleArrayStorage == 4);
            if (i == 4) assert(out.SimpleArrayStorage == 8);
            if (i == 1024) assert(out.SimpleArrayStorage == 2048);
        }
        assert(out.SimpleArrayStorage == 3072);
        for (unsigned i = 0; i < out.iSize; ++i)
            assert(out.pBuffer[i] == i);
        indices = out.pBuffer;
        out.Clear(false);
        assert(!out.iSize && out.pBuffer == indices && FnvMemory::Size(indices));
    }
    assert(!FnvMemory::Size(indices));
    BSSimpleArray<signed char> bytes;
    bytes.SetSize(2, true);
    bytes.pBuffer[0] = -5;
    bytes.SetSize(8, true);
    assert(bytes.SimpleArrayStorage == 8 && bytes.pBuffer[0] == -5);
    bytes.SetSize(2, true);
    assert(bytes.SimpleArrayStorage == 2 && bytes.pBuffer[0] == -5);
    auto* old = bytes.pBuffer;
    bytes.Clear(true);
    assert(!bytes.iSize && !bytes.pBuffer && !bytes.SimpleArrayStorage && !FnvMemory::Size(old));
}

// In-memory save boundary. The numeric form registry and TES lookup are
// fixtures. Use the game's actual byte, spacer, count, grid and cell routines.
#include <cstring>
struct SaveMode { bool bSimulatedMode; };
static SaveMode saveMode{};
static SaveMode* DAT_011de134 = &saveMode;
static void SaveGameWarning(const char*, ...) { assert(false); }
static void _fnv_call_845cc0(const char*) { assert(false); }
static void* __memcpy(void* dst, const void* src, unsigned n) { return std::memcpy(dst, src, n); }
class NiQuaternion;
class BGSSaveGameBuffer
{
public:
    char pBuffer[512]{};
    unsigned iBufferPosition = 0, iBufferSize = sizeof(pBuffer), iDebugOverhead = 0;
    void ExpandBuffer() { assert(false); }
    void SaveData(void*, unsigned, unsigned);
    void SaveData(void*, unsigned, unsigned, unsigned);
    void WriteAtOffset(void*, unsigned, unsigned);
    void SaveVariableSizedValue(unsigned);
    void SerializeFormData(unsigned id, unsigned) { WriteAtOffset(&id, 3, 0); }
};
class BGSLoadGameBuffer
{
public:
    char* pBuffer;
    unsigned iBufferSize;
    unsigned iBufferPosition = 0;
    void LoadData(void*, unsigned);
    void ReadTypedData(NiQuaternion*, unsigned);
    int ReadElementCount();
    void ReadFormIdentifier(unsigned* id) { *id = 0; LoadData(id, 3); }
};
#include "los_grid_save.inl"

static void CheckGridSave(NavMeshInfo& info)
{
    TES world{};
    g_TES = &world;
    PathingLOSGrid original;
    original.info = &info;
    original.cells.SetSize(2, true);
    auto* first = original.cells.pBuffer[0] = new PathingLOSGridCell(&info, 0x1020304);
    auto* second = original.cells.pBuffer[1] = new PathingLOSGridCell(&info, 0);
    first->allSeen = true;
    first->results.SetSize(2, true); // Not serialized when allSeen is true.
    second->results.SetSize(64, true);
    for (int i = 0; i < 64; ++i)
        second->results.pBuffer[i] = static_cast<signed char>(i - 32);
    BGSSaveGameBuffer save;
    original.SaveGame(&save);
    const unsigned char prefix[] = {
        100, 0, 0, '|', 8, '|', 1, '|', 4, 3, 2, 1, '|',
        0, '|', 0, 0, 0, 0, '|', 1, 1, '|'
    };
    assert(save.iBufferPosition == sizeof(prefix) + 128);
    assert(!std::memcmp(save.pBuffer, prefix, sizeof(prefix)));
    for (auto* resolved : {&info, static_cast<NavMeshInfo*>(nullptr)})
    {
        world.found = resolved;
        BGSLoadGameBuffer load{save.pBuffer, save.iBufferPosition};
        PathingLOSGrid restored;
        restored.LoadGame(&load);
        assert(load.iBufferPosition == save.iBufferPosition);
        assert(restored.info == resolved && restored.cells.iSize == 2);
        auto** items = restored.cells.pBuffer;
        assert(items[0]->info == resolved && items[1]->info == resolved);
        assert(items[0]->allSeen && items[0]->identifier == 0x1020304 && !items[0]->results.iSize);
        assert(!items[1]->allSeen && !items[1]->identifier && items[1]->results.iSize == 64);
        assert(!std::memcmp(items[1]->results.pBuffer, second->results.pBuffer, 64));
    }
    g_TES = nullptr;
}

static void CheckGridVisibility()
{
    NavMeshPtr holder;
    auto* mesh = new NavMesh(100, 4);
    mesh->IncRefCount();
    holder.m_pObject = mesh;
    NavMeshInfo info;
    info.handle = &holder;
    info.NavMeshID = mesh->iFormID;
    BSSimpleArray<unsigned short> lists[4];
    auto& grid = mesh->MeshGrid;
    grid.GridData = lists;
    grid.iGridSize = 2;
    grid.GridBoundsMin.x = -5;
    grid.GridBoundsMin.y = -10;
    grid.fColumnSectionLen = 5;
    grid.fRowSectionLen = 10;
    assert(mesh->GetGridCellCount() == 4 && mesh->GetTrianglesForGridCell(3) == &lists[3]);
    assert(!mesh->GetTrianglesForGridCell(4) && !mesh->GetTrianglesForGridCell(~0u));
    for (unsigned i = 0; i < 4; ++i)
    {
        auto& list = lists[i];
        list.iSize = list.SimpleArrayStorage = 2;
        list.pBuffer = list._Allocate(2);
        list.pBuffer[0] = 3;
        list.pBuffer[1] = (i == 1 || i == 3) ? 1 : 2;
    }
    assert(lists[1].FindIndexBy(1u, 0, MatchTriangleIndex) == 1);
    assert(lists[1].FindIndexBy(0x10001u, 0, MatchTriangleIndex) == ~0u);
    assert(lists[1].FindIndexBy(3u, 1, MatchTriangleIndex) == ~0u);
    NavMeshTriangle triangles[4]{};
    triangles[1].Vertices[1] = 1;
    triangles[1].Vertices[2] = 2;
    mesh->Triangles.data = triangles;
    for (int i = 0; i < 3; ++i)
    {
        mesh->points[i].x = i ? 2.f : -50.f;
        mesh->points[i].y = i == 2 ? 15.f : -1.f;
        mesh->points[i].z = 0.f;
    }
    assert(mesh->GetCellIndex(mesh->points[0]) == 0 && mesh->GetCellIndex(mesh->points[1]) == 1);
    BSSimpleArray<unsigned> selected;
    unsigned int oldCell = 88;
    selected.Add(oldCell);
    auto* initial = selected.pBuffer;
    assert(mesh->CollectTriangleCells(1, selected) == 2 && selected.pBuffer == initial);
    assert(selected.pBuffer[0] == 1 && selected.pBuffer[1] == 3);

    mesh->pNavMeshInfo = &info;
    CheckGridSave(info);
    PathingLOSGrid los(holder);
    assert(los.info == &info && los.cells.iSize == 4 && los.cells.SimpleArrayStorage == 4);
    auto** cells = los.cells.pBuffer;
    for (unsigned i = 0; i < 4; ++i)
        assert(cells[i]->info == &info && cells[i]->identifier == i && !cells[i]->allSeen);

    PathingLOSGridCell* first = nullptr;
    PathingLOSGridCell** slots = nullptr;
    {
        PathingLOSGrid other(&info);
        assert(other.info == &info && other.cells.iSize == 4 && mesh->GetRefCount() == 1);
        slots = other.cells.pBuffer;
        first = slots[0];
        assert(first != cells[0] && FnvMemory::Size(first) && FnvMemory::Size(slots));
        first->allSeen = true;
        other.RebuildFromNavMesh(holder);
        assert(other.cells.pBuffer == slots && slots[0] == first && first->allSeen);
        NavMeshInfo unresolved;
        other.SetInput(&unresolved);
        assert(!other.info && other.cells.iSize == 4 && slots[0] == first);
    }
    assert(!FnvMemory::Size(first) && !FnvMemory::Size(slots));
    PathingLOSGridCell blank;
    assert(!blank.info && blank.identifier == ~0U && !blank.allSeen);

    PathingLocation query{&info, 1, mesh->points[1]};
    NiPointer<PathingLOSMap> map(new PathingLOSMap(query.Location, 5));
    assert(map->GetRatio() == 1.f);
    map->iTotalTrianglesSeen = 1;
    map->iTotalTrianglesUnseen = 3;
    assert(map->GetRatio() == 0.25f);
    BSSimpleArray<NavMeshPtr> input;
    input.AppendValue(holder);
    assert(map->BuildNavMeshMap(input));
    auto* scores = map->GetTriangleScore(100);
    scores[3] = 2;
    scores[1] = 1;
    scores[2] = -3;
    assert(los.SetSeenTrianglesFromLOSMap(map));
    assert(cells[1]->allSeen && !cells[1]->results.pBuffer && cells[3]->allSeen);
    assert(!cells[0]->allSeen && cells[0]->results.pBuffer[1] == -3);
    assert(los.IsLocationSeen(&query));
    assert(los.SetLocationSeen(&query, false) && !los.IsLocationSeen(&query));
    for (auto i : {1u, 3u})
    {
        assert(!cells[i]->allSeen && cells[i]->results.iSize == 2);
        assert(cells[i]->results.pBuffer[0] == 1 && cells[i]->results.pBuffer[1] == -1);
    }
    assert(cells[0]->results.pBuffer[1] == -3 && cells[2]->results.pBuffer[1] == -3);
    assert(los.SetLOSMapFromSeenTriangles(map));
    assert(scores[1] == -1 && scores[3] == 1 && scores[2] == -3 && scores[0] == 0x7f);
    assert(los.SetLocationSeen(&query, true) && los.IsLocationSeen(&query));
    assert(cells[1]->InitFromLookup(map) && !cells[1]->allSeen);
    scores[1] = 0x7f;
    assert(cells[1]->InitFromLookup(map) && !cells[1]->allSeen);
    cells[1]->results.Clear(false);
    assert(!cells[1]->UpdateNavMeshResults(&query, false));
    assert(cells[1]->ApplyTriFlags(map) && scores[1] == 0 && scores[3] == 1);
    scores[1] = 5;
    assert(cells[1]->InitFromLookup(map) && cells[1]->allSeen);
    assert(cells[1]->ApplyTriFlags(map) && scores[1] == 3 && scores[3] == 3);
    cells[1]->identifier = 4;
    assert(!cells[1]->InitFromLookup(map) && !cells[1]->ApplyTriFlags(map));
    assert(los.SetSeenTrianglesFromLOSMap(map) && los.SetLOSMapFromSeenTriangles(map));
    info.NavMeshID = 777;
    assert(!cells[0]->InitFromLookup(map) && !cells[0]->ApplyTriFlags(map));
    info.NavMeshID = 100;
    info.handle = nullptr;
    assert(!los.SetLocationSeen(&query, true) && !los.IsLocationSeen(&query));
    assert(!cells[0]->InitFromLookup(map));
    assert(mesh->GetRefCount() == 3 && map->GetRefCount() == 1);
}

#include "PathingAvoidNodeArray.h"
#include "PathingAvoidNode.h"
template <> PathingAvoidNode* BSSimpleArray<PathingAvoidNode>::_Allocate(unsigned int);
template <> void BSSimpleArray<PathingAvoidNode>::InitializeItems(PathingAvoidNode*, unsigned int);
// Request shell only: use the production getter and setter with the real
// secondary-refcounted array. The game unit also checks the full request layout.
struct PathingRequest {
    unsigned char prefix[0x68]{};
    float fActorRadius = 51;
    unsigned char tail[0x94 - 0x6c]{};
    NiPointer<PathingAvoidNodeArray> spAvoidNodeArray{nullptr};
    unsigned after = 0x89abcdef;
    PathingAvoidNodeArray* GetAvoidNodeArray() const;
    void SetAvoidNodeArray(PathingAvoidNodeArray*);
};
static_assert(offsetof(PathingRequest, spAvoidNodeArray) == 0x94, "Win32 node pointer");
// Only the process callback, movement sink and output containers are fixtures.
struct Actor;
struct ProcessFixture {
    PathingAvoidNodeArray* nodes;
    Actor* last = nullptr;
    int calls = 0;
    PathingAvoidNodeArray* GetPathingAvoidNodeArray(Actor* actor)
    {
        ++calls;
        last = actor;
        return nodes;
    }
};
struct MoverFixture {
    const PathingRequest* last = nullptr;
    bool result = false;
    int calls = 0;
    bool SetGoal(const PathingRequest* request)
    {
        ++calls;
        last = request;
        return result;
    }
};
struct Actor {
    ProcessFixture* pCurrentProcess;
    MoverFixture* pActorMover;
    bool SetPathingRequestAvoidNodes(PathingRequest*);
};
struct PathSmootherPOVPoint {
    int eType;
    NiPoint3 m_kFirstEdge, m_kSecondEdge, Center;
    float fRadius, m_fWeight;
    unsigned m_uiReferenceIndex, m_uiCompositeId;
};
struct PointOutput {
    PathSmootherPOVPoint* values[3]{};
    unsigned count = 0;
    void Add(PathSmootherPOVPoint* p) { assert(count < 3); values[count++] = p; }
};
struct PathSmootherPOVSearch {
    PathingRequest* pRequest;
    PointOutput allPOVs, m_kRequestPathPoints;
    void CollectAvoidSpheres();
};
static const NiPoint3 DAT_011f426c{};
#include "avoid_bodies.inl"
#include "PathingAvoidNodes.inl"

static void CheckAvoidNodes()
{
    NiPointer<PathingAvoidNodeArray> holder(new PathingAvoidNodeArray);
    auto* array = holder.m_pObject;
    assert(array->GetRefCount() == 1 && !array->pBuffer && !array->iSize && !array->SimpleArrayStorage);
    assert(reinterpret_cast<char*>(static_cast<NiRefObject*>(array)) - reinterpret_cast<char*>(array) == 0x10);
    holder = array;
    assert(array->GetRefCount() == 1);
    {
        PathingRequest first, copy;
        first.tail[0x27] = 0xb4;
        assert(!first.GetAvoidNodeArray());
        first.SetAvoidNodeArray(array);
        first.SetAvoidNodeArray(first.GetAvoidNodeArray());
        assert(first.GetAvoidNodeArray() == array && array->GetRefCount() == 2);
        copy.SetAvoidNodeArray(first.GetAvoidNodeArray());
        assert(array->GetRefCount() == 3);
        first.SetAvoidNodeArray(new PathingAvoidNodeArray);
        assert(first.GetAvoidNodeArray()->GetRefCount() == 1);
        assert(copy.GetAvoidNodeArray() == array && array->GetRefCount() == 2);
        first.SetAvoidNodeArray(nullptr);
        assert(!first.GetAvoidNodeArray() && NiRefObject::ms_lObjectCount == 1);
        assert(first.tail[0x27] == 0xb4 && first.after == 0x89abcdef);
    }
    assert(array->GetRefCount() == 1);
    NiPoint3 point;
    point.x = 1; point.y = -2; point.z = 3;
    alignas(PathingAvoidNode) unsigned char storage[sizeof(PathingAvoidNode)];
    std::memset(storage, 0x55, sizeof(storage));
    auto* node = ::new (storage) PathingAvoidNode(point, 512, 25);
    for (int i = 12; i < 24; ++i)
        assert(storage[i] == 0x55);
    assert(node->m_kLocation.y == -2 && node->fRadius == 512 && node->m_fPathingCostCur == 25 && !node->eType);
    {
        PathingRequest request;
        ProcessFixture process{array};
        MoverFixture mover;
        Actor actor{&process, &mover};
        assert(!actor.SetPathingRequestAvoidNodes(nullptr));
        assert(!process.calls && !mover.last && mover.calls == 1);
        assert(!actor.SetPathingRequestAvoidNodes(&request));
        assert(process.calls == 1 && process.last == &actor && mover.last == &request);
        assert(request.GetAvoidNodeArray() == array && array->GetRefCount() == 2);
        mover.result = true;
        process.nodes = nullptr;
        assert(actor.SetPathingRequestAvoidNodes(&request));
        assert(process.calls == 1 && mover.calls == 3 && request.GetAvoidNodeArray() == array);
        PathSmootherPOVSearch smoother{&request};
        smoother.CollectAvoidSpheres();
        assert(!smoother.allPOVs.count && array->GetRefCount() == 2);
        PathingAvoidNode sphere(point, 3, 10);
        array->Add(static_cast<const PathingAvoidNode&>(sphere));
        sphere.eType = 2;
        sphere.m_kLocation.x = 9;
        array->Add(static_cast<const PathingAvoidNode&>(sphere));
        smoother.CollectAvoidSpheres();
        assert(smoother.allPOVs.count == 3 && smoother.m_kRequestPathPoints.count == 3);
        assert(array->GetRefCount() == 2);
        for (unsigned i = 0; i != 3; ++i)
        {
            auto* p = smoother.allPOVs.values[i];
            assert(smoother.m_kRequestPathPoints.values[i] == p);
            assert(p->m_uiCompositeId == (i ? 1u : 0u) && p->m_uiReferenceIndex == ~0u);
            assert(p->Center.x == (i ? 9 : 1) && p->Center.y == -2 && p->Center.z == 3);
            assert(p->eType == (i == 2 ? 5 : 4) && p->m_fWeight == (i == 2 ? 10 : 1));
            assert(p->fRadius == (i == 2 ? 61.95000076293945f : 64.20000457763672f));
            delete p;
        }
        array->Clear(true);
    }
    assert(array->GetRefCount() == 1);
    for (unsigned i = 0; i <= 2048; ++i)
    {
        node->m_kLocation.x = static_cast<float>(i);
        assert(array->Add(static_cast<const PathingAvoidNode&>(*node)) == i);
        if (i == 0 || i == 4 || i == 1024 || i == 2048)
            assert(array->SimpleArrayStorage == (i == 0 ? 4 : i == 4 ? 8 : i == 1024 ? 2048 : 3072));
    }
    for (unsigned i = 0; i < array->iSize; ++i)
    {
        node->m_kLocation.x = static_cast<float>(i);
        assert(std::memcmp(array->BSSimpleArray_PathingAvoidNode_1024_GetAt(i), node, sizeof(*node)) == 0);
    }
    array->SetSize(769, true);
    assert(array->SimpleArrayStorage == 3072);
    array->SetSize(768, true);
    assert(array->SimpleArrayStorage == 768 && array->pBuffer[767].m_kLocation.x == 767);
    array->SetSize(12, false);
    array->SetSize(773, true);
    assert(array->SimpleArrayStorage == 773 && array->pBuffer[11].m_kLocation.x == 11);
    array->MoveItems(array->pBuffer + 1, array->pBuffer, 9);
    assert(array->pBuffer[9].m_kLocation.x == 8);
    array->MoveItems(array->pBuffer, array->pBuffer + 1, 9);
    assert(array->pBuffer[0].m_kLocation.x == 0);
    array->BSSimpleArray_PathingAvoidNode_1024_SetSize(0, false);
    assert(!array->iSize && array->SimpleArrayStorage == 773);
    array->Clear(true);
    assert(!array->pBuffer && !array->SimpleArrayStorage);
    array->SetSize(3, true);
    assert(array->iSize == 3 && array->SimpleArrayStorage == 3);
    holder = new PathingAvoidNodeArray;
    assert(NiRefObject::ms_lObjectCount == 1 && holder->GetRefCount() == 1);
}

int main()
{
    assert(FnvMemory::Initialize());
    for (int i = 0; i < 3; ++i)
    {
        CheckAvoidNodes();
        assert(NiRefObject::ms_lObjectCount == 0);
        CheckLoadedMeshes();
        CheckFindAndVisit();
        CheckScores();
        CheckGrowth();
        CheckGridArrays();
        CheckGridVisibility();
        CheckDeletingDestructor(0);
        CheckDeletingDestructor(1);
        assert(NiRefObject::ms_lObjectCount == 0);
    }
    std::puts("Win32 LOS: 3 cycles, merge/search, grid membership, score round trip, 2049 indices/handles, zero live objects.");
}
