#include "../../../include/BGSLoadFormBuffer.h"
#include "../../../include/MobileObject.h"
#include "../../../include/PathingAvoidNode.h"
#include "../../../include/PathingAvoidNodeArray.h"
#include "../../../include/PathingRequestClosePoint.h"
#include "../../../include/PathingRequestCoveredMove.h"
#include "../../../include/PathingRequestHide.h"
#include "../../../include/PathingRequestFlee.h"
#include "../../../include/PathingRequestLOS.h"
#include "../../../include/PathingRequestOptimalLocation.h"
#ifndef PATHINGREQUEST_DECLS_H
#define PATHINGREQUEST_DECLS_H

class Actor;
class BGSLoadFormBuffer;
class TESForm;
class TESObjectREFR;
class TESPackage;
class PlayerCharacter;
class BGSLoadFormBufferView
{
  public:
    virtual unsigned char GetVersion();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();
};
// pdb: class Calendar, size 0x1c (here 0x1), 7 members
class Calendar
{
  public:
    unsigned int GetDaysPassed();
};
extern PlayerCharacter* g_thePlayer;
class PathingLocationLoadView
{
  public:
    virtual void vfn_0();
    virtual void LoadGame(BGSLoadFormBuffer*);
};
template <class T, unsigned int N> class BSSimpleArray;

int Warning(const char*, ...);
class FUN_006e4080 : public PathingRequest
{
  public:
    char extra[60];
    FUN_006e4080();
};
class FUN_006e4a50 : public PathingRequest
{
  public:
    char extra[92];
    FUN_006e4a50();
};
extern const float runtimeFloatSettingDefault65;
extern const NiPoint3 pathingrequestZero;
#endif
