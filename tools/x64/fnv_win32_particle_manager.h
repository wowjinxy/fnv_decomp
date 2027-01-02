#pragma once
#include "NiNode.h"

class BSWin32TaskletGroupData;

// 010C23FC. Creation registers an idle task group, not an open batch.
class BSParticleSystemManager : public NiNode {
public:
    BSParticleSystemManager();
    ~BSParticleSystemManager() override;
    static const NiRTTI ms_kRTTI;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void AttachChildInAvailableSlot(NiAVObject*, bool) override;
    void RemoveObject2(NiAVObject*, NiAVObject**) override;
    void RemoveNthObject2(unsigned, NiAVObject**) override;
    void ReplaceNthObject2(unsigned, NiAVObject*, NiAVObject**) override;

    void AddMasterParticleSystem(NiAVObject*);
    static void ConfigureMaster(NiNode*, unsigned index, unsigned id, unsigned short addon);
    void ClearAllParticles();
    unsigned FindChildIndex(NiAVObject*) const;

    unsigned* childIndices;
    unsigned capacity;
    BSWin32TaskletGroupData** group;
};
static_assert(sizeof(BSParticleSystemManager) == 0xb8);
static_assert(offsetof(BSParticleSystemManager, childIndices) == 0xac);
static_assert(offsetof(BSParticleSystemManager, capacity) == 0xb0);
static_assert(offsetof(BSParticleSystemManager, group) == 0xb4);

extern const NiRTTI masterParticleSystemType;
extern NiPointer<NiNode> g_011ded58;
BSParticleSystemManager* __cdecl Main_GetMasterParticleSystemManager();
