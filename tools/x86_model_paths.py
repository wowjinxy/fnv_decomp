"""Win32 444040: filename queue, distinct from 443D30 (TESModel*) and 4442C0 (texture list)."""

from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER
from x86_sky_roots import MAIN
from x86_terminal_geometry import LOADER


API = '#include "fnv_model_loader.h"\n'
DECAL = '#include "BSTempEffectSimpleDecal.h"\n'


def bound_items(text):
    # The three-argument calls mislabeled ProcessModelRequest are releases.
    text = block(text, 'struct LoaderS\n', '// @fnv 0x00807ee0', API)
    text = block(text, 'struct AEModelLoader\n', '// Copies the effect and its item entries', '')
    text = block(text, 'struct BIModelLoader\n', 'struct BIShaderManager\n', '')
    text = edit(text, 'extern BIModelLoader* DAT_011c3b3c;\n', '')
    text = block(text, 'class ModelLoader\n', 'extern const char kMagicModelHitEffectName[];', '')
    text = block(text, 'struct ModelLoaderP\n', 'struct FUN_00410360 : ExtraP', '')
    text = block(text, 'struct ModelLoaderA\n', '// Loads saved weapon and armor models', '')
    text = edit(text, 'g_modelLoader->ProcessModelRequest(', 'g_modelLoader->ReleaseModel(', 3)
    text = edit(text, 'g_pAEModelLoader->ProcessModelRequest(', 'g_modelLoader->QueueModel(', 2)
    text = edit(text, 'DAT_011c3b3c->ModelLoader_ReleaseModel(', 'g_modelLoader->ReleaseModel(', 3)
    text = edit(text, '((ModelLoader*)g_modelLoader)->ModelLoader_ReleaseModel(', 'g_modelLoader->ReleaseModel(')
    text = edit(text, '((ModelLoader*)g_modelLoader)', 'g_modelLoader')
    text = edit(text, '((ModelLoaderP*)DAT_011c3b3c)', 'g_modelLoader', 2)
    text = edit(text, '->ModelLoader_LoadFile(', '->LoadFile(', 2)
    return edit(text, '((ModelLoaderA*)DAT_011c3b3c)->ModelLoader_QueueModel_00444040(',
                'g_modelLoader->QueueModel(', 2)


def magic(text):
    text = edit(text, '    virtual void* GetModelFilePath();', '    virtual const char* GetModelFilePath();')
    text = block(text, 'class B81D920ModelLoader\n', 'class B81D920Base\n', '')
    text = edit(text, 'g_pkB81D920ModelLoader->ProcessModelRequest(', 'g_modelLoader->QueueModel(')
    text = block(text, 'struct QueueHelper\n', 'extern TESSaveLoadGame* g_TESSaveLoadGame;', '')
    text = block(text, '        ((fnv_0081d2a0::QueueHelper*)g_modelLoader)', '((TESModel*)',
                 '        g_modelLoader->QueueModel(')
    return edit(text, 'g_modelLoader->QueueModelLoad(', 'g_modelLoader->ReleaseModel(', 2)


def script(text):
    # 5D235C pushes the temporary for 4472A0, not the model's v+14.
    text = block(text, 'namespace fnv_005d22d0 {', 'bool __cdecl Script_ParseParameters(',
                 API + '''namespace fnv_005d22d0 {
struct ScriptOwner {
    unsigned pad[6];
    TESModel model;
};
static_assert(offsetof(ScriptOwner, model) == 0x18);

''')
    return block(text, '        if (obj->m_18.GetCount() > 0) {', '\n    }\n    return true;',
                 '''        if (obj->model.m_kModelFilePath.Length()) {
            NiPointer<Model> held(nullptr);
            if (!g_modelLoader->FindModel(obj->model.GetModelFilePath(), held))
                g_modelLoader->QueueModel(obj->model.GetModelFilePath(), 5, nullptr, 0, true, false, false);
        }''')


