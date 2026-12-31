#include "NiRTTI.h"

static_assert(sizeof(BSFaceGenNiNode) == 0xf0);
static_assert(offsetof(BSFaceGenNiNode, spAnimationData) == 0xac);
static_assert(offsetof(BSFaceGenNiNode, baseRotation) == 0xb0);
static_assert(offsetof(BSFaceGenNiNode, forceBaseMorph) == 0xd4);
static_assert(offsetof(BSFaceGenNiNode, bAnimationUpdate) == 0xd6);
static_assert(offsetof(BSFaceGenNiNode, bApplyRotationToParent) == 0xd8);
static_assert(offsetof(BSFaceGenNiNode, lastTime) == 0xdc);
static_assert(offsetof(BSFaceGenNiNode, inDialogue) == 0xe2);
static_assert(offsetof(BSFaceGenNiNode, fieldE4) == 0xe4);
static_assert(offsetof(BSFaceGenNiNode, actor) == 0xe8);
static_assert(offsetof(BSFaceGenNiNode, fieldEC) == 0xec);

const NiRTTI BSFaceGenNiNode::ms_kRTTI("BSFaceGenNiNode", &NiNode::ms_kRTTI);

// 6628C0: starts with matrix 011A9448. No store to +E4.
BSFaceGenNiNode::BSFaceGenNiNode()
    : NiNode(0), spAnimationData(nullptr), forceBaseMorph(false), fixedNormals(false),
      bAnimationUpdate(true), rotatedLastUpdate(true), bApplyRotationToParent(false),
      lastTime(-1.f), usingLoResHead(false), playerCharacter(false), inDialogue(false),
      actor(nullptr), fieldEC(false)
{
    for (unsigned row = 0; row < 3; ++row)
        for (unsigned col = 0; col < 3; ++col)
            baseRotation.m_pEntry[row][col] = row == col ? 1.f : 0.f;
}

// 662B00: clear borrowed actor before releasing animation data.
BSFaceGenNiNode::~BSFaceGenNiNode() { actor = nullptr; }

NiMatrix3 BSFaceGenNiNode::GetBaseRotation() { return baseRotation; }
void BSFaceGenNiNode::SetBaseRotation(const NiMatrix3& rotation)
{
    baseRotation = rotation;
    rotatedLastUpdate = true;
    m_kLocal.m_Rotate = GetBaseRotation(); // 662B70 calls slot 66 then 43FA80.
}
bool BSFaceGenNiNode::GetAnimationUpdate() { return bAnimationUpdate; }
bool BSFaceGenNiNode::GetApplyRotToParent() { return bApplyRotationToParent; }
char BSFaceGenNiNode::GetFixedNormals() { return fixedNormals; }
void BSFaceGenNiNode::SetFixedNormals(bool fixed) { fixedNormals = fixed; }

// 663C30: no copy of D8, E2, E4, E8 or EC.
void BSFaceGenNiNode::CopyFaceMembers(BSFaceGenNiNode* dest, CloningProcess& process)
{
    if (!dest)
        return;
    NiNode::CopyMemberData(dest, process);
    dest->spAnimationData = spAnimationData;
    dest->baseRotation = baseRotation;
    dest->forceBaseMorph = forceBaseMorph;
    dest->fixedNormals = fixedNormals;
    dest->bAnimationUpdate = bAnimationUpdate;
    dest->rotatedLastUpdate = rotatedLastUpdate;
    dest->lastTime = lastTime;
    dest->usingLoResHead = usingLoResHead;
    dest->playerCharacter = playerCharacter;
}

// 663B80: slot 26 is called on the source, not on the new node.
NiObject* BSFaceGenNiNode::MakeClone(CloningProcess& process)
{
    auto* copy = new BSFaceGenNiNode;
    CopyFaceMembers(copy, process);
    ProcessClone(process);
    return copy;
}
