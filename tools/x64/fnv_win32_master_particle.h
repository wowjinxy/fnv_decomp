#pragma once
#include "NiNode.h"
#include "NiTListItem.h"
#include "NiTPointerList.h"
#include "NiTPrimitiveArray.h"
#include <cstddef>

class NiParticles;
extern const NiRTTI masterParticleSystemType;
NiObject* __cdecl BSMasterParticleSystem_CreateObject();

// PC 010C2FB4. Emitter references are owned, particle entries are borrowed.
class BSMasterParticleSystem : public NiNode {
public:
    BSMasterParticleSystem();
    ~BSMasterParticleSystem() override;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void CopyMemberData(BSMasterParticleSystem*, CloningProcess&);
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    void PostLinkObject(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void UpdateDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateSelectedDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateRigidDownwardPass(NiUpdateData&, unsigned) override;

    void AddEmitterObj(NiAVObject*);
    void ClearAllEmitterObj();
    void ClearUnreferencedEmitters();
    NiAVObject* NextEmitter();
    bool ChildHasActiveParticles() const;
    void UpdateParticleSystemList();
    void FindNiParticlesRecurse(NiAVObject*);
    void ClearAllParticles();

    using Cell = NiTListItem<NiPointer<NiAVObject>>;
    NiTPointerList<NiPointer<NiAVObject>> emitters;
    unsigned short activeCount;
    unsigned short maxCount;
    unsigned short addonIndex;
    unsigned char unknownBE[2];
    Cell* cursor;
    unsigned id;
    unsigned index;
    NiTPrimitiveArray<NiParticles*> systems;
    float elapsed;
};

static_assert(sizeof(BSMasterParticleSystem) == 0xe0);
static_assert(offsetof(BSMasterParticleSystem::Cell, m_pkNext) == 0);
static_assert(offsetof(BSMasterParticleSystem::Cell, m_element) == 8);
static_assert(offsetof(BSMasterParticleSystem, emitters) == 0xac);
static_assert(offsetof(BSMasterParticleSystem, activeCount) == 0xb8);
static_assert(offsetof(BSMasterParticleSystem, maxCount) == 0xba);
static_assert(offsetof(BSMasterParticleSystem, addonIndex) == 0xbc);
static_assert(offsetof(BSMasterParticleSystem, cursor) == 0xc0);
static_assert(offsetof(BSMasterParticleSystem, id) == 0xc4);
static_assert(offsetof(BSMasterParticleSystem, index) == 0xc8);
static_assert(offsetof(BSMasterParticleSystem, systems) == 0xcc);
static_assert(offsetof(BSMasterParticleSystem, elapsed) == 0xdc);
