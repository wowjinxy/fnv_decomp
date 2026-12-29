"""Win32 shadow queue consumers: portal lists, radius and light removal."""
from x86_doors import block, edit
from x86_shadow_dispatch import HEADER
from x86_shadow_queue import SHADER, INTERFACE

LIGHT = 'src/staging/blk_00b40000_o2.cpp'
PORTAL = 'src/staging/blk_00c40000_od.cpp'
RADIUS = '#include "fnv_win32_shadow_radius.h"\n'


def shadow_consumers(text, path):
    if path in (INTERFACE, 'src/fallout/ai/middlehighprocess.cpp'):
        text = RADIUS + edit(text, 'extern float DAT_010231d0;\n', '')
    if path == SHADER:
        return scene_removal(text)
    if path == LIGHT:
        # B5EF90 chooses by graph identity, not by a texture descriptor.
        return block(text, 'struct TextureDesc\n', 'extern void* __cdecl FUN_00ec61c0(', '''#include "ShadowSceneNode.h"
#include "ShadowSceneLight.h"
#include "fnv_win32_shadow_unlink.inl"

// @fnv 0x00b5ef90
void __fastcall RemoveQueuedShadowLight(ShadowSceneNode* scene, int, ShadowSceneLight* const& light)
{
    auto& list = light->bCastShadow ? scene->lShadowLightList : scene->lLightList;
    if (light->pPortalGraph != scene->pBSPortalGraph) {
        RemoveShadowEntry(list, light);
    } else if (auto* pos = FindShadowEntry(list, light)) {
        fnv_00b5d040::RemoveLightFromNode(scene, 0, &light, pos);
    }
}

''')
    if path == PORTAL:
        return portal(text)
    return text


def scene_removal(text):
    text = block(text, 'namespace fnv_00b5d040 {\n', 'int __cdecl Object_ComputeValue_00b5a980(',
                 '#include "fnv_win32_shadow_unlink.inl"\nnamespace fnv_00b5d040 {\n')
    text = edit(text, 'RemoveLightFromNode(ShadowSceneNode* self, int, void** object, void* apLight)',
                'RemoveLightFromNode(ShadowSceneNode* self, int, ShadowSceneLight* const* object, ShadowListItem*& position)')
    text = edit(text, 'item->container.Find(object, 0, &Object_ComputeValue_00b5a980)',
                'item->container.Find(const_cast<ShadowSceneLight**>(object), 0, &Object_ComputeValue_00b5a980)')
    text = block(text, '    if (node->bCastShadow)\n        reinterpret_cast<List_b9fcc0*>',
                 '\n}', '    UnlinkShadowEntry(node->bCastShadow ? self->lShadowLightList : self->lLightList, position);')
    text = block(text, 'struct FirstOwner\n', 'struct Vec3f\n', '')
    text = block(text, '__declspec(noinline) RefPtr_b9fcc0 List_b9fcc0::FUN_00b9efa0(',
                 '}  // namespace fnv_00b5e870', '')
    text = edit(text, 'void* y = reinterpret_cast<List_b9fcc0&>(lLightList).m_pFirstNode;', 'auto* y = lLightList.head;')
    text = edit(text, 'void* v = y;\n            ShadowSceneLight* idx = reinterpret_cast<List_b9fcc0&>(lLightList).GetNext(y);',
                'auto* v = y;\n            ShadowSceneLight* idx = y->light;\n            y = y->next;')
    text = edit(text, 'FirstOwner q(idx);', 'RefPtr_b9fcc0 q(idx);')
    text = edit(text, 'reinterpret_cast<List_b9fcc0&>(lShadowLightList).FUN_00b9fcc0(q);',
                'RemoveShadowEntry(lShadowLightList, q.m_pObject);')
    text = edit(text, 'reinterpret_cast<List_b9fcc0&>(lLightList).FUN_00b9efa0(v);',
                'UnlinkShadowEntry(lLightList, v);')
    return edit(text, 'RemoveLightFromNode(*this, q, v);',
                'fnv_00b5d040::RemoveLightFromNode(this, 0, &q.m_pObject, v);')


def portal(text):
    text = edit(text, 'extern void* DAT_01203328;', '''#include "fnv_win32_shadow_entries.inl"
extern CRITICAL_SECTION DAT_01203328;''')
    marker = 'typedef NiTListItem<NiPointer<NiProperty> > SpawnNode;'
    start = text.index(marker)
    end = text.index('\n}', text.index('void SpawnedObject::BSPortalGraph_ProcessQueue()')) + 2
    body = text[start:end]
    body = edit(body, 'NiPointer<NiProperty>', 'NiPointer<NiAVObject>', 4)
    body = edit(body, '    void BSPortalGraph_ProcessQueue();\n', '')
    body = edit(body, 'void SpawnedObject::BSPortalGraph_ProcessQueue()\n{', '''void __fastcall ProcessPortalQueues(BSPortalGraph* graph)
{
    static_assert(offsetof(SpawnedObject, m_50) == 0x50);
    static_assert(offsetof(SpawnedObject, m_5c) == 0x5c);
    auto* view = reinterpret_cast<SpawnedObject*>(graph);''')
    body = edit(body, '(LPCRITICAL_SECTION)&DAT_01203328', '&DAT_01203328', 2)
    for field, action in (('m_50', 'Attach'), ('m_5c', 'Detach')):
        body = edit(body, f'head = {field}.', f'head = view->{field}.')
        target = f'BSPortalGraph_{action}QAlwaysRenderChild(value);'
        body = edit(body, target, 'view->' + target)
        body = edit(body, field + '.RemoveAll();', f'ClearShadowQueue<NiAVObject>(view->{field});')
    return HEADER + text[:start] + body + text[end:]