def model_paths(text, path):
    # F864B0/FD7750 are the initializer/exit thunk of the existing
    # NiPointer<QueuedFile> in BSTempEffectSimpleDecal, not another slot.
    if path == GLOBALS:
        return block(text, '// @fnv 0x00f864b0', '// @fnv 0x00f864d0',
                     '// 011D6C40: owned by BSTempEffectSimpleDecal::ms_pPreloadDecalDataFile.\n')
    if path == GLOBAL_HEADER:
        return edit(text, 'extern GlobalObject_00528cb0 g_011d6c40;\n', '')
    if path == MAIN:
        text = edit(text, 'void PreloadDecalData();\n', '')
        return DECAL + edit(text, '    PreloadDecalData();', '    ::BSTempEffectSimpleDecal::PreloadDecalData();')
    if path == 'src/fallout_shared/tesobjectweap_decls.h':
        return block(text, '// pdb: class ModelLoader, size 0x30', '#include "../../include/TES.h"', API)
    if path == 'src/fallout_shared/tesobjectweap.cpp':
        text = block(text, '// BGSProjectile and BGSImpactDataSet reached', '// @fnv 0x00525510', '''
static_assert(offsetof(TESObjectWEAP, data) + offsetof(WeaponProperties, cFlags) == 0x100);
static_assert(offsetof(TESObjectWEAP, data) + offsetof(WeaponProperties, pProjectile) == 0x118);
static_assert(offsetof(TESAmmo, NVdata) + offsetof(AmmoProjectileData, m_pProjectile) == 0xb4);
static_assert(offsetof(TESObjectWEAP, ShellCasingModel) == 0x1d0);
static_assert(offsetof(TESObjectWEAP, ScopeModel) == 0x1e8);
static_assert(offsetof(TESObjectWEAP, pImpactDataSet) == 0x24c);

// @fnv 0x004ad010
bool TESObjectWEAP::GetHasScope()
{
    return (data.cFlags & 4) != 0;
}

// @fnv 0x00525a90
BGSProjectile* TESObjectWEAP::GetProjectileData(Actor* holder)
{
    auto* ammo = GetCurrentAmmo(holder);
    if (ammo && ammo->NVdata.m_pProjectile)
        return ammo->NVdata.m_pProjectile;
    return data.pProjectile;
}

''')
        text = edit(text, 'reinterpret_cast<ProjectilePreloadView*>(GetProjectileData(0))',
                    'static_cast<BGSPreloadable*>(GetProjectileData(0))')
        return edit(text, 'reinterpret_cast<ImpactDataSetPreloadView*>(pImpactDataSet)',
                    'static_cast<BGSPreloadable*>(pImpactDataSet)')
    if path == 'src/staging/blk_00520000_od.cpp':
        return block(text, 'struct Obj\n{\n    int FUN_008d80e0();', 'struct _ref_006815c0\n', '')
    if path == LOADER:
        text = block(text, 'struct QEntry444;', 'namespace fnv_00444350 {', '')
        text = block(text, '    void QueueKFPathDirect(', '\n', '')
        return edit(text, 'QueueKFPathDirect(name, priority, queued, 0, 1, 0, 0);',
                    'QueueModel(name, priority, static_cast<QueuedFile*>(queued), 0, true, false, false);')
    if path == 'src/fallout_shared/tes.cpp':
        text = edit(text, '    return iResult;\n}\n\nstruct SkyModeAccess', '''    return iResult;
}

// 45C6B0 is the same form-type switch in weapon, stage and bound-object queues.
int TES::GetModelResourceType(TESObject* object)
{
    return TES_GetLODMult(object);
}

struct SkyModeAccess''')
        text = block(text, 'namespace fnv_0045a1e0 {', 'struct ModelSetting\n', '''
#include "BGSBodyPartData.h"
#include "TESObjectWEAP.h"
extern TESObjectWEAP* DAT_011ca278; // TESDataHandler's default Fists (form 1F4)
static_assert(offsetof(TES, spPreloadedForms) == 0xac);
static_assert(offsetof(TESDataHandler, listPartData) == 0x180);
static_assert(offsetof(BGSBodyPartData, pPartArray) == 0x34);
static_assert(sizeof(BGSPreloadable) == 4);

// @fnv 0x0045a1e0
void TES::PreloadForms()
{
    if (spPreloadedForms)
        return;
    AutoMemContext context(7, true, DAT_01017874, 0x1bd0);
    AssignPreloadQueue(spPreloadedForms, new QueuedFile(5));
    auto* node = g_dataHandler->GetBGSBodyPartDataList();
    while (node && (node->m_pkNext || node->m_item)) {
        auto* body = node->m_item;
        node = node->m_pkNext;
        if (body)
            static_cast<BGSPreloadable*>(body)->QueueResourceLoad(
                IO_TASK_PRIORITY_IO_TASK_PRIORITY_VERY_LOW, spPreloadedForms);
    }
    if (DAT_011ca278)
        DAT_011ca278->QueueResourceLoad(5, spPreloadedForms, false);
}

// @fnv 0x0045a350
void TES::UnPreloadForms()
{
    AssignPreloadQueue(spPreloadedForms, nullptr);
}

''')
        text = block(text, 'namespace fnv_0045a520 {', 'struct AnimIdle;\nstruct AttachDistant3DTask;', '')
        return block(text, 'namespace fnv_0045a370 {', '#include "fnv_win32_exterior_water.inl"',
                     '#include "fnv_win32_default_models.inl"\n\n')
    if path == 'src/staging/blk_00440000_od.cpp':
        text = edit(text, 'void __cdecl UnloadDecalData();\n', '')
        text = DECAL + edit(text, '    UnloadDecalData();', '    ::BSTempEffectSimpleDecal::UnloadDecalData();')
        text = block(text, 'namespace fnv_0045a350 {', '}  // namespace fnv_0045a350', '')
        text = edit(text, '}  // namespace fnv_0045a350\n', '')
        text = edit(text, '    void ClearIdlePointer();\n', '')
        text = edit(text, '    ClearIdlePointer();', '    reinterpret_cast<::TES*>(this)->UnPreloadForms();')
        text = edit(text, '    void LoadStartMenuModels();\n', '')
        return edit(text, '    LoadStartMenuModels();', '    reinterpret_cast<::TES*>(this)->UnloadDefaultModels();')
    if path == 'src/fallout_shared/tesnpc.cpp':
        return block(text, 'struct GlobalObject_00528cb0\n', 'extern BSFaceGenManager* DAT_011d59e8;', '')
    if path == 'src/fallout/ai/playercharacter.cpp':
        text = edit(text, 'g_modelLoader->ModelLoader_QueueModel_00444040(', 'g_modelLoader->QueueModel(')
        return edit(text, 'false), priority, task, 0, true, false,',
                    'false), priority, reinterpret_cast<QueuedFile*>(task), 0, true, false,')
    if path == 'src/fallout/magic/bounditemeffect.cpp':
        return bound_items(text)
    if path == 'src/fallout/magic/magicmodelhiteffect.cpp':
        return magic(text)
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        return script(text)
    if path == 'src/fallout_shared/bipedanim_decl_variant.cpp':
        return edit(text, 'g_modelLoader->QueueFile(path,', 'g_modelLoader->QueueModel(path,')
    if path == 'src/fallout_shared/bipedanim_decls_decl_bipedanim.h':
        return block(text, 'class ModelLoader\n', 'class BipedAnimBone\n', API)
    if path in ('src/fallout_shared/sky/precipitation_decls.h',
                'src/fallout/magic/magicmodelhiteffect_decls.h'):
        return block(text, 'class ModelLoader\n', 'extern ModelLoader* g_modelLoader;', API)
    return text
