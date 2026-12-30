"""Win32 NiInterpolator and NiKeyBasedInterpolator (PC tables 0109A924 / 01097054)."""
import re

from x86_bool_data import ANIM
from x86_doors import block, edit
from x86_fixed_string import MAIN

INTERP = ANIM + 'niinterpolator.cpp'
KEYED = ANIM + 'nikeybasedinterpolator_o2_variant.cpp'
LOOK = ANIM + 'nilookatinterpolator.cpp'


def interpolator(text, path):
    if path == 'include/NiInterpolator.h':
        text = edit(text, 'class NiAVObject;', 'class NiAVObject;\nclass NiAVObjectPalette;')
        text = edit(text, '    NiInterpolator();', '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    NiInterpolator();''')
        return block(text, '    virtual bool IsPoseValue();', '    virtual bool AlwaysUpdate', '''    virtual bool ResolveTargetObject(NiAVObjectPalette* palette);
    virtual bool PrepareForSequence();
''')
    if path == 'include/NiKeyBasedInterpolator.h':
        return edit(text, '    NiKeyBasedInterpolator() throw();', '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    NiKeyBasedInterpolator() throw();''')
    if path == 'include/NiLookAtInterpolator.h':
        text = edit(text, '    bool ResolveTargetObject(NiAVObjectPalette* pkPalette);', '')
        text = edit(text, '    virtual bool IsPoseValue();', '    bool ResolveTargetObject(NiAVObjectPalette*) override;')
        return edit(text, '    virtual bool IsTimeVarying();', '    bool PrepareForSequence() override;')
    if path == LOOK:
        return edit(text, 'bool __fastcall ResolveLookAtName(NiLookAtInterpolator* self)\n{',
                    'bool NiLookAtInterpolator::PrepareForSequence()\n{\n    auto* self = this;')
    if path == MAIN + 'nidefaultavobjectpalette.cpp':
        # The first call at A6EA40 is A88A40 -> A5D610, shared by multiple classes.
        return edit(text, '((NiInterpolator*)this)->NiInterpolator::LoadBinary(stream);',
                    'NiObject::LoadBinary(stream);')
    if path == ANIM + 'nirotkey.cpp':
        # Move A3CA30 and A3CA40 into the key-based owner.
        return block(text, 'void __cdecl FUN_00a57010();', 'struct FUN_00a3e9a0_src', '')
    if path == INTERP:
        addrs = re.findall(r'^// @fnv 0x(\w+)', text, re.M)
        if addrs != ['00a56ff0', '00a57030', '00a57070', '00a57010',
                     '00a570b0', '00a57050', '00a57020', '00a57080']:
            raise ValueError('Review NiInterpolator unit')
        return '#include "../../../../include/NiInterpolator.h"\n#include "fnv_win32_interpolator.inl"\n'
    if path != KEYED:
        return text
    text = block(text, 'extern "C" void __cdecl operator delete(', '// The shared class has no declaration', '''#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include <cfloat>
static_assert(sizeof(NiKeyBasedInterpolator) == 0xc);
const NiRTTI NiKeyBasedInterpolator::ms_RTTI("NiKeyBasedInterpolator", &NiInterpolator::ms_RTTI);
const NiRTTI* NiKeyBasedInterpolator::GetRTTI() const { return &ms_RTTI; }
NiKeyBasedInterpolator::~NiKeyBasedInterpolator() = default;
void NiKeyBasedInterpolator::LoadBinary(NiStream& stream) { NiInterpolator::LoadBinary(stream); }
void NiKeyBasedInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}

''')
    text = block(text, 'namespace fnv_00a3cbf0 {', '#include "../../../../include/NiAnimationKey.h"', '')
    text = block(text, 'extern float DAT_0109704c;', '// @fnv 0x00a3cac0', '')
    text = edit(text, 'fBeginKeyTime = DAT_0109704c;', 'fBeginKeyTime = FLT_MAX;')
    return edit(text, 'fEndKeyTime = DAT_01015f5c;', 'fEndKeyTime = -FLT_MAX;')
