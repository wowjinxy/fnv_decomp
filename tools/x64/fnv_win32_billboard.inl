// PC 0102BF44. The saved update is replayed after camera alignment.
#include "NiBillboardNode.h"
#include "NiBound.h"
#include "NiCullingProcess.h"
#include "NiRTTI.h"
#include "NiUpdateData.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_native_viewer_strings.inl"
#include <cmath>

float NiACos(float);
void __fastcall NiNode_UpdateRigidDownwardPass(NiNode*, int, NiUpdateData&, unsigned);

// @fnv 0x00a7e710
NiObject* NiBillboardNode::MakeClone(CloningProcess& process)
{
    auto* copy = new NiBillboardNode;
    NiNode::CopyMemberData(copy, process);
    copy->m_usFlags = m_usFlags;
    return copy;
}

// @fnv 0x00a7db30
bool NiBillboardNode::IsEqual(NiObject* object) const
{
    return NiNode::IsEqual(object) &&
           !((m_usFlags ^ static_cast<NiBillboardNode*>(object)->m_usFlags) & 7);
}

// @fnv 0x00a7e7b0
void NiBillboardNode::LoadBinary(NiStream& stream)
{
    NiNode::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a000102) {
        unsigned short bits = stream.m_usNiAVObjectFlags;
        if (stream.m_uiNifFileVersion < 0x04020003)
            bits = static_cast<unsigned short>(((bits & 0xe000) << 1) | (bits & 0x1fff));
        m_usFlags = bits >> 6;
    } else {
        FnvStartup::ReadStreamValue(stream, m_usFlags);
    }
    m_usFlags |= 8;
}

// @fnv 0x00a7e850
void NiBillboardNode::SaveBinary(NiStream& stream)
{
    NiNode::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_usFlags);
}

// @fnv 0x00a7db60
char* __cdecl NiBillboardNode_GetViewerString(const char* prefix, int mode)
{
    static const char* const labels[] = {"ALWAYS_FACE_CAMERA", "ROTATE_ABOUT_UP",
        "RIGID_FACE_CAMERA", "ALWAYS_FACE_CENTER", "RIGID_FACE_CENTER", "BSROTATE_ABOUT_UP"};
    if (static_cast<unsigned>(mode) < 6)
        return FormatViewerText(prefix, 0x16, "%s = %s", labels[mode]);
    // The original allocates before dispatch and has no default formatter.
    return static_cast<char*>(_NiMalloc_00aa1070(std::strlen(prefix) + 0x16));
}

// @fnv 0x00a7e890
void NiBillboardNode::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiNode::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*strings, NiBillboardNode_GetViewerString("m_eMode", m_usFlags & 7));
}

// @fnv 0x00a7dae0
void NiBillboardNode::UpdateDownwardPass(NiUpdateData& data, unsigned flags)
{
    m_fSavedTime = data.fTime;
    m_usFlags = (m_usFlags & ~8u) | (data.pad1 ? 8u : 0u);
    NiNode::UpdateDownwardPass(data, flags);
    UpdateWorldBound();
}

// @fnv 0x00a7da80
void NiBillboardNode::UpdateSelectedDownwardPass(NiUpdateData& data, unsigned flags)
{
    m_fSavedTime = data.fTime;
    NiNode::UpdateSelectedDownwardPass(data, flags);
    UpdateWorldBound();
}

// @fnv 0x00a7dab0
void NiBillboardNode::UpdateRigidDownwardPass(NiUpdateData& data, unsigned flags)
{
    m_fSavedTime = data.fTime;
    NiNode_UpdateRigidDownwardPass(this, 0, data, flags);
    UpdateWorldBound();
}

// @fnv 0x00a7e630
void NiBillboardNode::UpdateWorldBound()
{
    if (!m_kChildren.m_usESize)
        return;
    EnsureWorldBound();
    auto& bound = *reinterpret_cast<NiBound*>(m_kWorldBound);
    const auto& t = m_kWorld.m_Translate;
    const auto& center = bound.m_kCenter;
    const NiPoint3 delta(center.x - t.x, center.y - t.y, center.z - t.z);
    const float radius = std::sqrt(delta.Dot(delta)) + bound.m_fRadius;
    bound.SetCenterAndRadius(t, radius);
}

namespace {
NiPoint3 BoardColumn(const NiMatrix3& m, unsigned i)
{
    return NiPoint3(m.m_pEntry[0][i], m.m_pEntry[1][i], m.m_pEntry[2][i]);
}

void PutBoardColumn(NiMatrix3& m, unsigned i, const NiPoint3& v)
{
    m.m_pEntry[0][i] = v.x;
    m.m_pEntry[1][i] = v.y;
    m.m_pEntry[2][i] = v.z;
}
}

