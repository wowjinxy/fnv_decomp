// PC 010A1024. The first plane is persistent, the second is derived.
#include "NiBSPNode.h"
#include "NiCullingProcess.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_equal_four.h"
#include "fnv_native_stream_bytes.h"

static_assert(sizeof(NiBSPNode) == 0xcc);
static_assert(offsetof(NiBSPNode, m_kModelPlane) == 0xac);
static_assert(offsetof(NiBSPNode, m_kWorldPlane) == 0xbc);

// fnv_native_node.inl owns this specialization, even in units with generic array bodies.
template<> void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::SetSize(unsigned);

const NiRTTI NiBSPNode::ms_kRTTI("NiBSPNode", &NiNode::ms_kRTTI);
const NiRTTI* NiBSPNode::GetRTTI() const { return &ms_kRTTI; }

NiBSPNode::NiBSPNode() : NiNode(0)
{
    m_kChildren.SetSize(2);
    m_kChildren.m_usGrowBy = 0;
}

// @fnv 0x00a9aea0
NiObject* __cdecl NiBSPNode_CreateObject()
{
    return new NiBSPNode;
}

// @fnv 0x00a9ae00
NiObject* NiBSPNode::MakeClone(CloningProcess& process)
{
    auto* copy = new NiBSPNode;
    NiNode::CopyMemberData(copy, process);
    copy->m_kModelPlane = m_kModelPlane;
    return copy;
}

// @fnv 0x00a9acb0
bool NiBSPNode::IsEqual(NiObject* other) const
{
    return NiNode::IsEqual(other) &&
           FnvScene::EqualFour(m_kModelPlane, static_cast<const NiBSPNode*>(other)->m_kModelPlane);
}

// A69AC0 / EB5410 share the four-float record layout with NiSphere.
void NiBSPNode::LoadBinary(NiStream& stream)
{
    NiNode::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_kModelPlane.m_kNormal);
    FnvStartup::ReadStreamValue(stream, m_kModelPlane.y);
    FnvStartup::ReadStreamValue(stream, m_kModelPlane.z);
    FnvStartup::ReadStreamValue(stream, m_kModelPlane.m_fConstant);
}

void NiBSPNode::SaveBinary(NiStream& stream)
{
    NiNode::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_kModelPlane.m_kNormal);
    FnvStartup::WriteStreamValue(stream, m_kModelPlane.y);
    FnvStartup::WriteStreamValue(stream, m_kModelPlane.z);
    FnvStartup::WriteStreamValue(stream, m_kModelPlane.m_fConstant);
}

char* __fastcall NiPlane_GetViewerString(const NiPlane*, void*, const char*);

// @fnv 0x00a9acf0
void NiBSPNode::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiNode::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*strings, NiPlane_GetViewerString(&m_kModelPlane, nullptr, "m_kModelPlane"));
    AppendViewerString(*strings, NiPlane_GetViewerString(&m_kWorldPlane, nullptr, "m_kWorldPlane"));
}

namespace {
NiPoint3 BSPNormal(const NiPlane& plane)
{
    return NiPoint3(plane.m_kNormal, plane.y, plane.z);
}

void SetBSPNormal(NiPlane& plane, const NiPoint3& normal)
{
    plane.m_kNormal = normal.x;
    plane.y = normal.y;
    plane.z = normal.z;
}
}

// @fnv 0x00a9a760
void NiBSPNode::UpdateWorldPlane()
{
    const auto normal = m_kWorld.m_Rotate * BSPNormal(m_kModelPlane);
    SetBSPNormal(m_kWorldPlane, normal);
    const float offset = m_kWorld.m_Translate.Dot(normal);
    m_kWorldPlane.m_fConstant = offset + m_kWorld.m_fScale * m_kModelPlane.m_fConstant;
}

// @fnv 0x00a9a840
void NiBSPNode::UpdateWorldData(NiUpdateData& data)
{
    NiAVObject::UpdateWorldData(data);
    UpdateWorldPlane();
}

// @fnv 0x00a9a860
void NiBSPNode::ApplyTransform(const NiMatrix3& rotation, const NiPoint3& translation, bool left)
{
    NiMatrix3 localRotation;
    NiPoint3 localTranslation;
    if (left) {
        const auto& r = m_kLocal.m_Rotate;
        const auto& t = m_kLocal.m_Translate;
        localRotation = r.TransposeTimes(rotation * r);
        NiPoint3 offset = rotation * t;
        for (unsigned i = 0; i < 3; ++i)
            offset.components[i] = (translation.components[i] + offset.components[i]) - t.components[i];
        localTranslation = r.Transpose() * offset;
        localTranslation *= 1.f / m_kLocal.m_fScale;
    }
    const auto& matrix = left ? localRotation : rotation;
    const auto& shift = left ? localTranslation : translation;
    NiMatrix3 inverse;
    matrix.Inverse(inverse); // The PC uses the adjugate even on failure.
    const auto normal = inverse.Transpose() * BSPNormal(m_kModelPlane);
    SetBSPNormal(m_kModelPlane, normal);
    m_kModelPlane.m_fConstant += normal.Dot(shift);
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
        if (auto* child = m_kChildren.m_pBase[i].m_pObject)
            child->ApplyTransform(matrix, shift, true);
}

// @fnv 0x00a9ac10
void NiBSPNode::OnVisible(NiCullingProcess& culler)
{
    const auto& camera = culler.m_pkCamera->m_kWorld;
    float distance = m_kWorldPlane.Distance(camera.m_Translate);
    if (!(distance < 0 || distance > 0)) {
        // The tie-break classifies column zero as a point, including the constant.
        const auto& r = camera.m_Rotate.m_pEntry;
        distance = m_kWorldPlane.Distance(NiPoint3(r[0][0], r[1][0], r[2][0]));
    }
    const unsigned firstIndex = distance < 0 ? 1 : 0;
    auto* first = m_kChildren.m_pBase[firstIndex].m_pObject;
    auto* second = m_kChildren.m_pBase[1 - firstIndex].m_pObject;
    if (first)
        first->Cull(culler);
    if (second)
        second->Cull(culler);
}
