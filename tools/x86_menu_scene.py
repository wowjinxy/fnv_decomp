"""Resolve PC 00450B80 by index, without treating the menu scene as a player."""

from x86_doors import edit

MENUS = 'src/fallout/interface/menus/'
HEADER = '#include "NiAdditionalGeometryData.h"\n'
GET = 'NiAdditionalGeometryData::GetShadowSceneNodeForIndex'
MENU = GET + '(1)'


def menu_scene(text, path):
    if path == 'src/bsshader/shadowscenelight.cpp':
        return edit(text, 'template <class T> inline NiPointer<T>::NiPointer() : m_pObject(0) {}', '''
static_assert(offsetof(ShadowSceneLight, lGeomList) == 0xe0);
static_assert(offsetof(ShadowSceneLight, lRootList) == 0x12c);
#include "fnv_win32_shadow_geometry.inl"

template <class T> inline NiPointer<T>::NiPointer() : m_pObject(0) {}''')
    if path == 'src/bsshader/shadowscenenode.cpp':
        # 00E74D40 releases each owned reference before returning its
        # node. Keep the raw shadow lists distinct from smart queues.
        text = edit(text, 'void __fastcall RemoveShadowList(void*);\n', '')
        text = edit(text, 'inline void ShadowList::RemoveAll() { RemoveShadowList(this); }\n', '')
        text = edit(text, 'template <class T> inline void ShadowSceneList<T>::RemoveAll() { RemoveShadowList(this); }\n', '')
        text = edit(text, 'struct ShadowLightFlags\n',
                    '#include "fnv_win32_shadow_lists.inl"\n\nstruct ShadowLightFlags\n')
        for queue in ('lLightQueueAdd', 'lLightQueueRemove', 'lLightQueueUpdate',
                      'lObjectQueueUpdate', 'lObjectQueueUpdateActiveOnly'):
            text = edit(text, f'RemoveShadowList(&self->{queue});', f'self->{queue}.RemoveAll();')
        text = edit(text, 'reinterpret_cast<NiTPointerList<NiPointer<ShadowSceneLight> >&>(lShadowLightList).RemoveAll();',
                    'lShadowLightList.RemoveAll();')
        # B5D22D and B5D253 both call B5C3C0 on this node, not a
        # two-argument free function. Keep the intervening list reset.
        text = edit(text, 'void __fastcall RefreshShadowLights(ShadowSceneNode*, int);\n', '''
static_assert(offsetof(ShadowSceneNode, lShadowLightList) == 0xc0);
static_assert(offsetof(ShadowSceneNode, kShadowLightActiveFence) == 0xd0);
static_assert(offsetof(ShadowSceneNode, kShadowLightFadingInFence) == 0xd4);
static_assert(offsetof(ShadowSceneLight, spDynamicShadowMap) == 0x10c);
''')
        return edit(text, 'reinterpret_cast<void (__thiscall*)(ShadowSceneNode*)>(&RefreshShadowLights)(this);',
                    'UpdateShadowLights();', 2)
    if path == MENUS + 'lovetestermenu.cpp':
        text = edit(text, 'void* FUN_00450b80(int);\n', '', 2)
        text = edit(text, '''struct ResetPlayer
{
    void NiNode_RemoveAllChildren();
    void RemoveAllLights();
};
''', '')
        text = edit(text, '((ResetPlayer*)FUN_00450b80(1))', MENU, 2)
        return HEADER + edit(text, 'FUN_00450b80(1)', MENU, 7)
    if path == MENUS + 'blackjackmenu.cpp':
        text = edit(text, 'void* __cdecl FUN_00450b80(int);\n', '')
        text = edit(text, '    void RemoveAllLights();\n', '')
        text = edit(text, '((SSNStub*)FUN_00450b80(1))->RemoveAllLights();', MENU + '->RemoveAllLights();')
        return HEADER + edit(text, 'FUN_00450b80(1)', MENU, 4)
    if path == MENUS + 'slotmachinemenu.cpp':
        text = edit(text, 'ShadowSceneNodeW7* __cdecl FUN_00450b80(int);\n', '')
        text = edit(text, 'struct SlotSceneNode\n{\n    void RemoveAllLights();\n};\n', '')
        text = edit(text, '((SlotSceneNode*)FUN_00450b80(1))', MENU)
        text = edit(text, 'FUN_00450b80(1)->', f'reinterpret_cast<ShadowSceneNodeW7*>({MENU})->', 2)
        return edit(text, 'FUN_00450b80(1)', MENU)
    if path == MENUS + 'roulettemenu.cpp':
        for decl in ('Renderer* ', 'Scene* __cdecl ', 'void* '):
            text = edit(text, decl + 'FUN_00450b80(int);\n', '')
        text = edit(text, '    void RemoveAllLights();\n', '')
        text = edit(text, 'FUN_00450b80(1)->RemoveAllLights();', MENU + '->RemoveAllLights();')
        text = edit(text, 'FUN_00450b80(1)->Detach(', f'reinterpret_cast<Renderer*>({MENU})->Detach(')
        text = edit(text, 'FUN_00450b80(1)->', f'reinterpret_cast<Scene*>({MENU})->', 2)
        return HEADER + edit(text, 'FUN_00450b80(1)', MENU)
    if path == 'src/fallout/magic/lighteffect.cpp':
        text = edit(text, 'void* __cdecl FUN_00450b80(int aiArg);\n', '')
        return edit(text, 'FUN_00450b80(0)', GET + '(0)', 2)
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        # Leave the typed fog and portal views alone.
        text = edit(text, 'extern void* __cdecl FUN_00450b80(int);\n', '')
        text = edit(text, 'void* FUN_00450b80(int);\n', '')
        for index in (1, 3):
            text = edit(text, f'FUN_00450b80({index})', f'{GET}({index})', 2)
        return edit(text, '(FormIterator*)FUN_00450b80(0)', f'(FormIterator*){GET}(0)')
    return text