// @fnv 0x00a7dc40
bool __stdcall NiBillboardNode_RotateToCenter(const NiAVObject* camera,
    const NiPoint3& position, NiPoint3& dir, NiPoint3& up, NiPoint3& right)
{
    const auto& eye = camera->m_kWorld;
    const auto& t = eye.m_Translate;
    NiPoint3 at(t.x - position.x, t.y - position.y, t.z - position.z);
    if (at.Dot(at) < 0.001f)
        return false;
    at.Unitize();
    dir = BoardColumn(eye.m_Rotate, 0);
    dir *= -1.f;
    up = BoardColumn(eye.m_Rotate, 1);
    right = BoardColumn(eye.m_Rotate, 2);
    const float dot = dir.Dot(at);
    if (dot < 0.999999f) {
        // 53D1A0 returns a *normalized* cross product.
        const auto axis = at.CrossProduct(dir);
        NiMatrix3 turn;
        turn.MakeRotation(NiACos(dot), axis.x, axis.y, axis.z);
        dir = at;
        up = turn * up;
        right = turn * right;
    }
    return true;
}

extern const float DAT_010959f4 = 1.0e-6f;
extern const float DAT_0109deb8 = 1.0e-12f;

// @fnv 0x00a7de40
void NiBillboardNode::RotateToCamera(const NiCamera* camera)
{
    NiTransform parent;
    if (m_pkParent)
        parent = m_pkParent->m_kWorld;
    else
        parent.ResetToIdentity();
    m_kWorld = parent * m_kLocal;
    auto& world = m_kWorld.m_Rotate;
    const auto& position = m_kWorld.m_Translate;
    const auto& eye = camera->m_kWorld;
    const auto mode = m_usFlags & 7;
    NiMatrix3 face;
    face.MakeIdentity();
    switch (mode) {
    case 0:
    case 2:
    case 3:
    case 4: {
        NiPoint3 dir, up, right;
        if (mode == 3 || mode == 4) {
            if (!NiBillboardNode_RotateToCenter(camera, position, dir, up, right))
                break;
        } else {
            dir = BoardColumn(eye.m_Rotate, 0);
            dir *= -1.f;
            up = BoardColumn(eye.m_Rotate, 1);
            right = BoardColumn(eye.m_Rotate, 2);
        }
        const auto inverse = world.Transpose();
        dir = inverse * dir;
        up = inverse * up;
        right = inverse * right;
        if (mode == 0 || mode == 3) {
            const float length = std::sqrt(up.y * up.y + right.y * right.y);
            if (length > DAT_010959f4) {
                const float factor = 1.f / length;
                const float c = up.y * factor, s = -right.y * factor;
                for (unsigned i = 0; i < 3; ++i) {
                    face.m_pEntry[i][0] = s * up.components[i] + c * right.components[i];
                    face.m_pEntry[i][1] = c * up.components[i] - s * right.components[i];
                }
            } else {
                up *= -1.f;
                right *= -1.f;
                PutBoardColumn(face, 0, right);
                PutBoardColumn(face, 1, up);
            }
        } else {
            PutBoardColumn(face, 0, right);
            PutBoardColumn(face, 1, up);
        }
        PutBoardColumn(face, 2, dir);
        break;
    }
    case 1:
    case 5: {
        // Mode 5 resets the world basis and reflects in XY. Mode 1 keeps
        // the parent's basis and rotates around the local Y axis.
        if (mode == 5)
            world.MakeIdentity();
        const auto& t = eye.m_Translate;
        NiPoint3 delta(t.x - position.x, t.y - position.y, t.z - position.z);
        auto relative = world.Transpose() * delta;
        relative *= 1.f / m_kWorld.m_fScale;
        const unsigned axis = mode == 5 ? 1 : 2;
        const float x = relative.x, y = relative.components[axis];
        const float length = std::sqrt(float(double(x) * x + double(y) * y));
        if (!(length < DAT_0109deb8)) {
            const float factor = 1.f / length;
            face.m_pEntry[0][0] = (mode == 5 ? -y : y) * factor;
            face.m_pEntry[axis][0] = (mode == 5 ? x : -x) * factor;
            face.m_pEntry[0][axis] = x * factor;
            face.m_pEntry[axis][axis] = y * factor;
        }
        break;
    }
    }
    world = world * face;
    NiUpdateData data;
    data.fTime = m_fSavedTime;
    data.pad1 = (m_usFlags & 8) != 0;
    data.pad2 = data.pad3 = data.pad4 = data.pad5 = 0;
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
        if (auto* child = m_kChildren.m_pBase[i].m_pObject)
            child->UpdateDownwardPass(data, 0);
}

// @fnv 0x00a7e610
void NiBillboardNode::OnVisible(NiCullingProcess& culler)
{
    RotateToCamera(culler.m_pkCamera);
    NiNode::OnVisible(culler);
}
