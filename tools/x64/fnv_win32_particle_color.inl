// 010C3384: the PC factory and clone construct the same 96-byte class.
#include "NiViewerStrings.h"
#include "NiBinaryStream.h"
#include "NiRTTI.h"
#include <cstddef>
#include <new>

static_assert(sizeof(BSPSysSimpleColorModifier) == 0x60);
static_assert(offsetof(BSPSysSimpleColorModifier, kColor1) == 0x18);
static_assert(offsetof(BSPSysSimpleColorModifier, kColor3) == 0x38);
static_assert(offsetof(BSPSysSimpleColorModifier, fFadeInPct) == 0x48);
static_assert(offsetof(BSPSysSimpleColorModifier, fColor3StartPct) == 0x5c);
static_assert(offsetof(NiPSysData, m_pkColor) == 0x28);
static_assert(offsetof(NiPSysData, m_usActive) == 0x50);
static_assert(offsetof(NiPSysData, m_pkParticleInfo) == 0x70);

const NiRTTI BSPSysSimpleColorModifier::ms_RTTI("BSPSysSimpleColorModifier", &NiPSysModifier::ms_RTTI);
const NiRTTI* BSPSysSimpleColorModifier::GetRTTI() const { return &ms_RTTI; }

// 00C60240 clears three RGBA tuples; leave the six pending stream fields alone.
BSPSysSimpleColorModifier::BSPSysSimpleColorModifier() : kColor1(), kColor2(), kColor3() {}

// 00C607D0 checks AA13E0 before constructing.
NiObject* __cdecl BSPSysSimpleColorModifier_CreateObject()
{
    void* memory = NiMemObject::operator new(sizeof(BSPSysSimpleColorModifier));
    return memory ? ::new (memory) BSPSysSimpleColorModifier : nullptr;
}

// 00C60670 + 00C60700. Register through the parent before copying derived values.
NiObject* BSPSysSimpleColorModifier::MakeClone(CloningProcess& process)
{
    auto* dest = static_cast<BSPSysSimpleColorModifier*>(BSPSysSimpleColorModifier_CreateObject());
    NiPSysModifier::CopyMembers(dest, process);
    dest->kColor1 = kColor1;
    dest->kColor2 = kColor2;
    dest->kColor3 = kColor3;
    dest->fFadeInPct = fFadeInPct;
    dest->fFadeOutPct = fFadeOutPct;
    dest->fColor1EndPct = fColor1EndPct;
    dest->fColor2StartPct = fColor2StartPct;
    dest->fColor2EndPct = fColor2EndPct;
    dest->fColor3StartPct = fColor3StartPct;
    return dest;
}

// 00C60850 and 00C60950 transfer six individual scalar components
// before the three colors. Advance by the actual transfer, not the request.
void BSPSysSimpleColorModifier::LoadBinary(NiStream& stream)
{
    NiPSysModifier::LoadBinary(stream);
    auto read = [&](float& value) {
        auto* in = stream.m_pkIstr;
        unsigned width = sizeof(value);
        const auto n = in->m_pfnRead(in, &value, sizeof(value), &width, 1);
        in->m_uiAbsoluteCurrentPos += n;
    };
    read(fFadeInPct);
    read(fFadeOutPct);
    read(fColor1EndPct);
    read(fColor2StartPct);
    read(fColor2EndPct);
    read(fColor3StartPct);
    kColor1.LoadBinary(stream);
    kColor2.LoadBinary(stream);
    kColor3.LoadBinary(stream);
}

void BSPSysSimpleColorModifier::SaveBinary(NiStream& stream)
{
    NiPSysModifier::SaveBinary(stream);
    auto write = [&](float& value) {
        auto* out = stream.m_pkOstr;
        unsigned width = sizeof(value);
        const auto n = out->m_pfnWrite(out, &value, sizeof(value), &width, 1);
        out->m_uiAbsoluteCurrentPos += n;
    };
    write(fFadeInPct);
    write(fFadeOutPct);
    write(fColor1EndPct);
    write(fColor2StartPct);
    write(fColor2EndPct);
    write(fColor3StartPct);
    kColor1.SaveBinary(stream);
    kColor2.SaveBinary(stream);
    kColor3.SaveBinary(stream);
}

// 00C60A10
bool BSPSysSimpleColorModifier::IsEqual(NiObject* object) const
{
    if (!NiPSysModifier::IsEqual(object))
        return false;
    const auto* other = static_cast<BSPSysSimpleColorModifier*>(object);
    return other->fFadeInPct == fFadeInPct && other->fFadeOutPct == fFadeOutPct &&
        other->fColor1EndPct == fColor1EndPct && other->fColor2StartPct == fColor2StartPct &&
        other->fColor2EndPct == fColor2EndPct && other->fColor3StartPct == fColor3StartPct &&
        other->kColor1 == kColor1 && other->kColor2 == kColor2 && other->kColor3 == kColor3;
}

// 00C60B20 presents the transition percentages before the fades.
void BSPSysSimpleColorModifier::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPSysModifier::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    auto percent = [&](const char* label, float n) {
        AppendViewerString(*strings, NiGetViewerString_00a7d550(label, n * 100.0f));
    };
    percent("Color 1 End Pct", fColor1EndPct);
    percent("Color 2 Start Pct", fColor2StartPct);
    percent("Color 2 End Pct", fColor2EndPct);
    percent("Color 3 Start Pct", fColor3StartPct);
    percent("Fade In Pct", fFadeInPct);
    percent("Fade Out Pct", fFadeOutPct);
    AppendViewerString(*strings, kColor1.GetViewerString("Color 1"));
    AppendViewerString(*strings, kColor2.GetViewerString("Color 2"));
    AppendViewerString(*strings, kColor3.GetViewerString("Color 3"));
}
