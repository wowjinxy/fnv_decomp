"""Win32: one face-node class at 010660DC, including its source-side post-clone."""
from x86_doors import block, edit


def face_node(text, path):
    if path == 'include/BSFaceGenAnimationData.h':
        return edit(text, '    void IncRefCount();\n    void DecRefCount();',
                    '    using NiRefObject::IncRefCount;\n    using NiRefObject::DecRefCount;')
    if path == 'include/BSFaceGenNiNode.h':
        text = edit(text, '    virtual void Unk_108();\n    virtual void Unk_10C();\n    virtual void Unk_110();',
                    '''    virtual NiMatrix3 GetBaseRotation();
    virtual void SetBaseRotation(const NiMatrix3&);
    virtual bool GetAnimationUpdate();''')
        text = edit(text, '    virtual void Unk_118();', '    virtual bool GetApplyRotToParent();')
        text = block(text, '    virtual void vf72();', '    void UpdateFaceGenAnimation(', '''    virtual char GetFixedNormals();
    virtual void SetFixedNormals(bool);
    virtual void FixSkinInstances(NiNode*, bool);
    NiObject* MakeClone(CloningProcess&) override;
    void CopyFaceMembers(BSFaceGenNiNode*, CloningProcess&);
    void UpdateDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateTransformAndBounds(NiUpdateData&) override;
    void OnVisible(NiCullingProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
''')
        return block(text, '    char padB0[0x26];', '};', '''    NiMatrix3 baseRotation;
    bool forceBaseMorph, fixedNormals, bAnimationUpdate, rotatedLastUpdate;
    bool bApplyRotationToParent;
    float lastTime;
    bool usingLoResHead, playerCharacter, inDialogue;
    unsigned char padE3;
    bool fieldE4;
    void* actor;
    bool fieldEC;
''')
    if path != 'src/fallout_shared/facegen/bsfacegenninode.cpp':
        return text

    # The local pointer assignment retained first; 66B0D0 and 6E5CC0 both
    # release first. Use the existing NiPointer bodies for both overloads.
    text = '#define FNV64_NIPOINTER_INLINE_BODIES\n' + block(
        text, 'template <class T> inline NiPointer<T>::~NiPointer()', '// @fnv 0x006629e0', '')
    text = edit(text, '    return spAnimationData;', '    return spAnimationData.m_pObject;')
    text = block(text, 'namespace fnv_00663a70 {', '}  // namespace fnv_00663a70', '')
    text = edit(text, '}  // namespace fnv_00663a70', '')
    text = block(text, 'struct FUN_00663ae0_shell : public BSFaceGenNiNode', '#if defined(_M_IX86)', '')
    text = edit(text, 'void FUN_00663ae0_shell::CullWithBoundAccum(NiCullingProcess* arCuller)\n{',
                'void BSFaceGenNiNode::OnVisible(NiCullingProcess& culler)\n{\n    auto* arCuller = &culler;')
    text = block(text, 'struct FUN_00662a40_shell\n', 'struct GlobalObject_0044f440', '')
    text = block(text, 'struct FUN_00662aa0_shell : BSFaceGenNiNode', 'class Actor;\nclass PlayerCharacter;', '')
    text = block(text, 'struct CloningProcess\n{\n};', '// ApplyParamValues candidate',
                 '#include "fnv_win32_face_node.inl"\n\n')
    text = block(text, '// @fnv 0x00662b00', 'struct S_00662e90_Result', '')
    text = block(text, 'extern const char DAT_01066238[];', 'struct DumpAnimation\n', '')
    text = block(text, 'struct DumpAnimation\n', 'const char* BSFaceGenManager_GetFaceGenExpressionText(int);', '')
    text = block(text, 'struct DumpNode\n', '    int i, k, buffer;', '''#include "NiViewerStrings.h"
void BSFaceGenNiNode::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiNode::GetViewerStrings(apStrings);
''')
    text = edit(text, 'DAT_011d5bf8.Modelloader_GetReferencedThis()', 'ms_kRTTI.m_pcName')
    text = edit(text, ', animationUpdate ? ', ', bAnimationUpdate ? ')
    text = edit(text, ', applyRotationToParent ? ', ', bApplyRotationToParent ? ')
    text = edit(text, 'apStrings->FUN_0096a610(', 'AppendViewerString(*apStrings, ', 16)
    text = edit(text, 'DAT_01066238, actor', '"pActor = %08X", reinterpret_cast<unsigned>(actor)')
    text = edit(text, 'actor->GetHavokWorldObjectCountInSceneGraph_0084e3a0()',
                '*reinterpret_cast<const unsigned*>(static_cast<const char*>(actor) + 0xc)')
    text = edit(text, 'animation.Modelloader_GetReferencedThis()', 'spAnimationData.m_pObject', 8)
    text = edit(text, '"spAnimationData = %08X", spAnimationData.m_pObject',
                '"spAnimationData = %08X", reinterpret_cast<unsigned>(spAnimationData.m_pObject)')
    text = edit(text, 'spAnimationData.m_pObject->v25(i)',
                'spAnimationData.m_pObject->GetExpressionWeight(static_cast<BS_FACEGEN_EXPRESSION>(i))', 2)
    text = edit(text, 'spAnimationData.m_pObject->v29(buffer)',
                'spAnimationData.m_pObject->GetPhonemeWeight(static_cast<BS_FACEGEN_PHONEME>(buffer))', 2)
    return text + '''
// 663A70 / 663AB0 call the same 663510 implementation; only the
// downward pass checks application culling before making the call.
void BSFaceGenNiNode::UpdateDownwardPass(NiUpdateData& update, unsigned flags)
{
    if (!GetAppCulled_00456610())
        reinterpret_cast<fnv_00663510::FUN_00663510_t*>(this)->BSFaceGenNiNode_UpdateMorphing(&update);
    NiNode::UpdateDownwardPass(update, flags);
}

void BSFaceGenNiNode::UpdateTransformAndBounds(NiUpdateData& update)
{
    reinterpret_cast<fnv_00663510::FUN_00663510_t*>(this)->BSFaceGenNiNode_UpdateMorphing(&update);
    NiNode::UpdateTransformAndBounds(update);
}

// 6642E0, slot 74. The recovered body still uses local skeleton views.
void BSFaceGenNiNode::FixSkinInstances(NiNode* root, bool warn)
{
    reinterpret_cast<FaceNode*>(this)->AttachBones(reinterpret_cast<SceneNode*>(root), warn);
}
'''
