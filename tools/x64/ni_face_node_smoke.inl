#include "BSFaceGenAnimationData.h"
#include "BSFaceGenNiNode.h"
#include "face_node_bodies.inl"
#include "fnv_win32_face_node.inl"

// Not part of the isolated clone test. Production uses the morph and
// culling bodies in bsfacegenninode.cpp.
void BSFaceGenNiNode::UpdateDownwardPass(NiUpdateData&, unsigned) { std::abort(); }
void BSFaceGenNiNode::UpdateTransformAndBounds(NiUpdateData&) { std::abort(); }
void BSFaceGenNiNode::OnVisible(NiCullingProcess&) { std::abort(); }
void BSFaceGenNiNode::GetViewerStrings(NiViewerStringsArray*) { std::abort(); }
void BSFaceGenNiNode::FixSkinInstances(NiNode*, bool) { std::abort(); }

void checkFaceClone()
{
    const auto live = NiRefObject::ms_lObjectCount;
    {
        CloneTestTable clones;
        ProcessTable seen;
        auto* table = static_cast<TrackProcessMap*>(&seen);
        CloningProcess ctx{&clones, nullptr, NiObjectNET::COPY_NONE, '#'};
        std::memcpy(&ctx.m_pProcessMap, &table, sizeof(table));
        NiPointer<BSFaceGenNiNode> source(new BSFaceGenNiNode);
        assert(!source->GetAnimationData() && source->GetAnimationUpdate());
        assert(!source->GetFixedNormals() && !source->GetApplyRotToParent());
        assert(source->lastTime == -1 && !source->actor);
        auto m = source->GetBaseRotation();
        assert(m.m_pEntry[1][1] == 1 && m.m_pEntry[0][1] == 0);
        m.m_pEntry[2][0] = -0.5f;
        source->rotatedLastUpdate = false;
        source->SetBaseRotation(m);
        assert(source->rotatedLastUpdate && source->m_kLocal.m_Rotate.m_pEntry[2][0] == -0.5f);
        source->rotatedLastUpdate = false;
        source->SetAnimationUpdate(false);
        source->SetFixedNormals(true);
        source->SetApplyRotToParent(true);
        source->actor = &clones;
        source->forceBaseMorph = source->inDialogue = source->fieldEC = true;
        source->lastTime = 45.f;
        source->usingLoResHead = source->playerCharacter = true;
        source->CopyFaceMembers(nullptr, ctx);
        assert(!clones.assigned && !seen.used);
        NiPointer<NiObject> holder(source->MakeClone(ctx));
        auto* copy = static_cast<BSFaceGenNiNode*>(holder.m_pObject);
        assert(copy != source.m_pObject && copy->GetRTTI() == &BSFaceGenNiNode::ms_kRTTI);
        assert(clones.entries[0].m_val == copy && seen.used == 1 && seen.entries[0].m_key == source.m_pObject);
        assert(copy->GetFixedNormals() && !copy->GetAnimationUpdate() && !copy->rotatedLastUpdate);
        assert(copy->GetBaseRotation().m_pEntry[2][0] == -0.5f && copy->lastTime == 45.f);
        assert(copy->forceBaseMorph && copy->usingLoResHead && copy->playerCharacter);
        assert(!copy->GetApplyRotToParent() && !copy->inDialogue && !copy->fieldEC && !copy->actor);
    }
    assert(live == NiRefObject::ms_lObjectCount);
    std::puts("Win32 face node: rotation, selective copy and source processing passed");
}
