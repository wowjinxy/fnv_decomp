"""PC scene slot 5, typed BSParticleSystemManager and master-system IDs."""
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER
from x86_sky_roots import MAIN

HEADER = '#include "fnv_win32_particle_manager.h"\n'
STAGE = 'src/staging/blk_00c40000_od'

ADDON_QUEUE = '''
static_assert(sizeof(QueuedFile) == 0x28);
static_assert(offsetof(TES, spPreloadedAddonNodes) == 0xa4);
static_assert(offsetof(BGSAddonNode, iIndex) == 0x50);
static_assert(offsetof(BGSAddonNode, Data) == 0x58);
static_assert(offsetof(BGSAddonNode, iMasterParticleSystemIndex) == 0x5c);
static_assert(offsetof(AddonData, m_usAddonNodeIndex) == 0);
static_assert(offsetof(AddonData, m_ucEntryType) == 2);

// 6F74F0: a task reference (+8), not NiRefObject (+4).
static void AssignPreloadQueue(QueuedFile*& slot, QueuedFile* next)
{
    if (slot == next)
        return;
    if (slot)
        slot->DecRefCount();
    slot = next;
    if (next)
        next->IncRefCount();
}

// @fnv 0x0045a1c0
void TES::UnloadAddonNodes()
{
    AssignPreloadQueue(spPreloadedAddonNodes, nullptr);
}

'''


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
        text = block(text, 'struct FUN_0045a140_Class\n', 'namespace fnv_0045a350 {', '')
        text = edit(text, '    void TES_UnloadAddonNodes();\n', '')
        text = edit(text, '    TES_UnloadAddonNodes();', '    reinterpret_cast<::TES*>(this)->UnloadAddonNodes();')
        return block(text, 'struct FUN_0045a160_Cls\n', 'struct FUN_0045baf0_This\n', HEADER + '''
// 45A190 -> 559450: borrow, no extra retain.
BSParticleSystemManager* __cdecl Main_GetMasterParticleSystemManager()
{
    return static_cast<BSParticleSystemManager*>(g_011ded58.m_pObject);
}

''')
    if path == 'src/fallout_shared/tes_ob1_variant.cpp':
        return block(text, 'struct AddonQueuePointer\n', 'struct ModelSetting\n', HEADER)
    if path == 'src/fallout_shared/tes.cpp':
        text = block(text, 'struct AddonQueuePointer\n', 'extern ModelLoader* g_modelLoader;', HEADER)
        text = block(text, 'struct AddonOwner\n', '// @fnv 0x00459f10', ADDON_QUEUE)
        text = edit(text, 'void AddonOwner::TES_PreloadAddonNodes()', 'void TES::PreloadAddonNodes()')
        text = edit(text, 'queuedFile.Modelloader_GetReferencedThis()', 'spPreloadedAddonNodes', 2)
        text = edit(text, 'queuedFile.AssignTaskReference(new QueuedFile(5));',
                    'AssignPreloadQueue(spPreloadedAddonNodes, new QueuedFile(5));')
        text = edit(text, 'addon->FUN_00448bf0()', 'addon->IsMasterParticleSystem()')
        return block(text, '                    AddonParticleNode* particle = ',
                     '                }\n                g_modelLoader->ReleaseModel', '''                    BSParticleSystemManager::ConfigureMaster(model, addon->iIndex,
                        addon->iMasterParticleSystemIndex, addon->Data.m_usAddonNodeIndex);
                    Main_GetMasterParticleSystemManager()->AddMasterParticleSystem(model);
''')
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        return edit(text, '// @fnv 0x004617e0', '''// 45A120 -> 658930: logical end including null slots.
static_assert(offsetof(TESDataHandler, arrayAddonNodes) == 0x1ec);
unsigned int TESDataHandler::GetAddonNodeCount()
{
    return arrayAddonNodes->GetSize();
}

// @fnv 0x004617e0''')
    if path == 'src/fallout_shared/bgssceneinfo.cpp':
        text = block(text, 'struct StatDetector\n', 'extern StatUnique DAT_011c5b30;', '')
        return edit(text, 'DAT_011dea10->TES_UnloadAddonNodes();', '::g_TES->UnloadAddonNodes();')
    if path == 'src/fallout_shared/bgsaddonnode.cpp':
        text = edit(text, 'extern unsigned int DAT_011c8054;', 'static unsigned int DAT_011c8054;')
        return edit(text, 'if (FUN_00448bf0())', 'if (IsMasterParticleSystem())')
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
