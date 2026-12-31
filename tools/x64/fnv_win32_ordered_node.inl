#include "BSOrderedNode.h"
#include "NiRTTI.h"
#include "fnv_equal_four.h"

// 00FBAA00: 01201F84 derives from 01204380, not directly from NiNode.
extern const NiRTTI cellBSNodeType;
namespace {
const NiRTTI orderedNodeType("BSOrderedNode", &cellBSNodeType);
}

const NiRTTI* BSOrderedNode::GetRTTI() const { return &orderedNodeType; }

// @fnv 0x00bc2bd0
BSOrderedNode::BSOrderedNode() : bound{}, staticBound(false) {}

// @fnv 0x00bc2cb0
NiObject* BSOrderedNode_CreateObject() { return new BSOrderedNode; }

// 00BC2E00 -> 00BC2C50: unlike BSNiNode::MakeClone this path doesn't
// refresh the world bound. Copy the sphere even in dynamic mode.
NiObject* BSOrderedNode::MakeClone(CloningProcess& process)
{
    auto* dest = new BSOrderedNode;
    BSNiNode::CopyMemberData(dest, &process);
    dest->bound = bound;
    dest->staticBound = staticBound;
    return dest;
}

// @fnv 0x00bc2d20
bool BSOrderedNode::IsEqual(NiObject* other) const
{
    if (!NiNode::IsEqual(other))
        return false;
    const auto* rhs = static_cast<const BSOrderedNode*>(other);
    return staticBound == rhs->staticBound &&
           (!staticBound || FnvScene::EqualFour(bound, rhs->bound));
}
