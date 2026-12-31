"""NiPSysModifierCtlr: distinguish ordinary stream linking from post-link rebinding."""
from x86_doors import block, edit
from x86_particle_loaders import PARTICLE

_DECL = '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void PostLinkObject(NiStream&) override;
    void SetTarget(NiObjectNET*) override;
    bool TargetIsRequired(NiObjectNET*) const override;
    bool IsEqual(NiObject*) const override;
    void SaveBinary(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
'''

_METHODS = '''#include "NiGlobalStringTable.h"
#include "NiViewerStrings.h"
#include "fnv_win32_light_controller_types.h"
#include "fnv_win32_particle_cloning.h"

static_assert(sizeof(NiPSysModifierCtlr) == 0x40);
static_assert(offsetof(NiPSysModifierCtlr, m_pkModifier) == 0x3c);
static_assert(offsetof(NiPSysModifierCtlr, m_pkTarget) == 0x2c);
static_assert(offsetof(NiPSysModifier, m_kName) == 8);
const NiRTTI NiPSysModifierCtlr::ms_RTTI("NiPSysModifierCtlr", &FnvControllerTypes::Single);

// C31400: defined in niparticlesystem.inl. Receiver is the controller.
void __fastcall FindParticleModifier(NiPSysModifierCtlr*, void*);

// @fnv 0x00c31340
void NiPSysModifierCtlr::ProcessClone(CloningProcess& process)
{
    NiSingleInterpController::ProcessClone(process);
    NiObject* mapped = nullptr;
    process.m_pCloneMap->GetAt(this, mapped);
    auto* copy = static_cast<NiPSysModifierCtlr*>(mapped);
    if (m_pkTarget && copy->m_pkTarget) {
        process.m_pCloneMap->GetAt(m_pkModifier, mapped);
        copy->m_pkModifier = static_cast<NiPSysModifier*>(mapped);
    }
}

// @fnv 0x00c31500
void NiPSysModifierCtlr::SetTarget(NiObjectNET* target)
{
    m_pkModifier = nullptr;
    NiTimeController::SetTarget(target);
    if (m_pkTarget)
        FindParticleModifier(this, nullptr);
}

// @fnv 0x00c31530
bool NiPSysModifierCtlr::TargetIsRequired(NiObjectNET* target) const
{
    if (!target)
        return false;
    for (const NiRTTI* type = target->GetRTTI(); type; type = type->m_pkBaseRTTI) {
        if (type == &NiParticleSystem::ms_kRTTI) {
            return m_kModifierName.m_kHandle != NiGlobalStringTable::ms_pcEmptyString &&
                m_pkTarget && static_cast<NiParticleSystem*>(target)->GetModifier(m_kModifierName);
        }
    }
    return false;
}

// @fnv 0x00a57630
void NiPSysModifierCtlr::LinkObject(NiStream& stream)
{
    NiSingleInterpController::LinkObject(stream);
}

// @fnv 0x00c31590
void NiPSysModifierCtlr::PostLinkObject(NiStream& stream)
{
    NiObject::PostLinkObject(stream);
    if (m_pkTarget)
        FindParticleModifier(this, nullptr);
}

// @fnv 0x00a57130
void NiPSysModifierCtlr::SaveBinary(NiStream& stream)
{
    NiSingleInterpController::SaveBinary(stream);
    stream.WriteFixedString(m_kModifierName);
}

// @fnv 0x00a57780
bool NiPSysModifierCtlr::RegisterStreamables(NiStream& stream)
{
    return NiSingleInterpController::RegisterStreamables(stream);
}

// @fnv 0x00c313a0
bool NiPSysModifierCtlr::IsEqual(NiObject* object) const
{
    if (!NiSingleInterpController::IsEqual(object))
        return false;
    auto* other = static_cast<NiPSysModifierCtlr*>(object);
    if ((m_pkModifier == nullptr) != (other->m_pkModifier == nullptr))
        return false;
    if (m_pkModifier && !m_pkModifier->IsEqual(other->m_pkModifier))
        return false;
    return m_kModifierName.m_kHandle == other->m_kModifierName.m_kHandle;
}

// @fnv 0x00c315b0
void NiPSysModifierCtlr::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiSingleInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("Modifier Name", m_kModifierName.m_kHandle));
}

'''

_LOOKUP = '''// @fnv 0x00c1b0f0
NiPSysModifier* NiParticleSystem::GetModifier(const NiFixedString& name)
{
    auto* node = m_kModifiers.m_pkHead;
    while (node) {
        auto* modifier = node->m_element.m_pObject;
        node = node->m_pkNext;
        if (modifier && modifier->m_kName.m_kHandle == name.m_kHandle)
            return modifier;
    }
    return nullptr;
}

'''


def modifier_binding(text, path):
    if path == 'include/NiPSysModifierCtlr.h':
        return edit(text, '    virtual void LoadBinary(', _DECL + '    virtual void LoadBinary(')
    if path == PARTICLE + 'niparticlesystem.cpp':
        text = edit(text, 'extern const NiRTTI DAT_012027c8;', '')
        text = edit(text, '&DAT_012027c8, pkCtlr', '&NiPSysModifierCtlr::ms_RTTI, pkCtlr')
        return block(text, 'struct ModifierLookupItem', 'struct S_00c1b260_Data', _LOOKUP)
    if path == PARTICLE + 'nipsysmodifierboolctlr_o2_nood_variant.cpp':
        text = edit(text, '#include "nipsysmodifierboolctlr_packet.h"', '#include "NiPSysModifierCtlr.h"')
        return block(text, '// 54-byte covered span:', '\n}', '''// @fnv 0x00c31290
const NiRTTI* NiPSysModifierCtlr::GetRTTI() const
{
    return &ms_RTTI;''')
    if path != PARTICLE + 'nipsysmodifierctlr.cpp':
        return text
    text = edit(text, '#include "nipsysmodifierctlr_decls.h"', '')
    text = block(text, '// @fnv 0x00c31340', 'extern int DAT_010c08ac;', _METHODS)
    return block(text, 'namespace fnv_00c31530 {', 'static_assert(offsetof(NiPSysModifierCtlr, m_kModifierName)', '')
