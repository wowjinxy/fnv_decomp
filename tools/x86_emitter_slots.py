"""Native Win32 NiPSysEmitterCtlr slots (PC 010BD594)."""
from x86_doors import block, edit


SLOTS = '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void Stop() override;
    unsigned short GetTargetCount() const override;
    const char* GetTargetName(unsigned short) const override;
    using NiSingleInterpController::GetTargetIndex;
    unsigned short GetTargetIndex(const char*) const override;
    NiInterpolator* GetInterpolator(unsigned short) const override;
    void AdvanceControllerTime() override;
    NiInterpolator* GetInterpolatorAtIndex(unsigned short) override;
    void SetInterpolatorForTarget(NiInterpolator*, unsigned short) override;
    NiBlendInterpolator* GetBlendInterpolator(unsigned short, bool, bool, float, unsigned char) override;
    void SetActiveTimeRange(float, float) override;
    bool ControlsTransform(NiInterpolator*, unsigned short) const override;
'''

TARGETS = '''// FBAF50: 012024E8, parent 012027C8.
const NiRTTI NiPSysEmitterCtlr::ms_RTTI("NiPSysEmitterCtlr", &NiPSysModifierCtlr::ms_RTTI);

// @fnv 0x00c1c2f0
const NiRTTI* NiPSysEmitterCtlr::GetRTTI() const
{
    return &ms_RTTI;
}

// @fnv 0x00c1ba30
void NiPSysEmitterCtlr::Stop()
{
    m_fLastScaledTime = -FLT_MAX;
    NiTimeController::Stop();
}

// PC 011AE754/8. The fixed-string overload in slot 48 stays inherited.
static const char* const kEmitterTargets[] = { "BirthRate", "EmitterActive" };

// @fnv 0x00c1ba40
unsigned short NiPSysEmitterCtlr::GetTargetCount() const
{
    return 2;
}

// @fnv 0x00c1ba50
const char* NiPSysEmitterCtlr::GetTargetName(unsigned short index) const
{
    return index < 2 ? kEmitterTargets[index] : nullptr;
}

// @fnv 0x00c1ba80
unsigned short NiPSysEmitterCtlr::GetTargetIndex(const char* id) const
{
    if (::NiStricmp(id, kEmitterTargets[0]) == 0)
        return 0;
    if (::NiStricmp(id, kEmitterTargets[1]) == 0)
        return 1;
    return NiInterpController::INVALID_INDEX;
}

// @fnv 0x00c1bc90
NiInterpolator* NiPSysEmitterCtlr::GetInterpolator(unsigned short index) const
{
    if (index == 0)
        return m_spInterpolator.m_pObject;
    if (index == 1)
        return m_spEmitterActiveInterpolator.m_pObject;
    return nullptr;
}

// @fnv 0x00c1bcc0
void NiPSysEmitterCtlr::SetInterpolator(NiInterpolator* interpolator, unsigned short index)
{
    if (index == 0)
        m_spInterpolator = interpolator;
    else if (index == 1)
        m_spEmitterActiveInterpolator = interpolator;
}

// @fnv 0x00c1bad0
NiInterpolator* NiPSysEmitterCtlr::GetInterpolatorAtIndex(unsigned short index)
{
    static_assert(sizeof(NiFloatInterpolator) == 0x18 && sizeof(NiBoolInterpolator) == 0x18);
    if (index >= 2)
        return nullptr;
    void* storage = NiMemObject::operator new(0x18);
    if (!storage)
        return nullptr;
    if (index == 0)
        return ::new (storage) NiFloatInterpolator(0.0f);
    return ::new (storage) NiBoolInterpolator(false);
}

// Slot 54: D070A0 is ret 8; it does not assign either interpolator.
void NiPSysEmitterCtlr::SetInterpolatorForTarget(NiInterpolator*, unsigned short) {}

// Slot 60: A29680 is the same empty operation as slot 59.
void NiPSysEmitterCtlr::vf60() {}

// @fnv 0x00c1bb20
NiBlendInterpolator* NiPSysEmitterCtlr::GetBlendInterpolator(
    unsigned short index, bool managed, bool, float threshold, unsigned char size)
{
    static_assert(sizeof(NiBlendFloatInterpolator) == 0x34 && sizeof(NiBlendBoolInterpolator) == 0x34);
    if (index >= 2)
        return nullptr;
    void* storage = NiMemObject::operator new(0x34);
    if (!storage)
        return nullptr;
    if (index == 0)
        return ::new (storage) NiBlendFloatInterpolator(managed, threshold, size);
    return ::new (storage) NiBlendBoolInterpolator(managed, threshold, size);
}

// @fnv 0x00c1bbc0
void NiPSysEmitterCtlr::SetActiveTimeRange(float start, float end)
{
    NiSingleInterpController::SetActiveTimeRange(start, end);
    if (NiInterpolator* active = m_spEmitterActiveInterpolator.m_pObject)
        active->SetActiveTimeRange(start, end);
}

// @fnv 0x00c1c040
bool NiPSysEmitterCtlr::ControlsTransform(NiInterpolator* interpolator, unsigned short index) const
{
    if (!interpolator)
        return false;
    if (index == 0)
        return interpolator->IsKindOfType(&NiFloatInterpolator::ms_RTTI) ||
               interpolator->IsKindOfType(&NiBlendFloatInterpolator::ms_RTTI);
    if (index == 1)
        return interpolator->IsKindOfType(&NiBoolInterpolator::ms_RTTI) ||
               interpolator->IsKindOfType(&NiBlendBoolInterpolator::ms_RTTI);
    return false;
}

