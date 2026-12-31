"""Restore the screen-space LOD stream type for Win32, distinct from range LOD."""
from x86_doors import block, edit
from x86_scene_defaults import SDM


def screen_lod(text, path):
    if path == 'src/gamebryo2.2/corelibs/niconsolerenderer/nidynamicgeometrygroup.cpp':
        # A93DF5 calls A93C50 on the switch node's unsigned revision array.
        # Emit the existing sparse RemoveAt body, not a pointer-array alias.
        anchor = 'template NiVBDynamicSet* DynamicSetArray::RemoveAt(unsigned int);'
        return edit(text, anchor, anchor + '\n'
                    'template unsigned NiTArray<unsigned, NiTMallocInterface<unsigned>>::RemoveAt(unsigned);')
    if path == 'src/bsshader/shadowscenenode.cpp':
        # Both B5C4F3 and B5C61E test 011F5EB4, not the LOD subclass.
        text = block(text, 'struct FUN_00b5aa40_self\n{\n    unsigned char pad0[0xa0];',
                     '// Walks the linked list from self->head and counts nodes',
                     '#include "NiSwitchNode.h"\n#include "fnv_win32_switch_child.inl"\n\n')
        text = edit(text, 'extern NiRTTI g_011f5f1c_arg1;\n', '')
        text = block(text, 'struct DynCastHelper\n{\n    NiObject* DynamicCast(const void*);\n};\nstruct FUN_00b5aa40_self',
                     'bool ShadowSceneNode_UpdateQueuedObjectLighting(', '')
        text = block(text, 'struct SW5\n{', 'bool ShadowSceneNode_UpdateQueuedObjectLightingList(', '')
        text = block(text, '    FUN_00b5aa40_self* pSwitch = pNode ?', '    if (pSwitch)',
                     '''    auto* pSwitch = pNode ? static_cast<NiSwitchNode*>(
        reinterpret_cast<NiObject*>(pNode)->DynamicCast(&NiSwitchNode::ms_kRTTI)) : nullptr;
''')
        text = edit(text, 'pSwitch->NiSwitchNode_GetActiveChild()',
                    'reinterpret_cast<AVObj_b5c490*>(pSwitch->GetActiveChild())')
        text = block(text, '        SW5* sw;', '            if (child)',
                     '''        auto* sw = node ? static_cast<NiSwitchNode*>(
            reinterpret_cast<NiObject*>(node)->DynamicCast(&NiSwitchNode::ms_kRTTI)) : nullptr;
        if (sw)
        {
            AV5* child = reinterpret_cast<AV5*>(sw->GetActiveChild());
''')
        return text
    if path == 'src/gamebryo2.2/corelibs/nicollision/nicollisiontraversals.cpp':
        text = '#include "NiRTTI.h"\n#include "NiSwitchNode.h"\n' + text
        text = block(text, 'extern int DAT_011f5eb4;', 'struct ItemOwner', '')
        text = edit(text, 'virtual NicollisiontraversalsListNodeView* v08();', 'virtual const NiRTTI* v08();')
        return block(text, '        NicollisiontraversalsListNodeView* node = pkNode->v08();',
                     '    bool result = false;', '''        for (auto* type = pkNode->v08(); type; type = type->m_pkBaseRTTI)
        {
            if (type == &NiSwitchNode::ms_kRTTI)
                return NiCollisionTraversals_FindIntersectionsSwitchNode(kOrigin, kDir, kPick, pkNode);
        }
    }

''')
    if path == 'src/gamebryo2.2/corelibs/nimain/ninode.cpp':
        return block(text, '// @fnv 0x00a5e1f0', 'namespace fnv_00a5e5b0 {',
                     '#include "fnv_win32_node_traversal.inl"\n\n')
    if path == 'include/NiSwitchNode.h':
        text = edit(text, 'template <> unsigned int NiTArray<unsigned int, NiTMallocInterface<unsigned int> >'
                    '::RemoveAt(unsigned int uiIndex) throw();',
                    'extern template unsigned NiTArray<unsigned, NiTMallocInterface<unsigned>>::RemoveAt(unsigned);')
        text = block(text, '    bool __thiscall NiNode_IsEqual(', '    void __thiscall FUN_00a94360();', '')
        text = edit(text, '    void __thiscall FUN_00a94360();\n', '')
        return edit(text, '    NiSwitchNode();', '''    NiSwitchNode();
    NiObject* MakeClone(CloningProcess&) override;
    void CopySwitchMembers(NiSwitchNode*, CloningProcess&);
    void OnVisible(NiCullingProcess&) override;
    void UpdateControllers(NiUpdateData&) override;
    void UpdateDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateSelectedDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateRigidDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateWorldBound() override;
    NiAVObject* GetActiveChild() const;
    void AttachChildInAvailableSlot(NiAVObject*, bool) override;
    void ReplaceNthObject2(unsigned, NiAVObject*, NiAVObject**) override;
    void RemoveObject2(NiAVObject*, NiAVObject**) override;
    void RemoveNthObject2(unsigned, NiAVObject**) override;
    static const NiRTTI ms_kRTTI;
    const NiRTTI* GetRTTI() const override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;''')
    if path == 'src/gamebryo2.2/corelibs/nimain/niswitchnode.cpp':
        text = block(text, 'struct FUN_00a944a0_shell : public NiSwitchNode',
                     '__declspec(nothrow) inline void IncChildRefCount(', '')
        text = block(text, 'namespace fnv_00a93dd0 {', 'struct SwitchChildB10050 : NiAVObject',
                     '#include "fnv_win32_switch_children.inl"\n\n')
        text = block(text, 'struct Node_a94440 : NiSwitchNode',
                     'void* __cdecl Object_DispatchCommandFour(unsigned int);', '')
        text = block(text, 'extern char const* const g_011f5f1c_arg1;',
                     'extern unsigned char DAT_011f4380;', '#include "fnv_win32_switch_identity.inl"\n\n')
        text = block(text, 'template <class T> inline void BA94570BinaryStreamLoad(',
                     'class SwitchNodeUpdate : public NiSwitchNode', '#include "fnv_win32_switch_stream.inl"\n\n')
        text = block(text, 'extern unsigned char DAT_011f4380;', '__declspec(nothrow) inline void IncChildRefCount(', '')
        text = block(text, 'struct SwitchChildB10050 : NiAVObject', 'void* __cdecl NiMalloc(unsigned int uiSize)',
                     '#include "fnv_win32_switch_updates.inl"\n\n')
        text = block(text, 'void* __cdecl Object_DispatchCommandFour(unsigned int);',
                     '#include "fnv_win32_switch_stream.inl"',
                     'inline NiUpdateData::NiUpdateData() {}\n#include "fnv_win32_switch_clone.inl"\n\n')
        if not text.rstrip().endswith('A946SaveBinary(kStream, node->m_iIndex);\n}'):
            raise ValueError('Review NiSwitchNode writer')
        return text[:text.index('class SwitchNodeUpdate : public NiSwitchNode')]
    if path == 'include/NiLODNode.h':
        text = edit(text, '    NiLODNode();', '    NiLODNode();\n    static const NiRTTI ms_kRTTI;')
        text = block(text, '    bool __thiscall NiBSPNode_RegisterStreamables(',
                     '    void __thiscall UpdateChildrenWorldData();', '')
        return block(text, '    void UpdateTargetIndex(Arg99* argument);', '    NiPointer<NiLODData> m_spLODData;', '\n')
    if path == 'src/gamebryo2.2/corelibs/nimain/nilodnode.cpp':
        text = edit(text, 'extern "C" void FUN_00a94680();\n', '')
        text = edit(text, 'extern "C" const void* NiLODNode_ms_RTTI;', '', 2)
        text = block(text, '// @fnv 0x00a994c0', 'extern int DAT_010a0b64;',
                     '#include "fnv_win32_lod_identity.inl"\n\n')
        text = block(text, 'extern "C" char* __cdecl NiViewerStrings_NiGetViewerString_Title(',
                     'void __stdcall NiBSPNode_LinkObject(', '')
        text = block(text, 'inline unsigned int LODGetFileVersion(', 'inline void NiRangeLODData::SetGridPosition(', '')
        text = edit(text, 'extern "C" void FUN_00a94610();\n', '')
        text = edit(text, 'extern "C" void NiSwitchNode_LoadBinary();\n', '')
        text = block(text, '// @fnv 0x00a99310', '// Replaces m_sp with p,', '')
        if not text.rstrip().endswith('stream->ReadLinkIDStub();\n    }\n}'):
            raise ValueError('Review NiLODNode legacy reader')
        text = text[:text.index('template <class T> inline unsigned LODBinaryStreamLoad(')]
        text += '#include "fnv_win32_lod_stream.inl"\n'
        # 010A0B64 slots 20/21. The two parent thunks A9A730 and
        # A93C40 jump to NiNode, not to BSP-specific code.
        text = edit(text, 'bool __thiscall NiLODNode::RegisterStreamables_00a992e0(NiStream* stream)',
                    'bool NiLODNode::RegisterStreamables(NiStream& stream)')
        text = edit(text, 'if (!NiBSPNode_RegisterStreamables(stream))',
                    'if (!NiNode::RegisterStreamables(stream))')
        text = edit(text, 'node->RegisterStreamables(*stream);', 'node->RegisterStreamables(stream);')
        text = edit(text, 'void __thiscall NiLODNode::UpdateWorldData_00a99110(NiUpdateData& UpdateData)',
                    'void NiLODNode::UpdateWorldData(NiUpdateData& UpdateData)')
        text = edit(text, '((NiAVObject*)this)->NiAVObject::UpdateWorldData(UpdateData);',
                    'NiAVObject::UpdateWorldData(UpdateData);')
        text = '#define FNV_X86_POINTER_DEFAULT\n#define FNV_X86_POINTER_ASSIGN\n' + text
        text = block(text, 'extern int DAT_010a0b64;', '// @fnv 0x00a992e0', '')
        text = block(text, '// Calls FUN_00a99470, frees', '// Updates world data, then', '')
        text = block(text, "// NiSwitchNode's stream and copy overrides", 'inline NiUpdateData::NiUpdateData()', '')
        text = block(text, '// @fnv 0x00a99390', 'void __cdecl NiFree(void* pvMem) throw();', '')
        text = block(text, 'void __stdcall NiBSPNode_LinkObject(', '#include "fnv_win32_lod_stream.inl"', '''
// @fnv 0x00a99270
void NiLODNode::LinkObject(NiStream& stream)
{
    NiNode::LinkObject(stream);
    if (stream.GetFileVersion() < 0x0a00010cu)
        return; // Older records already built the range data inline.
    auto* next = static_cast<NiLODData*>(stream.GetLoadedObject());
    auto*& current = m_spLODData.m_pObject;
    if (current != next)
    {
        if (current)
            current->DecRefCount();
        current = next;
        if (current)
            current->IncRefCount();
    }
}

''')
        return block(text, '// @fnv 0x00a996a0', '// @fnv 0x00a99270', '#include "fnv_win32_lod_clone.inl"\n\n')
    if path == 'src/fallout_shared/bgsdestructibleobjectform.cpp':
        # A95FB0 -> 4B4880 -> 4768C0 transposes the rotation. 476980
        # constructs that result from three columns via 4769C0.
        return block(text, 'struct FUN_00476980_S', 'void __fastcall _ref_006815c0(void*);', '''
#include "NiMatrix3.h"
// @fnv 0x00476980
NiMatrix3::NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2)
{
    SetCol(0, col0.components);
    SetCol(1, col1.components);
    SetCol(2, col2.components);
}

''')
    if path == SDM:
        for name, factory in [('NiSwitchNode', 'CreateSwitchNode'), ('NiLODNode', 'NiLODNode_CreateObject')]:
            text = edit(text, f'void __cdecl {factory}();', f'NiObject* __cdecl {factory}();')
            text = edit(text, f'FUN_00a64900("{name}", {factory});',
                        f'NiStream::RegisterObjectLoader("{name}", {factory});')
        text = edit(text, 'void __cdecl AllocateAndConstruct();',
                    'NiObject* __cdecl NiScreenLODData_CreateObject();')
        return edit(text, 'FUN_00a64900("NiScreenLODData", AllocateAndConstruct);',
                    'NiStream::RegisterObjectLoader("NiScreenLODData", NiScreenLODData_CreateObject);')
    if path == 'include/NiScreenLODData.h':
        if 'ScreenData* m_kBound;' not in text or 'UpdateScreenBound(' in text:
            raise ValueError('Review screen LOD and NiSkinInstance layout')
        return text[:text.index('class ScreenData;')] + '''
class NiScreenLODData : public NiLODData
{
public:
    static const NiRTTI ms_RTTI;
    NiScreenLODData();
    ~NiScreenLODData() override;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    int GetLODLevel(const NiCamera*, NiLODNode*) const override;
    void UpdateWorldData(NiLODNode*) override;
    NiLODData* Duplicate() override;
    int GetLODIndex(int) const override;
    void SetProportionCount(unsigned);

    NiBound m_kBound;
    NiBound m_kWorldBound;
    unsigned m_uiProportionCount;
    float* m_pfProportions;

private:
    NiScreenLODData* CopyLocalData() const;
};
'''
    if path == 'src/gamebryo2.2/corelibs/nimain/niscreenloddata.cpp':
        # The unrelated A86530 skin update has already moved to NiSkinInstance.
        if text.count('// @fnv 0x') != 16 or '00a86530' in text:
            raise ValueError('Review screen LOD entries')
        return '#include "fnv_win32_screen_lod.inl"\n'
    return text
