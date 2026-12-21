// Retail object-reference accessors. Use the native members, including the
// TESChildCell override whose receiver is adjusted by the compiler.
#include "TESFile.h"
#include "TESObjectCELL.h"
#include "TESBoundObject.h"
#include "TESWorldSpace.h"

// 0055d760 uses a local reconstruction of the TESObjectREFR receiver.
static void FnvIndexMarkerFromInit(void* receiver)
{
    auto* ref = static_cast<TESObjectREFR*>(receiver);
    if (auto* world = ref->GetParentWorldSpace())
        world->AddMultiBoundRef(ref);
}

namespace FnvReferences {
bool CanTreatPluginReferenceAsPersistent();
bool IsReadingMasterReferences();
bool IsReconstructingPlacedForms();
}
namespace FnvReferenceRuntime {
void ParentCellChanged(TESObjectREFR&, TESObjectCELL*);
void ResetLoadedData(TESObjectREFR&, bool release);
void DestroyReference(TESObjectREFR&);
}

TESChildCell::TESChildCell() = default; // 0x00533240

TESObjectREFR::TESObjectREFR() // 0x0055a2f0
    : pRandomSound(nullptr), data{}, fRefScale(1.0f), pParentCell(nullptr), pLoadedData(nullptr)
{
    SetFormType(static_cast<ENUM_FORM_ID>(0x3a));
    data.m_pPlacedObject = nullptr;
    InitializeComponent();
}

TESObjectREFR::~TESObjectREFR()
{
    // The live destructor also detaches scripts, collision, and process state.
    // Keep that requirement explicit; no call through the x86 receiver.
    FnvReferenceRuntime::DestroyReference(*this);
}

void TESObjectREFR::InitializeComponent() // 0x0055ac90
{
    data.Location.x = data.Location.y = data.Location.z = 0.0f;
    data.Angle.x = data.Angle.y = data.Angle.z = 0.0f;
    fRefScale = 1.0f;
    if (pLoadedData)
        FnvReferenceRuntime::ResetLoadedData(*this, !FnvReferences::IsReconstructingPlacedForms());
}

TESObjectCELL* TESObjectREFR::GetParentCell() { return pParentCell; } // 0x008d6f30
TESObjectCELL* TESObjectREFR::GetParentCell() const { return pParentCell; }
TESBoundObject* TESObjectREFR::GetObjectReference() const { return data.m_pPlacedObject; } // 0x007af430
TESBoundObject* TESObjectREFR::GetObjectReference() { return data.m_pPlacedObject; }
// Legacy reference callers use the save-buffer spelling for the same placed object read.
TESBoundObject* TESObjectREFR::BGSSaveFormBuffer_GetForm() { return GetObjectReference(); }
const ExtraDataList* TESObjectREFR::GetExtra() const { return &m_Extra; } // 0x005d43c0
ExtraDataList* TESObjectREFR::GetExtraData() { return &m_Extra; }
bool TESObjectREFR::IsDeleted() { return static_cast<const TESForm&>(*this).IsDeleted(); }
ExtraDataList* TESObjectREFR::BSFile_GetDevice() { return GetExtraData(); }
bool TESObjectREFR::SetEditorID_AtRuntime(const char*) { return true; } // Retail slot 0x4d, 0x00401290; refs don't retain EDID.
NiPoint3* TESObjectREFR::GetPos() const { return const_cast<NiPoint3*>(&data.Location); } // 0x00436aa0
NiPoint3* TESObjectREFR::GetPos() { return static_cast<const TESObjectREFR&>(*this).GetPos(); }
const NiPoint3& TESObjectREFR::GetAngleOnReference() const { return data.Angle; }

bool TESObjectREFR::MustBeVisibleDistant() // 0x00564e60
{
    const auto* base = GetObjectReference();
    return (iFormFlags & 0x8000) || (base && (base->iFormFlags & 0x8000));
}

void TESObjectREFR::SetParentCell(TESObjectCELL* cell) // 0x00575bb0
{
    pParentCell = cell;
    if (pLoadedData || !FnvReferences::IsReadingMasterReferences())
        FnvReferenceRuntime::ParentCellChanged(*this, cell);
}

bool TESObjectREFR::GetReferencePersistence() // 0x005653d0
{
    auto* file = GetFile(-1);
    // 0x0047c850 (legacy save loading) always returns false on retail PC.
    return (iFormFlags & 0x400) || (file && !file->IsMasterFile() &&
        FnvReferences::CanTreatPluginReferenceAsPersistent());
}

TESObjectCELL* TESObjectREFR::GetSaveParentCell() // 0x00575dc0
{
    if ((GetReferencePersistence() || IsTemporary()) && (!pParentCell || !pParentCell->IsCellInterior()))
        return m_Extra.GetPersistentCell();
    return pParentCell;
}

TESWorldSpace* TESObjectREFR::GetParentWorldSpace() const // 0x00575d70
{
    auto* cell = pParentCell;
    if (!cell)
        cell = const_cast<TESObjectREFR*>(this)->GetSaveParentCell();
    return cell ? cell->GetParentWorldSpace() : nullptr;
}

TESWorldSpace* TESObjectREFR::GetParentWorldSpace()
{
    return static_cast<const TESObjectREFR&>(*this).GetParentWorldSpace();
}
