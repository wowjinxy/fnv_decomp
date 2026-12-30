"""Win32 camera setup and scene property calls in the debug-text paths."""
from x86_doors import edit


# Direct calls to 00A5A040 in the PC functions corresponding to these
# units. Other scene update passes and local wrappers have distinct ABIs.
PROPERTY_UPDATES = {
    'src/fallout/ai/combat/combatmanager.cpp': 1,
    'src/fallout/interface/fadermanager.cpp': 1,
    'src/fallout/interface/fopipboymanager.cpp': 3,
    'src/fallout/interface/forenderedmenu.cpp': 1,
    'src/fallout/interface/interfacemanager.cpp': 1,
    'src/fallout/interface/menus/surgerymenu.cpp': 1,
    'src/fallout/misc/main.cpp': 1,
    'src/fallout/misc/taskqueueinterface.cpp': 1,
    'src/fallout_shared/bgsprimitive.cpp': 7,
    'src/fallout_shared/bipedanim.cpp': 2,
    'src/fallout_shared/facegen/bsfacegenmanager.cpp': 1,
    'src/fallout_shared/facegen/bsfacegenmodel.cpp': 1,
    'src/fallout_shared/gridcell.cpp': 1,
    'src/fallout_shared/pathfinding/navmeshrender.cpp': 4,
    'src/fallout_shared/sky/precipitation.cpp': 1,
    'src/fallout_shared/tes.cpp': 1,
    'src/fallout_shared/tesnpc.cpp': 2,
    'src/fallout_shared/tesobject.cpp': 3,
    'src/fallout_shared/tesscriptfunctions.cpp': 1,
    'src/fallout_shared/testerrainlodmanager.cpp': 1,
    'src/staging/blk_00800000_od.cpp': 1,
    'src/staging/blk_00ba0000_o2.cpp': 2,
}


def property_updates(text, path):
    # NiScreenElements declares a different, unimplemented nonvirtual method.
    # All five calls below go directly to NiAVObject at 00A5A040.
    if path == 'src/bsshader/imagespacemanager.cpp':
        return edit(text, '->UpdateSceneObject();', '->NiAVObject::UpdateProperties();', 2)
    if path in ('src/bsshader/debugshader.cpp', 'src/bsshader/imagespaceeffectwaterdisplacement.cpp',
                'src/bsshader/imagespaceshadermenuunpack.cpp'):
        return edit(text, '->UpdateProperties();', '->NiAVObject::UpdateProperties();')
    if path == 'src/gamebryo2.2/corelibs/nimain/niavobject.cpp':
        # 00A5A430 is the virtual pre-attach slot. The temporary parent is
        # visible during upward and downward traversal, then cleared, not restored.
        text = edit(text, 'void NiAVObject::SetEventualParent(NiNode* pEventualParent)',
                    'void NiAVObject::PreAttachUpdateProperties(NiNode* pEventualParent)')
        return edit(text, '    NiAVObject::UpdateSceneObject();', '    NiAVObject::UpdateProperties();')
    if path == 'src/bsmenu/font.cpp':
        # TQShape has a separate local body. Only the NiAVObject read in
        # 00A14A20 needs this change.
        return edit(text, 'pshape->UpdateSceneObject();', 'pshape->UpdateProperties();')
    if path in PROPERTY_UPDATES:
        return edit(text, '->UpdateSceneObject();', '->UpdateProperties();', PROPERTY_UPDATES[path])
    return text


def scene_calls(text, path):
    if path == 'src/gamebryo2.2/corelibs/nimain/niavobject.cpp':
        start = text.index('struct FUN_00a71b70_cls\n')
        end = text.index('\n}', text.index('FUN_00a71b70_cls* FUN_00a71b70_cls::SetField18(', start)) + 2
        return text[:start] + '''#include "NiFrustum.h"
// @fnv 0x00a71b70
static_assert(sizeof(NiFrustum) == 0x1c && offsetof(NiFrustum, m_bOrthographic) == 0x18);
void NiFrustum::Init(bool orthographic)
{
    m_bOrthographic = orthographic;
}''' + text[end:]

    if path == 'src/staging/blk_00bc0000_o2.cpp':
        # 00bd83f3 copies seven dwords directly, unlike the clamping
        # NiCamera::UpdateViewFrustum at 00a6faf0.
        text = edit(text, '''inline void NiCamera::UpdateViewFrustum(const NiFrustum& frustum)
{
    m_kViewFrustum = frustum;
}''', '')
        text = edit(text, 'extern float g_011c7b14_arg1;', '')
        text = edit(text, 'perspective frustum via UpdateViewFrustum', 'perspective frustum by direct copy')
        text = edit(text, '    NiFrustum kFrustum;', '    NiFrustum kFrustum{};')
        text = edit(text, 'kFrustum.m_fFarPlane = g_011c7b14_arg1;', 'kFrustum.m_fFarPlane = 2048.0f;')
        return edit(text, '    UpdateViewFrustum(kFrustum);', '    m_kViewFrustum = kFrustum;')
    if path == 'src/bsmenu/debugtext_ob1_variant.cpp':
        # All three calls target 00a5a040, including the local door view.
        # The NiAVObject owner supplies locking and temporary state lifetime.
        start = text.index('struct A0FE20MemoryFree {')
        end = text.index('class TESObjectDoorController : public NiMemObject {', start)
        text = text[:start] + text[end:]
        start = text.index('// src: XBOX_PDB 0x00a5a040\n    void UpdateProperties() {')
        end = text.index('    void* m_pVtbl;', start)
        text = text[:start] + text[end:]
        text = edit(text, '    aw->UpdateProperties();',
                    '    reinterpret_cast<NiAVObject*>(aw)->UpdateProperties();')
        start = text.index('struct State107 {')
        body = text.index('inline void NiAVObject::UpdateProperties() {', start)
        reopen = 'namespace fnv_00a10770 {'
        end = text.index(reopen, body) + len(reopen)
        return text[:start] + text[end:]
    return text
