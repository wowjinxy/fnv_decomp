// Compiled with NiSkinData's stream records. Bone transforms and weights
// are borrowed; the bound at +34 is a four-float NiSphere, not a pointer.
#include "NiSkinInstance.h"
#include "NiBound.h"

static_assert(offsetof(NiSkinInstance, m_pSkinData) == 8);
static_assert(offsetof(NiSkinInstance, m_pRootParent) == 0x10);
static_assert(offsetof(NiSkinInstance, m_ppBones) == 0x14);
static_assert(offsetof(NiSkinData, m_kSkinTransform) == 0x0c);
static_assert(offsetof(NiSkinData, m_pBoneData) == 0x40);
static_assert(offsetof(NiSkinData, m_uiBoneCount) == 0x44);
static_assert(offsetof(SkinBoneData, m_kBound) == 0x34 && sizeof(SkinBoneData) == 0x4c);
static_assert(offsetof(NiAVObject, m_kWorld) == 0x68);

// @fnv 0x00a86530
void NiSkinInstance::UpdateModelBound(NiBound& bound)
{
    auto* data = GetSkinData();
    const auto* bones = data->m_pBoneData;
    auto read = [&](unsigned i, NiBound& local) {
        const auto& sphere = bones[i].m_kBound;
        local.m_kCenter.x = sphere.m_kCenter;
        local.m_kCenter.y = sphere.y;
        local.m_kCenter.z = sphere.z;
        local.m_fRadius = sphere.m_fRadius;
    };
    NiBound local;
    read(0, local);
    bound.Update(local, m_ppBones[0]->m_kWorld);
    for (unsigned i = 1, count = data->m_uiBoneCount; i < count; ++i) {
        read(i, local);
        const auto& world = m_ppBones[i]->m_kWorld;
        // A86571: only later bones with exactly unit scale skip rotation.
        if (world.m_fScale == 1.0f) {
            local.m_kCenter.x += world.m_Translate.x;
            local.m_kCenter.y += world.m_Translate.y;
            local.m_kCenter.z += world.m_Translate.z;
        } else {
            local.Update(local, world);
        }
        bound.Merge(static_cast<const NiBound*>(&local));
    }
    NiTransform inverse;
    static_cast<NiAVObject*>(m_pRootParent)->m_kWorld.InvertTransform(inverse);
    bound.TransformPoint(data->m_kSkinTransform * inverse);
}
