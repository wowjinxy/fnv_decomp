// A42F60/A42F90, table 01097904: a tread blend accepts transforms,
// but unlike NiBlendTransformInterpolator does not advertise slot 46.
#include "BSBlendTreadTransfInterpolator.h"
#include "BSTreadTransfInterpolator.h"
#include "fnv_win32_transform_channels.h"
#include "NiRTTI.h"
#include "niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"

static_assert(sizeof(BSBlendTreadTransfInterpolator) == 0x34);
static_assert(offsetof(BSBlendTreadTransfInterpolator, fCurrLerp) == 0x30);
static_assert(offsetof(BSTreadTransfInterpolator, fDiffLerp) == 0x18);

const NiRTTI BSBlendTreadTransfInterpolator::ms_RTTI("BSBlendTreadTransfInterpolator", &NiBlendInterpolator::ms_RTTI);
const NiRTTI* BSBlendTreadTransfInterpolator::GetRTTI() const { return &ms_RTTI; }
BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator() : fCurrLerp(0.f) {}

NiObject* __cdecl BSBlendTreadTransfInterpolator_CreateObject() { return new BSBlendTreadTransfInterpolator; }

// A42FF0: phase survives cloning but isn't part of the streamed parent state.
NiObject* BSBlendTreadTransfInterpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new BSBlendTreadTransfInterpolator;
    NiBlendInterpolator::CopyMembers(dest, process);
    dest->fCurrLerp = fCurrLerp;
    return dest;
}
