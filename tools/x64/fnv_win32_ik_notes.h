#pragma once
#include "NiObject.h"
#include "NiFixedString.h"
#include <cstddef>

struct FnvAnimTextKey
{
    float time;
    NiFixedString text;
};

class BSAnimNote : public NiObject
{
public:
    static const NiRTTI ms_RTTI;
    explicit BSAnimNote(int type) : eType(type), fTime(0) {}
    ~BSAnimNote() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    virtual bool ParseTextKey(const FnvAnimTextKey*); // slot 35

    int eType;
    float fTime;

protected:
    void CopyMembers(BSAnimNote*, CloningProcess&);
    static bool ParseGain(const char*, float&, int&);
    static void ShowGain(NiViewerStringsArray*, float, int);
};

class BSGrabIKNote : public BSAnimNote
{
public:
    static const NiRTTI ms_RTTI;
    BSGrabIKNote();
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool ParseTextKey(const FnvAnimTextKey*) override;

    unsigned eArm;
    float fGain;
    int eState;
};

class BSLookIKNote : public BSAnimNote
{
public:
    static const NiRTTI ms_RTTI;
    BSLookIKNote();
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool ParseTextKey(const FnvAnimTextKey*) override;

    float fGain;
    int eState;
};

static_assert(sizeof(FnvAnimTextKey)==8 && offsetof(FnvAnimTextKey, text)==4);
static_assert(sizeof(BSAnimNote)==0x10 && offsetof(BSAnimNote,eType)==8 && offsetof(BSAnimNote,fTime)==0xc);
static_assert(sizeof(BSGrabIKNote)==0x1c && offsetof(BSGrabIKNote,eArm)==0x10 &&
              offsetof(BSGrabIKNote,fGain)==0x14 && offsetof(BSGrabIKNote,eState)==0x18);
static_assert(sizeof(BSLookIKNote)==0x18 && offsetof(BSLookIKNote,fGain)==0x10 && offsetof(BSLookIKNote,eState)==0x14);