'''

STREAM = '''// @fnv 0x00c1be10
bool NiPSysEmitterCtlr::RegisterStreamables(NiStream& stream)
{
    if (!NiPSysModifierCtlr::RegisterStreamables(stream))
        return false;
    if (NiInterpolator* active = m_spEmitterActiveInterpolator.m_pObject)
        active->RegisterStreamables(stream);
    return true;
}

// @fnv 0x00c1be40
void NiPSysEmitterCtlr::SaveBinary(NiStream& stream)
{
    NiPSysModifierCtlr::SaveBinary(stream);
    stream.SaveLinkID(m_spEmitterActiveInterpolator.m_pObject);
}

// @fnv 0x00c1be60
bool NiPSysEmitterCtlr::IsEqual(NiObject* object) const
{
    if (!NiPSysModifierCtlr::IsEqual(object))
        return false;
    NiInterpolator* other = static_cast<NiPSysEmitterCtlr*>(object)->m_spEmitterActiveInterpolator.m_pObject;
    NiInterpolator* active = m_spEmitterActiveInterpolator.m_pObject;
    if (!other || !active)
        return other == active;
    return other->IsEqual(active);
}

// @fnv 0x00c1ce70
void NiPSysEmitterCtlr::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPSysModifierCtlr::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    if (NiInterpolator* active = m_spEmitterActiveInterpolator.m_pObject)
        active->GetViewerStrings(strings);
}

'''


def script_limits(text):
    # 5DE240/5DE2C0 each write a different word. Both script commands use
    # 5ACCB0, with the eighth parameter passed through as an offset pointer.
    text = edit(text, 'extern short DAT_011ae75c;', 'extern unsigned short DAT_011ae75c;')
    text = edit(text, 'extern unsigned short DAT_011afa9c;', 'unsigned short DAT_011afa9c = 100;')
    text = edit(text, 'void NiPSysEmitterCtlr_SetParticlesLimit(short value)',
                'void NiPSysEmitterCtlr_SetParticlesLimit(unsigned short value)')
    text = edit(text, 'void NiPSysEmitterCtlr_SetParticlesLimit(short);', '')
    text = edit(text, 'NiPSysEmitterCtlr_SetParticlesLimit((short)value);',
                'NiPSysEmitterCtlr_SetParticlesLimit(static_cast<unsigned short>(value));')
    # Same parse and unsigned-short guard; keep the distinct command and writer.
    first = text.index('// @fnv 0x005de1d0')
    command = text[first:text.index('\n}', first) + 2]
    command = edit(command, '0x005de1d0', '0x005de250', 2)
    command = edit(command, 'Cmd_SetEmitterParticleMax_Execute', 'Cmd_SetMPSParticleMax_Execute')
    command = edit(command, 'NiPSysEmitterCtlr_SetParticlesLimit',
                   'BSPSysMultiTargetEmitterCtlr_SetMaxParticlesPerEmitter')
    end = '}  // namespace fnv_005de250'
    text = block(text, 'namespace fnv_005de250 {', end, command)
    return edit(text, end, '')


def emitter_slots(text, path):
    if path == 'include/NiPSysEmitterCtlr.h':
        return edit(text, 'public:\n    bool TargetIsRequiredType()', 'public:\n' + SLOTS + '    bool TargetIsRequiredType()')
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        return script_limits(text)
    if path != 'src/gamebryo2.2/corelibs/niparticle/nipsysemitterctlr.cpp':
        return text
    text = '#define FNV_X86_POINTER_ASSIGN\n#include <cfloat>\n#include <cstdlib>\n' + text
    text = edit(text, '#include "nipsysemitterctlr_external.h"',
                '#include "NiRTTI.h"\n#include "NiViewerStrings.h"\nextern void* kVtbl_NiPSysEmitterCtlr;')
    text = edit(text, 'GetRandomNumber() / DAT_01029790 * DAT_01017a40',
                'static_cast<float>(std::rand() / 32767.0 * 100.0)', 2)
    text = edit(text, 'extern float DAT_01015f5c;', '')
    text = edit(text, 'extern unsigned short DAT_011ae75c;', 'unsigned short DAT_011ae75c = 15;')
    text = block(text, '// @fnv 0x00c1bbc0', 'extern int DAT_0109a864;', '')
    text = block(text, 'struct GlobalObjectO2_00a7b610;', 'void* __cdecl _NiMalloc(', TARGETS + STREAM)
    text = edit(text, 'DAT_01015f5c', '(-FLT_MAX)', 3)
    text = block(text, '// The shared emitter has no declaration for this operation;',
                 '// @fnv 0x00c1bc10', '')
    text = edit(text, 'void EmitterKeyTimeRange::UpdateKeyTimeRange()',
                'void NiPSysEmitterCtlr::AdvanceControllerTime()')
    text = block(text, 'namespace fnv_00c1be60 {', 'struct EmitterStandIn', '')
    return block(text, 'struct C040Node\n', 'struct ParticleAgeSet :', '')
