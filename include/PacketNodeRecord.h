#pragma once
#include "PathingLocation.h"

class BGSLoadFormBuffer;
class TESObjectREFR;

// VirtualPathingNode. Unlike a detailed PathingGraphNode this has no tangent:
// the door pointer follows the location immediately.
class PacketNodeRecord
{
public:
    unsigned int iFlags;
    PathingLocation Location;
    TESObjectREFR* m_pDoorRef;

    bool IsTransitionNode() const { return (iFlags & 4u) != 0; } // 006ca0c0
    bool VirtualPathingNode_HasActualLocation() { return (iFlags & 2u) != 0; } // 006cac70
    void LoadGame(BGSLoadFormBuffer*);
};
