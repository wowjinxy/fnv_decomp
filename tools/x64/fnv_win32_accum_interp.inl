// PC 01097AF4. Slot 20 seeds the previous key; slot 35 accumulates.
#include "BSRotAccumTransfInterpolator.h"
#include "NiRTTI.h"
#include "fnv_win32_transform_sample.h"
#include "fnv_win32_rotation_math.h"
#include <cstddef>

static_assert(sizeof(BSRotAccumTransfInterpolator) == 0x58);
static_assert(offsetof(BSRotAccumTransfInterpolator, PrevKeyRot) == 0x48);
static_assert(offsetof(NiAVObject, m_kLocal) + offsetof(NiTransform, m_Rotate) == 0x34);

// FB4E00 / A43AB0
const NiRTTI BSRotAccumTransfInterpolator::ms_RTTI("BSRotAccumTransfInterpolator", &NiTransformInterpolator::ms_RTTI);
const NiRTTI* BSRotAccumTransfInterpolator::GetRTTI() const { return &ms_RTTI; }

BSRotAccumTransfInterpolator::BSRotAccumTransfInterpolator()
    : NiTransformInterpolator(nullptr), PrevKeyRot(1.f, 0.f, 0.f, 0.f) {}
BSRotAccumTransfInterpolator::~BSRotAccumTransfInterpolator() = default;
NiObject* __cdecl CreateRotAccumTransfInterpolator() { return new BSRotAccumTransfInterpolator; }

NiObject* BSRotAccumTransfInterpolator::MakeClone(CloningProcess& process)
{
    auto* clone = new BSRotAccumTransfInterpolator;
    CopyMembers(clone, process);
    std::memcpy(&clone->PrevKeyRot, &PrevKeyRot, sizeof(PrevKeyRot));
    return clone;
}

// A43A70 through A43AA0 are jumps to the base, not new serialization.
void BSRotAccumTransfInterpolator::LoadBinary(NiStream& stream) { NiTransformInterpolator::LoadBinary(stream); }
bool BSRotAccumTransfInterpolator::RegisterStreamables(NiStream& stream)
{
    return NiTransformInterpolator::RegisterStreamables(stream);
}
void BSRotAccumTransfInterpolator::SaveBinary(NiStream& stream) { NiTransformInterpolator::SaveBinary(stream); }
bool BSRotAccumTransfInterpolator::IsEqual(NiObject* other) const { return NiTransformInterpolator::IsEqual(other); }

void BSRotAccumTransfInterpolator::LinkObject(NiStream& stream)
{
    NiTransformInterpolator::LinkObject(stream);
    auto* data = m_spData.m_pObject;
    if (data && data->m_usNumRotKeys)
        std::memcpy(&PrevKeyRot, reinterpret_cast<const char*>(data->m_pkRotationKeys) + 4, sizeof(PrevKeyRot));
}

bool BSRotAccumTransfInterpolator::UpdateTransform(float time, NiObjectNET* target, NiQuatTransform& output)
{
    return FnvTransform::Sample(*this, time, output, [&](NiQuatTransform& value, const NiQuaternion& sample) {
        if (target)
            FnvTransform::Store(value, FnvRotation::Accumulate(
                static_cast<NiAVObject*>(target)->m_kLocal.m_Rotate, sample, PrevKeyRot));
        else
            FnvTransform::Store(value, sample);
        std::memcpy(&PrevKeyRot, &sample, sizeof(sample));
    });
}
