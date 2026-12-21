// fallout_shared/pathfinding/navmeshsearchlos.cpp: BSSimpleArray<PathingLocation>, BSMultiBoundRoom, PathingLOSMap, PathSearch (14 functions)

#define FNV64_NIPOINTER_INLINE_BODIES
#include "../../../include/NiPointer.h"
#include "../../../include/NiMemObject.h"
#include "../../../include/BSSimpleArray.h"
#include "../../../include/BSMultiBoundRoom.h"
#include "../../../include/DoorAccessData.h"
#include "../../../include/GO.h"
#include "../../../include/NavMesh.h"
#include "../../../include/NavMeshTriangle.h"
#include "../../../include/NavMeshPtr.h"
#include "../../../include/NiPoint3.h"
#include "../../../include/NiPoint3Unitize.h"
#include "../../../include/NiPoint3.h"
#include "../../../include/PathingLocation.h"
#include "../../../include/PathingLOSMap.h"
// PodPoint3: unit-local copy of the former shared stand-in Point3. Same layout as NiPoint3 but constructor-free (an aggregate under VC9): with NiPoint3, 0x006aacb0 does not match (POD construction/return; NiPoint3's user constructors change the code).
#include <stddef.h>
#include "../../../include/NavMeshTriangleReference.h"
class PodPoint3
{
public:
    float x;
    float y;
    float z;

    // Legacy compilers require an aggregate for brace initialization.
#if !defined(_MSC_VER) || _MSC_VER >= 1800
    PodPoint3()
    {}
    PodPoint3(float fX, float fY, float fZ)
        : x(fX), y(fY), z(fZ)
    {}
#endif

    PodPoint3 operator+(const PodPoint3& other) const;
    // PC 00439EF0, used at the four displacement calculations in ExpandNeighbors.
    // Keep this local type's arithmetic independent of the bounds renderer.
    PodPoint3 operator-(const PodPoint3& other) const
    {
        PodPoint3 result;
        result.x = x - other.x;
        result.y = y - other.y;
        result.z = z - other.z;
        return result;
    }
    PodPoint3 operator-() const;
    PodPoint3 operator*(float scalar) const;
    float operator*(const PodPoint3& other) const;
    PodPoint3& operator+=(const PodPoint3& other);
    friend PodPoint3 operator*(float scalar, const PodPoint3& point);

    float DotPart(float value, const PodPoint3& point) const;
    float DotProduct(const PodPoint3& point) const;
    double DotProduct(const PodPoint3& point);
    float Length() const;

    PodPoint3& ScaleComponents(float scalar);
    PodPoint3 FUN_00439e90(const PodPoint3& shift) const;
    PodPoint3* FUN_00439e90(PodPoint3* output, const PodPoint3* other) const;
    PodPoint3 SubtractIntoVector(const PodPoint3& other) const;
    void SubtractIntoVector();
    PodPoint3 FUN_004b3800(const PodPoint3& pt) const;
    float FUN_00457910();
    float FUN_00457990() const;
    double FUN_004a7290();
    PodPoint3* FUN_006815c0();
    PodPoint3* SetComponents(float x, float y, float z);
    void FUN_0043d410(float x, int y, int z);
    char* GetViewerString_00a59af0(const char* text);

    static void* operator new[](size_t size);
    static void operator delete[](void* memory);
    static const PodPoint3 ZERO;
};

// The storage-release helper at 0x006a8500 dispatches through _Deallocate (slot 2).
// Keep its declaration here until the shared array exposes this helper.
template <class T, unsigned int Growth>
void __fastcall FreeSimpleArrayStorage(BSSimpleArray<T, Growth>* array);

// @fnv 0x006ac010
// pdb: BSSimpleArray<PathingLocation,1024>::Clear | NavMeshSearchMultipleGoals.obj | debug, call graph, medium
// pdb params: abFreeMemory
template <>
void BSSimpleArray<PathingLocation, 1024>::Clear(bool freeStorage)
{
    if (pBuffer)
    {
        ReleaseElements(pBuffer, iSize);
        if (freeStorage)
        {
            FreeSimpleArrayStorage(this);
            pBuffer = 0;
            SimpleArrayStorage = 0;
        }
        iSize = 0;
    }
}

struct _dummy_FUN_00984230
{
    void* hkpAabbPhantom_getAabb();
};

// @fnv 0x00984230
// src: XBOX_PDB 0x00984230
void* __fastcall hkpAabbPhantom_getAabb(char* pThis)
{
    return pThis + 0xB0;
}

struct FUN_006aabf0_shell
{
    unsigned char GetByteAt39();
};

// @fnv 0x006aabf0
// pdb: PathingLOSGridMap::GetCenterPoint | NavMeshSearchLOS.obj | debug, object-file gap fill, medium
unsigned char FUN_006aabf0_shell::GetByteAt39()
{
    return *(unsigned char*)((char*)this + 0x39);
}

struct FUN_006ab150_shell
{
    char m_data[0xc8];
    NiPoint3 m_kPoint;
    NiPoint3& PathingRequestLOS_GetSearchCenter(NiPoint3& akDest);
};

// Copies the stored point into akDest and returns akDest.
// @fnv 0x006ab150
// src: COMMUNITY 0x006ab150
NiPoint3& FUN_006ab150_shell::PathingRequestLOS_GetSearchCenter(NiPoint3& akDest)
{
    akDest = m_kPoint;
    return akDest;
}

// @fnv 0x006ab360
// src: XBOX_PDB 0x006ab360
void* BSMultiBoundRoom::TESCombatStyle_GetAdvancedData()
{
    return reinterpret_cast<char*>(this) + 0xB4;
}

namespace fnv_006ab380 {
struct FUN_006ab380_shell
{
    char m[0x3c];
    NiPoint3 mDest;
    NiPoint3& GetDest(NiPoint3& akDest);
};

// Copies mDest into akDest and returns akDest.
// @fnv 0x006ab380
NiPoint3& FUN_006ab380_shell::GetDest(NiPoint3& akDest)
{
    akDest = mDest;
    return akDest;
}
}  // namespace fnv_006ab380

struct SD_006aa6e0
{
    void FUN_006aa710();
    void* FUN_006aa6e0(unsigned int);
};
void _Deallocate(void*);
// Calls FUN_006aa710, deallocates this when flags has bit 0 set, and returns this.
// @fnv 0x006aa6e0
// pdb: NavMeshSearchLOS::`scalar deleting destructor' | NavMeshSearchLOS.obj | retail, vtable slot, high
void* SD_006aa6e0::FUN_006aa6e0(unsigned int flags)
{
    FUN_006aa710();
    if (flags & 1)
        _Deallocate(this);
    return this;
}

struct LocS
{
    void GetLocation(int a);
};
struct FUN_006aabd0_shell
{
    int GetLocationAndReturn(int a);
};
// @fnv 0x006aabd0
// pdb: NavMeshSearchLOS::GetKeyForNode | NavMeshSearchLOS.obj | debug, object-file gap fill, medium
// pdb params: apNavMesh, aiTri
int FUN_006aabd0_shell::GetLocationAndReturn(int aiValue)
{
    ((LocS*)((char*)this + 0x1c))->GetLocation(aiValue);
    return aiValue;
}

// @fnv 0x006ab3b0
char PathingLOSMap::GetLOSValue(unsigned int aiOffset, unsigned short aOffset)
{
    unsigned int uiBase;
    if (NavMeshToOffsetMap.GetAt(aiOffset, uiBase))
    {
        if (aOffset + uiBase >= iTotalTriangleCount)
            return 0x7f;
        return pTriangleScores[aOffset + uiBase];
    }
    else
        return 0x7f;
}

struct FUN_006a7bc0_Class
{
    virtual ~FUN_006a7bc0_Class();
};
struct FUN_006aa710 : public FUN_006a7bc0_Class
{
    char m_000000[0x206c];
    GO m_002070;
    ~FUN_006aa710();
};
// Destructor for the class; destroys the embedded GO member and the base class.
// @fnv 0x006aa710
// pdb: NavMeshSearchLOS::~NavMeshSearchLOS | NavMeshSearchLOS.obj | retail, call graph (shared callers), high
FUN_006aa710::~FUN_006aa710()
{}

