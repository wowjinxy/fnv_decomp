// TESObjectREFR::Load (0x0055af90). The PC DATA chunk stores position followed
// by rotation, whereas the object stores angle followed by position.
#include "fnv_native_tes_reference_record.h"
#include "ExtraAction.h"

namespace FnvReferenceRuntime {
void ClearForDeletedRecord(TESObjectREFR&);
bool LoadExtraChunk(TESObjectREFR&, TESFile&);
void ValidatePatrolScript(TESObjectREFR&);
}

#ifdef _M_IX86
#include "FnvWarning.h"
#else
void Warning(const char*, ...);
#endif

bool TESObjectREFR::LoadForm(TESFile* file)
{
    if (!file)
        return false;
    SetInitializationState(false);
    LoadRecordHeader(file);
    SetInitializationState(false);

    if (static_cast<const TESForm&>(*this).IsDeleted())
    {
        auto* persistentCell = m_Extra.GetPersistentCell();
        if (!FnvReferences::IsReconstructingPlacedForms())
            FnvReferenceRuntime::ClearForDeletedRecord(*this);
        m_Extra.BaseExtraList_RemoveAll(true);
        m_Extra.SetPersistentCell(persistentCell);
        return data.m_pPlacedObject != nullptr;
    }
    if (file->IsCurrentFormCompressed() && !file->GetDecompressedBuffer())
        return false;

    namespace RefRecord = FnvTES::ReferenceRecord;
    bool missingBase = false;
    for (unsigned tag = file->GetChunkID(); tag; tag = file->GetChunkID())
    {
        switch (tag)
        {
        case FnvTES::Tag('E', 'D', 'I', 'D'): {
            char text[512]{};
            const auto size = file->GetChunkSize();
            if (size >= sizeof text || !file->GetChunkData(text, 0) || !SetEditorID_AtRuntime(text))
                return false;
            break;
        }
        case FnvTES::Tag('O', 'B', 'N', 'D'):
            readOBNDSubRecord(file);
            break;
        case FnvTES::Tag('N', 'A', 'M', 'E'): {
            unsigned id;
            if (!file->GetChunkData(&id))
                return false;
            TESForm::RemapFormIDForFile(id, file);
            // Reconstruction keeps a replacement base form created by a save.
            if (auto* base = data.m_pPlacedObject)
                if (base->GetFormID() >= 0xff000000u && FnvReferences::IsReconstructingPlacedForms())
                    break;
            data.m_pPlacedObject = dynamic_cast<TESBoundObject*>(TESForm::GetFormByID(id));
            missingBase = !data.m_pPlacedObject;
            if (missingBase)
                Warning("MASTERFILE: Missing/Invalid base object (%08X) for reference (%08X)", id, GetFormID());
            break;
        }
        case FnvTES::Tag('D', 'A', 'T', 'A'): {
            if (missingBase)
                break;
            unsigned char bytes[RefRecord::TransformBytes];
            if (file->GetChunkSize() != sizeof bytes || !file->GetChunkData(bytes, sizeof bytes))
                return false;
            if (pLoadedData)
                MarkForDeletion(false);
            if (!RefRecord::DecodeTransform(bytes, sizeof bytes, file->IsEndianConversionRequired(),
                                            data.Location.components, data.Angle.components))
                return false;
            break;
        }
        case FnvTES::Tag('X', 'S', 'C', 'L'):
            if (!file->GetChunkData(&fRefScale))
                return false;
            break;
        case FnvTES::Tag('R', 'C', 'L', 'R'):
            break;
        case FnvTES::Tag('O', 'N', 'A', 'M'): {
            // 0x00572d50 passes bit 8 to ExtraDataList::SetAction.
            auto* action = dynamic_cast<ExtraAction*>(m_Extra.GetExtraData(0x0e));
            if (!action)
            {
                action = new ExtraAction;
                m_Extra.AddExtra(action);
            }
            action->eAction |= 8;
            break;
        }
        default:
            if (!FnvReferenceRuntime::LoadExtraChunk(*this, *file))
                return false;
            break;
        }
        if (!file->NextChunk())
            break;
    }
    FnvReferenceRuntime::ValidatePatrolScript(*this);
    return data.m_pPlacedObject != nullptr;
}
