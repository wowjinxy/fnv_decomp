// PC 0x00B4E150 (constructor), 0x00B4DEE0 and 0x00B4DF10 (stream
// slots are tail calls to NiNode). No extra fade fields appear in the NIF.
#include "NiRTTI.h"
#include "NiStream.h"
#include <limits>

namespace {
const NiRTTI kFadeNodeRTTI("BSFadeNode", &NiNode::ms_kRTTI);
}

BSFadeNode::BSFadeNode()
    : NiNode(0), fNearDistSqr((std::numeric_limits<float>::max)()), fFarDistSqr(fNearDistSqr),
      fLastFade(0), fCurrentFade(0), fBoundRadius(0), fTimeSinceUpdate(0), eMultType(0),
#if !defined(_M_IX86)
      iFrameCounter(0), // The PC constructor skips the word at +C8.
#endif
      pUserData(nullptr), pBoundArray(nullptr), ParentRoomList{}, ParentPortalList{}
{
    m_uFlags &= ~0x2c000u;
}

BSFadeNode::~BSFadeNode() = default;
const NiRTTI* BSFadeNode::GetRTTI() const { return &kFadeNodeRTTI; }
BSFadeNode* BSFadeNode::IsFadeNode() const { return const_cast<BSFadeNode*>(this); }
