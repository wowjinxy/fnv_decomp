// 004E6620: the group's own geometry and its placed refs have different gates.
#include "BSShader.h"
#include "BSRenderedTexture.h"
#include "BSTextureManager.h"
#include "fnv_render_cleanup.h"
#include "fnv_win32_water_globals.h"

namespace WaterRelease {
struct Property
{
    unsigned char prefix[0x138];
    NiPointer<NiRefObject> t138, t13c, t140, t144;
};
static_assert(offsetof(Property, t138) == 0x138 && offsetof(Property, t144) == 0x144);
static_assert(offsetof(BSShader, iShaderType) == 0x68);
static_assert(offsetof(TESWaterSystem, m04) == 4);

inline void ClearProperty(NiAVObject* object)
{
    auto* prop = reinterpret_cast<Property*>(object->GetProperty(3u));
    prop->t13c = nullptr;
    prop->t140 = nullptr;
    prop->t138 = nullptr;
    prop->t144 = nullptr;
}

inline void ReturnTarget(const NiPointer<NiRefObject>& slot)
{
    if (slot.m_pObject)
        ::BSShaderManager_GetTextureManager()->AddRenderedTexture(
            reinterpret_cast<BSRenderedTexture*>(slot.m_pObject));
}
}

// 004E8030: 0043B4A0 borrows slot zero, not the first occupied slot.
NiAVObject* TESWaterSystem::GetWaterGeometry(TESObjectREFR* ref)
{
    if (!ref || !ref->GetNiNode())
        return nullptr;
    auto* base = static_cast<BGSPlaceableWater*>(ref->GetObjectReference());
    ++m04;
    if (!ref->GetNiNode() || !ref->GetNiNode()->IsSceneNode())
        return nullptr;
    NiAVObject* node = ref->GetNiNode()->m_kChildren.m_pBase[0].m_pObject;
    if (!node || !node->IsSceneNode())
        return nullptr;
    NiAVObject* child = static_cast<NiNode*>(node)->m_kChildren.m_pBase[0].m_pObject;
    if (!base || !base->IsFlagSet(0x40000000u))
        return child;
    if (!child || !child->IsSceneNode())
        return nullptr;
    return static_cast<NiNode*>(child)->m_kChildren.m_pBase[0].m_pObject;
}

// @fnv 0x004e6620
bool TESWaterSystem::DisableWaterSystem(bool release, bool keep)
{
    using namespace fnv_004e6620;
    DAT_01189624 = 0;
    DAT_011ad86e = 0;
    if (release)
    {
        auto* pos = m_kWaterZoneList.m_pkHead;
        while (pos)
        {
            auto* next = pos->m_pkNext;
            auto* group = pos->m_element;
            if (group->geometry.m_pObject)
                WaterRelease::ClearProperty(group->geometry.m_pObject);
            auto* child = group->m_kWaterReferences.m_pkHead;
            while (child)
            {
                auto* following = child->m_pkNext;
                if (child->m_element)
                {
                    if (auto* object = GetWaterGeometry(child->m_element))
                    {
                        auto* shader = static_cast<NiGeometry*>(object)->m_spShader;
                        if (shader && static_cast<BSShader*>(shader)->iShaderType == 13)
                            WaterRelease::ClearProperty(object);
                    }
                }
                child = following;
            }
            pos = next;
        }
        WaterRelease::ReturnTarget(sp08);
        WaterRelease::ReturnTarget(sp10);
        WaterRelease::ReturnTarget(sp14);
        WaterRelease::ReturnTarget(g_011c7b68);
        sp08 = nullptr;
        sp10 = nullptr;
        sp14 = nullptr;
        sp18 = nullptr;
        g_011c7b68 = nullptr;
        WaterRelease::ReturnTarget(g_011c7b64);
        g_011c7b64 = nullptr;
        if (((WaterService*)WaterShader_GetInstance()))
        {
            ((WaterService*)WaterShader_GetInstance())->AssignMember238(0);
            ((WaterService*)WaterShader_GetInstance())->WaterShader_SetWaterShaderReflectionTexture(0);
            ((WaterService*)WaterShader_GetInstance())->SetParam(0);
        }
        if (((OtherService*)ImageSpaceEffectWaterFFT_GetInstance()))
            ((OtherService*)ImageSpaceEffectWaterFFT_GetInstance())->ImageSpaceEffectWaterFFT_FreeUpTextureMemory();
        if (((OtherService*)ImageSpaceEffectWaterDisplacement_GetInstance()))
            ((OtherService*)ImageSpaceEffectWaterDisplacement_GetInstance())->Object_DoNothing();
        if (sound.IsValid())
            sound.Release();
        if (((WaterService*)WaterShader_GetInstance()))
            ((WaterService*)WaterShader_GetInstance())->WaterShader_SetWaterShaderNoiseMap(0);
    }
    DAT_011c7a68 = 0;
    if (!keep)
        DisplayWater(false, false, false);
    return true;
}
