// 00A47CE0, 00A47F40, 00A48070: the same NiSequence crosses all three calls.
#include "fnv_win32_sequence_helper.h"
#include "NiStringExtraData.h"
#include "fnv_native_extradata.h"

void RemoveSequenceHelperExtra(NiObjectNET&, unsigned short);
void ClearSequenceHelperExtras(NiObjectNET&);

namespace {
NiSequence* ConvertLegacySequence(NiObject* object, const char* name)
{
    auto* source = static_cast<NiSequenceStreamHelper*>(object->DynamicCast(&NiSequenceStreamHelper::ms_RTTI));
    if (!source)
        return nullptr;
    auto* sequence = new NiSequence(name ? name : source->m_kName.m_kHandle, 12, 12);
    sequence->m_uiSequenceValue = 0;
    for (unsigned short i = 0; i < source->m_usExtraDataSize; ++i) {
        auto* extra = source->m_ppkExtra[i];
        auto* keys = extra ? static_cast<NiTextKeyExtraData*>(extra->DynamicCast(&NiTextKeyExtraData::ms_RTTI)) : nullptr;
        if (keys) {
            sequence->m_spTextKeyData = keys;
            RemoveSequenceHelperExtra(*source, i);
            break;
        }
    }
    NiPointer<NiTimeController> current(source->m_spControllers);
    for (unsigned i = 0; i < source->m_usExtraDataSize; ++i) {
        auto* extra = source->m_ppkExtra[i];
        auto* key = extra ? static_cast<NiStringExtraData*>(extra->DynamicCast(NiStringExtraDataRTTI())) : nullptr;
        auto* controller = current.m_pObject;
        auto* transform = controller ? static_cast<NiTransformController*>(
            controller->DynamicCast(&NiTransformController::ms_RTTI)) : nullptr;
        sequence->AddNameControllerPair(key->m_kString.m_kHandle, transform);
        NiPointer<NiTimeController> next(controller->m_spNext);
        controller->m_spNext = nullptr;
        current = next;
    }
    ClearSequenceHelperExtras(*source);
    return sequence;
}

void ReadKFSequence(NiStream& stream, unsigned index, NiPointer<NiSequence>& out, const char* name)
{
    NiPointer<NiSequence> result;
    if (index < stream.m_kTopObjects.m_uiSize) {
        auto* object = stream.m_kTopObjects.m_pBase[index].m_pObject;
        if (object) {
            if (stream.m_uiNifFileVersion < 0x04010003)
                result = ConvertLegacySequence(object, name);
            else
                result = static_cast<NiSequence*>(object->DynamicCast(&NiSequence::ms_RTTI));
        }
    }
    if (result.m_pObject && name)
        result.m_pObject->SetName(name);
    out = result;
}
}

void NiSequence::CreateFromKFFile(const char* path, unsigned index, NiPointer<NiSequence>& out, const char* name)
{
    NiStream stream;
    if (stream.Load(path))
        ReadKFSequence(stream, index, out, name);
    else
        out = nullptr;
}
