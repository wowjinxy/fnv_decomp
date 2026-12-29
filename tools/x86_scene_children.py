"""Win32 NiNode cleanup: only DetachAllChildren severs parent links."""

from x86_doors import block, edit

MENUS = 'src/fallout/interface/menus/'
SHARED = 'src/fallout_shared/'
GC = 'src/fallout/misc/garbagecollector.cpp'


def scene_children(text, path):
    if path == GC:
        # The code at 0050F5A0 clears the +18 parent, not a garbage
        # collection flag. Finish that entire pass before any releases.
        return block(text, '// NiAVObject.h does not yet expose the child cleanup', 'extern void(__stdcall* DAT_00fdf0e4)', '''
static_assert(offsetof(NiNode, m_kChildren) == 0x9c);
static_assert(offsetof(NiAVObject, m_pkParent) == 0x18);
// @fnv 0x00572160
void NiNode::DetachAllChildren()
{
    const unsigned count = m_kChildren.m_usSize;
    for (unsigned i = 0; i < count; ++i) {
        auto* child = m_kChildren.m_pBase[i].m_pObject;
        if (child)
            child->m_pkParent = nullptr;
    }
    NiNode_RemoveAllChildren();
}

''')
    if path == MENUS + 'specialbookmenu.cpp':
        text = edit(text, '// NiNode.h does not declare this cleanup helper; fastcall passes the node in ECX.\n'
                    'void __fastcall RemoveSpecialBookSceneChildren(NiNode* node);\n', '')
        return edit(text, 'RemoveSpecialBookSceneChildren(NiAdditionalGeometryData::GetShadowSceneNodeForIndex(1));',
                    'NiAdditionalGeometryData::GetShadowSceneNodeForIndex(1)->NiNode_RemoveAllChildren();')
    if path == MENUS + 'caravanmenu.cpp':
        text = edit(text, '    void DetachAllChildren_00572160();\n', '')
        return edit(text, '((NodeFromGO*)DAT_011d91e4.Modelloader_GetReferencedThis())->DetachAllChildren_00572160();',
                    'reinterpret_cast<NiNode*>(DAT_011d91e4.Modelloader_GetReferencedThis())->DetachAllChildren();')
    if path == MENUS + 'roulettemenu.cpp':
        text = edit(text, '    void DetachAllChildren_00572160();\n', '')
        return edit(text, 'DAT_011da8a0.Modelloader_GetReferencedThis()->DetachAllChildren_00572160();',
                    'reinterpret_cast<NiNode*>(DAT_011da8a0.Modelloader_GetReferencedThis())->DetachAllChildren();')
    if path == MENUS + 'slotmachinemenu.cpp':
        text = edit(text, 'struct NiNodeRef\n{\n    void DetachAllChildren();\n};\n', '')
        return edit(text, '((NiNodeRef*)((GObjW7*)&g_011da9fc)', '((NiNode*)((GObjW7*)&g_011da9fc)')
    if path == SHARED + 'distant terrain system/bgsterrainmanager.cpp':
        return edit(text, '->DetachAllChildren_00572160();', '->DetachAllChildren();')
    if path == SHARED + 'tesobjectrefr.cpp':
        text = edit(text, 'struct FUN_00572160_shell\n{\n    void DetachAllChildren_00572160();\n};\n', '')
        text = edit(text, '((FUN_00572160_shell*)apNode)->DetachAllChildren_00572160();',
                    'reinterpret_cast<NiNode*>(apNode)->DetachAllChildren();')
        text = edit(text, '    void RemoveAllChildren();\n', '')
        return edit(text, 'pActivateLineNode2->RemoveAllChildren();',
                    'reinterpret_cast<NiNode*>(pActivateLineNode2)->NiNode_RemoveAllChildren();')
    if path == 'src/staging/blk_004e0000_od.cpp':
        text = edit(text, 'struct IdleCleanup { void NiNode_RemoveAllChildren(); };\n', '')
        return edit(text, 'reinterpret_cast<IdleCleanup*>', 'reinterpret_cast<NiNode*>')
    if path == SHARED + 'pathfinding/navmeshobstaclemanager.cpp':
        text = edit(text, '    void NiNode_RemoveAllChildren();\n', '')
        return edit(text, 'scene->NiNode_RemoveAllChildren();',
                    'reinterpret_cast<NiNode*>(scene.operator->())->NiNode_RemoveAllChildren();', 2)
    views = {
        'src/fallout/ai/actor.cpp': ('i', 'g'),
        'src/fallout/ai/actor_magic.cpp': ('pkGroupNode', 'pkMagicNode'),
    }
    if path in views:
        if path.endswith('/actor_magic.cpp'):
            text = '#include "NiNode.h"\n' + text
        names = views[path]
        text = edit(text, '    void NiNode_RemoveAllChildren();\n', '', 2 if path.endswith('/actor_magic.cpp') else 1)
        for name in names:
            text = edit(text, f' {name}->NiNode_RemoveAllChildren();',
                        f' reinterpret_cast<NiNode*>({name})->NiNode_RemoveAllChildren();')
    return text
