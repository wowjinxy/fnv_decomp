#define FNV64_NIPOINTER_INLINE_READS
#include "../../../include/NiRefObject.h"
#include "../../../include/PathingLocation.h"
#include "../../../include/PathingLOSGridMap.h"
#include "../../../include/PathingLOSGrid.h"
#include "../../../include/PathingGridArrays.inl"
#include "../../../include/NiTMapLookup.inl"
#include "../../../include/NiTMapIteration.inl"
#include "../../../include/NiTMapMutation.inl"
#include "../../../include/PathingLOSMap.h"
#include "../../../include/BGSSaveFormBuffer.h"
#include "../../../include/BGSLoadFormBuffer.h"
#include "../../../include/BSSimpleArray.h"
#include "../../../include/GO.h"
#include "../../../include/NavMesh.h"
#include "../../../include/NavMeshInfo.h"
#include "../../../include/NiPointer.h"
#include "../../../include/NiAVObject.h"
#include "../../../include/BGSSaveGameBuffer.h"
#include "../../../include/DummyPointerMap.h"
#include "../../../include/TESWorldInstance.h"
#include "../../../include/NavMeshInfoMap.h"

// src/fallout_shared/pathfinding/pathinglosgridmap.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/fallout shared/pathfinding/pathinglosgridmap.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

// @fnv 0x006e0590
PathingLOSGridCell::~PathingLOSGridCell() = default;

// @fnv 0x006a62f0
template <>
signed char& __thiscall BSSimpleArray<signed char>::GetAt(unsigned int index)
{
    return *(pBuffer + index);
}

// @fnv 0x006e0ed0
// pdb: BSSimpleArray<char,1024>::GetAt | PathingLOSGridMap.obj | debug, call graph, high
// pdb params: aiIndex
template <>
signed char& __thiscall BSSimpleArray<signed char>::GetElement(unsigned int aiIndex)
{
    return GetAt(aiIndex);
}


// @fnv 0x006e08f0
bool PathingLOSGrid::GetNavMesh(NavMeshPtr& mesh)
{
    return info && info->ResolveNavMesh(mesh);
}

void __cdecl _delete(void*, unsigned int);
// Calls FUN_006e02a0, then frees this with _delete when flags has bit 0 set, and returns this.
// @fnv 0x006e0270
// pdb: PathingLOSGridMap::`scalar deleting destructor' | PathingLOSGridMap.obj | retail, vtable slot, high
void* __thiscall PathingLOSGridMap::FUN_006e0270(unsigned int flags)
{
    this->FUN_006e02a0();
    if (flags & 1)
        _delete(this, 0x54);
    return this;
}

// 006e0480 / 006e0560 are the compiler-generated deleting destructors.


// The map at +8 is NiTMap<unsigned int, PathingLOSGrid*> (PC vtable 0106ceb8).
typedef NiTMap<unsigned int, PathingLOSGrid*> PathingLOSGridTable;

static bool FindLOSGrid(PathingLOSGridMap* owner, PathingLocation* location, PathingLOSGrid*& grid)
{
    const NavMeshInfo* info = location->pNavMesh;
    if (!info || location->GetShortValueAtOffset24() == 0xffff)
        return false;
    return reinterpret_cast<PathingLOSGridTable*>(&owner->_pad0)->GetAt(info->NavMeshID, grid);
}

// @fnv 0x006e0bc0
bool PathingLOSGridMap::SetLocationSeen(PathingLocation* location, bool seen)
{
    PathingLOSGrid* grid = 0;
    return FindLOSGrid(this, location, grid) && grid->SetLocationSeen(location, seen);
}

// @fnv 0x006e1020
template <>
BSSimpleArray<PathingLOSGridCell*>::BSSimpleArray() : pBuffer(nullptr), iSize(0), SimpleArrayStorage(0)
{}

// @fnv 0x006e0190
PathingLOSGridCell::PathingLOSGridCell() : allSeen(false), info(nullptr), identifier(~0U)
{}

