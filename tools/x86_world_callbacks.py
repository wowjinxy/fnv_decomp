"""Win32 TES callback slots, consumers, and the shader flag used by debug geometry."""
from x86_doors import block, edit


SLOTS = 'src/staging/blk_00440000_od.cpp'
TRANSFORM = 'src/staging/blk_00c60000_o2.cpp'
COLOR = 'src/staging/blk_00c80000_o2.cpp'
REFERENCE = 'src/fallout_shared/tesobjectrefr.cpp'
GRASS = 'src/staging/blk_00bc0000_o2.cpp'
SPHERE = 'src/fallout_shared/bgsprimitive.cpp'
TERRAIN = 'src/fallout_shared/distant terrain system/bgsterrainchunk.cpp'


def reference_callbacks(text):
    text = edit(text, 'void FUN_00b57e30(void* apObject, int abFaceGenModel, int abSkipPreCache);',
                '''#include "bhkNiCollisionObject.h"
#include "BSShaderManager.h"
#include "fnv_win32_world_callbacks.h"

TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject*);
static_assert(offsetof(bhkNiCollisionObject, m_pkSceneObject) == 8);''')
    text = block(text, 'void NiNode_SetWireframe(TESObjectREFR* refr)', 'struct NodeView\n',
                 '''void __cdecl FnvWorldCallbacks::DebugDisplay(NiAVObject* scene, NiColor*)
{
    if (scene)
    {
        static_assert(sizeof(BSShaderNoLightingProperty) == 0x80);
        auto* node = new BSShaderNoLightingProperty();
        node->SetFlag(0x30, true);
        scene->AttachProperty(node);
        BSShaderManager::UpdateObjectTypeRecurse(scene, false, false);
    }
}

''')
    text = edit(text, '    Node577* FUN_0044ddc0();\n', '')
    text = edit(text, 'Ref577* __cdecl TESObjectREFR_FindReferenceFor3D(Node577*);\n', '')
    return edit(text, '''void __cdecl TESObjectREFR_TransChangeCallback(Param577* apCollision, unsigned aiChanged)
{
    Node577* source = apCollision->FUN_0044ddc0();
    Ref577* ref = TESObjectREFR_FindReferenceFor3D(source);''',
                '''void __cdecl TESObjectREFR_TransChangeCallback(bhkNiCollisionObject* collision, unsigned aiChanged)
{
    auto* apCollision = reinterpret_cast<Param577*>(collision);
    auto* source = reinterpret_cast<Node577*>(collision->m_pkSceneObject);
    auto* ref = reinterpret_cast<Ref577*>(::TESObjectREFR_FindReferenceFor3D(collision->m_pkSceneObject));''')


def world_callbacks(text, relative):
    if relative == SLOTS:
        return block(text, 'extern int DAT_01267b68;', 'namespace fnv_004505f0 {',
                     '#include "fnv_win32_world_callbacks.inl"\n\n')
    if relative == TRANSFORM:
        text = edit(text, 'typedef void(__cdecl* TransformCallback)(bhkNiCollisionObject*, int);',
                    '#include "fnv_win32_world_callbacks.h"')
        text = edit(text, 'extern TransformCallback DAT_01267b68;\n', '')
        return edit(text, 'DAT_01267b68', 'FnvWorldCallbacks::transform', 2)
    if relative == COLOR:
        text = edit(text, 'extern void(__cdecl* g_pfnC11F0EmissiveChanged)(NiAVObject* pkObject, NiColor* pkColor);',
                    '#include "fnv_win32_world_callbacks.h"')
        return edit(text, 'g_pfnC11F0EmissiveChanged', 'FnvWorldCallbacks::debug', 2)
    if relative == REFERENCE:
        return reference_callbacks(text)
    if relative == GRASS:
        # The local grass helper takes a mask in the SECOND word, not a bit
        # number. It cannot share the linker's inline SetFlag definition.
        text = block(text, 'inline void BSShaderProperty::SetFlag(unsigned int aiFlag, bool abSetFlag)',
                     'struct Settings383\n', '''static_assert(offsetof(BSShaderProperty, ulFlags) == 0x20);
static_assert(offsetof(BSShaderProperty, iLastRenderPassState) == 0x38);
''')
        for bit in (42, 43, 44):
            mask = 1 << (bit - 32)
            text = edit(text, f'property->SetFlag(0x{mask:x}, settings.flag{mask:x});',
                        f'property->SetFlag({bit}, settings.flag{mask:x});')
    if relative == SPHERE:
        return edit(text, 'm_kGeometry->NiAVObject::GetProperty(3u)->BSShaderProperty_SetFlag(32, false);',
                    'static_cast<BSShaderProperty*>(m_kGeometry->NiAVObject::GetProperty(3u))->SetFlag(32, false);')
    if relative == TERRAIN:
        text = edit(text, '#include "../../../include/NiProperty.h"',
                    '#include "../../../include/NiProperty.h"\n#include "BSShaderProperty.h"')
        return edit(text, 'prop->BSShaderProperty_SetFlag(0x21, 1);',
                    'static_cast<BSShaderProperty*>(prop)->SetFlag(0x21, true);')
    return text
