#pragma once
#include "NiPointer.h"

class PathingSolution;

enum PATHING_MESSAGE_TYPE
{
    PATHING_MESSAGE_TYPE_PMT_UNDEF = -1,
    PATHING_MESSAGE_TYPE_PMT_OK = 0,
    PATHING_MESSAGE_TYPE_PMT_ERROR = 1
};

// pdb: class ActorPathingMessage, size 0x8, 2 members
class ActorPathingMessage
{
  public:
    int msgType; // src: XBOX_RETAIL_PDB +0x0 (old: m_eMessageType)
    NiPointer<PathingSolution> spSolution; // src: XBOX_RETAIL_PDB +0x4 (old: m_pPathingSolution)
    ActorPathingMessage();
    ActorPathingMessage(PATHING_MESSAGE_TYPE type, const NiPointer<PathingSolution>& solution);
    ~ActorPathingMessage();
    ActorPathingMessage& operator=(const ActorPathingMessage&);
};