struct FUN_006aac10_shell
{
    unsigned char m_bLOS;
    NavMeshTriangleReference m_node;
    void InitNavMeshPoint(void* apNode, NavMesh* apNavMesh, unsigned short aiTriangle);
};
// @fnv 0x006aac10
// pdb: NavMeshSearchLOS::SetNodeData | NavMeshSearchLOS.obj | debug, call graph, high
// pdb params: apNode, apNavMesh, aiTriangle
// pdb locals: center
void FUN_006aac10_shell::InitNavMeshPoint(void* apNode, NavMesh* apNavMesh, unsigned short aiTriangle)
{
    ((unsigned int*)((char*)apNode + 8))[0] = (unsigned int)apNavMesh;
    ((unsigned short*)((char*)apNode + 12))[0] = aiTriangle;
    NiPoint3 vecPos = apNavMesh->GetNavMeshData(aiTriangle);
    ((float*)((char*)apNode + 16))[0] = vecPos.x;
    ((float*)((char*)apNode + 16))[1] = vecPos.y;
    ((float*)((char*)apNode + 16))[2] = vecPos.z;
    if (((unsigned char*)((char*)this + 0x2074))[0])
        ((float*)apNode)[1] =
            ((NiPoint3*)&(reinterpret_cast<const NiPoint3&>(vecPos) -
                          ((NavMeshTriangleReference*)((char*)this + 0x2078))->FastNavMeshTriLocation_GetLocation()))
                ->NiPoint3_XYLength();
    else
        ((float*)apNode)[1] = 0.0f;
}

