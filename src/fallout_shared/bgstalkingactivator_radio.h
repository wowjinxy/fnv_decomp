#include "../../include/Pathing.h"
// fallout_shared/bgstalkingactivator_radio.h: declares NiPoint3, TESObjectREFR, ParentSpaceNode, TeleportLink, PathingPath and more
#ifndef FNV_BGSTALKINGACTIVATOR_RADIO_H
#define FNV_BGSTALKINGACTIVATOR_RADIO_H

#include "bgstalkingactivator.h"
#include <float.h>
#include "../../include/PathingPath.h"
#include "../../include/BSSimpleArray.h"
class TESWorldSpace;
class TESObjectCELL;
class NavMeshInfo;
class PathingActorData;
#include "../../include/NiPoint3.h"
#include "../../include/RADIO_RANGE_TYPE.h"
#include "../../include/TESObjectREFR.h"
// pdb: structure ParentSpaceNode, size 0xc, 3 members
class ParentSpaceNode
{
  public:
    bool m_bIsWorldspace;
    TESWorldSpace* m_pContainingWorldspace;
    TESObjectCELL* m_pReferenceCell;
};
// pdb: structure TeleportLink, size 0x10, 2 members
class TeleportLink
{
  public:
    TESObjectREFR* pPathNodeDoor;
    NiPoint3 m_kDestinationPosition;
};
#include "../../include/PathingLocation.h"

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 34
FNV_STATIC_ASSERT(sizeof(PathingPath) == 56);
FNV_STATIC_ASSERT(sizeof(ParentSpaceNode) == 12);
#endif
#line 36
#endif
