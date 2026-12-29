"""PC 0086D590: retain independent Sky and Weather scene graph owners."""
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER

HEADER = '#include "fnv_win32_sky_roots.h"\n'
MAIN = 'src/fallout/misc/main.cpp'
ROOTS = ('011deb34', '011deda4')


def sky_roots(text, path):
    if path == GLOBAL_HEADER:
        for key in ROOTS:
            text = edit(text, f'extern GlobalObject_00633c90 g_{key};\n', '')
        return HEADER + text
    if path == GLOBALS:
        for key in ROOTS:
            text = edit(text, f'GlobalObject_00633c90 g_{key}(0);', f'NiPointer<NiNode> g_{key}(0);')
        return text
    if path in ('src/fallout_shared/tesobjectcell.cpp',
                'src/fallout_shared/tesobjectcell_rtti_variant_decl_variant.cpp'):
        # Include after the cell unit enables NiPointer inline bodies.
        text = edit(text, 'extern GlobalObject_00633c90 g_011deda4;\n',
                    HEADER if path.endswith('tesobjectcell.cpp') else '')
        if path.endswith('tesobjectcell.cpp'):
            text = edit(text, 'return g_011deda4.operator->();', 'return g_011deda4.m_pObject;')
        return text
    if path != MAIN:
        return text

    text = edit(text, '#include "BSFogProperty.h"\n',
                HEADER + '#include "BSFogProperty.h"\n#include "BSMultiBoundNode.h"\n#include "SceneGraph.h"\n')
    text = block(text, 'struct FUN_00c46970 : NiMemObject', 'struct FUN_00bc2980 : NiMemObject', '')
    text = edit(text, 'InputObject* FUN_00c46970();', '')
    text = edit(text, 'InputObject* FUN_00a5ecb0(int);', '')
    for name in ROOTS:
        text = edit(text, f'extern Resource DAT_{name};\n', '')
    text = block(text, '    DAT_011deb34.FUN_0066b0d0(', '    TESMain_CreateMenuRootNode();',
                 '''    static_assert(sizeof(::BSMultiBoundNode) == 0xb4 && sizeof(::NiNode) == 0xac);
    static_assert(offsetof(::BSMultiBoundNode, unkB0) == 0xb0);
    g_011deb34 = new ::BSMultiBoundNode;
    static_cast<::BSMultiBoundNode*>(g_011deb34.m_pObject)->unkB0 = 1; // 005468D0
    g_011deb34.m_pObject->SetBit(true, 0x2000); // 005467C0
    g_011deb34.m_pObject->SetName(NiFixedString(str_01082c88));
    p->AddObjectAt(0, g_011deb34.m_pObject);

    g_011deda4 = new ::NiNode(0);
    g_011deda4.m_pObject->NiAVObject_SetAlwaysDraw(true);
    g_011deda4.m_pObject->SetBit(true, 0x2000);
    g_011deda4.m_pObject->SetName(NiFixedString(str_0101fe78));
    p->AddObjectAt(1, g_011deda4.m_pObject);
''')
    text = block(text, 'struct GO00\n', 'using ::SettingT;', '')
    text = edit(text, 'DAT_011deb34.Modelloader_GetReferencedThis()', 'g_011deb34.m_pObject', 5)
    text = edit(text, 'g_011deda4.Modelloader_GetReferencedThis()', 'g_011deda4.m_pObject', 3)
    text = block(text, 'struct CamNode\n', 'struct BoolSetting\n', '')
    text = edit(text, '((CamNode*)g_011deb7c)->GetAnimationData()', 'FnvStartup::WorldScene()->GetCamera()')
    for key in ROOTS:
        text = edit(text, f'((::NiAVObject*)g_{key})->', f'g_{key}.m_pObject->NiAVObject::', 2)
    return edit(text, 'NiAVObject_SetTranslate(((CamNode*)g_011deb7c)->BSSceneGraph_GetCameraRoot()->GetTranslate_0043c490())',
                'NiAVObject_SetTranslate(FnvStartup::WorldCameraRoot()->m_kLocal.m_Translate)', 2)
