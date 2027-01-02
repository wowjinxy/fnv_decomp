"""PC scene slot 5, typed BSParticleSystemManager and master-system IDs."""
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER
from x86_sky_roots import MAIN

HEADER = '#include "fnv_win32_particle_manager.h"\n'
STAGE = 'src/staging/blk_00c40000_od'


def particle_manager(text, path):
    if path == GLOBAL_HEADER:
        return edit(text, 'extern GlobalObject_00633c90 g_011ded58;\n', '')
    if path == GLOBALS:
        return edit(text, 'GlobalObject_00633c90 g_011ded58(0);', 'NiPointer<NiNode> g_011ded58(0);')
    if path == MAIN:
        text = edit(text, '    InputObject* FUN_00c503d0();\n', '')
        text = edit(text, 'extern Resource DAT_011ded58;\n', '')
        text = block(text, 'struct FUN_00c503d0 : NiMemObject', 'using ::NiUpdateData;', '')
        text = block(text, '    DAT_011ded58.FUN_0066b0d0(', '    world->GetCameraRoot()->NiAVObject_SetTranslate_004bc1f0(',
                     '''    g_011ded58 = new ::BSParticleSystemManager;
    g_011ded58.m_pObject->SetName(NiFixedString(str_01082c28));
    p->AddObjectAt(5, g_011ded58.m_pObject);

''')
        return edit(text, '#include "fnv_win32_sky_roots.h"\n', HEADER + '#include "fnv_win32_sky_roots.h"\n')
    if path == 'src/staging/blk_00440000_od.cpp':
        return block(text, 'struct FUN_0045a160_Cls\n', 'struct FUN_0045baf0_This\n', HEADER + '''
// 45A190 -> 559450: borrow, no extra retain.
BSParticleSystemManager* __cdecl Main_GetMasterParticleSystemManager()
{
    return static_cast<BSParticleSystemManager*>(g_011ded58.m_pObject);
}

''')
    if path in ('src/fallout_shared/tes.cpp', 'src/fallout_shared/tes_ob1_variant.cpp'):
        text = block(text, 'struct AddonParticleManager\n', 'extern ModelLoader* g_modelLoader;', HEADER)
        if path.endswith('/tes.cpp'):
            text = edit(text, '->BSParticleSystemManager_AddMasterParticleSystem(particle);',
                        '->AddMasterParticleSystem(particle);')
        return text
    if path == 'src/fallout/misc/saveload/bgssaveloadglobaldata.cpp':
        text = edit(text, 'BSPortal* Main_GetMasterParticleSystemManager();\n', HEADER)
        return edit(text, 'Main_GetMasterParticleSystemManager()->BSPortal::~BSPortal();',
                    'Main_GetMasterParticleSystemManager()->ClearAllParticles();')
    if path == 'src/fallout_shared/screencustomsplatter.cpp':
        text = block(text, 'class PortalEntry\n', '// pdb: class ScreenCustomSplatter,', '')
        # Keep the native implementation with C50930. The C50610 staging
        # unit still declares a private task manager view for its update.
        return block(text, '// Releases each non-null portal entry;', '// @fnv 0x004defb0',
                     '#include "fnv_win32_particle_manager.inl"\n')
    if path == STAGE + '.cpp':
        text = block(text, 'struct FUN_00c51550 {', 'struct BaseT {', HEADER)
        text = block(text, 'extern void* g_01203110;', 'extern const char* const g_011df0c0_arg1;', '')
        text = block(text, 'extern "C" void* g_0120436c;', 'struct GlobalObject_00a7b610 {', '')
        text = block(text, 'namespace fnv_00c514c0 {', '// 0x00c5cb20 copies', '')
        text = block(text, 'namespace fnv_00c503d0 {', 'struct FUN_00c509a0_Class {', '')
        text = block(text, 'struct FUN_00c50dd0_Holder {', 'extern const NiRTTI DAT_012024e0;', '')
        text = block(text, 'struct FUN_00c51590_cls {', 'namespace fnv_00c515d0 {', '')
        text = edit(text, 'extern char g_sentinel_0120436c;', '')
        return edit(text, '&g_sentinel_0120436c', '&masterParticleSystemType', 2)
    if path == STAGE + '_ob1_variant.cpp':
        text = block(text, 'struct Mgr_00c50b80\n', 'struct RefTarget\n', '')
        text = block(text, 'struct FUN_00c504e0_pool\n', 'struct C50Type\n', '')
        text = block(text, 'namespace fnv_00c50c30 {', 'namespace fnv_00c52d80 {', '')
        return text
    if path == STAGE + '_ob1_variant_rtm_variant.cpp':
        return block(text, 'inline void NiMemcpyC509(', 'struct FrustumPlaneSet : ::NiMemObject', '')
    return text
