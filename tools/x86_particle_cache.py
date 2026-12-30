"""Win32 TES particle model cache: the list, callers and model release path."""
from x86_cell_eviction import WORLD, PLAYER, RESET, SHUTDOWN
from x86_doors import block, edit, SHARED

DEBRIS = SHARED + 'tempeffects/bstempeffectdebris.cpp'
PARTICLE = SHARED + 'tempeffects/bstempeffectparticle.cpp'


def particle_cache(s, path):
    if path == 'include/TES.h':
        return edit(s, '    unsigned int GetUnusedCachedParticleObject(NiAVObject*, void*);',
                    '''    unsigned int GetUnusedCachedParticleObject(NiAVObject*, NiPointer<NiAVObject>&);
    void SetupTemporaryParticleCache();
    void CleanupTemporaryParticleCache();''')
    if path == WORLD:
        return world(s)
    if path == PLAYER:
        s = edit(s, '    void PreloadModelSettings();\n', '')
        return edit(s, 'DAT_011dea10->PreloadModelSettings();', '::g_TES->SetupTemporaryParticleCache();')
    if path == RESET:
        s = block(s, 'struct FUN_004539a0_tes\n', 'struct FUN_00ad8780_audio\n', '')
        s = edit(s, 'extern FUN_004539a0_tes* DAT_011dea10;\n', '')
        return edit(s, 'DAT_011dea10->TES_CleanupTemporaryParticleCache();',
                    '::g_TES->CleanupTemporaryParticleCache();')
    if path == SHUTDOWN:
        s = edit(s, '    void TES_CleanupTemporaryParticleCache();\n', '')
        return edit(s, '    TES_CleanupTemporaryParticleCache();',
                    '    reinterpret_cast<::TES*>(this)->CleanupTemporaryParticleCache();')
    if path == DEBRIS:
        return debris(s)
    if path == PARTICLE:
        return particle(s)
    return s


def world(s):
    # The scalar (0045AE20) and vector (00667120) deleting destructors
    # are compiler output for delete node and delete[] clones respectively.
    s = block(s, 'struct FUN_0045ae20_shell\n', 'struct FUN_00451250_shell\n', '')
    s = block(s, 'struct ParticleCacheEntry : GO\n', 'struct FUN_00b5ddb0_self\n', '')
    s = block(s, '// Exe 0x0066b0d0 / 0x0045cec0:', 'namespace s450dd0 {', '')
    s = block(s, 'struct ModelPtr\n', 'struct NavMeshHolder\n', CACHE)
    s = block(s, 'extern bool DAT_011c3f08;', '// @fnv 0x0045a750',
              'static bool particleModelsPreloaded; // 011C3F08, process lifetime\n')
    s = edit(s, 'void PreloadOwner::PreloadModelSettings()', 'void TES::SetupTemporaryParticleCache()')
    s = edit(s, 'DAT_011c3f08', 'particleModelsPreloaded', 2)
    s = edit(s, 'AddCloneEntry((NiObject*)g_modelLoader->LoadFile(',
             'AddTemporaryParticleObjectToCache(g_modelLoader->LoadFile(', 8)
    s = block(s, 'struct FUN_0045ae20\n', '// @fnv 0x0045ac80', '')
    s = edit(s, 'void Target::TES_CleanupTemporaryParticleCache()', 'void TES::CleanupTemporaryParticleCache()')
    s = edit(s, 'FUN_0045ae20* current = head;', 'auto* current = pParticleCacheHead;')
    s = edit(s, 'FUN_0045ae20* next = current->FUN_0044ddc0();', 'auto* next = current->next;')
    return edit(s, '    head = 0;\n    if (*::FnvGame::Value_011cebb0.String())',
                '    pParticleCacheHead = nullptr;\n    if (*::FnvGame::Value_011cebb0.String())')


