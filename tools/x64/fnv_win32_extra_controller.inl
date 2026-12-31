// PC 0109AA14: NiExtraDataController. A572A0 initializes the name
// and cached pointer; A572D0 destroys them in reverse order.
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiRefObject_inline.h"
#include "NiPointer.h"
#include "NiExtraDataController.h"
#include "NiPSysModifierCtlr.h"
#include "NiStream.h"
#include "NiViewerStrings.h"
#include "fnv_win32_particle_cloning.h"
#include "fnv_win32_light_controller_types.h"
#include <cstddef>

static_assert(sizeof(NiExtraDataController) == 0x40);
static_assert(offsetof(NiExtraDataController, m_pkTarget) == 0x2c);
static_assert(offsetof(NiExtraDataController, m_spInterpolator) == 0x34);
static_assert(offsetof(NiExtraDataController, m_kExtraDataName) == 0x38);
static_assert(offsetof(NiExtraDataController, m_spExtraData) == 0x3c);
static_assert(offsetof(NiExtraData, m_kName) == 8);
static_assert(offsetof(NiObjectNET, m_ppkExtra) == 0x10);
static_assert(offsetof(NiObjectNET, m_usExtraDataSize) == 0x14);

namespace FnvStartup { extern const NiRTTI NiObjectNETRTTI; }
const NiRTTI NiExtraDataController::ms_RTTI("NiExtraDataController", &FnvControllerTypes::Single);
const NiRTTI* NiExtraDataController::GetRTTI() const { return &ms_RTTI; }

// A57240: the cache belongs to the controller, not to its target.
void NiExtraDataController::GetExtraDataPointerFromName()
{
    m_spExtraData = m_pkTarget->GetExtraData(m_kExtraDataName);
}

void NiExtraDataController::SetTarget(NiObjectNET* target)
{
    m_spExtraData = nullptr;
    NiTimeController::SetTarget(target);
    if (m_pkTarget)
        GetExtraDataPointerFromName();
}

void NiExtraDataController::PostLinkObject(NiStream& stream)
{
    NiObject::PostLinkObject(stream);
    if (m_pkTarget)
        GetExtraDataPointerFromName();
}

// A57380 scans the candidate directly, not the binding or the sorted lookup.
bool NiExtraDataController::TargetIsRequired(NiObjectNET* candidate) const
{
    auto* type = candidate ? candidate->GetRTTI() : nullptr;
    while (type && type != &FnvStartup::NiObjectNETRTTI)
        type = type->m_pkBaseRTTI;
    if (!type || m_kExtraDataName.m_kHandle == NiGlobalStringTable::ms_pcEmptyString)
        return false;
    for (unsigned i = 0; i < candidate->m_usExtraDataSize; ++i)
        if (candidate->m_ppkExtra[i]->m_kName.m_kHandle == m_kExtraDataName.m_kHandle)
            return true;
    return false;
}

bool NiExtraDataController::IsEqual(NiObject* object) const
{
    if (!NiSingleInterpController::IsEqual(object))
        return false;
    auto* other = static_cast<NiExtraDataController*>(object);
    auto* data = m_spExtraData.m_pObject;
    auto* rhs = other->m_spExtraData.m_pObject;
    if ((data == nullptr) != (rhs == nullptr) || (data && !data->IsEqual(rhs)))
        return false;
    return m_kExtraDataName.m_kHandle == other->m_kExtraDataName.m_kHandle;
}

// C312F0 copies the name but neither the cached object nor the computed ID.
void NiExtraDataController::CopyMemberData(NiExtraDataController* copy, CloningProcess& process)
{
    NiSingleInterpController::CopyMemberData(copy, process);
    auto name = m_kExtraDataName.m_kHandle;
    if (name != copy->m_kExtraDataName.m_kHandle)
    {
        NiGlobalStringTable::IncRefCount(name);
        NiGlobalStringTable::DecRefCount(copy->m_kExtraDataName.m_kHandle);
        copy->m_kExtraDataName.m_kHandle = name;
    }
}

void NiExtraDataController::ProcessClone(CloningProcess& process)
{
    NiSingleInterpController::ProcessClone(process);
    NiObject* mapped = nullptr;
    process.m_pCloneMap->GetAt(this, mapped);
    auto* copy = static_cast<NiExtraDataController*>(mapped);
    if (m_pkTarget && copy->m_pkTarget)
    {
        process.m_pCloneMap->GetAt(m_spExtraData.m_pObject, mapped);
        copy->m_spExtraData = static_cast<NiExtraData*>(mapped);
    }
}

// A571A0 is shared with the particle controller, whose +38 is a modifier name.
static void ReadBindingName(NiStream& stream, NiFixedString& name)
{
    if (stream.m_uiNifFileVersion < 0x14010001)
        stream.ReadFixedString(name);
    else
        stream.ReadStringTableEntry(name);
}

void NiPSysModifierCtlr::LoadBinary(NiStream& stream)
{
    NiSingleInterpController::LoadBinary(stream);
    ReadBindingName(stream, m_kModifierName);
}

void NiExtraDataController::LoadBinary(NiStream& stream)
{
    NiSingleInterpController::LoadBinary(stream);
    ReadBindingName(stream, m_kExtraDataName);
}

void NiExtraDataController::SaveBinary(NiStream& stream)
{
    NiSingleInterpController::SaveBinary(stream);
    stream.WriteFixedString(m_kExtraDataName);
}

bool NiExtraDataController::RegisterStreamables(NiStream& stream)
{
    if (!NiSingleInterpController::RegisterStreamables(stream))
        return false;
    stream.RegisterFixedString(m_kExtraDataName);
    return true;
}

void NiExtraDataController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiSingleInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("Extra Data Name", m_kExtraDataName.m_kHandle));
}
