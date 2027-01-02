// PC shader controllers, registered by B4F1A0. Shared nonvirtual helpers
// keep the original NiFloatInterpController inheritance and slot order.
#include "fnv_win32_light_controller_types.h"
#include "NiViewerStrings.h"
#include "NiStream.h"
#include <cstddef>
#include <new>

extern const float NiInterpController_INVALID_TIME;
static_assert(offsetof(NiStream, m_uiNifFileVersion) == 0xd8);
static_assert(offsetof(NiMaterialProperty, m_fEmitMult) == 0x40);
static_assert(offsetof(NiMaterialProperty, m_uiRevID) == 0x44);
static_assert(offsetof(BSShaderPPLightingProperty, fRefractionPower) == 0xe0);
static_assert(offsetof(BSShaderPPLightingProperty, iRefractionFirePeriod) == 0xe4);

namespace {
template<class T> T* NewShaderController()
{
    static_assert(sizeof(T) == 0x38);
    void* storage = NiMemObject::operator new(sizeof(T));
    return storage ? ::new (storage) T : nullptr;
}

// BC3080, BC3290, BC34C0 all reach A36250, then slots 53 and 39.
// Don't cache the target across sampling: the controller reads it again.
bool SampleShaderController(NiFloatInterpController& c, NiUpdateData& update, float& value)
{
    if (c.m_uiObjectFlags & 0x20)
        c.m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (c.DontDoUpdate(update.fTime) &&
             (!c.m_spInterpolator.m_pObject || !c.m_spInterpolator.m_pObject->AlwaysUpdate()))
        return false;
    return c.m_spInterpolator.m_pObject &&
           c.m_spInterpolator.m_pObject->UpdateFloat(c.m_fScaledTime, c.m_pkTarget, value);
}

// BC3540 is shared by all three. Only refraction uses A44D20 during load.
void LinkShaderController(NiFloatInterpController& c, NiStream& stream)
{
    c.NiFloatInterpController::LinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
    {
        auto* data = static_cast<NiFloatData*>(stream.GetLoadedObject());
        c.m_spInterpolator = new NiFloatInterpolator(data);
        c.m_spInterpolator.m_pObject->Collapse();
    }
}
}

// BC3190 / 010BA858 / FBAA30
class BSMaterialEmittanceMultController final : public NiFloatInterpController
{
public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    NiObject* MakeClone(CloningProcess& process) override
    {
        auto* clone = NewShaderController<BSMaterialEmittanceMultController>();
        NiFloatInterpController::CopyMemberData(clone, &process);
        return clone;
    }
    void LinkObject(NiStream& stream) override { LinkShaderController(*this, stream); }
    void GetViewerStrings(NiViewerStringsArray* strings) override
    {
        NiFloatInterpController::GetViewerStrings(strings);
        AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    }
    bool TargetIsRequired(NiObjectNET* target) const override
    {
        return HasControllerProperty(target, NiMaterialProperty::ms_RTTI);
    }
    void UpdateFloatValue(float* value) override
    {
        *value = static_cast<NiMaterialProperty*>(m_pkTarget)->m_fEmitMult;
    }
    void Update(NiUpdateData& update) override
    {
        float value;
        if (!SampleShaderController(*this, update, value))
            return;
        auto* material = static_cast<NiMaterialProperty*>(m_pkTarget);
        ++material->m_uiRevID;
        material->m_fEmitMult = value;
    }
};

const NiRTTI BSMaterialEmittanceMultController::ms_RTTI(
    "BSMaterialEmittanceMultController", &FnvControllerTypes::Float);

NiObject* __cdecl BSMaterialEmittanceMultController_CreateObject()
{
    return NewShaderController<BSMaterialEmittanceMultController>();
}

// BC33F0 / 010BA948 / FBAA60
class BSRefractionFirePeriodController final : public NiFloatInterpController
{
public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    NiObject* MakeClone(CloningProcess& process) override
    {
        auto* clone = NewShaderController<BSRefractionFirePeriodController>();
        NiFloatInterpController::CopyMemberData(clone, &process);
        return clone;
    }
    void LoadBinary(NiStream& stream) override
    {
        NiFloatInterpController::LoadBinary(stream);
        if (stream.m_uiNifFileVersion < 0x0a010068)
            stream.ReadLinkID();
    }
    void LinkObject(NiStream& stream) override { LinkShaderController(*this, stream); }
    void GetViewerStrings(NiViewerStringsArray* strings) override
    {
        NiFloatInterpController::GetViewerStrings(strings);
        AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    }
    bool TargetIsRequired(NiObjectNET* target) const override
    {
        return HasControllerProperty(target, BSShaderPPLightingProperty::ms_RTTI);
    }
    void UpdateFloatValue(float* value) override
    {
        *value = static_cast<float>(static_cast<BSShaderPPLightingProperty*>(m_pkTarget)->iRefractionFirePeriod);
    }
    void Update(NiUpdateData& update) override
    {
        float value;
        if (!SampleShaderController(*this, update, value))
            return;
        // Round away from zero at ties, with a float store before truncation.
        value += value > 0.0f ? 0.5f : -0.5f;
        static_cast<BSShaderPPLightingProperty*>(m_pkTarget)->iRefractionFirePeriod = static_cast<int>(value);
    }
};

const NiRTTI BSRefractionFirePeriodController::ms_RTTI(
    "BSRefractionFirePeriodController", &FnvControllerTypes::Float);

NiObject* __cdecl BSRefractionFirePeriodController_CreateObject()
{
    return NewShaderController<BSRefractionFirePeriodController>();
}

// BC36A0 / 010BAA38 / FBAA90
class BSRefractionStrengthController final : public NiFloatInterpController
{
public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    NiObject* MakeClone(CloningProcess& process) override
    {
        auto* clone = NewShaderController<BSRefractionStrengthController>();
        NiFloatInterpController::CopyMemberData(clone, &process);
        return clone;
    }
    void LoadBinary(NiStream& stream) override
    {
        NiFloatInterpController::LoadBinary(stream);
        if (stream.m_uiNifFileVersion < 0x0a010068)
            stream.ReadLinkID();
    }
    void LinkObject(NiStream& stream) override { LinkShaderController(*this, stream); }
    void GetViewerStrings(NiViewerStringsArray* strings) override
    {
        NiFloatInterpController::GetViewerStrings(strings);
        AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    }
    bool TargetIsRequired(NiObjectNET* target) const override
    {
        return HasControllerProperty(target, BSShaderPPLightingProperty::ms_RTTI);
    }
    void UpdateFloatValue(float* value) override
    {
        *value = static_cast<BSShaderPPLightingProperty*>(m_pkTarget)->fRefractionPower;
    }
    void Update(NiUpdateData& update) override
    {
        float value;
        if (!SampleShaderController(*this, update, value))
            return;
        static_cast<BSShaderPPLightingProperty*>(m_pkTarget)->SetRefractionPower(value);
    }
};

const NiRTTI BSRefractionStrengthController::ms_RTTI(
    "BSRefractionStrengthController", &FnvControllerTypes::Float);

NiObject* __cdecl BSRefractionStrengthController_CreateObject()
{
    return NewShaderController<BSRefractionStrengthController>();
}
