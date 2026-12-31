#pragma once
// C1F550. These use the same prefixed pointer-array storage as the screen
// camera, with distinct element types and different initial capacities.
#include "NiRTTI.h"
#include "NiGeometryData.h"
#include "NiParticleSystem.h"
#include "NiViewerStrings.h"
#include "fnv_win32_particle_cloning.h"
#include "fnv_win32_screen_arrays.h"
#include "fnv_native_stream_bytes.h"
#include <cstdlib>

void CopyEmitterMembers(NiPSysEmitter*, NiPSysEmitter*, CloningProcess&);

class NiPSysMeshEmitter : public NiPSysEmitter
{
public:
    struct NiSkinnedEmitterData : NiRefObject {
        NiPointer<NiObject> partition;
        bool EnsureSkinPartition(NiGeometry*);
    };

    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    NiPSysMeshEmitter();
    ~NiPSysMeshEmitter() override;
    void AddGeometryEmitter(NiGeometry*);
    void GetPositionAndDirection(NiPoint3&, NiPoint3&) override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    NiObject* MakeClone(CloningProcess&) override;
    void ProcessClone(CloningProcess&) override;

    void ComputeEmitterParticleTransform(NiAVObject*, NiPoint3&, NiPoint3&);
    bool EmitFromVertex(NiGeometry*, NiPoint3&, NiPoint3&);
    bool EmitFromEdge(NiGeometry*, NiPoint3&, NiPoint3&);
    bool EmitFromFace(NiGeometry*, NiPoint3&, NiPoint3&);
    bool EmitFromSkinnedVertex(NiSkinnedEmitterData*, NiGeometry*, NiPoint3&, NiPoint3&);
    bool EmitFromSkinnedEdge(NiSkinnedEmitterData*, NiGeometry*, NiPoint3&, NiPoint3&);
    bool EmitFromSkinnedFace(NiSkinnedEmitterData*, NiGeometry*, NiPoint3&, NiPoint3&);

    NiTObjectArray<NiPointer<NiGeometry>> geometry;
    NiTObjectArray<NiPointer<NiSkinnedEmitterData>> records;
    unsigned velocityMode, emissionMode;
    NiPoint3 direction;
};
static_assert(sizeof(NiPSysMeshEmitter) == 0x88);
static_assert(offsetof(NiPSysMeshEmitter, geometry) == 0x54);
static_assert(offsetof(NiPSysMeshEmitter, records) == 0x64);
static_assert(offsetof(NiPSysMeshEmitter, velocityMode) == 0x74);
static_assert(offsetof(NiPSysMeshEmitter, emissionMode) == 0x78);
static_assert(offsetof(NiPSysMeshEmitter, direction) == 0x7c);
static_assert(sizeof(NiPSysMeshEmitter::NiSkinnedEmitterData) == 12);
static_assert(offsetof(NiPSysMeshEmitter::NiSkinnedEmitterData, partition) == 8);
static_assert(offsetof(NiGeometryData, m_ucKeepFlags) == 0x38);
static_assert(offsetof(NiSkinInstance, m_pkSkinMeshPartition) == 12);

const NiRTTI NiPSysMeshEmitter::ms_RTTI("NiPSysMeshEmitter", &NiPSysEmitter::ms_RTTI);

// C1F360 / C1F420: fill a gap before growing. The hole case increments
// the occupied count after assignment; SetAt handles the append case.
template<class T>
static void AddFirstSlot(NiTObjectArray<NiPointer<T>>& slots, const NiPointer<T>& value)
{
    if (!value.m_pObject)
        return;
    for (unsigned i = 0; i < slots.m_usSize; ++i) {
        if (!slots.m_pBase[i].m_pObject) {
            slots.m_pBase[i] = value;
            ++slots.m_usESize;
            return;
        }
    }
    const unsigned end = slots.m_usSize;
    if (end >= slots.m_usMaxSize)
        slots.SetSize(end + slots.m_usGrowBy);
    slots.SetAt(end, value);
}
