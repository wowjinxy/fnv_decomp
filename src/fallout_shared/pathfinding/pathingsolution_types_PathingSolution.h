// Names of nested/template specializations use the canonical generator identifier mapping.
#include "../../../include/PathingGraphNode.h"
#include "../../../include/PathingInfoEntry.h"
#include "../../../include/PathingInfoParams.h"
#include "../../../include/PathingPath.h"
#ifndef FNV_PATHINGSOLUTION_H
#define FNV_PATHINGSOLUTION_H

#include "layout_support.h"
#include "NiPoint3.h"
#include "PathingLocation.h"
#include "TESObjectREFR.h"
#include "layout_support.h"
class SineCosine;
class CircularArc;
class CompactNavMeshEdgeReference;
class NavMesh;
class NavMeshInfoSearchNode;
class NavMeshTrianglePathEntry;
class ParentSpaceNode;
class PathSmootherPOVDebugArcRecord;
class PathSmootherPOVDebugTests;
class PathSmootherPOVDebugSphereTest;
class PathSmootherPOVDebugRay;
class PathingInfoEntry;
class PathingInfoParams;
class PathingGraphNode;
class BGSLoadFormBuffer;
class Sphere;
class TeleportLink;
class PathingPath;
class PacketNodeRecord;
class PathingPoint
{
  public:
    float GetDistance();
};
class PathingDoorRef
{
  public:
    PathingDoorRef* GetLocation();
    PathingPoint* GetDoorPathingPoint();
};
#include "../../../include/PATHING_INFO_TYPE.h"
#include "../../../include/PATHING_MESSAGE_ID.h"
#include "../../../include/PATHING_PARAMETER_ID.h"
enum PathSmootherPOVDebugRayTest__Result
{
    PathSmootherPOVDebugRayTest__Result_RESULT_PASS = 0,
    PathSmootherPOVDebugRayTest__Result_RESULT_FAIL = 1,
    PathSmootherPOVDebugRayTest__Result_RESULT_INFINITE_LOOP = 2
};
#include "../../../include/ANGLE_DIRECTION.h"
enum PathSmootherPOVDebugArcTest__Result
{
    PathSmootherPOVDebugArcTest__Result_RESULT_PASS = 0,
    PathSmootherPOVDebugArcTest__Result_RESULT_FAIL = 1,
    PathSmootherPOVDebugArcTest__Result_RESULT_INFINITE_LOOP = 2
};
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
// pdb: structure ParentSpaceNode, size 0xc, 3 members
class ParentSpaceNode
{
  public:
    bool m_bIsWorldspace;  // +0x0, 1 bytes
    unsigned char layoutPadding1[3];
    TESWorldSpace* m_pContainingWorldspace;  // +0x4, 4 bytes
    TESObjectCELL* m_pReferenceCell;         // +0x8, 4 bytes
};
#pragma pack(pop)
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 75
FNV_STATIC_ASSERT(sizeof(ParentSpaceNode) == 12);
#endif
#line 76
FNV_STATIC_ASSERT(offsetof(ParentSpaceNode, m_bIsWorldspace) == 0);
FNV_STATIC_ASSERT(offsetof(ParentSpaceNode, m_pContainingWorldspace) == 4);
FNV_STATIC_ASSERT(offsetof(ParentSpaceNode, m_pReferenceCell) == 8);
#pragma pack(push, 4)
// pdb: structure TeleportLink, size 0x10, 2 members
class TeleportLink
{
  public:
    TESObjectREFR* pPathNodeDoor;             // +0x0, 4 bytes
    NiPoint3 m_kDestinationPosition;  // +0x4, 12 bytes
    // void __cdecl TeleportLink::*()
};
#pragma pack(pop)
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 89
FNV_STATIC_ASSERT(sizeof(TeleportLink) == 16);
#endif
#line 90
FNV_STATIC_ASSERT(offsetof(TeleportLink, pPathNodeDoor) == 0);
FNV_STATIC_ASSERT(offsetof(TeleportLink, m_kDestinationPosition) == 4);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
class NavMeshInfoSearchNode
{
  public:
    const NavMeshInfo* pInfo;  // +0x0, 4 bytes
    float m_fPathingCostCur;               // +0x4, 4 bytes
    float m_fCost;             // +0x8, 4 bytes
};
#pragma pack(pop)
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 103
FNV_STATIC_ASSERT(sizeof(NavMeshInfoSearchNode) == 12);
#endif
#line 104
FNV_STATIC_ASSERT(offsetof(NavMeshInfoSearchNode, pInfo) == 0);
FNV_STATIC_ASSERT(offsetof(NavMeshInfoSearchNode, m_fPathingCostCur) == 4);
FNV_STATIC_ASSERT(offsetof(NavMeshInfoSearchNode, m_fCost) == 8);
#pragma pack(push, 4)
class CompactNavMeshEdgeReference
{
  public:
    NavMesh* m_pLocationNavMesh;    // +0x0, 4 bytes
    unsigned short m_usTriangleID;  // +0x4, 2 bytes
    unsigned char layoutPadding6[2];
    // CompactNavMeshEdgeReference
    // CompactNavMeshEdgeReference& __cdecl CompactNavMeshEdgeReference::*(const CompactNavMeshEdgeReference&)
    // bool __cdecl CompactNavMeshEdgeReference::*(const CompactNavMeshEdgeReference&)
    // bool __cdecl CompactNavMeshEdgeReference::*(const CompactNavMeshEdgeReference&)
    // unsigned __int64 __cdecl CompactNavMeshEdgeReference::*()
    // void __cdecl CompactNavMeshEdgeReference::*(char*, unsigned int)
};
#pragma pack(pop)
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 122
FNV_STATIC_ASSERT(sizeof(CompactNavMeshEdgeReference) == 8);
#endif
#line 123
FNV_STATIC_ASSERT(offsetof(CompactNavMeshEdgeReference, m_pLocationNavMesh) == 0);
FNV_STATIC_ASSERT(offsetof(CompactNavMeshEdgeReference, m_usTriangleID) == 4);
#pragma pack(push, 4)
class NavMeshTrianglePathEntry
{
  public:
    CompactNavMeshEdgeReference Triangle;  // +0x0, 8 bytes
    float m_fPathingCostCur;                           // +0x8, 4 bytes
    float m_fCost;                         // +0xC, 4 bytes
    float NavMeshTrianglePathCostData;     // +0x10, 4 bytes
    int NavMeshPathCostData;               // +0x14, 4 bytes
    // NavMeshTrianglePathEntry
    // NavMeshTrianglePathEntry& __cdecl NavMeshTrianglePathEntry::*(const NavMeshTrianglePathEntry&)
};
#pragma pack(pop)
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 138
FNV_STATIC_ASSERT(sizeof(NavMeshTrianglePathEntry) == 24);
#endif
#line 139
FNV_STATIC_ASSERT(offsetof(NavMeshTrianglePathEntry, Triangle) == 0);
FNV_STATIC_ASSERT(offsetof(NavMeshTrianglePathEntry, m_fPathingCostCur) == 8);
FNV_STATIC_ASSERT(offsetof(NavMeshTrianglePathEntry, m_fCost) == 12);
FNV_STATIC_ASSERT(offsetof(NavMeshTrianglePathEntry, NavMeshTrianglePathCostData) == 16);
FNV_STATIC_ASSERT(offsetof(NavMeshTrianglePathEntry, NavMeshPathCostData) == 20);
#pragma pack(push, 4)
class PathSmootherPOVDebugSphereTest
{
  public:
    NiPoint3 Center;            // +0x0, 12 bytes
    float fRadius;              // +0xC, 4 bytes
    unsigned short m_usResult;  // +0x10, 2 bytes
    unsigned char layoutPadding12[2];
    // void __cdecl PathSmootherPOVDebugSphereTest::*()
};
#pragma pack(pop)
FNV_STATIC_ASSERT(sizeof(PathSmootherPOVDebugSphereTest) == 20);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugSphereTest, Center) == 0);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugSphereTest, fRadius) == 12);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugSphereTest, m_usResult) == 16);
#pragma pack(push, 4)
class PathSmootherPOVDebugRay
{
  public:
    NiPoint3 Start;                                 // +0x0, 12 bytes
    NiPoint3 End;                                   // +0xC, 12 bytes
    PathSmootherPOVDebugRayTest__Result m_kResult;  // +0x18, 4 bytes
    float m_fPathingCostCur;                                    // +0x1C, 4 bytes
    // void __cdecl PathSmootherPOVDebugRay::*()
};
#pragma pack(pop)
FNV_STATIC_ASSERT(sizeof(PathSmootherPOVDebugRay) == 32);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugRay, Start) == 0);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugRay, End) == 12);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugRay, m_kResult) == 24);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugRay, m_fPathingCostCur) == 28);
#pragma pack(push, 4)
class SineCosine
{
  public:
    float fCos;  // +0x0, 4 bytes
    float fSin;  // +0x4, 4 bytes
    // SineCosine
    // SineCosine& __cdecl SineCosine::*(const SineCosine&)
    // SineCosine __cdecl SineCosine::*(const SineCosine&)
    // SineCosine __cdecl SineCosine::*(const SineCosine&)
    // SineCosine& __cdecl SineCosine::*(const SineCosine&)
    // SineCosine& __cdecl SineCosine::*(const SineCosine&)
    // bool __cdecl SineCosine::*()
    // void __cdecl SineCosine::*(float)
    // float __cdecl SineCosine::*()
    // NiPoint2 __cdecl SineCosine::*(float)
    // NiPoint3 __cdecl SineCosine::*(float)
    // bool __cdecl SineCosine::*(const SineCosine&, const SineCosine&, float)
    // ANGLE_DIRECTION __cdecl SineCosine::*(const SineCosine&, const SineCosine&)
    // int __cdecl SineCosine::*()
    // bool __cdecl SineCosine::*(const SineCosine&)
    // bool __cdecl SineCosine::*(const SineCosine&)
    // bool __cdecl SineCosine::*(const SineCosine&)
    // bool __cdecl SineCosine::*(const SineCosine&)
};
#pragma pack(pop)
FNV_STATIC_ASSERT(sizeof(SineCosine) == 8);
FNV_STATIC_ASSERT(offsetof(SineCosine, fCos) == 0);
FNV_STATIC_ASSERT(offsetof(SineCosine, fSin) == 4);
#pragma pack(push, 4)
class CircularArc
{
  public:
    SineCosine Start;     // +0x0, 8 bytes
    SineCosine End;       // +0x8, 8 bytes
    ANGLE_DIRECTION Dir;  // +0x10, 4 bytes
    // CircularArc
    // bool __cdecl CircularArc::*()
    // bool __cdecl CircularArc::*(const SineCosine&)
    // float __cdecl CircularArc::*(float)
    // CircularArc& __cdecl CircularArc::*(const CircularArc&)
};
#pragma pack(pop)
FNV_STATIC_ASSERT(sizeof(CircularArc) == 20);
FNV_STATIC_ASSERT(offsetof(CircularArc, Start) == 0);
FNV_STATIC_ASSERT(offsetof(CircularArc, End) == 8);
FNV_STATIC_ASSERT(offsetof(CircularArc, Dir) == 16);
#pragma pack(push, 4)
// pdb: structure Sphere, size 0x10, 2 members
class Sphere
{
  public:
    NiPoint3 Center;  // +0x0, 12 bytes
    float fRadius;    // +0xC, 4 bytes
    // Sphere
    // Sphere& __cdecl Sphere::*(const Sphere&)
    // void __cdecl Sphere::*(const NiPoint3&)
};
#pragma pack(pop)
FNV_STATIC_ASSERT(sizeof(Sphere) == 16);
FNV_STATIC_ASSERT(offsetof(Sphere, Center) == 0);
FNV_STATIC_ASSERT(offsetof(Sphere, fRadius) == 12);
#pragma pack(push, 4)
class PathSmootherPOVDebugArcRecord
{
  public:
    CircularArc Arc;                                // +0x0, 20 bytes
    Sphere m_kTestSphere;                           // +0x14, 16 bytes
    PathSmootherPOVDebugArcTest__Result m_kResult;  // +0x24, 4 bytes
    // PathSmootherPOVDebugArcRecord
    // PathSmootherPOVDebugArcRecord& __cdecl PathSmootherPOVDebugArcRecord::*(const PathSmootherPOVDebugArcRecord&)
};
#pragma pack(pop)
FNV_STATIC_ASSERT(sizeof(PathSmootherPOVDebugArcRecord) == 40);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugArcRecord, Arc) == 0);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugArcRecord, m_kTestSphere) == 20);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugArcRecord, m_kResult) == 36);
#pragma pack(push, 4)
class PathSmootherPOVDebugTests
{
  public:
    BSSimpleArray<PathSmootherPOVDebugSphereTest, 1024> POVPointerArray;  // +0x0, 16 bytes
    BSSimpleArray<PathSmootherPOVDebugRay, 1024> Rays;                    // +0x10, 16 bytes
    BSSimpleArray<PathSmootherPOVDebugArcRecord, 1024> m_kThirdArray;     // +0x20, 16 bytes
    // void __cdecl PathSmootherPOVDebugTests::*(PathSmootherPOVDebugTests*)
    // PathSmootherPOVDebugTests
    // void __cdecl PathSmootherPOVDebugTests::*()
    // PathSmootherPOVDebugTests& __cdecl PathSmootherPOVDebugTests::*(const PathSmootherPOVDebugTests&)
    // void* __cdecl PathSmootherPOVDebugTests::*(unsigned int)
};
#pragma pack(pop)
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 266
FNV_STATIC_ASSERT(sizeof(PathSmootherPOVDebugTests) == 48);
#endif
#line 267
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugTests, POVPointerArray) == 0);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugTests, Rays) == 16);
FNV_STATIC_ASSERT(offsetof(PathSmootherPOVDebugTests, m_kThirdArray) == 32);
#pragma pack(push, 4)
class PacketNodeRecord
{
  public:
    unsigned int iFlags;       // +0x0, 4 bytes
    PathingLocation Location;  // +0x4, 40 bytes
    TESObjectREFR* m_pDoorRef;   // +0x2C, 4 bytes
    void LoadGame(BGSLoadFormBuffer*);
    bool IsDoor();
    class PathingDoorRef* GetPosition(NiPoint3&);
    class PathingDoorRef* GetPosition(NiPoint3&, NiPoint3&, class PathingDoorRef*);
    // PacketNodeRecord
    // void __cdecl PacketNodeRecord::*()
    // PacketNodeRecord* __cdecl PacketNodeRecord::*()
    // void __cdecl PacketNodeRecord::*(NiPointer<NiNode>&)
    // GetLocation
    // void __cdecl PacketNodeRecord::*(PathingLocation&)
    // void __cdecl PacketNodeRecord::*()
    // TESObjectREFR* __cdecl PacketNodeRecord::*()
    // bool __cdecl PacketNodeRecord::*()
    // bool __cdecl PacketNodeRecord::*()
    // bool __cdecl PacketNodeRecord::*()
    // void __cdecl PacketNodeRecord::*(IDebugText*)
    // void __cdecl PacketNodeRecord::*(BGSSaveFormBuffer*)
    // void __cdecl PacketNodeRecord::*(BGSLoadFormBuffer*)
    // PacketNodeRecord& __cdecl PacketNodeRecord::*(const PacketNodeRecord&)
    // void* __cdecl PacketNodeRecord::*(unsigned int)
};
#pragma pack(pop)
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 299
FNV_STATIC_ASSERT(sizeof(PacketNodeRecord) == 48);
#endif
#line 300
FNV_STATIC_ASSERT(offsetof(PacketNodeRecord, iFlags) == 0);
FNV_STATIC_ASSERT(offsetof(PacketNodeRecord, Location) == 4);
FNV_STATIC_ASSERT(offsetof(PacketNodeRecord, m_pDoorRef) == 44);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#endif
