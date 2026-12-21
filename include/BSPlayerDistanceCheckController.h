#pragma once

#include "NiTimeController.h"

// pdb: class BSPlayerDistanceCheckController, size 0x3c, bases: NiTimeController, 2 members
class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    static const NiRTTI ms_RTTI;

    BSPlayerDistanceCheckController();
    ~BSPlayerDistanceCheckController() override;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess& process) override;
    void Update(NiUpdateData& update) override;
    bool TargetIsRequiredType() const override;
    void CopyMembers(BSPlayerDistanceCheckController* dest, CloningProcess& process);
    void* __thiscall ScalarDeletingDestructor(unsigned int flags);

    float fCheckDistance;
    void (__cdecl* pfnCallback)(NiAVObject*);
};

static_assert(sizeof(void*) != 4 || sizeof(BSPlayerDistanceCheckController) == 0x3c, "PC distance controller");
static_assert(sizeof(void*) != 4 || offsetof(BSPlayerDistanceCheckController, fCheckDistance) == 0x34, "PC check distance");
static_assert(sizeof(void*) != 4 || offsetof(BSPlayerDistanceCheckController, pfnCallback) == 0x38, "PC callback");