CACHE = '''class TES__ParticleObjectCache
{
public:
    NiPointer<NiAVObject> model;
    NiPointer<NiAVObject>* slots;
    TES__ParticleObjectCache* next;
    TES__ParticleObjectCache();
    ~TES__ParticleObjectCache();
};
static_assert(offsetof(TES, pParticleCacheHead) == 0xb0);
static_assert(offsetof(NiAVObject, m_pkParent) == 0x18);
static_assert(sizeof(TES__ParticleObjectCache) == 12);
static_assert(offsetof(TES__ParticleObjectCache, slots) == 4);
static_assert(offsetof(TES__ParticleObjectCache, next) == 8);

// @fnv 0x0045ab30
TES__ParticleObjectCache::TES__ParticleObjectCache() : model(nullptr)
{
    model = nullptr;
    slots = nullptr;
    next = nullptr;
}

// @fnv 0x0045ae50
TES__ParticleObjectCache::~TES__ParticleObjectCache()
{
    model = nullptr;
    delete[] slots;
}

// @fnv 0x0045a9a0
void TES::AddTemporaryParticleObjectToCache(NiAVObject* model)
{
    if (!model)
        return;
    for (auto* node = pParticleCacheHead; node; node = node->next)
        if (node->model.m_pObject == model)
            return;
    auto* node = new TES__ParticleObjectCache;
    node->model = model;
    node->next = pParticleCacheHead;
    pParticleCacheHead = node;
    node->slots = new NiPointer<NiAVObject>[3];
    node->slots[0] = model;
    for (int i = 1; i < 3; ++i)
        node->slots[i] = static_cast<NiAVObject*>(model->NiObject::Clone());
}

// @fnv 0x0045aba0
unsigned int TES::GetUnusedCachedParticleObject(NiAVObject* model, NiPointer<NiAVObject>& instance)
{
    instance = nullptr;
    auto* node = pParticleCacheHead;
    while (node && node->model.m_pObject != model)
        node = node->next;
    if (!node)
        return 0;
    if (node->slots)
        for (int i = 0; i < 3; ++i)
            if (node->slots[i].m_pObject && !node->slots[i].m_pObject->m_pkParent)
            {
                instance = node->slots[i];
                return 2;
            }
    return 1;
}

'''


def debris(s):
    s = block(s, 'class MemberPtr\n', 'class FUN_00682c40 : public EffectBase', '')
    s = block(s, 'struct ScenePointer : MemberPtr\n', 'struct ModelService\n', '')
    s = block(s, 'struct QueueService\n', 'struct EffectRegistry\n', '')
    s = edit(s, 'extern QueueService* g_011dea10;', 'extern TES* g_TES;')
    s = edit(s, 'MemberPtr m_18;', 'NiPointer<NiAVObject> m_18;')
    s = edit(s, 'm_18.FUN_0066b0d0(0);', 'm_18 = nullptr;', 2)
    s = edit(s, 'm_18.FUN_0066b0d0((int)update->FUN_00a5d2c0(clone));',
             'm_18 = reinterpret_cast<NiAVObject*>(update->FUN_00a5d2c0(clone));')
    s = edit(s, 'static_cast<ScenePointer&>(m_18).Modelloader_GetReferencedThis()',
             'reinterpret_cast<SceneObject*>(m_18.m_pObject)', 10)
    s = edit(s, '''        if (g_011dea10)
            g_011dea10->FindMatchingNode(update, &m_18);''',
             '''        static_assert(offsetof(FUN_00682c40, m_18) == 0x18);
        if (g_TES)
            g_TES->GetUnusedCachedParticleObject(reinterpret_cast<NiAVObject*>(update), m_18);''')
    return '#include "TES.h"\n#include "NiAVObject.h"\n' + s


def particle(s):
    s = block(s, 'struct WorldMgr\n{\n    int TryLoad(', 'struct Queue\n', 'extern TES* g_TES;\n')
    s = edit(s, '        success = g_TES->TryLoad(loaded6, &reinterpret_cast<Ptr&>(m_flt));',
             '''        success = g_TES->GetUnusedCachedParticleObject(reinterpret_cast<NiAVObject*>((Obj*)loaded6),
                                                        reinterpret_cast<NiPointer<NiAVObject>&>(m_flt));''')
    return '#include "TES.h"\n' + s