// @fnv 0x006e05b0
// pdb: PathingLOSGridMap::ClearSeen | PathingLOSGridMap.obj | debug, object-file gap fill, medium
void __thiscall PathingLOSGridMap::Reset()
{
    m_fCellSize = 0.0f;
    ClearMap();
    Initialize_006e0320(&m_1C, fRadius);
}

void* __cdecl operator new(size_t);
// @fnv 0x006e0d20
void PathingLOSGridMap::LoadGame(BGSLoadFormBuffer* buffer)
{
    BGSLoadGameBuffer* input = buffer;
    auto& grids = *reinterpret_cast<PathingLOSGridTable*>(&_pad0);
    const unsigned int count = input->ReadElementCount();
    for (unsigned int i = 0; i < count; ++i)
    {
        PathingLOSGrid* grid = new PathingLOSGrid;
        unsigned int key;
        input->ReadFormIdentifier(&key);
        // Dropped references still occupy a complete record in the stream.
        grid->LoadGame(input);
        if (key)
            grids.SetAt(key, grid);
        else
            delete grid;
    }
    input->LoadData(&m_fCellSize, 4);
    input->LoadData(&fRadius, 4);
    input->LoadData(static_cast<void*>(&savedValue), 4);
    reinterpret_cast<PathingLocation*>(&m_1C)->LoadGame(buffer);
}

// @fnv 0x006e03e0
// pdb: PathingLOSGridMap::Clear | PathingLOSGridMap.obj | debug, object-file gap fill, medium
// pdb locals: it, inavmeshID, pgrid
void PathingLOSGridMap::ClearMap()
{
    lock.LockForWrite();
    void* position = ((PathingLOSGridTable*)((char*)this + 8))->GetFirstPos();
    while (position)
    {
        unsigned int key = 0;
        PathingLOSGrid* value = nullptr;
        reinterpret_cast<PathingLOSGridTable*>(&_pad0)->GetNext(position, key, value);
        delete value;
    }
    ((PathingLOSGridTable*)((char*)this + 8))->RemoveAll();
    lock.UnlockWrite();
}

// @fnv 0x006df9c0
void PathingLOSGridCell::SaveGame(BGSSaveGameBuffer* buffer)
{
    buffer->SaveData(static_cast<void*>(&allSeen), 1U, 0U);
    buffer->SaveData(static_cast<void*>(&identifier), 4U, 0U);
    if (!allSeen)
    {
        const unsigned int count = results.iSize;
        buffer->SaveVariableSizedValue(count);
        for (unsigned int i = 0; i < count; ++i)
            buffer->SaveData(static_cast<void*>(&results.GetElement(i)), 1U, 0U);
    }
}

template <>
void __thiscall BSSimpleArray<signed char>::SetSize(unsigned int, bool);

// @fnv 0x006dfa70
void PathingLOSGridCell::LoadGame(BGSLoadGameBuffer* buffer)
{
    buffer->LoadData(&allSeen, 1);
    buffer->LoadData(&identifier, 4);
    if (!allSeen)
    {
        const unsigned int count = buffer->ReadElementCount();
        results.SetSize(count, true);
        for (unsigned int i = 0; i < count; ++i)
            buffer->LoadData(&results.GetElement(i), 1);
    }
}

// @fnv 0x006e10c0
// pdb: PathingLOSGridMap::SaveGame | PathingLOSGridMap.obj | retail, object-file run extension, low
// pdb note: debug build links it to BSSimpleArray<char,1024>::SetSize
// pdb params: apSaveGameBuffer
// pdb locals: isaveGameBufferPos, isaveGameCount, it, ppathingLOSGrid, inavmeshID
template <>
void __thiscall BSSimpleArray<signed char>::SetSize(unsigned int uiNewSize, bool abShrinkCapacity)
{
    if (uiNewSize == 0)
    {
        Clear(abShrinkCapacity);
    }
    else if (uiNewSize > SimpleArrayStorage)
    {
        if (SimpleArrayStorage == 0)
        {
            pBuffer = _Allocate(uiNewSize);
            SimpleArrayStorage = uiNewSize;
        }
        else
        {
            ReallocateStorage(uiNewSize, iSize);
            SimpleArrayStorage = uiNewSize;
        }

        InitializeItems(pBuffer + iSize, uiNewSize - iSize);
        iSize = uiNewSize;
    }
    else if (uiNewSize < iSize)
    {
        ReleaseElements(pBuffer + uiNewSize, iSize - uiNewSize);
        iSize = uiNewSize;

        if (abShrinkCapacity && uiNewSize <= (SimpleArrayStorage >> 2))
        {
            ReallocateStorage(uiNewSize, uiNewSize);
            SimpleArrayStorage = uiNewSize;
        }
    }
    else
    {
        InitializeItems(pBuffer + iSize, uiNewSize - iSize);
        iSize = uiNewSize;
    }
}


