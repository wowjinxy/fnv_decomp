"""The Win32 dither property is streamable but has no searchable state slot."""
from x86_camera_stream import SDM
from x86_doors import block, edit
from x86_scene_defaults import DITHER


def dither_property(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl NiDitherProperty_CreateObject();',
                    'NiObject* __cdecl NiDitherProperty_CreateObject();')
        return edit(text, 'FUN_00a64900("NiDitherProperty", NiDitherProperty_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiDitherProperty", NiDitherProperty_CreateObject);')
    if path == 'include/NiProperty.h':
        return edit(text, '        WIREFRAME,\n        COUNT\n',
                    '        WIREFRAME,\n        COUNT,\n        DITHER = 8  // 00DC9BC0; not a slot in NiPropertyState\n')
    if path != DITHER:
        return text
    text = block(text, '#include "../../../../include/BSFadeNode.h"', '// @fnv 0x00a9a5e0', '''#include "NiProperty.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"

static const NiRTTI ditherRTTI("NiDitherProperty", &NiProperty::ms_RTTI);

class NiDitherProperty : public NiProperty
{
public:
    unsigned short m_uFlags = 0;
    const NiRTTI* GetRTTI() const override;
    enum NiProperty::Type GetType() const override;
    NiObject* MakeClone(CloningProcess& cloning) override;
    void LoadBinary(NiStream& stream) override;
    void SaveBinary(NiStream& stream) override;
    bool IsEqual(NiObject* other) const override;
    void GetViewerStrings(NiViewerStringsArray* strings) override;
};
static_assert(sizeof(NiDitherProperty) == 0x1c && offsetof(NiDitherProperty, m_uFlags) == 0x18);
static_assert(NiProperty::COUNT == 7 && NiProperty::DITHER == 8);
static_assert(offsetof(NiStream, m_usNiPropertyFlags) == 0x288);

''')
    text = block(text, 'void* __cdecl NiDitherProperty_GetRTTI()', '// @fnv 0x00a9a640',
                 '''const NiRTTI* NiDitherProperty::GetRTTI() const
{
    return &ditherRTTI;
}

// @fnv 0x00dc9bc0
enum NiProperty::Type NiDitherProperty::GetType() const
{
    return DITHER;
}

''')
    text = block(text, 'void* __cdecl NiDitherProperty_CreateObject()', '// @fnv 0x00a9a5f0',
                 '''NiObject* __cdecl NiDitherProperty_CreateObject()
{
    return new NiDitherProperty();
}

''')
    text = block(text, 'NiCullingProperty* NiCullingProperty::NiDitherProperty_CreateClone(',
                 '// @fnv 0x00a9a670', '''NiObject* NiDitherProperty::MakeClone(CloningProcess& cloning)
{
    auto* dest = new NiDitherProperty();
    // 00A5D7A0 tail-calls 00A5C290, shared by all property subclasses.
    NiObjectNET::CopyMemberData(dest, cloning);
    dest->m_uFlags = m_uFlags;
    return dest;
}

// 00A95190 and 00A815C0 also serve other 16-bit flag properties.
void NiDitherProperty::LoadBinary(NiStream& stream)
{
    NiProperty::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0A000102)
        m_uFlags = stream.m_usNiPropertyFlags & 1;
    else
        FnvStartup::ReadStreamValue(stream, m_uFlags);
}

void NiDitherProperty::SaveBinary(NiStream& stream)
{
    NiObjectNET::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uFlags);
}

// 00A9A5B0 compares bit zero only after parent equality succeeds.
bool NiDitherProperty::IsEqual(NiObject* other) const
{
    return NiObjectNET::IsEqual(other) &&
           ((m_uFlags ^ static_cast<NiDitherProperty*>(other)->m_uFlags) & 1) == 0;
}

''')
    return block(text, 'void NiDitherProperty::AppendDitherSettings(', '\n}', '''void NiDitherProperty::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiProperty::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ditherRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString("m_bDither", (m_uFlags & 1) != 0));''')
