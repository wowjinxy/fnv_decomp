#pragma once
#include "NiPoint3.h"

class NiNode;
class TESFile;
class TESObjectREFR;

// 0055A400 initializes two NiPoint3 members, not an array of door records.
struct TransformEntry
{
    signed char id;
    NiPoint3 translate;
    NiPoint3 rotate;
    void EndianSwap();
};
static_assert(sizeof(TransformEntry) == 0x1c);
static_assert(offsetof(TransformEntry, translate) == 4 && offsetof(TransformEntry, rotate) == 0x10);

class RagDollData
{
public:
    unsigned char count;
    TransformEntry* bones;
    NiPoint3 rotation;

    RagDollData();
    ~RagDollData();
    void Copy(const RagDollData*);
    bool Compare(const RagDollData*) const;
    bool FindBoneIndex(NiNode*, unsigned int&);
    bool UpdateDataFromReference(TESObjectREFR*);
    bool CollectBoneTransforms(NiNode*, unsigned int&, bool);
    void InitFromRef(TESObjectREFR*);
    void ReadFromActor(TESObjectREFR*);
    bool LoadRagdollChunk(TESFile*);
};

static_assert(sizeof(RagDollData) == 0x14 && offsetof(RagDollData, count) == 0);
static_assert(offsetof(RagDollData, bones) == 4 && offsetof(RagDollData, rotation) == 8);