// @fnv 0x006e05f0
bool PathingLOSGridMap::AddNavMeshes(const BSSimpleArray<NavMeshPtr>& meshes)
{
    auto& grids = *reinterpret_cast<PathingLOSGridTable*>(&_pad0);
    lock.LockForWrite();
    for (unsigned int i = 0; i < meshes.iSize; ++i)
    {
        NavMeshPtr mesh(meshes.pBuffer[i]);
        PathingLOSGrid* grid = nullptr;
        if (!grids.GetAt(mesh->iFormID, grid))
        {
            grid = new PathingLOSGrid(mesh);
            grids.SetAt(mesh->iFormID, grid);
        }
        else
            grid->RebuildFromNavMesh(mesh);
    }
    lock.UnlockWrite();
    return true;
}

// @fnv 0x006df440
bool PathingLOSGridCell::InitFromLookup(const NiPointer<PathingLOSMap>& map)
{
    char* scores = map.m_pObject->GetTriangleScore(info->NavMeshID);
    if (!scores)
        return false;
    NavMeshPtr mesh;
    if (!info->ResolveNavMesh(mesh))
        return false;
    const BSSimpleArray<unsigned short>* triangles = mesh->GetTrianglesForGridCell(identifier);
    if (!triangles)
        return false;
    results.Clear(false);
    results.SetSize(triangles->iSize, true);
    allSeen = true;
    for (unsigned int i = 0; i < triangles->iSize; ++i)
    {
        results.GetAt(i) = scores[triangles->pBuffer[i]];
        if (results.GetAt(i) <= 0 || results.GetAt(i) == 0x7f)
            allSeen = false;
    }
    if (allSeen)
        results.Clear(true);
    return true;
}


class B6E01D0Array
{
  public:
    B6E01D0Array(int iGrowBy);
    ~B6E01D0Array();

    void* m_pData;
    int m_uiLogicalSize;
    int m_iCapacity;
    int m_iGrowBy;
};



class FUN_006e01d0_cls : public NiRefObject
{
  public:
    FUN_006e01d0_cls();
    virtual ~FUN_006e01d0_cls();

    B6E01D0Array m_kNodeArray;
    float m_fCost;
    PathingLocation m_kGoal;
    float m_fHitDistance;
    float m_fTime;
    BSReadWriteLock m_kLock;
};

// Constructs the solution object, initializing its array with grow-by 0x25 and zeroing cost, time and related floats.
// @fnv 0x006e01d0
// pdb: PathingLOSGridMap::PathingLOSGridMap | PathingLOSGridMap.obj | debug, object-file gap fill, medium
FUN_006e01d0_cls::FUN_006e01d0_cls() : m_kNodeArray(0x25), m_fCost(0.0f), m_fHitDistance(0.0f), m_fTime(0.0f)
{}

struct Loc14
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    Loc14();
    ~Loc14();
};



unsigned char __cdecl Pathing_FindConnectedNavmeshesForLocation(void* aLocation, float afRadius, Loc14* apRetNavMeshes);


