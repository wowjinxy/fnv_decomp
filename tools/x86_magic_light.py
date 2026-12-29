"""Win32 magic light ownership, caster update and point-light forwarding."""
from x86_doors import block, edit

HEADER = '#include "fnv_win32_magic_light.h"\n'
MAGIC = 'src/fallout/magic/'


def caster(text):
    text = block(text, 'class MagicEffectCollection\n', '// pdb: clas', HEADER + '\n')
    text = block(text, 'class B8B10Effect\n', '// @fnv 0x00818b10', '')
    text = block(text, 'void B8B10Owner::UpdateEffect(float fTime)', '\n}', '''void MagicCaster::UpdateMagicCaster(float delta)
{
    if (apTargetLight)
    {
        apTargetLight->MagicLight_Update(delta);
        if (!GetSelectedMagicItem() && !apTargetLight->IsActive())
        {
            if (apTargetLight)
                apTargetLight->MagicLight_ScalarDtor(1);
            apTargetLight = nullptr;
        }
    }''')
    text = block(text, 'struct FUN_0081c470_shell\n', 'struct CastingCheck', '')
    text = edit(text, '((FUN_0081c470_shell*)apTargetLight)->', 'apTargetLight->')
    text = block(text, 'struct LightDelete\n', 'extern Setting AimRangeSetting;', '')
    return edit(text, 'delete (LightDelete*)apTargetLight;', 'apTargetLight->MagicLight_ScalarDtor(1);')


def light(text):
    text = block(text, 'struct FUN_0081c470_shell\n', '// @fnv 0x0081c320', HEADER + '''
extern ShadowSceneNode* DAT_011f91c8[4];
static_assert(offsetof(TESObjectLIGH, data) + offsetof(LightSourceData, color) == 0xa4, "RGB");

// @fnv 0x0081c470
void MagicEffectCollection::MagicLight_Fade(bool rising, float seconds)
{
    fadeIn = rising;
    duration = seconds;
    elapsed = 0.0f;
}

''')
    text = block(text, 'void MagicEffectCollection::MagicLight_Update(', '\n}', '''void MagicEffectCollection::MagicLight_Update(float delta)
{
    if (!form)
        return;

    if (duration > 0.0f)
    {
        elapsed += delta;
        const unsigned rgb = form->data.color;
        float scale = fadeIn ? elapsed / duration : 1.0f - elapsed / duration;
        // Landing exactly on either endpoint does not finish the fade.
        if (scale > 1.0f)
        {
            duration = 0.0f;
            scale = 1.0f;
        }
        else if (scale < 0.0f)
        {
            duration = 0.0f;
            scale = 0.0f;
        }
        const float factor = static_cast<float>(scale / 255.0);
        const NiColor color((rgb & 255) * factor, ((rgb >> 8) & 255) * factor,
                            ((rgb >> 16) & 255) * factor);
        static_cast<NiPointLight*>(state.point.m_pObject)->SetDiffuseColor(color);
    }
    form->UpdatePointLight(&state, nullptr);''')
    text = edit(text, 'ShadowSceneNode* __cdecl MLGetShadowSceneNode(int aiIndex);\n', '')
    text = edit(text, 'MLGetShadowSceneNode(0)', 'DAT_011f91c8[0]')
    text = block(text, 'ShadowSceneNode* FUN_00450b80(int i);', '// @fnv 0x0081c240', '')
    return block(text, 'FUN_0081c240::~FUN_0081c240()', '\n}', '''MagicEffectCollection::~MagicEffectCollection()
{
    if (owner.m_pObject)
        static_cast<NiNode*>(owner.m_pObject)->RemoveObject(static_cast<NiPointLight*>(state.point.m_pObject));
    owner = static_cast<NiRefObject*>(nullptr);
    if (ShadowSceneNode* shadow = DAT_011f91c8[0])
        FnvRemoveMagicLight(shadow, static_cast<NiPointLight*>(state.point.m_pObject));
    state.point = static_cast<NiRefObject*>(nullptr);
    form = nullptr;''')


