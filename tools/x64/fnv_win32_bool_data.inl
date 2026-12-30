// Win32 vtable 0109A1D4. LinkObject and RegisterStreamables are tail
// jumps to the parent methods. MakeClone also inherits the identity return.
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_win32_key_release.h"
#include <cstddef>

static_assert(sizeof(NiBoolData) == 0x18);
static_assert(offsetof(NiBoolData, m_uiNumKeys) == 8);
static_assert(offsetof(NiBoolData, m_pkKeys) == 0xc);
static_assert(offsetof(NiBoolData, m_eType) == 0x10);
static_assert(offsetof(NiBoolData, m_ucKeySize) == 0x14);

// 00FB53E0: 011F4054, parent 011F4418.
const NiRTTI NiBoolData::ms_RTTI("NiBoolData", &NiObject::ms_RTTI);
const NiRTTI* NiBoolData::GetRTTI() const { return &ms_RTTI; }

NiBoolData::NiBoolData()
    : m_uiNumKeys(0), m_pkKeys(nullptr), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0) {}

// 00A537F0, shared by NiBoolData and legacy NiVisData.
NiObject* __cdecl NiBoolData_CreateObject()
{
    return new NiBoolData;
}

// 00A53A10 frees the cookie directly, unlike 00A538B0's replace path.
NiBoolData::~NiBoolData()
{
    NiStepPosKey_DeleteArray(m_pkKeys);
}

// 00A53BA0
void NiBoolData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiNumKeys", m_uiNumKeys));
}