// @fnv 0x006e0320
// src: COMMUNITY 0x006e0320
// pdb: PathingLOSGridMap::Initialize | PathingLOSGridMap.obj | retail, object-file run extension, high
// pdb params: arCenter, afRadius
// pdb locals: navmeshes
void PathingLOSGridMap::Initialize_006e0320(void* arCenter, float afRadius)
{
    lock.LockForWrite();
    *reinterpret_cast<PathingLocation*>(&m_1C) = *static_cast<const PathingLocation*>(arCenter);
    fRadius = afRadius;
    Loc14 locResult;
    if (Pathing_FindConnectedNavmeshesForLocation(&m_1C, afRadius, &locResult) != 0)
    {
        AddNavMeshes(*reinterpret_cast<BSSimpleArray<NavMeshPtr>*>(&locResult));
    }
    else
    {
        fRadius = 0.0f;
    }
    lock.UnlockWrite();
}



struct LOSGridOwner
{
    int unk00;
    int unk04;
    PathingLOSGridTable kMap;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    BSReadWriteLock kLock;

    bool UpdateNavMeshes(NiPointer<PathingLOSMap>& arTarget);
};

// @fnv 0x006e07a0
// pdb: PathingLOSGridMap::SetLOSMapFromSeenTriangles | PathingLOSGridMap.obj | debug, object-file gap fill, medium
// pdb params: aspLOSMap
// pdb locals: loadedNavMeshes, it, navMeshID, spmesh, pgrid
bool LOSGridOwner::UpdateNavMeshes(NiPointer<PathingLOSMap>& arTarget)
{
    kLock.LockForRead();
    BSSimpleArray<NavMeshPtr> loadedNavMeshes;
    void* pPos3;
    for (pPos3 = kMap.GetFirstPos(); pPos3;)
    {
        PathingLOSGrid* pInfo;
        unsigned int uiKey;
        kMap.GetNext(pPos3, uiKey, pInfo);
        NavMeshPtr mesh;
        if (pInfo->GetNavMesh(mesh))
            loadedNavMeshes.AppendValue(mesh);
    }
    arTarget.m_pObject->BuildNavMeshMap(loadedNavMeshes);
    for (pPos3 = kMap.GetFirstPos(); pPos3;)
    {
        PathingLOSGrid* pInfo2;
        unsigned int uiKey2;
        kMap.GetNext(pPos3, uiKey2, pInfo2);
        NavMeshPtr mesh;
        if (pInfo2->GetNavMesh(mesh))
            pInfo2->SetLOSMapFromSeenTriangles(arTarget);
    }
    kLock.UnlockRead();
    return true;
}



void* __cdecl operator new(size_t);

// Local PathingLOSGridMap fallback: the shared header lacks this update method.
struct LOSGridUpdateState
{
    int unk00;
    int unk04;
    PathingLOSGridTable kMap;
    float fValue;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    BSReadWriteLock kLock;

    bool UpdateFromNavMeshArray(const NiPointer<PathingLOSMap>& arArray);
};

// @fnv 0x006e0920
// pdb: PathingLOSGridMap::SetSeenTrianglesFromLOSMap | PathingLOSGridMap.obj | debug, object-file run extension, low
// pdb params: aspLOSMap
// pdb locals: i, spmesh, pgrid
bool LOSGridUpdateState::UpdateFromNavMeshArray(const NiPointer<PathingLOSMap>& arNavMeshArray)
{
    kLock.LockForWrite();
    for (unsigned int i6 = 0; i6 < arNavMeshArray.m_pObject->NavMeshes.iSize; i6++)
    {
        NavMeshPtr spNavMesh2(arNavMeshArray.m_pObject->NavMeshes.pBuffer[i6]);
        PathingLOSGrid* pEntry = nullptr;
        if (!kMap.GetAt(spNavMesh2->iFormID, pEntry))
        {
            pEntry = new PathingLOSGrid(spNavMesh2->pNavMeshInfo);
            kMap.SetAt(spNavMesh2->iFormID, pEntry);
        }
        pEntry->SetSeenTrianglesFromLOSMap(arNavMeshArray);
    }
    fValue = arNavMeshArray.m_pObject->GetRatio();
    kLock.UnlockWrite();
    return true;
}

// @fnv 0x006e0a90
PathingLOSGrid::PathingLOSGrid(NavMeshInfo* metadata) : info(nullptr)
{
    SetInput(metadata);
}

