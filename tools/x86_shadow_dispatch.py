"""Win32 B60040 and B5FD60: live scene slots and five owning queues."""
from x86_doors import block, edit
from x86_shadow_queue import SHADER, INTERFACE

DISPATCH = 'src/fallout/interface/interface_o2_variant.cpp'
HEADER = '#include "fnv_win32_shadow_dispatch.h"\n'
PROCESS = 'void __fastcall ShadowSceneNode_ProcessQueuedLights(ShadowSceneNode* scene)'


def shadow_object_lights(text, path):
    # The PC shadow vtable inherits A5D8F0 at +E8. B5B1C0 is a direct
    # operation on lighting, not an override of NiNode::RemoveObject.
    if path == 'include/ShadowSceneNode.h':
        text = edit(text, '    void RemoveObject(NiAVObject* object);\n', '')
        return edit(text, 'void RemoveObject_00b5b1c0(NiAVObject* object);',
                    'void RemoveObjectLights(NiAVObject* object);\n'
                    '    void RemoveObjectLightsRecursive(NiNode* node);')
    if path == SHADER:
        text = block(text, 'struct VTableStub_00b5b150', 'void __fastcall BSSimpleArray_Resize(',
                     '#include "fnv_win32_shadow_object_lights.inl"\n\n')
        return block(text, 'struct NiAVObjectVirt\n', '// Walks the linked list from self->head', '')
    if path in ('src/fallout/misc/taskqueueinterface.cpp', 'src/fallout_shared/tesland_od_variant.cpp'):
        return edit(text, '->ShadowSceneNode::RemoveObject(', '->RemoveObjectLights(')
    if path == 'src/fallout/ai/highprocess.cpp':
        return edit(text, '->RemoveObject_00b5b1c0(', '->RemoveObjectLights(')
    return text


def shadow_dispatch(text, path):
    if path == DISPATCH:
        text = block(text, 'extern char* DAT_011f91c8;', '// @fnv 0x00b60040', HEADER)
        return block(text, '    char** p = &DAT_011f91c8;', '\n}', '''    for (auto* scene : DAT_011f91c8)
        if (scene)
            ShadowSceneNode_ProcessQueuedLights(scene);''')
    if path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'void __cdecl ShadowSceneNode_ProcessAllQueuedLights();\n', '')
        return HEADER + edit(text, '    ShadowSceneNode_ProcessAllQueuedLights();',
                             '    ::ShadowSceneNode_ProcessAllQueuedLights();')
    if path == 'src/fallout/misc/memorylevelmanager.cpp':
        return HEADER + edit(text, 'void __fastcall ShadowSceneNode_ProcessQueuedLights(ShadowSceneNode*);\n', '')
    if path in ('src/fallout/ai/playercharacter.cpp', 'src/fallout_shared/tes.cpp'):
        # 93C837 / 453F3C: 450B80(0) immediately before B5FD60, like 878269.
        if path.endswith('/playercharacter.cpp'):
            text = block(text, 'struct MatchScene\n', 'struct MatchCtx\n', '')
            text = edit(text, '    MatchScene* __cdecl FUN_00450b80(int);\n', '')
            text = '#include "NiAdditionalGeometryData.h"\n' + text
            getter = 'FUN_00450b80'
        else:
            text = edit(text, '    void ShadowSceneNode_ProcessQueuedLights();\n', '')
            getter = 'ReloadGetMain'
        return HEADER + edit(text, getter + '(0)->ShadowSceneNode_ProcessQueuedLights();',
                             '::ShadowSceneNode_ProcessQueuedLights(::NiAdditionalGeometryData::GetShadowSceneNodeForIndex(0));')
    if path == SHADER:
        text = edit(text, 'extern ShadowSceneNode* DAT_011f91c8;\n', '', 3)
        text = edit(text, 'scene = DAT_011f91c8;', 'scene = DAT_011f91c8[0];')
        text = edit(text, '&DAT_011f91c8->kLightingOffset', '&DAT_011f91c8[0]->kLightingOffset')
        text = edit(text, 'self != DAT_011f91c8)', 'self != DAT_011f91c8[0])')
        return HEADER + edit(text, '((ShadowSceneNode**)&DAT_011f91c8)[cSceneGraphIndex]',
                             'DAT_011f91c8[cSceneGraphIndex]')
    if path == INTERFACE:
        return processor(text)
    return text


def processor(text):
    text = block(text, 'struct Sub1e0\n', '#include "fnv_win32_shadow_queue.h"', '')
    text = edit(text, 'Sub1e0* field_1e0;', 'BSPortalGraph* field_1e0;')
    text = block(text, '    void ShadowSceneNode_AddQueuedShadowLight(Item*);', '// @fnv 0x00b5fd60',
                 '};\n#include "fnv_win32_shadow_drain.inl"\n\n')
    text = edit(text, 'void Owner::ShadowSceneNode_ProcessQueuedLights()\n{',
                PROCESS + '\n{\n    auto* view = reinterpret_cast<Owner*>(scene);')
    for field in ('list0e4', 'list0fc', 'list0f0', 'list114', 'list108'):
        text = edit(text, field + '.', 'view->' + field + '.', 3)
    text = edit(text, 'if (field_1e0)', 'if (view->field_1e0)')
    text = edit(text, 'field_1e0->BSPortalGraph_ProcessQueue();', 'ProcessPortalQueues(view->field_1e0);')
    text = edit(text, 'flag_1fc = true;', 'view->flag_1fc = true;')
    text = edit(text, 'ShadowSceneNode_RemoveQueuedLight(spItem);',
                'RemoveQueuedShadowLight(scene, 0, reinterpret_cast<ShadowSceneLight* const&>(spItem.m_pObject));', 2)
    for name in ('AddQueuedShadowLight', 'AddQueuedLight', 'UpdateQueuedDynamicLight', 'FUN_00b5d300'):
        fun = 'ShadowSceneNode_' + name if not name.startswith('FUN') else name
        target = fun if fun != 'FUN_00b5d300' else 'fnv_00b5d300::ProcessPortalLight'
        text = edit(text, fun + '(item);', target + '(scene, 0, reinterpret_cast<ShadowSceneLight*>(item));')
    return HEADER + edit(text, 'ShadowSceneNode_UpdateQueuedObjectLightingStart(item, this, ',
                         'ShadowSceneNode_UpdateQueuedObjectLightingStart(reinterpret_cast<Obj5*>(item), scene, ', 4)
