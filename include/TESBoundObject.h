#pragma once

#include "TESObject.h"
#include "TESBoundObject__BOUND_DATA.h"

class NiPoint3;

// pdb: class TESBoundObject, size 0x30, bases: TESObject, 1 members
class TESBoundObject : public TESObject
{
public:
    TESBoundObject();
    virtual ~TESBoundObject();

    virtual NiNode* Clone3DAlt(TESObjectREFR* requester);
    virtual bool ReplaceModelAlt(const char* path);

    float GetBoundSize();
    bool CannotSell();
    int GetSpellType();
    int FUN_0044ddc0();
    unsigned int FUN_00401170();
    void TESBoundObject_GetBoundMax(NiPoint3* point);
    NiPoint3* TESBoundObject_GetBoundMin(NiPoint3* point);
    TESBoundObject* BGSSaveFormBuffer_GetForm();
    void LoadBoundData(TESFile* apFile);
    NiAVObject* Get3DObject(TESObjectREFR* apRef);
    NiNode* Get3DObject(TESObjectREFR* pRequester, bool deepCopy);
    unsigned int ID();

    struct Bounds
    {
        short x;
        short y;
        short z;
    };

    unsigned char unk18[0xC];
    union
    {
        TESBoundObject__BOUND_DATA TESBoundObjectBounds;
        struct TESBoundObjectBounds
        {
            Bounds kMinBoundsCur;
            Bounds kMaxPoint;
        } kBoundData;
    };
};
