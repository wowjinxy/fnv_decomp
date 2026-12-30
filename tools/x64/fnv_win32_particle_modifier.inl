// Win32 010C09CC. The fixed-string member owns one reference. Both
// constructors leave the three bytes following the active flag untouched.
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include <cstddef>

static_assert(sizeof(NiPSysModifier) == 0x18);
static_assert(offsetof(NiPSysModifier, m_kName) == 8);
static_assert(offsetof(NiPSysModifier, m_uiUpdateOrder) == 0xc);
static_assert(offsetof(NiPSysModifier, m_pkTarget) == 0x10);
static_assert(offsetof(NiPSysModifier, m_bModifierActive) == 0x14);

// 00FBB660: 012027D0, parent 011F4418.
const NiRTTI NiPSysModifier::ms_RTTI("NiPSysModifier", &NiObject::ms_RTTI);
const NiRTTI* NiPSysModifier::GetRTTI() const { return &ms_RTTI; }

// 00C31720 / 00C316A0
NiPSysModifier::NiPSysModifier()
    : m_uiUpdateOrder(0), m_pkTarget(nullptr), m_bModifierActive(true) {}

NiPSysModifier::NiPSysModifier(const NiFixedString& name, unsigned int order) throw()
    : m_kName(name), m_uiUpdateOrder(order), m_pkTarget(nullptr), m_bModifierActive(true) {}

// The PC base leaves Update pure. Its next two slots are actual empty
// hooks: 00D070A0 (ret 8) and 00A29680 (ret), not the derived overrides.
void NiPSysModifier::Initialize(NiPSysData*, unsigned short) {}
void NiPSysModifier::HandleReset() {}
void NiPSysModifier::SetActive(bool active) { m_bModifierActive = active; } // 00C1F4E0
bool NiPSysModifier::IsDeferred() const { return false; } // 00EE8990

// 00C319E0
void NiPSysModifier::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("Name", m_kName.m_kHandle));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("Order", m_uiUpdateOrder));
    AppendViewerString(*strings, NiGetViewerString("Active", m_bModifierActive));
}
