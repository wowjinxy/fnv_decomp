"""Win32: only A952A0/A953B0 construct a 0xB0 sorting node."""
from x86_doors import block, edit
from x86_scene_defaults import SDM

# These allocate 0xAC and call A5ECB0(0) without replacing the vtable.
PLAIN = {
    'src/fallout/interface/fadermanager.cpp': 4,
    'src/fallout/interface/menus/lockpickmenu.cpp': 2,
    'src/fallout_shared/modelloader.cpp': 5,
    'src/fallout_shared/sky/precipitation.cpp': 2,
    'src/fallout_shared/teslight.cpp': 5,
}


def sort_adjust(text, path):
    if path == 'include/NiSortAdjustNode.h':
        return block(text, '// pdb: class NiSortAdjustNode,', '};', '''class NiSortAdjustNode : public NiNode
{
public:
    NiSortAdjustNode() : NiNode(0), m_eSortingMode(0) {}
    static const NiRTTI ms_kRTTI;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void OnVisible(NiCullingProcess&) override;
    int m_eSortingMode;
''')
    if path == SDM:
        text = edit(text, 'void __cdecl NiSortAdjustNode_CreateObject();',
                    'NiObject* __cdecl NiSortAdjustNode_CreateObject();')
        return edit(text, 'FUN_00a64900("NiSortAdjustNode", NiSortAdjustNode_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiSortAdjustNode", NiSortAdjustNode_CreateObject);')
    if path == 'src/gamebryo2.2/corelibs/nimain/nisortadjustnode.cpp':
        if text.count('// @fnv 0x') != 10 or not text.rstrip().endswith('NiNode_ProcessClone();\n}'):
            raise ValueError('Recheck sorting methods; A95290 forwards to the inherited ProcessClone')
        return '#include "fnv_win32_sort_adjust.inl"\n'
    if path in PLAIN:
        return edit(text, 'NiSortAdjustNode', 'NiNode', PLAIN[path])
    if path == 'include/PathingLOSMap.h':
        return edit(text, 'NiSortAdjustNode', 'NiNode', 2)
    if path == 'src/fallout_shared/pathfinding/pathinglosmap.cpp':
        text = block(text, '// @fnv 0x006e1fe0', '// Looks up aiNavMeshID', '')
        text = edit(text, 'rootNode->SetArraySize(', 'rootNode->m_kChildren.SetSize(')
        text = edit(text, '((NiSortAdjustNode*)ac1)', '((NiAVObject*)ac1)')
        return edit(text, 'NiSortAdjustNode', 'NiNode', 6)
    if path == 'src/fallout_shared/sky/skyobject.cpp':
        # 66B0D0 assigns the pointer; 4902F0/635FE0 use 43B370 with masks
        # 2 and 0x20. DC is the NiAVObject* overload, not the NiNode* helper.
        text = edit(text, '#include "../../../include/NiSortAdjustNode.h"\n', '')
        if not text.rstrip().endswith('apSkyRoot->AttachChildInAvailableSlot(m_spNode, true);\n}'):
            raise ValueError('Review sky init')
        return text[:text.index('class F940NodePtr')] + '''static_assert(offsetof(SkyObject, spRoot) == 4);
// @fnv 0x0063f940
void SkyObject::Initialize(NiNode* parent)
{
    spRoot = new NiNode(0);
    spRoot.m_pObject->m_uFlags |= 0x02u;
    spRoot.m_pObject->m_uFlags |= 0x20u;
    parent->AttachChildInAvailableSlot(static_cast<NiAVObject*>(spRoot.m_pObject), true);
}
'''
    if path == 'src/gamebryo2.2/corelibs/nianimation/nimaterialcolorcontroller.cpp':
        # Table 010BA608: BC29E0 is the clear-Z deleting destructor, not
        # a color controller method. BC29C0 jumps to NiNode's viewer.
        text = block(text, 'extern "C" void* BSClearZNode_ms_RTTI;',
                     '// Selects an RGB color', '')
        head, tail = text.split('extern float DAT_010ba600;')
        if (tail.count('// @fnv ') != 3 or not tail.rstrip().endswith('return this;\n}')
                or not all('// @fnv 0x00bc29' + s in tail for s in ('80', 'c0', 'e0'))):
            raise ValueError('Recheck the detached clear-Z definitions')
        return head
    if path == 'src/staging/blk_00bc0000_o2.cpp':
        # BC29D0 returns 01201F74. Slot 18 is a clear-Z clone, not a
        # sort node. A5DC80 copies only NiNode, leaving the new tail alone.
        text = edit(text, '#include "../../include/NiSortAdjustNode.h"',
                    '#include "fnv_native_clear_z_node.h"')
        return block(text, 'class FUN_00bc29e0Tail', 'class hkSlotABCE8', '''static_assert(sizeof(BSClearZNode) == 0xb8);
// @fnv 0x00bc2a30
NiObject* BSClearZNode::MakeClone(CloningProcess& process)
{
    auto* copy = new BSClearZNode;
    NiNode::CopyMemberData(copy, process);
    return copy;
}

''')
    return text