// pdb: structure EdgeExtraInfo, size 0xc (here 0x4), 2 members
class EdgeExtraInfo
{
public:
    unsigned int state;
};
struct TriRegion
{
    bool HasNavMeshEntry();
};
struct NodeLink
{
    void* head;
    TriRegion* Modelloader_GetReferencedThis(int roomID);
};
struct TerrainChunk
{
    unsigned char FUN_00518000();
};
struct MaterialObject
{
    TerrainChunk* BGSSaveFormBuffer_GetForm();
};
struct VectVec
{
    double SumNodeValues(const PodPoint3* arPoint);
};
struct QueryObject
{
    bool FUN_0073cb80();
    void* GetActorLockData();
    double GetFirstLightParameter();
    PodPoint3 PathingRequestLOS_GetSearchCenter();
    double GetFloatAtOffset68();
    VectVec* GetString();
};
struct FlagCollection
{
    void FUN_007cb2e0(void* nodeAddress);
};
struct NodeInternals
{
    NavMesh* mesh;
    unsigned short triangle;
    unsigned short flags;
    unsigned int edge;
    unsigned int state;
    unsigned int room;
};
struct NodeCost
{
    float cost;
    int unk04;
    NodeInternals node;
};
struct SearchNode
{
    unsigned int state00, state04, state08, state0c, state10, state14, state18;
    NavMesh* mesh;
    unsigned short triangle, metadata22;
    unsigned int edge;
};
struct SearchPool
{
    void* blocks;
    void* current;
    unsigned int used;
    unsigned int capacity;
};
struct SearchHash
{
    SearchNode* buckets[2039];
    unsigned int count;
};
struct AStarBucketQueue
{
    float interval;
    SearchNode* buckets[20];
};
struct PathSearch
{
    void* vtable;
    SearchPool pool;
    SearchHash nodes;
    AStarBucketQueue queue;
    unsigned int count2048, count204c, count2050;
    bool state2054;
    QueryObject* query;
    NodeInternals source;
    NodeLink rooms;
    bool useDirection;
    NodeInternals destination;
    int GetKeyForNode_006a94f0(NavMesh* mesh, unsigned short triangle, float cost, SearchNode** out);
    int FUN_006a7e00(int aiKey);
    void InitNavMeshPoint(SearchNode* apNode, NavMesh* apNavMesh, unsigned short aiTriangle);
    unsigned char ExpandNeighbors(NodeCost* apNode, FlagCollection* apRetNodes);
};
struct ConfigValue
{
    float* Setting_Float_00403e20();
};
extern ConfigValue g_navConfig;
extern float g_navModifier;
extern float __cdecl BSMAX_00404010(float v, float fTargetUpperBound);
extern MaterialObject* __cdecl TESForm_GetFormByNumericID(unsigned int materialID);
// @fnv 0x006aacb0
// pdb: NavMeshSearchLOS::GetNodeConnections | NavMeshSearchLOS.obj | retail, vtable slot, high
// pdb params: apNode, apRetNodes
// pdb locals: aNodeCenter, i, potherMesh, iotherEdge, usotherTri, fdoorMultiplier, pextra, fcost, pnode, nodeCenter, fnodescore, doorID, pdoor, doorLock, bmustPick, lockData, vec, deltaToNode, deltaToGoal
unsigned char PathSearch::ExpandNeighbors(NodeCost* apNode, FlagCollection* apRetNodes)
{
    NiPoint3 originPos = ((NavMeshTriangleReference*)&apNode->node)->FastNavMeshTriLocation_GetLocation();
    for (int edgeIndex = 0; edgeIndex < 3; ++edgeIndex)
    {
        unsigned short connectedTri;
        {
            int boundary;
            {
                NavMesh* connectedMesh;
                {
                    float extraCost;
                    {
                        PodPoint3 candidatePoint;
                        {
                            SearchNode* nextNode;
                            {
                                float cost;
                                if (apNode->node.mesh->FindAdjacentEdge(apNode->node.triangle, edgeIndex,
                                                                        &connectedMesh, &connectedTri, &boundary))
                                {
                                    EdgeExtraInfo* edgeDetails =
                                        apNode->node.mesh->GetEdgeExtraInfo(apNode->node.triangle, edgeIndex);
                                    {
                                        float edgeModifier;
                                        if (edgeDetails != 0 && edgeDetails->state == 1)
                                            continue;
                                        if (connectedMesh != apNode->node.mesh)
                                        {
                                            if (!rooms.Modelloader_GetReferencedThis(connectedMesh->GetHavokWorldObjectCountInSceneGraph_0084e3a0())->HasNavMeshEntry())
                                                continue;
                                        }
                                        edgeModifier = 1.0f;
                                        if (connectedMesh->FUN_005582f0(connectedTri)->FUN_00691140(0x1000))
                                        {
                                            if (query->FUN_0073cb80())
                                            {
                                                continue;
                                            }
                                            else
                                            {
                                                MaterialObject* material;
                                                {
                                                    int materialID =
                                                        *connectedMesh->FUN_00699af0(connectedTri);
                                                    material = TESForm_GetFormByNumericID(materialID);
                                                    if (material)
                                                    {
                                                        void* filterRef;
                                                        {
                                                            bool inside;
                                                            {
                                                                DoorAccessData filter(reinterpret_cast<TESObjectREFR*>(material));
                                                                filterRef = query->GetActorLockData();
                                                                if (!filter.CanUnlockDoor(static_cast<const PathingActorData*>(filterRef),
                                                                                          reinterpret_cast<TESObjectREFR*>(material), inside))
                                                                    continue;
                                                                if (material->BGSSaveFormBuffer_GetForm()->FUN_00518000())
                                                                    edgeModifier = g_navModifier;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        if (query->GetFirstLightParameter() != 0.0)
                                        {
                                            PodPoint3 vecDifference =
                                                reinterpret_cast<const PodPoint3&>(
                                                    connectedMesh->FUN_00558220(connectedTri)) -
                                                query->PathingRequestLOS_GetSearchCenter();
                                            if (vecDifference.FUN_004a7290() >
                                                query->GetFirstLightParameter() * query->GetFirstLightParameter())
                                                continue;
                                        }
                                        if (query->GetFloatAtOffset68() > *g_navConfig.Setting_Float_00403e20())
                                        {
                                            if (connectedMesh->FUN_005582f0(connectedTri)->FUN_00691140(0x10))
                                                continue;
                                        }
                                        connectedMesh->FUN_00558220(reinterpret_cast<NiPoint3*>(&candidatePoint),
                                                                   connectedTri);
                                        cost = ((NiPoint3*)&(reinterpret_cast<const PodPoint3&>(originPos) - candidatePoint))
                                                   ->NiPoint3_XYLength();
                                        extraCost = 0.0f;
                                        if (query->GetString())
                                            extraCost = (float)query->GetString()->SumNodeValues(&candidatePoint);
                                        if (useDirection)
                                        {
                                            PodPoint3 vecDirectionA =
                                                reinterpret_cast<const PodPoint3&>(originPos) -
                                                reinterpret_cast<const PodPoint3&>(
                                                    ((NavMeshTriangleReference*)&destination)->FastNavMeshTriLocation_GetLocation());
                                            {
                                                PodPoint3 vecDirectionB =
                                                    reinterpret_cast<const PodPoint3&>(originPos) - candidatePoint;
                                                FnvMath::UnitizeComponents(vecDirectionA.x, vecDirectionA.y, vecDirectionA.z);
                                                FnvMath::UnitizeComponents(vecDirectionB.x, vecDirectionB.y, vecDirectionB.z);
                                                cost *= 1.0f - vecDirectionA.DotProduct(vecDirectionB);
                                                cost = BSMAX_00404010(cost, 0.0f);
                                            }
                                        }
                                        cost = (apNode->cost + cost) * (1.0f + extraCost);
                                        cost *= edgeModifier;
                                        switch (
                                            FUN_006a7e00(GetKeyForNode_006a94f0(connectedMesh, connectedTri, cost, &nextNode)))
                                        {
                                        case 0:
                                            InitNavMeshPoint(nextNode, connectedMesh, connectedTri);
                                        case 1:
                                            nextNode->mesh = apNode->node.mesh;
                                            nextNode->triangle = apNode->node.triangle;
                                            nextNode->edge = edgeIndex;
                                            apRetNodes->FUN_007cb2e0(&nextNode);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}

struct Node_006a08a0
{
    NavMesh* m_pkMesh;
    unsigned short m_usTriangle;
    NiPoint3 FastNavMeshTriLocation_GetLocation() const;
};
struct SeqObj
{
    char pad00[8];
    Node_006a08a0 m_kNode;
    const Node_006a08a0& GetName() const;
};
struct LOSPortalArray
{
    unsigned int FUN_0044ddc0();
    NiPoint3& Object_GetIndexedValue_006a1440(unsigned int uiIndex);
};
// The shared room header does not yet declare the radius accessor.
extern float __fastcall GetLOSRoomRadius(BSMultiBoundRoom* room);
struct LOSTarget
{
    char GetLOSValue(unsigned int uiMeshID, unsigned short m_usTriangleID);
    NiPoint3 GetDest();
};
class BSFadeNode;
struct FUN_006ab180_shell
{
    char pad0000[0x2058];
    BSMultiBoundRoom* m_pkRoom;
    Node_006a08a0 m_kRoomNode;
    char pad2064[0xc];
    NiPointer<BSFadeNode> m_spReferencedObject;
    char pad2074[0x1c];
    SeqObj* m_pkInside;
    SeqObj* m_pkFound;
    SeqObj* m_pkClosest;
    float m_fClosest;
    bool NavMeshSearchLOS_IsGoalNode(SeqObj* apNode);
};
// @fnv 0x006ab180
// src: XBOX_PDB 0x006ab180
// pdb: NavMeshSearchLOS::IsGoalNode | NavMeshSearchLOS.obj | retail, upstream name already matches, high
// pdb params: apNode
// pdb locals: cscore, ignoreLocations, i, triangleCenter, vec, fnodeDistanceSquared, nodeVector
bool FUN_006ab180_shell::NavMeshSearchLOS_IsGoalNode(SeqObj* apNode)
{
    char cLineOfSightValue = ((LOSTarget*)(BSFadeNode*)m_spReferencedObject)
                                 ->GetLOSValue(apNode->m_kNode.m_pkMesh->GetHavokWorldObjectCountInSceneGraph_0084e3a0(), apNode->m_kNode.m_usTriangle);
    if (cLineOfSightValue < 0)
    {
        LOSPortalArray* pkArray = static_cast<LOSPortalArray*>(m_pkRoom->TESCombatStyle_GetAdvancedData());
        for (unsigned int i = 0; i < pkArray->FUN_0044ddc0(); i++)
        {
            NiPoint3 kTargetCenter = apNode->m_kNode.FastNavMeshTriLocation_GetLocation();
            NiPoint3 kDiff = kTargetCenter - pkArray->Object_GetIndexedValue_006a1440(i);
            if (kDiff.GetSquaredXYLength() < GetLOSRoomRadius(m_pkRoom) * GetLOSRoomRadius(m_pkRoom))
            {
                if (!m_pkInside)
                    m_pkInside = apNode;
                return false;
            }
        }
        return true;
    }
    else
    {
        if (cLineOfSightValue != 0x7f)
        {
            m_pkFound = apNode;
        }
        else if (!m_pkFound)
        {
            if (apNode->GetName().m_usTriangle != m_kRoomNode.m_usTriangle ||
                apNode->GetName().m_pkMesh != m_kRoomNode.m_pkMesh)
            {
                NiPoint3 kDelta = ((LOSTarget*)(BSFadeNode*)m_spReferencedObject)->GetDest() -
                                    *(NiPoint3*)&apNode->GetName().FastNavMeshTriLocation_GetLocation();
                float fDist = kDelta.SqrLength();
                if (fDist < m_fClosest)
                {
                    m_pkClosest = apNode;
                    m_fClosest = fDist;
                }
            }
        }
        return false;
    }
}

namespace fnv_006aa780 {
struct Mesh
{
    NiPoint3 GetLocationAndReturn();
    float GetFieldAtOffset44();
    void UpdateNavMeshes(void*);
};
struct WorldStateManager
{
    Mesh* Modelloader_GetReferencedThis();
};
struct Position
{
    float x, y, z;
    void FUN_005c3420();
};
struct World
{
    WorldStateManager* hkpAabbPhantom_getAabb();
    Position* GetOffsetC(Position*);
    void* NiAVObject_GetRotate_006a9540();
};
struct Location
{
    NavMesh* mesh;
    unsigned short triangle, unknown;
    NiPoint3 point;
    NiPoint3 FastNavMeshTriLocation_GetLocation() const;
};
extern unsigned char __cdecl MinInt(int, int);
struct FUN_006aa780_Class
{
    int unkCur;
    int unkValue;
    int uNewnk;
    int unk000c;
    int uTmpnk;
    int unk0014;
    int unk0018;
    int unk001c;
    int unk0020;
    int unk0024;
    int unk0028;
    int unk002c;
    int unk0030;
    int unk0034;
    int unk0038;
    int unk003c;
    int unk0040;
    int unk0044;
    int unk0048;
    int unk004c;
    int unk0050;
    int unk0054;
    int unk0058;
    int unk005c;
    int unk0060;
    int unk0064;
    int unk0068;
    int unk006c;
    int unk0070;
    int unk0074;
    int unk0078;
    int unk007c;
    int unk0080;
    int unk0084;
    int unk0088;
    int unk008c;
    int unk0090;
    int unk0094;
    int unk0098;
    int unk009c;
    int unk00a0;
    int unk00a4;
    int unk00a8;
    int unk00ac;
    int unk00b0;
    int unk00b4;
    int unk00b8;
    int unk00bc;
    int unk00c0;
    int unk00c4;
    int unk00c8;
    int unk00cc;
    int unk00d0;
    int unk00d4;
    int unk00d8;
    int unk00dc;
    int unk00e0;
    int unk00e4;
    int unk00e8;
    int unk00ec;
    int unk00f0;
    int unk00f4;
    int unk00f8;
    int unk00fc;
    int unk0100;
    int unk0104;
    int unk0108;
    int unk010c;
    int unk0110;
    int unk0114;
    int unk0118;
    int unk011c;
    int unk0120;
    int unk0124;
    int unk0128;
    int unk012c;
    int unk0130;
    int unk0134;
    int unk0138;
    int unk013c;
    int unk0140;
    int unk0144;
    int unk0148;
    int unk014c;
    int unk0150;
    int unk0154;
    int unk0158;
    int unk015c;
    int unk0160;
    int unk0164;
    int unk0168;
    int unk016c;
    int unk0170;
    int unk0174;
    int unk0178;
    int unk017c;
    int unk0180;
    int unk0184;
    int unk0188;
    int unk018c;
    int unk0190;
    int unk0194;
    int unk0198;
    int unk019c;
    int unk01a0;
    int unk01a4;
    int unk01a8;
    int unk01ac;
    int unk01b0;
    int unk01b4;
    int unk01b8;
    int unk01bc;
    int unk01c0;
    int unk01c4;
    int unk01c8;
    int unk01cc;
    int unk01d0;
    int unk01d4;
    int unk01d8;
    int unk01dc;
    int unk01e0;
    int unk01e4;
    int unk01e8;
    int unk01ec;
    int unk01f0;
    int unk01f4;
    int unk01f8;
    int unk01fc;
    int unk0200;
    int unk0204;
    int unk0208;
    int unk020c;
    int unk0210;
    int unk0214;
    int unk0218;
    int unk021c;
    int unk0220;
    int unk0224;
    int unk0228;
    int unk022c;
    int unk0230;
    int unk0234;
    int unk0238;
    int unk023c;
    int unk0240;
    int unk0244;
    int unk0248;
    int unk024c;
    int unk0250;
    int unk0254;
    int unk0258;
    int unk025c;
    int unk0260;
    int unk0264;
    int unk0268;
    int unk026c;
    int unk0270;
    int unk0274;
    int unk0278;
    int unk027c;
    int unk0280;
    int unk0284;
    int unk0288;
    int unk028c;
    int unk0290;
    int unk0294;
    int unk0298;
    int unk029c;
    int unk02a0;
    int unk02a4;
    int unk02a8;
    int unk02ac;
    int unk02b0;
    int unk02b4;
    int unk02b8;
    int unk02bc;
    int unk02c0;
    int unk02c4;
    int unk02c8;
    int unk02cc;
    int unk02d0;
    int unk02d4;
    int unk02d8;
    int unk02dc;
    int unk02e0;
    int unk02e4;
    int unk02e8;
    int unk02ec;
    int unk02f0;
    int unk02f4;
    int unk02f8;
    int unk02fc;
    int unk0300;
    int unk0304;
    int unk0308;
    int unk030c;
    int unk0310;
    int unk0314;
    int unk0318;
    int unk031c;
    int unk0320;
    int unk0324;
    int unk0328;
    int unk032c;
    int unk0330;
    int unk0334;
    int unk0338;
    int unk033c;
    int unk0340;
    int unk0344;
    int unk0348;
    int unk034c;
    int unk0350;
    int unk0354;
    int unk0358;
    int unk035c;
    int unk0360;
    int unk0364;
    int unk0368;
    int unk036c;
    int unk0370;
    int unk0374;
    int unk0378;
    int unk037c;
    int unk0380;
    int unk0384;
    int unk0388;
    int unk038c;
    int unk0390;
    int unk0394;
    int unk0398;
    int unk039c;
    int unk03a0;
    int unk03a4;
    int unk03a8;
    int unk03ac;
    int unk03b0;
    int unk03b4;
    int unk03b8;
    int unk03bc;
    int unk03c0;
    int unk03c4;
    int unk03c8;
    int unk03cc;
    int unk03d0;
    int unk03d4;
    int unk03d8;
    int unk03dc;
    int unk03e0;
    int unk03e4;
    int unk03e8;
    int unk03ec;
    int unk03f0;
    int unk03f4;
    int unk03f8;
    int unk03fc;
    int unk0400;
    int unk0404;
    int unk0408;
    int unk040c;
    int unk0410;
    int unk0414;
    int unk0418;
    int unk041c;
    int unk0420;
    int unk0424;
    int unk0428;
    int unk042c;
    int unk0430;
    int unk0434;
    int unk0438;
    int unk043c;
    int unk0440;
    int unk0444;
    int unk0448;
    int unk044c;
    int unk0450;
    int unk0454;
    int unk0458;
    int unk045c;
    int unk0460;
    int unk0464;
    int unk0468;
    int unk046c;
    int unk0470;
    int unk0474;
    int unk0478;
    int unk047c;
    int unk0480;
    int unk0484;
    int unk0488;
    int unk048c;
    int unk0490;
    int unk0494;
    int unk0498;
    int unk049c;
    int unk04a0;
    int unk04a4;
    int unk04a8;
    int unk04ac;
    int unk04b0;
    int unk04b4;
    int unk04b8;
    int unk04bc;
    int unk04c0;
    int unk04c4;
    int unk04c8;
    int unk04cc;
    int unk04d0;
    int unk04d4;
    int unk04d8;
    int unk04dc;
    int unk04e0;
    int unk04e4;
    int unk04e8;
    int unk04ec;
    int unk04f0;
    int unk04f4;
    int unk04f8;
    int unk04fc;
    int unk0500;
    int unk0504;
    int unk0508;
    int unk050c;
    int unk0510;
    int unk0514;
    int unk0518;
    int unk051c;
    int unk0520;
    int unk0524;
    int unk0528;
    int unk052c;
    int unk0530;
    int unk0534;
    int unk0538;
    int unk053c;
    int unk0540;
    int unk0544;
    int unk0548;
    int unk054c;
    int unk0550;
    int unk0554;
    int unk0558;
    int unk055c;
    int unk0560;
    int unk0564;
    int unk0568;
    int unk056c;
    int unk0570;
    int unk0574;
    int unk0578;
    int unk057c;
    int unk0580;
    int unk0584;
    int unk0588;
    int unk058c;
    int unk0590;
    int unk0594;
    int unk0598;
    int unk059c;
    int unk05a0;
    int unk05a4;
    int unk05a8;
    int unk05ac;
    int unk05b0;
    int unk05b4;
    int unk05b8;
    int unk05bc;
    int unk05c0;
    int unk05c4;
    int unk05c8;
    int unk05cc;
    int unk05d0;
    int unk05d4;
    int unk05d8;
    int unk05dc;
    int unk05e0;
    int unk05e4;
    int unk05e8;
    int unk05ec;
    int unk05f0;
    int unk05f4;
    int unk05f8;
    int unk05fc;
    int unk0600;
    int unk0604;
    int unk0608;
    int unk060c;
    int unk0610;
    int unk0614;
    int unk0618;
    int unk061c;
    int unk0620;
    int unk0624;
    int unk0628;
    int unk062c;
    int unk0630;
    int unk0634;
    int unk0638;
    int unk063c;
    int unk0640;
    int unk0644;
    int unk0648;
    int unk064c;
    int unk0650;
    int unk0654;
    int unk0658;
    int unk065c;
    int unk0660;
    int unk0664;
    int unk0668;
    int unk066c;
    int unk0670;
    int unk0674;
    int unk0678;
    int unk067c;
    int unk0680;
    int unk0684;
    int unk0688;
    int unk068c;
    int unk0690;
    int unk0694;
    int unk0698;
    int unk069c;
    int unk06a0;
    int unk06a4;
    int unk06a8;
    int unk06ac;
    int unk06b0;
    int unk06b4;
    int unk06b8;
    int unk06bc;
    int unk06c0;
    int unk06c4;
    int unk06c8;
    int unk06cc;
    int unk06d0;
    int unk06d4;
    int unk06d8;
    int unk06dc;
    int unk06e0;
    int unk06e4;
    int unk06e8;
    int unk06ec;
    int unk06f0;
    int unk06f4;
    int unk06f8;
    int unk06fc;
    int unk0700;
    int unk0704;
    int unk0708;
    int unk070c;
    int unk0710;
    int unk0714;
    int unk0718;
    int unk071c;
    int unk0720;
    int unk0724;
    int unk0728;
    int unk072c;
    int unk0730;
    int unk0734;
    int unk0738;
    int unk073c;
    int unk0740;
    int unk0744;
    int unk0748;
    int unk074c;
    int unk0750;
    int unk0754;
    int unk0758;
    int unk075c;
    int unk0760;
    int unk0764;
    int unk0768;
    int unk076c;
    int unk0770;
    int unk0774;
    int unk0778;
    int unk077c;
    int unk0780;
    int unk0784;
    int unk0788;
    int unk078c;
    int unk0790;
    int unk0794;
    int unk0798;
    int unk079c;
    int unk07a0;
    int unk07a4;
    int unk07a8;
    int unk07ac;
    int unk07b0;
    int unk07b4;
    int unk07b8;
    int unk07bc;
    int unk07c0;
    int unk07c4;
    int unk07c8;
    int unk07cc;
    int unk07d0;
    int unk07d4;
    int unk07d8;
    int unk07dc;
    int unk07e0;
    int unk07e4;
    int unk07e8;
    int unk07ec;
    int unk07f0;
    int unk07f4;
    int unk07f8;
    int unk07fc;
    int unk0800;
    int unk0804;
    int unk0808;
    int unk080c;
    int unk0810;
    int unk0814;
    int unk0818;
    int unk081c;
    int unk0820;
    int unk0824;
    int unk0828;
    int unk082c;
    int unk0830;
    int unk0834;
    int unk0838;
    int unk083c;
    int unk0840;
    int unk0844;
    int unk0848;
    int unk084c;
    int unk0850;
    int unk0854;
    int unk0858;
    int unk085c;
    int unk0860;
    int unk0864;
    int unk0868;
    int unk086c;
    int unk0870;
    int unk0874;
    int unk0878;
    int unk087c;
    int unk0880;
    int unk0884;
    int unk0888;
    int unk088c;
    int unk0890;
    int unk0894;
    int unk0898;
    int unk089c;
    int unk08a0;
    int unk08a4;
    int unk08a8;
    int unk08ac;
    int unk08b0;
    int unk08b4;
    int unk08b8;
    int unk08bc;
    int unk08c0;
    int unk08c4;
    int unk08c8;
    int unk08cc;
    int unk08d0;
    int unk08d4;
    int unk08d8;
    int unk08dc;
    int unk08e0;
    int unk08e4;
    int unk08e8;
    int unk08ec;
    int unk08f0;
    int unk08f4;
    int unk08f8;
    int unk08fc;
    int unk0900;
    int unk0904;
    int unk0908;
    int unk090c;
    int unk0910;
    int unk0914;
    int unk0918;
    int unk091c;
    int unk0920;
    int unk0924;
    int unk0928;
    int unk092c;
    int unk0930;
    int unk0934;
    int unk0938;
    int unk093c;
    int unk0940;
    int unk0944;
    int unk0948;
    int unk094c;
    int unk0950;
    int unk0954;
    int unk0958;
    int unk095c;
    int unk0960;
    int unk0964;
    int unk0968;
    int unk096c;
    int unk0970;
    int unk0974;
    int unk0978;
    int unk097c;
    int unk0980;
    int unk0984;
    int unk0988;
    int unk098c;
    int unk0990;
    int unk0994;
    int unk0998;
    int unk099c;
    int unk09a0;
    int unk09a4;
    int unk09a8;
    int unk09ac;
    int unk09b0;
    int unk09b4;
    int unk09b8;
    int unk09bc;
    int unk09c0;
    int unk09c4;
    int unk09c8;
    int unk09cc;
    int unk09d0;
    int unk09d4;
    int unk09d8;
    int unk09dc;
    int unk09e0;
    int unk09e4;
    int unk09e8;
    int unk09ec;
    int unk09f0;
    int unk09f4;
    int unk09f8;
    int unk09fc;
    int unk0a00;
    int unk0a04;
    int unk0a08;
    int unk0a0c;
    int unk0a10;
    int unk0a14;
    int unk0a18;
    int unk0a1c;
    int unk0a20;
    int unk0a24;
    int unk0a28;
    int unk0a2c;
    int unk0a30;
    int unk0a34;
    int unk0a38;
    int unk0a3c;
    int unk0a40;
    int unk0a44;
    int unk0a48;
    int unk0a4c;
    int unk0a50;
    int unk0a54;
    int unk0a58;
    int unk0a5c;
    int unk0a60;
    int unk0a64;
    int unk0a68;
    int unk0a6c;
    int unk0a70;
    int unk0a74;
    int unk0a78;
    int unk0a7c;
    int unk0a80;
    int unk0a84;
    int unk0a88;
    int unk0a8c;
    int unk0a90;
    int unk0a94;
    int unk0a98;
    int unk0a9c;
    int unk0aa0;
    int unk0aa4;
    int unk0aa8;
    int unk0aac;
    int unk0ab0;
    int unk0ab4;
    int unk0ab8;
    int unk0abc;
    int unk0ac0;
    int unk0ac4;
    int unk0ac8;
    int unk0acc;
    int unk0ad0;
    int unk0ad4;
    int unk0ad8;
    int unk0adc;
    int unk0ae0;
    int unk0ae4;
    int unk0ae8;
    int unk0aec;
    int unk0af0;
    int unk0af4;
    int unk0af8;
    int unk0afc;
    int unk0b00;
    int unk0b04;
    int unk0b08;
    int unk0b0c;
    int unk0b10;
    int unk0b14;
    int unk0b18;
    int unk0b1c;
    int unk0b20;
    int unk0b24;
    int unk0b28;
    int unk0b2c;
    int unk0b30;
    int unk0b34;
    int unk0b38;
    int unk0b3c;
    int unk0b40;
    int unk0b44;
    int unk0b48;
    int unk0b4c;
    int unk0b50;
    int unk0b54;
    int unk0b58;
    int unk0b5c;
    int unk0b60;
    int unk0b64;
    int unk0b68;
    int unk0b6c;
    int unk0b70;
    int unk0b74;
    int unk0b78;
    int unk0b7c;
    int unk0b80;
    int unk0b84;
    int unk0b88;
    int unk0b8c;
    int unk0b90;
    int unk0b94;
    int unk0b98;
    int unk0b9c;
    int unk0ba0;
    int unk0ba4;
    int unk0ba8;
    int unk0bac;
    int unk0bb0;
    int unk0bb4;
    int unk0bb8;
    int unk0bbc;
    int unk0bc0;
    int unk0bc4;
    int unk0bc8;
    int unk0bcc;
    int unk0bd0;
    int unk0bd4;
    int unk0bd8;
    int unk0bdc;
    int unk0be0;
    int unk0be4;
    int unk0be8;
    int unk0bec;
    int unk0bf0;
    int unk0bf4;
    int unk0bf8;
    int unk0bfc;
    int unk0c00;
    int unk0c04;
    int unk0c08;
    int unk0c0c;
    int unk0c10;
    int unk0c14;
    int unk0c18;
    int unk0c1c;
    int unk0c20;
    int unk0c24;
    int unk0c28;
    int unk0c2c;
    int unk0c30;
    int unk0c34;
    int unk0c38;
    int unk0c3c;
    int unk0c40;
    int unk0c44;
    int unk0c48;
    int unk0c4c;
    int unk0c50;
    int unk0c54;
    int unk0c58;
    int unk0c5c;
    int unk0c60;
    int unk0c64;
    int unk0c68;
    int unk0c6c;
    int unk0c70;
    int unk0c74;
    int unk0c78;
    int unk0c7c;
    int unk0c80;
    int unk0c84;
    int unk0c88;
    int unk0c8c;
    int unk0c90;
    int unk0c94;
    int unk0c98;
    int unk0c9c;
    int unk0ca0;
    int unk0ca4;
    int unk0ca8;
    int unk0cac;
    int unk0cb0;
    int unk0cb4;
    int unk0cb8;
    int unk0cbc;
    int unk0cc0;
    int unk0cc4;
    int unk0cc8;
    int unk0ccc;
    int unk0cd0;
    int unk0cd4;
    int unk0cd8;
    int unk0cdc;
    int unk0ce0;
    int unk0ce4;
    int unk0ce8;
    int unk0cec;
    int unk0cf0;
    int unk0cf4;
    int unk0cf8;
    int unk0cfc;
    int unk0d00;
    int unk0d04;
    int unk0d08;
    int unk0d0c;
    int unk0d10;
    int unk0d14;
    int unk0d18;
    int unk0d1c;
    int unk0d20;
    int unk0d24;
    int unk0d28;
    int unk0d2c;
    int unk0d30;
    int unk0d34;
    int unk0d38;
    int unk0d3c;
    int unk0d40;
    int unk0d44;
    int unk0d48;
    int unk0d4c;
    int unk0d50;
    int unk0d54;
    int unk0d58;
    int unk0d5c;
    int unk0d60;
    int unk0d64;
    int unk0d68;
    int unk0d6c;
    int unk0d70;
    int unk0d74;
    int unk0d78;
    int unk0d7c;
    int unk0d80;
    int unk0d84;
    int unk0d88;
    int unk0d8c;
    int unk0d90;
    int unk0d94;
    int unk0d98;
    int unk0d9c;
    int unk0da0;
    int unk0da4;
    int unk0da8;
    int unk0dac;
    int unk0db0;
    int unk0db4;
    int unk0db8;
    int unk0dbc;
    int unk0dc0;
    int unk0dc4;
    int unk0dc8;
    int unk0dcc;
    int unk0dd0;
    int unk0dd4;
    int unk0dd8;
    int unk0ddc;
    int unk0de0;
    int unk0de4;
    int unk0de8;
    int unk0dec;
    int unk0df0;
    int unk0df4;
    int unk0df8;
    int unk0dfc;
    int unk0e00;
    int unk0e04;
    int unk0e08;
    int unk0e0c;
    int unk0e10;
    int unk0e14;
    int unk0e18;
    int unk0e1c;
    int unk0e20;
    int unk0e24;
    int unk0e28;
    int unk0e2c;
    int unk0e30;
    int unk0e34;
    int unk0e38;
    int unk0e3c;
    int unk0e40;
    int unk0e44;
    int unk0e48;
    int unk0e4c;
    int unk0e50;
    int unk0e54;
    int unk0e58;
    int unk0e5c;
    int unk0e60;
    int unk0e64;
    int unk0e68;
    int unk0e6c;
    int unk0e70;
    int unk0e74;
    int unk0e78;
    int unk0e7c;
    int unk0e80;
    int unk0e84;
    int unk0e88;
    int unk0e8c;
    int unk0e90;
    int unk0e94;
    int unk0e98;
    int unk0e9c;
    int unk0ea0;
    int unk0ea4;
    int unk0ea8;
    int unk0eac;
    int unk0eb0;
    int unk0eb4;
    int unk0eb8;
    int unk0ebc;
    int unk0ec0;
    int unk0ec4;
    int unk0ec8;
    int unk0ecc;
    int unk0ed0;
    int unk0ed4;
    int unk0ed8;
    int unk0edc;
    int unk0ee0;
    int unk0ee4;
    int unk0ee8;
    int unk0eec;
    int unk0ef0;
    int unk0ef4;
    int unk0ef8;
    int unk0efc;
    int unk0f00;
    int unk0f04;
    int unk0f08;
    int unk0f0c;
    int unk0f10;
    int unk0f14;
    int unk0f18;
    int unk0f1c;
    int unk0f20;
    int unk0f24;
    int unk0f28;
    int unk0f2c;
    int unk0f30;
    int unk0f34;
    int unk0f38;
    int unk0f3c;
    int unk0f40;
    int unk0f44;
    int unk0f48;
    int unk0f4c;
    int unk0f50;
    int unk0f54;
    int unk0f58;
    int unk0f5c;
    int unk0f60;
    int unk0f64;
    int unk0f68;
    int unk0f6c;
    int unk0f70;
    int unk0f74;
    int unk0f78;
    int unk0f7c;
    int unk0f80;
    int unk0f84;
    int unk0f88;
    int unk0f8c;
    int unk0f90;
    int unk0f94;
    int unk0f98;
    int unk0f9c;
    int unk0fa0;
    int unk0fa4;
    int unk0fa8;
    int unk0fac;
    int unk0fb0;
    int unk0fb4;
    int unk0fb8;
    int unk0fbc;
    int unk0fc0;
    int unk0fc4;
    int unk0fc8;
    int unk0fcc;
    int unk0fd0;
    int unk0fd4;
    int unk0fd8;
    int unk0fdc;
    int unk0fe0;
    int unk0fe4;
    int unk0fe8;
    int unk0fec;
    int unk0ff0;
    int unk0ff4;
    int unk0ff8;
    int unk0ffc;
    int unk1000;
    int unk1004;
    int unk1008;
    int unk100c;
    int unk1010;
    int unk1014;
    int unk1018;
    int unk101c;
    int unk1020;
    int unk1024;
    int unk1028;
    int unk102c;
    int unk1030;
    int unk1034;
    int unk1038;
    int unk103c;
    int unk1040;
    int unk1044;
    int unk1048;
    int unk104c;
    int unk1050;
    int unk1054;
    int unk1058;
    int unk105c;
    int unk1060;
    int unk1064;
    int unk1068;
    int unk106c;
    int unk1070;
    int unk1074;
    int unk1078;
    int unk107c;
    int unk1080;
    int unk1084;
    int unk1088;
    int unk108c;
    int unk1090;
    int unk1094;
    int unk1098;
    int unk109c;
    int unk10a0;
    int unk10a4;
    int unk10a8;
    int unk10ac;
    int unk10b0;
    int unk10b4;
    int unk10b8;
    int unk10bc;
    int unk10c0;
    int unk10c4;
    int unk10c8;
    int unk10cc;
    int unk10d0;
    int unk10d4;
    int unk10d8;
    int unk10dc;
    int unk10e0;
    int unk10e4;
    int unk10e8;
    int unk10ec;
    int unk10f0;
    int unk10f4;
    int unk10f8;
    int unk10fc;
    int unk1100;
    int unk1104;
    int unk1108;
    int unk110c;
    int unk1110;
    int unk1114;
    int unk1118;
    int unk111c;
    int unk1120;
    int unk1124;
    int unk1128;
    int unk112c;
    int unk1130;
    int unk1134;
    int unk1138;
    int unk113c;
    int unk1140;
    int unk1144;
    int unk1148;
    int unk114c;
    int unk1150;
    int unk1154;
    int unk1158;
    int unk115c;
    int unk1160;
    int unk1164;
    int unk1168;
    int unk116c;
    int unk1170;
    int unk1174;
    int unk1178;
    int unk117c;
    int unk1180;
    int unk1184;
    int unk1188;
    int unk118c;
    int unk1190;
    int unk1194;
    int unk1198;
    int unk119c;
    int unk11a0;
    int unk11a4;
    int unk11a8;
    int unk11ac;
    int unk11b0;
    int unk11b4;
    int unk11b8;
    int unk11bc;
    int unk11c0;
    int unk11c4;
    int unk11c8;
    int unk11cc;
    int unk11d0;
    int unk11d4;
    int unk11d8;
    int unk11dc;
    int unk11e0;
    int unk11e4;
    int unk11e8;
    int unk11ec;
    int unk11f0;
    int unk11f4;
    int unk11f8;
    int unk11fc;
    int unk1200;
    int unk1204;
    int unk1208;
    int unk120c;
    int unk1210;
    int unk1214;
    int unk1218;
    int unk121c;
    int unk1220;
    int unk1224;
    int unk1228;
    int unk122c;
    int unk1230;
    int unk1234;
    int unk1238;
    int unk123c;
    int unk1240;
    int unk1244;
    int unk1248;
    int unk124c;
    int unk1250;
    int unk1254;
    int unk1258;
    int unk125c;
    int unk1260;
    int unk1264;
    int unk1268;
    int unk126c;
    int unk1270;
    int unk1274;
    int unk1278;
    int unk127c;
    int unk1280;
    int unk1284;
    int unk1288;
    int unk128c;
    int unk1290;
    int unk1294;
    int unk1298;
    int unk129c;
    int unk12a0;
    int unk12a4;
    int unk12a8;
    int unk12ac;
    int unk12b0;
    int unk12b4;
    int unk12b8;
    int unk12bc;
    int unk12c0;
    int unk12c4;
    int unk12c8;
    int unk12cc;
    int unk12d0;
    int unk12d4;
    int unk12d8;
    int unk12dc;
    int unk12e0;
    int unk12e4;
    int unk12e8;
    int unk12ec;
    int unk12f0;
    int unk12f4;
    int unk12f8;
    int unk12fc;
    int unk1300;
    int unk1304;
    int unk1308;
    int unk130c;
    int unk1310;
    int unk1314;
    int unk1318;
    int unk131c;
    int unk1320;
    int unk1324;
    int unk1328;
    int unk132c;
    int unk1330;
    int unk1334;
    int unk1338;
    int unk133c;
    int unk1340;
    int unk1344;
    int unk1348;
    int unk134c;
    int unk1350;
    int unk1354;
    int unk1358;
    int unk135c;
    int unk1360;
    int unk1364;
    int unk1368;
    int unk136c;
    int unk1370;
    int unk1374;
    int unk1378;
    int unk137c;
    int unk1380;
    int unk1384;
    int unk1388;
    int unk138c;
    int unk1390;
    int unk1394;
    int unk1398;
    int unk139c;
    int unk13a0;
    int unk13a4;
    int unk13a8;
    int unk13ac;
    int unk13b0;
    int unk13b4;
    int unk13b8;
    int unk13bc;
    int unk13c0;
    int unk13c4;
    int unk13c8;
    int unk13cc;
    int unk13d0;
    int unk13d4;
    int unk13d8;
    int unk13dc;
    int unk13e0;
    int unk13e4;
    int unk13e8;
    int unk13ec;
    int unk13f0;
    int unk13f4;
    int unk13f8;
    int unk13fc;
    int unk1400;
    int unk1404;
    int unk1408;
    int unk140c;
    int unk1410;
    int unk1414;
    int unk1418;
    int unk141c;
    int unk1420;
    int unk1424;
    int unk1428;
    int unk142c;
    int unk1430;
    int unk1434;
    int unk1438;
    int unk143c;
    int unk1440;
    int unk1444;
    int unk1448;
    int unk144c;
    int unk1450;
    int unk1454;
    int unk1458;
    int unk145c;
    int unk1460;
    int unk1464;
    int unk1468;
    int unk146c;
    int unk1470;
    int unk1474;
    int unk1478;
    int unk147c;
    int unk1480;
    int unk1484;
    int unk1488;
    int unk148c;
    int unk1490;
    int unk1494;
    int unk1498;
    int unk149c;
    int unk14a0;
    int unk14a4;
    int unk14a8;
    int unk14ac;
    int unk14b0;
    int unk14b4;
    int unk14b8;
    int unk14bc;
    int unk14c0;
    int unk14c4;
    int unk14c8;
    int unk14cc;
    int unk14d0;
    int unk14d4;
    int unk14d8;
    int unk14dc;
    int unk14e0;
    int unk14e4;
    int unk14e8;
    int unk14ec;
    int unk14f0;
    int unk14f4;
    int unk14f8;
    int unk14fc;
    int unk1500;
    int unk1504;
    int unk1508;
    int unk150c;
    int unk1510;
    int unk1514;
    int unk1518;
    int unk151c;
    int unk1520;
    int unk1524;
    int unk1528;
    int unk152c;
    int unk1530;
    int unk1534;
    int unk1538;
    int unk153c;
    int unk1540;
    int unk1544;
    int unk1548;
    int unk154c;
    int unk1550;
    int unk1554;
    int unk1558;
    int unk155c;
    int unk1560;
    int unk1564;
    int unk1568;
    int unk156c;
    int unk1570;
    int unk1574;
    int unk1578;
    int unk157c;
    int unk1580;
    int unk1584;
    int unk1588;
    int unk158c;
    int unk1590;
    int unk1594;
    int unk1598;
    int unk159c;
    int unk15a0;
    int unk15a4;
    int unk15a8;
    int unk15ac;
    int unk15b0;
    int unk15b4;
    int unk15b8;
    int unk15bc;
    int unk15c0;
    int unk15c4;
    int unk15c8;
    int unk15cc;
    int unk15d0;
    int unk15d4;
    int unk15d8;
    int unk15dc;
    int unk15e0;
    int unk15e4;
    int unk15e8;
    int unk15ec;
    int unk15f0;
    int unk15f4;
    int unk15f8;
    int unk15fc;
    int unk1600;
    int unk1604;
    int unk1608;
    int unk160c;
    int unk1610;
    int unk1614;
    int unk1618;
    int unk161c;
    int unk1620;
    int unk1624;
    int unk1628;
    int unk162c;
    int unk1630;
    int unk1634;
    int unk1638;
    int unk163c;
    int unk1640;
    int unk1644;
    int unk1648;
    int unk164c;
    int unk1650;
    int unk1654;
    int unk1658;
    int unk165c;
    int unk1660;
    int unk1664;
    int unk1668;
    int unk166c;
    int unk1670;
    int unk1674;
    int unk1678;
    int unk167c;
    int unk1680;
    int unk1684;
    int unk1688;
    int unk168c;
    int unk1690;
    int unk1694;
    int unk1698;
    int unk169c;
    int unk16a0;
    int unk16a4;
    int unk16a8;
    int unk16ac;
    int unk16b0;
    int unk16b4;
    int unk16b8;
    int unk16bc;
    int unk16c0;
    int unk16c4;
    int unk16c8;
    int unk16cc;
    int unk16d0;
    int unk16d4;
    int unk16d8;
    int unk16dc;
    int unk16e0;
    int unk16e4;
    int unk16e8;
    int unk16ec;
    int unk16f0;
    int unk16f4;
    int unk16f8;
    int unk16fc;
    int unk1700;
    int unk1704;
    int unk1708;
    int unk170c;
    int unk1710;
    int unk1714;
    int unk1718;
    int unk171c;
    int unk1720;
    int unk1724;
    int unk1728;
    int unk172c;
    int unk1730;
    int unk1734;
    int unk1738;
    int unk173c;
    int unk1740;
    int unk1744;
    int unk1748;
    int unk174c;
    int unk1750;
    int unk1754;
    int unk1758;
    int unk175c;
    int unk1760;
    int unk1764;
    int unk1768;
    int unk176c;
    int unk1770;
    int unk1774;
    int unk1778;
    int unk177c;
    int unk1780;
    int unk1784;
    int unk1788;
    int unk178c;
    int unk1790;
    int unk1794;
    int unk1798;
    int unk179c;
    int unk17a0;
    int unk17a4;
    int unk17a8;
    int unk17ac;
    int unk17b0;
    int unk17b4;
    int unk17b8;
    int unk17bc;
    int unk17c0;
    int unk17c4;
    int unk17c8;
    int unk17cc;
    int unk17d0;
    int unk17d4;
    int unk17d8;
    int unk17dc;
    int unk17e0;
    int unk17e4;
    int unk17e8;
    int unk17ec;
    int unk17f0;
    int unk17f4;
    int unk17f8;
    int unk17fc;
    int unk1800;
    int unk1804;
    int unk1808;
    int unk180c;
    int unk1810;
    int unk1814;
    int unk1818;
    int unk181c;
    int unk1820;
    int unk1824;
    int unk1828;
    int unk182c;
    int unk1830;
    int unk1834;
    int unk1838;
    int unk183c;
    int unk1840;
    int unk1844;
    int unk1848;
    int unk184c;
    int unk1850;
    int unk1854;
    int unk1858;
    int unk185c;
    int unk1860;
    int unk1864;
    int unk1868;
    int unk186c;
    int unk1870;
    int unk1874;
    int unk1878;
    int unk187c;
    int unk1880;
    int unk1884;
    int unk1888;
    int unk188c;
    int unk1890;
    int unk1894;
    int unk1898;
    int unk189c;
    int unk18a0;
    int unk18a4;
    int unk18a8;
    int unk18ac;
    int unk18b0;
    int unk18b4;
    int unk18b8;
    int unk18bc;
    int unk18c0;
    int unk18c4;
    int unk18c8;
    int unk18cc;
    int unk18d0;
    int unk18d4;
    int unk18d8;
    int unk18dc;
    int unk18e0;
    int unk18e4;
    int unk18e8;
    int unk18ec;
    int unk18f0;
    int unk18f4;
    int unk18f8;
    int unk18fc;
    int unk1900;
    int unk1904;
    int unk1908;
    int unk190c;
    int unk1910;
    int unk1914;
    int unk1918;
    int unk191c;
    int unk1920;
    int unk1924;
    int unk1928;
    int unk192c;
    int unk1930;
    int unk1934;
    int unk1938;
    int unk193c;
    int unk1940;
    int unk1944;
    int unk1948;
    int unk194c;
    int unk1950;
    int unk1954;
    int unk1958;
    int unk195c;
    int unk1960;
    int unk1964;
    int unk1968;
    int unk196c;
    int unk1970;
    int unk1974;
    int unk1978;
    int unk197c;
    int unk1980;
    int unk1984;
    int unk1988;
    int unk198c;
    int unk1990;
    int unk1994;
    int unk1998;
    int unk199c;
    int unk19a0;
    int unk19a4;
    int unk19a8;
    int unk19ac;
    int unk19b0;
    int unk19b4;
    int unk19b8;
    int unk19bc;
    int unk19c0;
    int unk19c4;
    int unk19c8;
    int unk19cc;
    int unk19d0;
    int unk19d4;
    int unk19d8;
    int unk19dc;
    int unk19e0;
    int unk19e4;
    int unk19e8;
    int unk19ec;
    int unk19f0;
    int unk19f4;
    int unk19f8;
    int unk19fc;
    int unk1a00;
    int unk1a04;
    int unk1a08;
    int unk1a0c;
    int unk1a10;
    int unk1a14;
    int unk1a18;
    int unk1a1c;
    int unk1a20;
    int unk1a24;
    int unk1a28;
    int unk1a2c;
    int unk1a30;
    int unk1a34;
    int unk1a38;
    int unk1a3c;
    int unk1a40;
    int unk1a44;
    int unk1a48;
    int unk1a4c;
    int unk1a50;
    int unk1a54;
    int unk1a58;
    int unk1a5c;
    int unk1a60;
    int unk1a64;
    int unk1a68;
    int unk1a6c;
    int unk1a70;
    int unk1a74;
    int unk1a78;
    int unk1a7c;
    int unk1a80;
    int unk1a84;
    int unk1a88;
    int unk1a8c;
    int unk1a90;
    int unk1a94;
    int unk1a98;
    int unk1a9c;
    int unk1aa0;
    int unk1aa4;
    int unk1aa8;
    int unk1aac;
    int unk1ab0;
    int unk1ab4;
    int unk1ab8;
    int unk1abc;
    int unk1ac0;
    int unk1ac4;
    int unk1ac8;
    int unk1acc;
    int unk1ad0;
    int unk1ad4;
    int unk1ad8;
    int unk1adc;
    int unk1ae0;
    int unk1ae4;
    int unk1ae8;
    int unk1aec;
    int unk1af0;
    int unk1af4;
    int unk1af8;
    int unk1afc;
    int unk1b00;
    int unk1b04;
    int unk1b08;
    int unk1b0c;
    int unk1b10;
    int unk1b14;
    int unk1b18;
    int unk1b1c;
    int unk1b20;
    int unk1b24;
    int unk1b28;
    int unk1b2c;
    int unk1b30;
    int unk1b34;
    int unk1b38;
    int unk1b3c;
    int unk1b40;
    int unk1b44;
    int unk1b48;
    int unk1b4c;
    int unk1b50;
    int unk1b54;
    int unk1b58;
    int unk1b5c;
    int unk1b60;
    int unk1b64;
    int unk1b68;
    int unk1b6c;
    int unk1b70;
    int unk1b74;
    int unk1b78;
    int unk1b7c;
    int unk1b80;
    int unk1b84;
    int unk1b88;
    int unk1b8c;
    int unk1b90;
    int unk1b94;
    int unk1b98;
    int unk1b9c;
    int unk1ba0;
    int unk1ba4;
    int unk1ba8;
    int unk1bac;
    int unk1bb0;
    int unk1bb4;
    int unk1bb8;
    int unk1bbc;
    int unk1bc0;
    int unk1bc4;
    int unk1bc8;
    int unk1bcc;
    int unk1bd0;
    int unk1bd4;
    int unk1bd8;
    int unk1bdc;
    int unk1be0;
    int unk1be4;
    int unk1be8;
    int unk1bec;
    int unk1bf0;
    int unk1bf4;
    int unk1bf8;
    int unk1bfc;
    int unk1c00;
    int unk1c04;
    int unk1c08;
    int unk1c0c;
    int unk1c10;
    int unk1c14;
    int unk1c18;
    int unk1c1c;
    int unk1c20;
    int unk1c24;
    int unk1c28;
    int unk1c2c;
    int unk1c30;
    int unk1c34;
    int unk1c38;
    int unk1c3c;
    int unk1c40;
    int unk1c44;
    int unk1c48;
    int unk1c4c;
    int unk1c50;
    int unk1c54;
    int unk1c58;
    int unk1c5c;
    int unk1c60;
    int unk1c64;
    int unk1c68;
    int unk1c6c;
    int unk1c70;
    int unk1c74;
    int unk1c78;
    int unk1c7c;
    int unk1c80;
    int unk1c84;
    int unk1c88;
    int unk1c8c;
    int unk1c90;
    int unk1c94;
    int unk1c98;
    int unk1c9c;
    int unk1ca0;
    int unk1ca4;
    int unk1ca8;
    int unk1cac;
    int unk1cb0;
    int unk1cb4;
    int unk1cb8;
    int unk1cbc;
    int unk1cc0;
    int unk1cc4;
    int unk1cc8;
    int unk1ccc;
    int unk1cd0;
    int unk1cd4;
    int unk1cd8;
    int unk1cdc;
    int unk1ce0;
    int unk1ce4;
    int unk1ce8;
    int unk1cec;
    int unk1cf0;
    int unk1cf4;
    int unk1cf8;
    int unk1cfc;
    int unk1d00;
    int unk1d04;
    int unk1d08;
    int unk1d0c;
    int unk1d10;
    int unk1d14;
    int unk1d18;
    int unk1d1c;
    int unk1d20;
    int unk1d24;
    int unk1d28;
    int unk1d2c;
    int unk1d30;
    int unk1d34;
    int unk1d38;
    int unk1d3c;
    int unk1d40;
    int unk1d44;
    int unk1d48;
    int unk1d4c;
    int unk1d50;
    int unk1d54;
    int unk1d58;
    int unk1d5c;
    int unk1d60;
    int unk1d64;
    int unk1d68;
    int unk1d6c;
    int unk1d70;
    int unk1d74;
    int unk1d78;
    int unk1d7c;
    int unk1d80;
    int unk1d84;
    int unk1d88;
    int unk1d8c;
    int unk1d90;
    int unk1d94;
    int unk1d98;
    int unk1d9c;
    int unk1da0;
    int unk1da4;
    int unk1da8;
    int unk1dac;
    int unk1db0;
    int unk1db4;
    int unk1db8;
    int unk1dbc;
    int unk1dc0;
    int unk1dc4;
    int unk1dc8;
    int unk1dcc;
    int unk1dd0;
    int unk1dd4;
    int unk1dd8;
    int unk1ddc;
    int unk1de0;
    int unk1de4;
    int unk1de8;
    int unk1dec;
    int unk1df0;
    int unk1df4;
    int unk1df8;
    int unk1dfc;
    int unk1e00;
    int unk1e04;
    int unk1e08;
    int unk1e0c;
    int unk1e10;
    int unk1e14;
    int unk1e18;
    int unk1e1c;
    int unk1e20;
    int unk1e24;
    int unk1e28;
    int unk1e2c;
    int unk1e30;
    int unk1e34;
    int unk1e38;
    int unk1e3c;
    int unk1e40;
    int unk1e44;
    int unk1e48;
    int unk1e4c;
    int unk1e50;
    int unk1e54;
    int unk1e58;
    int unk1e5c;
    int unk1e60;
    int unk1e64;
    int unk1e68;
    int unk1e6c;
    int unk1e70;
    int unk1e74;
    int unk1e78;
    int unk1e7c;
    int unk1e80;
    int unk1e84;
    int unk1e88;
    int unk1e8c;
    int unk1e90;
    int unk1e94;
    int unk1e98;
    int unk1e9c;
    int unk1ea0;
    int unk1ea4;
    int unk1ea8;
    int unk1eac;
    int unk1eb0;
    int unk1eb4;
    int unk1eb8;
    int unk1ebc;
    int unk1ec0;
    int unk1ec4;
    int unk1ec8;
    int unk1ecc;
    int unk1ed0;
    int unk1ed4;
    int unk1ed8;
    int unk1edc;
    int unk1ee0;
    int unk1ee4;
    int unk1ee8;
    int unk1eec;
    int unk1ef0;
    int unk1ef4;
    int unk1ef8;
    int unk1efc;
    int unk1f00;
    int unk1f04;
    int unk1f08;
    int unk1f0c;
    int unk1f10;
    int unk1f14;
    int unk1f18;
    int unk1f1c;
    int unk1f20;
    int unk1f24;
    int unk1f28;
    int unk1f2c;
    int unk1f30;
    int unk1f34;
    int unk1f38;
    int unk1f3c;
    int unk1f40;
    int unk1f44;
    int unk1f48;
    int unk1f4c;
    int unk1f50;
    int unk1f54;
    int unk1f58;
    int unk1f5c;
    int unk1f60;
    int unk1f64;
    int unk1f68;
    int unk1f6c;
    int unk1f70;
    int unk1f74;
    int unk1f78;
    int unk1f7c;
    int unk1f80;
    int unk1f84;
    int unk1f88;
    int unk1f8c;
    int unk1f90;
    int unk1f94;
    int unk1f98;
    int unk1f9c;
    int unk1fa0;
    int unk1fa4;
    int unk1fa8;
    int unk1fac;
    int unk1fb0;
    int unk1fb4;
    int unk1fb8;
    int unk1fbc;
    int unk1fc0;
    int unk1fc4;
    int unk1fc8;
    int unk1fcc;
    int unk1fd0;
    int unk1fd4;
    int unk1fd8;
    int unk1fdc;
    int unk1fe0;
    int unk1fe4;
    int unk1fe8;
    int unk1fec;
    int unk1ff0;
    int unk1ff4;
    int unk1ff8;
    int unk1ffc;
    int unk2000;
    int unk2004;
    int unk2008;
    int unk200c;
    int unk2010;
    int unk2014;
    int unk2018;
    int unk201c;
    int unk2020;
    int unk2024;
    int unk2028;
    int unk202c;
    int unk2030;
    int unk2034;
    int unk2038;
    int unk203c;
    int unk2040;
    int unk2044;
    int unk2048;
    int unk204c;
    int unk2050;
    int unk2054;
    World* world;
    Location location;
    NiPointer<PathingLOSMap> entry;
    bool oldValid;
    Location old;
    unsigned char mode;
    int state;
    bool NavMeshSearchLOS_BuildNodePath(World*, const Location*, int, int);
    bool FUN_006a7d60(int, int, int);
    int GetKeyForNode_006a94f0(NavMesh*, unsigned short, Location*, float);
    void FUN_006a7c90(int);
};
// @fnv 0x006aa780
// src: COMMUNITY 0x006aa780
// pdb: NavMeshSearchLOS::BuildNodePath | NavMeshSearchLOS.obj | retail, upstream name already matches, high
// pdb params: apRequest, aStartNode, apReturnNodeArray, apReturnLinkArray
// pdb locals: startPoint, goalLoc, spgoalNodeMesh, fheuristic, center, usgoalNodeTri, goalNodeCenter
bool FUN_006aa780_Class::NavMeshSearchLOS_BuildNodePath(World* apRequest, const Location* aStartNode, int apReturnNodeArray, int apReturnLinkArray)
{
    unsigned short x8;
    world = apRequest;
    location = *aStartNode;
    if (!apRequest->hkpAabbPhantom_getAabb()->Modelloader_GetReferencedThis())
        return false;
    entry = new PathingLOSMap(apRequest->hkpAabbPhantom_getAabb()->Modelloader_GetReferencedThis()->GetLocationAndReturn(),
                              apRequest->hkpAabbPhantom_getAabb()->Modelloader_GetReferencedThis()->GetFieldAtOffset44());
    apRequest->hkpAabbPhantom_getAabb()->Modelloader_GetReferencedThis()->UpdateNavMeshes(&entry);
    state = 0;
    Position v5;
    apRequest->GetOffsetC(&v5)->FUN_005c3420();
    location.mesh = aStartNode->mesh;
    location.triangle = aStartNode->triangle;
    NiPoint3 y = location.mesh->FUN_00558220(location.triangle);
    location.point.x = y.x;
    location.point.y = y.y;
    location.point.z = y.z;
    float t2;
    if (oldValid)
        t2 = (location.FastNavMeshTriLocation_GetLocation() - old.FastNavMeshTriLocation_GetLocation()).NiPoint3_XYLength();
    else
        t2 = 0.0f;
    FUN_006a7c90(GetKeyForNode_006a94f0(location.mesh, location.triangle, &location, t2));
    NavMeshPtr uA;
    oldValid = false;
    PathingLocation z(static_cast<BGSWorldLocation*>(world->NiAVObject_GetRotate_006a9540()));
    if (z.FUN_006dd6f0(0))
    {
        if (z.FUN_006dd640(&uA, &x8))
        {
            oldValid = true;
            old.mesh = uA.Modelloader_GetReferencedThis();
            old.triangle = x8;
            NiPoint3 s4 = old.mesh->FUN_00558220(old.triangle);
            old.point.x = s4.x;
            old.point.y = s4.y;
            old.point.z = s4.z;
        }
    }
    mode = MinInt(entry->flag39 + 1, -1);
    if (!FUN_006a7d60(apReturnNodeArray, apReturnLinkArray, 0))
        return false;
    else
        return true;
}
}  // namespace fnv_006aa780
