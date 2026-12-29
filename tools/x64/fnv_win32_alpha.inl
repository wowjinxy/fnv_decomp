// PC vtable 010162DC. LoadBinary lives in fnv_native_objectnet_stream.inl.
// LinkObject and RegisterStreamables use the inherited NiObjectNET slots.
#include "NiAlphaProperty.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include "fnv_native_stream_bytes.h"

static_assert(sizeof(NiAlphaProperty) == 0x1c);
static_assert(offsetof(NiAlphaProperty, m_uFlags) == 0x18);
static_assert(offsetof(NiAlphaProperty, m_ucAlphaTestRef) == 0x1a);
static_assert(NiProperty::ALPHA == 0);
static const NiRTTI alphaRTTI("NiAlphaProperty", &NiProperty::ms_RTTI);
unsigned char treeCloneActive; // 011F4404, also written by the billboard clone

NiAlphaProperty::NiAlphaProperty() : m_uFlags(0xec), m_ucAlphaTestRef(0) {}
NiAlphaProperty::~NiAlphaProperty() = default;

const NiRTTI* NiAlphaProperty::GetRTTI() const { return &alphaRTTI; }
enum NiProperty::Type NiAlphaProperty::GetType() const { return ALPHA; }

// 00439340 / 00439390 / 004393E0 -> 00439360. The PC masks the old
// word, not the incoming mode. Keep the low word of the Win32 argument.
void NiAlphaProperty::NiAlphaProperty_SetSrcBlendMode(int mode)
{
    SetField_00439360(static_cast<unsigned short>(mode), 0x1e, 1);
}

void NiAlphaProperty::NiAlphaProperty_SetDestBlendMode(int mode)
{
    SetField_00439360(static_cast<unsigned short>(mode), 0x1e0, 5);
}

void NiAlphaProperty::SetTestMode(unsigned short mode)
{
    NiObjectNET::NiAlphaProperty_SetTestMode(mode);
}

// @fnv 0x0094db80
void NiAlphaProperty::NiAlphaProperty_SetTestRef(unsigned char threshold)
{
    m_ucAlphaTestRef = threshold;
}

// @fnv 0x00a5ce30
NiObject* NiAlphaProperty::MakeClone(CloningProcess& process)
{
    if (!m_spControllers && !treeCloneActive)
    {
        NiObject::CopyMemberData(this, process);
        return this;
    }
    auto* dest = new NiAlphaProperty();
    NiObjectNET::CopyMemberData(dest, process);
    dest->m_uFlags = m_uFlags;
    dest->m_ucAlphaTestRef = m_ucAlphaTestRef;
    return dest;
}

// @fnv 0x00a5cb10
bool NiAlphaProperty::IsEqual(NiObject* object) const
{
    if (!NiObjectNET::IsEqual(object))
        return false;
    const auto* rhs = static_cast<const NiAlphaProperty*>(object);
    // Comparison ignores the top two bits. Copy and serialization do not.
    return ((m_uFlags ^ rhs->m_uFlags) & 0x3fff) == 0 &&
           m_ucAlphaTestRef == rhs->m_ucAlphaTestRef;
}

// @fnv 0x00a5d020
void NiAlphaProperty::SaveBinary(NiStream& stream)
{
    NiObjectNET::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uFlags);
    FnvStartup::WriteStreamValue(stream, m_ucAlphaTestRef);
}

// @fnv 0x00a5d080
void NiAlphaProperty::GetViewerStrings(NiViewerStringsArray* strings)
{
    static const char* const blends[] = {
        "ALPHA_ONE", "ALPHA_ZERO", "ALPHA_SRCCOLOR", "ALPHA_INVSRCCOLOR",
        "ALPHA_DESTCOLOR", "ALPHA_INVDESTCOLOR", "ALPHA_SRCALPHA", "ALPHA_INVSRCALPHA",
        "ALPHA_DESTALPHA", "ALPHA_INVDESTALPHA", "ALPHA_SRCALPHASAT"
    };
    static const char* const tests[] = {
        "TEST_ALWAYS", "TEST_LESS", "TEST_EQUAL", "TEST_LESSEQUAL",
        "TEST_GREATER", "TEST_NOTEQUAL", "TEST_GREATEREQUAL", "TEST_NEVER"
    };
    const auto blend = [](unsigned mode) {
        return mode < ALPHA_MAX_MODES ? blends[mode] : "UNKNOWN!!!";
    };
    NiProperty::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(alphaRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString("m_bAlpha", (m_uFlags & 1) != 0));
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("m_eSrcBlend", blend((m_uFlags >> 1) & 15)));
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("m_eDestBlend", blend((m_uFlags >> 5) & 15)));
    AppendViewerString(*strings, NiGetViewerString("m_bAlphaTest", (m_uFlags & 0x200) != 0));
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("m_eTestMode", tests[(m_uFlags >> 10) & 7]));
    AppendViewerString(*strings, NiGetViewerString_00a7d410("m_ucTestRef", m_ucAlphaTestRef));
    AppendViewerString(*strings, NiGetViewerString("m_bNoSorter", (m_uFlags & 0x2000) != 0));
}
