#pragma once

#include <stddef.h>
#include "NiTMap.h"
#include "BSReadWriteLock.h"
#include "CombatTargetTimestamp.h"
#include "NiAVObject.h"
#include "NiPoint3.h"

class CombatTargetMap;
class CombatThreat;
class Actor;
class PathingAvoidNodeArray;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;

class __declspec(novtable) CombatThreatMap : public NiTMap<unsigned int, CombatThreat*>
{
public:
    using ReadWriteLock = BSReadWriteLock;

    class ThreatPair
    {
    public:
        unsigned int data[2];

        ThreatPair();
    };

    ReadWriteLock Lock;
    unsigned int unk18[2];
    CombatTargetTimestamp stamp;
    ThreatPair pair1;
    ThreatPair pair2;
    unsigned int mode;
    NiPointer<NiAVObject> object;

    CombatThreatMap();
    virtual ~CombatThreatMap();

    void InitThreatObjects();
    PathingAvoidNodeArray* CreateAvoidNodeArray(const NiPoint3& location, Actor* attacker, float time);
    void ApplyLoadBuffer(BGSLoadGameBuffer* buffer);
    void ClearAndDestroy(int);
    void ResetThreatObjects(int);
    void ProcessAllProjectiles(BGSLoadGameBuffer* buffer);
    void ProcessAllProjectiles(int aiDeltaTime);
    float EvaluateThreats(NiPoint3 pos, int arg, float delay, float a, CombatTargetTimestamp since, float b);
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

typedef char CombatThreatMap_size_check[(sizeof(CombatThreatMap) == 60) ? 1 : -1];
typedef char CombatThreatMap_lock_offset_check[(offsetof(CombatThreatMap, Lock) == 0x10) ? 1 : -1];
typedef char CombatThreatMap_stamp_offset_check[(offsetof(CombatThreatMap, stamp) == 0x20) ? 1 : -1];
typedef char CombatThreatMap_pair1_offset_check[(offsetof(CombatThreatMap, pair1) == 0x24) ? 1 : -1];
typedef char CombatThreatMap_pair2_offset_check[(offsetof(CombatThreatMap, pair2) == 0x2c) ? 1 : -1];
typedef char CombatThreatMap_mode_offset_check[(offsetof(CombatThreatMap, mode) == 0x34) ? 1 : -1];
typedef char CombatThreatMap_object_offset_check[(offsetof(CombatThreatMap, object) == 0x38) ? 1 : -1];
