"""Win32 face node field copy and 006E5CC0 reference order."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    copy = method(source('tools/x64/fnv_win32_face_node.inl'), 'void BSFaceGenNiNode::CopyFaceMembers(')
    check('face_node_copy', r'''
#include <cassert>
class CloningProcess {};
static int events;
struct NiNode {
    void CopyMemberData(NiNode*, CloningProcess&) { events = 1; }
};
struct BSFaceGenAnimationData {
    int refs = 1;
    void DecRefCount() { events = events * 10 + 2; --refs; }
    void IncRefCount() { events = events * 10 + 3; ++refs; }
};
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
// The scene test covers the actual face node and PC layout. This fixture
// isolates the production assignment, including both refcount callbacks.
struct BSFaceGenNiNode : NiNode {
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    int baseRotation;
    bool forceBaseMorph, fixedNormals, bAnimationUpdate, rotatedLastUpdate;
    bool bApplyRotationToParent;
    float lastTime;
    bool usingLoResHead, playerCharacter;
    void CopyFaceMembers(BSFaceGenNiNode*, CloningProcess&);
};
''' + copy + r'''
int main() {
    CloningProcess p;
    BSFaceGenAnimationData sourceRef, oldRef;
    BSFaceGenNiNode a{}, b{};
    a.spAnimationData.m_pObject = &sourceRef;
    b.spAnimationData.m_pObject = &oldRef;
    a.baseRotation = 37;
    a.forceBaseMorph = a.rotatedLastUpdate = a.playerCharacter = true;
    a.lastTime = 3.5f;
    b.bApplyRotationToParent = true;
    a.CopyFaceMembers(nullptr, p);
    assert(!events);
    a.CopyFaceMembers(&b, p);
    assert(events == 123 && oldRef.refs == 0 && sourceRef.refs == 2 && b.spAnimationData == a.spAnimationData);
    assert(b.baseRotation == 37 && b.forceBaseMorph && b.rotatedLastUpdate);
    assert(b.lastTime == 3.5f && b.playerCharacter && b.bApplyRotationToParent);
    a.CopyFaceMembers(&b, p);
    assert(events == 1 && sourceRef.refs == 2);
    a.spAnimationData = nullptr;
    a.CopyFaceMembers(&b, p);
    assert(events == 12 && sourceRef.refs == 0 && !b.spAnimationData.m_pObject);
}
''')


if __name__ == '__main__':
    run()
