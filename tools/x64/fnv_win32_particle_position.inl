// 010BEA54. Other reconstructed modifiers currently inherit an unrelated
// position-shaped provisional class. Never give those tables this Update.
#include "NiPSysModifier.h"
#include "NiPSysData.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include <cstddef>
#include <new>

static_assert(sizeof(NiPoint3) == 0xc);
static_assert(sizeof(Point3ParameterData) == 0x1c);
static_assert(offsetof(Point3ParameterData, m_kValue) == 0);
static_assert(offsetof(Point3ParameterData, m_fZValue) == 0x14);
static_assert(offsetof(NiPSysData, m_pkVertex) == 0x20);
static_assert(offsetof(NiPSysData, m_usActive) == 0x50);
static_assert(offsetof(NiPSysData, m_pkParticleInfo) == 0x70);

namespace fnv_00c28b20 {
class NiPSysPositionModifier final : public NiPSysModifier {
public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    NiObject* MakeClone(CloningProcess&) override;
    void Update(float, NiPSysData*) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
};

static_assert(sizeof(NiPSysPositionModifier) == 0x18);
const NiRTTI NiPSysPositionModifier::ms_RTTI("NiPSysPositionModifier", &NiPSysModifier::ms_RTTI);

// @fnv 0x00c28b20
NiObject* __cdecl NiPSysPositionModifier_CreateObject()
{
    void* buffer = NiMemObject::operator new(sizeof(NiPSysPositionModifier));
    return buffer ? ::new (buffer) NiPSysPositionModifier : nullptr;
}

// @fnv 0x00c28c60
NiObject* NiPSysPositionModifier::MakeClone(CloningProcess& process)
{
    auto* copy = static_cast<NiPSysPositionModifier*>(NiPSysPositionModifier_CreateObject());
    CopyMembers(copy, process);
    return copy;
}

// @fnv 0x00c28bc0
void NiPSysPositionModifier::Update(float time, NiPSysData* data)
{
    // +AC resolves newly added particles. Mesh data overrides this slot.
    data->vf43();
    auto* info = data->m_pkParticleInfo;
    for (unsigned short i = 0; i < data->m_usActive; ++i) {
        auto& position = data->m_pkVertex[i];
        const auto& velocity = info[i].m_kValue;
        float& lastUpdate = info[i].m_fZValue;
        const float dt = time - lastUpdate;
        const float dx = velocity.x * dt;
        const float dy = velocity.y * dt;
        const float dz = velocity.z * dt;
        position.x += dx;
        position.y += dy;
        position.z += dz;
        lastUpdate = time;
    }
}

// @fnv 0x00c28cb0
void NiPSysPositionModifier::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPSysModifier::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
}
