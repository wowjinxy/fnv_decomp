// PC 010BEBBC. The leaf only needs the presence of a named modifier.
#include "NiPSysModifierBoolCtlr.h"
#include "NiParticleSystem.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include <cstddef>
#include <new>

class NiPSysModifierActiveCtlr final : public NiPSysModifierBoolCtlr {
public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool TargetIsRequired(NiObjectNET*) const override;
    void GetValue(bool*) override;
    void SetTargetValue(bool) override;
};
static_assert(sizeof(NiPSysModifierActiveCtlr) == 0x40);
static_assert(offsetof(NiPSysModifier, m_bModifierActive) == 0x14);

const NiRTTI NiPSysModifierActiveCtlr::ms_RTTI("NiPSysModifierActiveCtlr", &NiPSysModifierBoolCtlr::ms_RTTI);

namespace fnv_00c29d00 {
// @fnv 0x00c29d00
NiObject* __cdecl NiPSysModifierActiveCtlr_CreateObject()
{
    void* buffer = NiMemObject::operator new(sizeof(NiPSysModifierActiveCtlr));
    return buffer ? ::new (buffer) NiPSysModifierActiveCtlr : nullptr;
}
}

// @fnv 0x00c29d80
NiObject* NiPSysModifierActiveCtlr::MakeClone(CloningProcess& process)
{
    auto* copy = static_cast<NiPSysModifierActiveCtlr*>(fnv_00c29d00::NiPSysModifierActiveCtlr_CreateObject());
    CopyMemberData(copy, process);
    return copy;
}

// @fnv 0x00c29dd0
bool NiPSysModifierActiveCtlr::TargetIsRequired(NiObjectNET* candidate) const
{
    return NiPSysModifierCtlr::TargetIsRequired(candidate) &&
        static_cast<NiParticleSystem*>(candidate)->GetModifier(m_kModifierName);
}

// @fnv 0x00c29d50
void NiPSysModifierActiveCtlr::GetValue(bool* out)
{
    *out = m_pkModifier->m_bModifierActive;
}

// @fnv 0x00c29d60
void NiPSysModifierActiveCtlr::SetTargetValue(bool value)
{
    if (m_pkModifier->m_bModifierActive != value)
        m_pkModifier->SetActive(value);
}

// @fnv 0x00c29e00
void NiPSysModifierActiveCtlr::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPSysModifierBoolCtlr::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