// @fnv 0x006e0b00
float PathingLOSMap::GetRatio() const
{
    unsigned int total = iTotalTrianglesSeen + iTotalTrianglesUnseen;
    return total ? static_cast<float>(static_cast<double>(iTotalTrianglesSeen) / total) : 1.0f;
}

// @fnv 0x006e0b50
bool PathingLOSGridMap::IsLocationSeen(PathingLocation* location)
{
    PathingLOSGrid* grid = 0;
    return FindLOSGrid(this, location, grid) && grid->IsLocationSeen(location);
}

// @fnv 0x006e0c40
void PathingLOSGridMap::SaveGame(BGSSaveGameBuffer* buffer)
{
    auto& grids = *reinterpret_cast<PathingLOSGridTable*>(&_pad0);
    unsigned int written = 0;
    const unsigned int start = buffer->StartVariableSizedValue();
    void* position = grids.GetFirstPos();
    while (position)
    {
        PathingLOSGrid* grid = nullptr;
        unsigned int key;
        grids.GetNext(position, key, grid);
        if (grid)
        {
            buffer->SerializeFormData(key, 0U);
            grid->SaveGame(buffer);
            ++written;
        }
    }
    buffer->SaveVariableSizedValue_00865ff0(written, start);
    buffer->SaveData(static_cast<void*>(&m_fCellSize), 4U, 0U);
    buffer->SaveData(static_cast<void*>(&fRadius), 4U, 0U);
    buffer->SaveData(static_cast<void*>(&savedValue), 4U, 0U);
    reinterpret_cast<PathingLocation*>(&m_1C)->SaveGame(buffer);
}

// @fnv 0x006df780
bool PathingLOSGridCell::UpdateNavMeshResults(PathingLocation* location, bool seen)
{
    NavMeshPtr mesh;
    if (!info->ResolveNavMesh(mesh))
        return false;
    const BSSimpleArray<unsigned short>* triangles = mesh->GetTrianglesForGridCell(identifier);
    if (allSeen)
    {
        if (seen)
            return true;
        allSeen = false;
        results.SetSize(triangles->iSize, true);
        for (unsigned int i = 0; i < triangles->iSize; ++i)
            results.GetAt(i) = triangles->pBuffer[i] == location->GetShortValueAtOffset24() ? -1 : 1;
        return true;
    }
    if (triangles->iSize != results.iSize)
        return false;
    for (unsigned int i = 0; i < triangles->iSize; ++i)
    {
        if (triangles->pBuffer[i] == location->GetShortValueAtOffset24())
        {
            results.GetAt(i) = seen ? 1 : -1;
            return true;
        }
    }
    return false;
}

// @fnv 0x006e04b0
PathingLOSGrid::~PathingLOSGrid()
{
    for (unsigned int i = 0; i < cells.iSize; ++i)
        delete cells.pBuffer[i];
}

// @fnv 0x006e0730
PathingLOSGrid::PathingLOSGrid(const NavMeshPtr& mesh) : info(nullptr)
{
    RebuildFromNavMesh(mesh);
}

// @fnv 0x006e0070
void PathingLOSGrid::LoadGame(BGSLoadGameBuffer* buffer)
{
    unsigned int id = 0;
    buffer->ReadFormIdentifier(&id);
    info = g_TES->GetNavMeshInfoMap()->FUN_00693d70(id);

    const unsigned int count = buffer->ReadElementCount();
    cells.SetSize(count, true);
    for (unsigned int i = 0; i < count; ++i)
    {
        PathingLOSGridCell* cell = new PathingLOSGridCell;
        cells.pBuffer[i] = cell;
        cell->LoadGame(buffer);
        // The serialized cell identifier is not necessarily the loop index.
        cell->info = info;
    }
}

// @fnv 0x006e02a0
// pdb: PathingLOSGridMap::~PathingLOSGridMap | PathingLOSGridMap.obj | retail, upstream name already matches, high
PathingLOSGridMap::~PathingLOSGridMap()
{
    ClearMap();
}
