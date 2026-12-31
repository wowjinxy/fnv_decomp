#include "NiBillboardNode.h"
#include "NiRTTI.h"

static_assert(sizeof(NiBillboardNode) == 0xb4);
static_assert(offsetof(NiBillboardNode, m_usFlags) == 0xac);
static_assert(offsetof(NiBillboardNode, m_fSavedTime) == 0xb0);

const NiRTTI NiBillboardNode::ms_kRTTI("NiBillboardNode", &NiNode::ms_kRTTI);

// 51CF00 sets mode 1 and bit 3; A7E770 and A7E710 set them in one store.
NiBillboardNode::NiBillboardNode() : NiNode(0), m_usFlags(9), m_fSavedTime(0) {}
NiBillboardNode::~NiBillboardNode() = default;

// @fnv 0x00a7e770
NiObject* __cdecl NiBillboardNode_CreateObject()
{
    return new NiBillboardNode;
}