def form(text):
    text = block(text, 'struct S_0050de20_Obj\n', '// @fnv 0x0050de20', HEADER + '''
#include "TESObjectLIGH.h"
static_assert(offsetof(TESObjectLIGH, data) + offsetof(LightSourceData, flags) == 0xa8 &&
              offsetof(TESObjectLIGH, fFade) == 0xb4, "light form");
''')
    text = block(text, 'bool __thiscall S_0050de20_Class::TESObjectLIGH_Update(', '\n}', '''bool TESObjectLIGH::UpdatePointLight(FnvLightUpdate* light, NiPoint3* extra)
{
    return UpdatePointLight(light->point, &light->time, extra);''')
    text = block(text, 'struct Ptr\n', 'struct TimeGlobal\n', '')
    text = block(text, 'struct Host\n', '// @fnv 0x0050de60', '')
    start = text.index('bool Host::TESObjectLIGH_Update_(Ptr p1,')
    end = text.index('\n}', start)
    body = edit(text[start:end], 'Host::TESObjectLIGH_Update_(Ptr p1,',
                'TESObjectLIGH::UpdatePointLight(NiPointer<NiRefObject> p1,')
    body = edit(body, 'p1.Modelloader_GetReferencedThis()', 'reinterpret_cast<Obj*>(p1.m_pObject)', 7)
    return text[:start] + body.replace('m_a8', 'data.flags').replace('m_b4', 'fFade') + text[end:]


def magic_light(text, path):
    if path == MAGIC + 'magiccaster.cpp':
        return caster(text)
    if path == MAGIC + 'magiclight.cpp':
        return light(text)
    if path == MAGIC + 'magicfogprojectile.cpp':
        text = block(text, '// Returns true when _m14 is greater than _gModifierZero.', '// @fnv 0x00818ba0', HEADER)
        return block(text, 'bool MagicFogProjectile::IsAboveZero()', '\n}', '''bool MagicEffectCollection::IsActive() const
{
    return duration > 0.0f;''')
    if path == 'src/staging/blk_00800000_od.cpp':
        text = block(text, 'struct FUN_0081c240_class\n', '// @fnv 0x0080fcc0', HEADER)
        text = edit(text, 'FUN_0080fcc0_class', 'MagicEffectCollection', 4)
        return edit(text, '((FUN_0081c240_class*)this)->FUN_0081c240();', 'this->~MagicEffectCollection();')
    if path == 'include/TESObjectLIGH.h':
        text = edit(text, 'class NiAVObject;', '''#include "NiPointer.h"
class NiRefObject;
class NiPoint3;
struct FnvLightUpdate;
class NiAVObject;''')
        return edit(text, '    unsigned int GetColor();', '''    unsigned int GetColor();
    bool UpdatePointLight(FnvLightUpdate*, NiPoint3*);
    bool UpdatePointLight(NiPointer<NiRefObject>, float*, NiPoint3*);''')
    if path == 'src/staging/blk_00500000_od.cpp':
        return form(text)
    if path == 'src/fallout_shared/extradatalist_o2_variant.cpp':
        # The only mapped function here is the B5EED0 light search.
        # B5EF5A calls B5CFF0; do not create a private copy of its lock.
        if text.count('// @fnv ') != 1 or '// @fnv 0x00b5eed0' not in text:
            raise ValueError('unexpected light removal unit')
        return '''#define FNV64_NIPOINTER_INLINE_BODIES
#include "ShadowSceneNode.h"
#include "ShadowSceneLight.h"
#include "NiPointLight.h"
#include "fnv_win32_shadow_queue.h"
''' + HEADER + '''
static_assert(offsetof(ShadowSceneNode, lLightList) == 0xb4 &&
              offsetof(ShadowSceneNode, bAllowLightRemoveQueues) == 0x1fc &&
              offsetof(ShadowSceneLight, spLight) == 0xf8, "shadow light removal");
// @fnv 0x00b5eed0
void FnvRemoveMagicLight(ShadowSceneNode* shadow, NiPointLight* light)
{
    if (!light || !shadow->bAllowLightRemoveQueues)
        return;
    for (auto* item = shadow->lLightList.head; item; item = item->next) {
        if (item->light && item->light->spLight.m_pObject == light) {
            QueueLightRemoval(shadow, 0, NiPointer<ShadowSceneLight>(item->light));
            return;
        }
    }
}
'''
    return text
