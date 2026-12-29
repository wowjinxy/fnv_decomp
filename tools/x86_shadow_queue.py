"""PC shadow light/object queue producers and their two distinct locks."""
from x86_doors import block, edit

SHADER = 'src/bsshader/shadowscenenode.cpp'
INTERFACE = 'src/fallout/interface/interfacemanager_o2_variant_fpfast_variant.cpp'
LOCKS = '#include "fnv_win32_shadow_queue.h"\n'


def shadow_queue(text, path):
    if path == INTERFACE:
        text = block(text, 'struct GlobalObject_0096a2d0\n', 'extern BSTextureManager*', LOCKS)
        text = edit(text, 'extern GlobalObject_0096a2d0 DAT_011f9ea0, DAT_011f9ec0;\n', '')
        for addr, lock in (('ea0', 'Light'), ('ec0', 'Object')):
            text = edit(text, f'DAT_011f9{addr}.', f'g_shadow{lock}QueueLock.', 2)
        return text
    if path == 'src/fallout/interface/menus/racesexmenu.cpp':
        return edit(text, 'RemoveSceneObject(g_thePlayer->GetNode(false), false)',
                    'RemoveSceneObject(static_cast<NiAVObject*>(g_thePlayer->GetNode(false)), false)')
    if path != SHADER:
        return text

    text = block(text, 'struct ShadowListItem\n', '#include "fnv_win32_shadow_lists.inl"', LOCKS)
    text = block(text, 'struct BoundRef_t\n', 'static_assert(offsetof(ShadowSceneNode, lShadowLightList)',
                 '#include "fnv_win32_shadow_queue.inl"\n\n')
    text = edit(text, 'g_kMultiBoundLockB5D.', 'g_shadowLightQueueLock.', 2)
    text = block(text, 'struct Obj_b5d270\n', '// @fnv 0x00b5d270', '')
    text = block(text, '    Obj_b5d270* pObj =', '\n}', '''    if (light)
        self->lLightQueueUpdate.AddTail(NiPointer<ShadowSceneLight>(light));''')

    text = block(text, 'void __cdecl ReleaseBoundB5E(', '// @fnv 0x00b5edf0', '')
    text = edit(text, 'static_cast<ShadowSceneLightRemoval*>(self)->RemoveBound(pkBound);',
                'QueueLightRemoval(self, 0, NiPointer<ShadowSceneLight>(pkBound));')
    text = block(text, 'struct LocalLock\n', 'struct LocalArray\n', '')
    for addr, lock in (('ea0', 'Light'), ('ec0', 'Object')):
        text = edit(text, f'DAT_011f9{addr}.BSSpinLock_Lock(0);', f'g_shadow{lock}QueueLock.Lock(nullptr);',
                    2 if lock == 'Object' else 1)
        text = edit(text, f'DAT_011f9{addr}.unlock();', f'g_shadow{lock}QueueLock.Unlock();')
    text = block(text, 'class LightCS\n', '// Validates pkLight is a directional', '')
    text = edit(text, 'g_kShadowLightCS.Enter(0);', 'g_shadowLightQueueLock.Lock(nullptr);')
    text = edit(text, 'g_kShadowLightCS.Leave();', 'g_shadowLightQueueLock.Unlock();')
    text = edit(text, 'reinterpret_cast<SSPointerList<NiPointer<ShadowSceneLight> >*>(&self->lLightQueueAdd)->AddTail(pkShadowSceneLight);',
                'self->lLightQueueAdd.AddTail(NiPointer<ShadowSceneLight>(pkShadowSceneLight));')
    text = block(text, 'namespace fnv_00b5cbd0 {\n', '// Finds a shadow light matching key', 'namespace fnv_00b5cbd0 {\n')
    text = edit(text, 'DAT_011f9ea0.', 'g_shadowLightQueueLock.', 2)
    text = edit(text, 'reinterpret_cast<ActiveLightList*>(&self->lLightQueueAdd)->AddTail(NiPointer<NiRefObject>(light));',
                'self->lLightQueueAdd.AddTail(NiPointer<ShadowSceneLight>(light));')
    text = block(text, 'struct S00b5d9f0_Lock\n', 'namespace fnv_00b5e870 {', 'class NiCullingProcess;\n')
    return text
