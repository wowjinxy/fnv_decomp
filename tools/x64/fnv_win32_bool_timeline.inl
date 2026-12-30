// PC 01099FB4. Only identity, clone, viewer and evaluation differ from the base.
#include <cstddef>
#include "NiRTTI.h"
#include "NiViewerStrings.h"

static_assert(sizeof(NiBoolTimelineInterpolator) == 0x20);
static_assert(offsetof(NiBoolTimelineInterpolator, m_uiPreviousIdx) == 0x18);
static_assert(offsetof(NiBoolTimelineInterpolator, m_bPreviousValue) == 0x1c);

const NiRTTI NiBoolTimelineInterpolator::ms_RTTI("NiBoolTimelineInterpolator", &NiBoolInterpolator::ms_RTTI);
const NiRTTI* NiBoolTimelineInterpolator::GetRTTI() const { return &ms_RTTI; }

NiObject* __cdecl NiBoolTimelineInterpolator_CreateObject() { return new NiBoolTimelineInterpolator; }
NiBoolTimelineInterpolator::NiBoolTimelineInterpolator() throw()
    : NiBoolInterpolator(static_cast<void*>(nullptr)), m_uiPreviousIdx(0), m_bPreviousValue(0) {}
NiBoolTimelineInterpolator::NiBoolTimelineInterpolator(NiBoolData* data)
    : NiBoolInterpolator(data), m_uiPreviousIdx(0), m_bPreviousValue(0) {}
NiBoolTimelineInterpolator::~NiBoolTimelineInterpolator() throw() = default;

NiObject* NiBoolTimelineInterpolator::MakeClone(CloningProcess& cloning)
{
    auto* object = new NiBoolTimelineInterpolator;
    NiBoolInterpolator::CopyMembers(object, cloning);
    return object;
}

void NiBoolTimelineInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBoolInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
