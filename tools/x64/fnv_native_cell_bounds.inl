// Multibound receivers used by cell loading. PC link IDs remain 32-bit even
// when an in-memory shape, room or node pointer is eight bytes.
#include "BSCullingProcess.h"
#include "BSMultiBoundSphere.h"
#include "BSMultiBoundCapsule.h"
#include "fnv_native_stream_bytes.h"
#include <cmath>
#if defined(_M_IX86)
#include "NiFrustumPlanes.h"
#include <cstring>
#include <type_traits>
#endif

void AppendNativeViewerTitle(NiViewerStringsArray*, const NiRTTI&);

#if defined(_M_IX86)
// 01204380 is shared by the multibound and range-node hierarchies.
extern const NiRTTI cellBSNodeType("BSNiNode", &NiNode::ms_kRTTI);
#endif
namespace {
#if !defined(_M_IX86)
const NiRTTI cellBSNodeType("BSNiNode", &NiNode::ms_kRTTI);
#endif
const NiRTTI cellBoundNodeType("BSMultiBoundNode", &cellBSNodeType);
const NiRTTI cellBoundType("BSMultiBound", &NiObject::ms_RTTI);
const NiRTTI cellShapeType("BSMultiBoundShape", &NiObject::ms_RTTI);
const NiRTTI cellBoxType("BSMultiBoundAABB", &cellShapeType);
const NiRTTI cellOrientedBoxType("BSMultiBoundOBB", &cellBoxType);
const NiRTTI cellSphereType("BSMultiBoundSphere", &cellShapeType);
const NiRTTI cellCapsuleType("BSMultiBoundCapsule", &cellShapeType);

FnvCellScene::Box NativeBox(const BSMultiBoundAABB& box)
{
    auto* obb = dynamic_cast<const BSMultiBoundOBB*>(&box);
    return {box.Center, box.HalfExtents, obb ? obb->axis : nullptr};
}

template<class T>
T* ReadCellLink(NiStream& stream)
{
    auto* object = stream.GetLoadedObject();
    auto* value = dynamic_cast<T*>(object);
    if (object && !value)
        throw std::runtime_error("Invalid object type for multibound link");
    return value;
}
}

BSNiNode::~BSNiNode() = default;
const NiRTTI* BSNiNode::GetRTTI() const { return &cellBSNodeType; }
BSMultiBoundNode::BSMultiBoundNode() : unkB0(0) { m_uFlags |= 0x800u; }
BSMultiBoundNode::~BSMultiBoundNode() = default;
const NiRTTI* BSMultiBoundNode::GetRTTI() const { return &cellBoundNodeType; }
BSMultiBoundNode* BSMultiBoundNode::IsMultiBoundNode() const { return const_cast<BSMultiBoundNode*>(this); }
BSMultiBoundRoom* BSMultiBoundNode::IsRoom() const { return nullptr; } // 00acbb70
void BSMultiBoundNode::SetMultiBound(BSMultiBound* value) { spMultiBound = value; }
BSMultiBound::~BSMultiBound() = default;
const NiRTTI* BSMultiBound::GetRTTI() const { return &cellBoundType; }
void BSMultiBound::SetShape(BSMultiBoundShape* shape) { spShape = shape; }

BSMultiBoundAABB::BSMultiBoundAABB()
{
    Center.x = Center.y = Center.z = 0;
    HalfExtents.x = HalfExtents.y = HalfExtents.z = 0;
    flags = 0; // culling result: untested
}
BSMultiBoundAABB::~BSMultiBoundAABB() = default;
BSMultiBoundOBB::BSMultiBoundOBB() : axis{{1,0,0},{0,1,0},{0,0,1}} {}
BSMultiBoundOBB::~BSMultiBoundOBB() = default;
const NiRTTI* BSMultiBoundAABB::GetRTTI() const { return &cellBoxType; }
const NiRTTI* BSMultiBoundOBB::GetRTTI() const { return &cellOrientedBoxType; }
const NiRTTI* BSMultiBoundSphere::GetRTTI() const { return &cellSphereType; }
const NiRTTI* BSMultiBoundCapsule::GetRTTI() const { return &cellCapsuleType; }
#if defined(_M_IX86)
#include "fnv_win32_bound_viewers.inl"

// PC 010C2324 and 010C34AC share these final two entries, unlike the
// pure slots above them. Capsules never test or move their endpoints here.
// 008D0370: xor al,al; ...; ret 4
bool BSMultiBoundShape::BSMultiBoundSphere_QPointWithin(NiPoint3*)
{
    return false;
}

// 004534F0: return without reading the point or writing the receiver.
void BSMultiBoundShape::SetGridPosition(const NiPoint3&)
{
}
#endif
bool BSMultiBoundSphere::BSMultiBoundSphere_QPointWithin(NiPoint3* p)
{
    if (!p)
        return false;
    const float x = p->x - Center.x, y = p->y - Center.y, z = p->z - Center.z;
    return std::sqrt(x*x + y*y + z*z) < Radius; // PC 0x00c50380 excludes the boundary.
}
float BSMultiBoundAABB::GetRadius() const { return NativeBox(*this).Radius(); }
bool BSMultiBoundAABB::BSMultiBoundSphere_QPointWithin(NiPoint3* p)
{
    return p && NativeBox(*this).Classify(*p, 0, 0.01f) != 0;
}

void BSMultiBoundAABB::BSMultiBoundAABB_GetVertices(NiPoint3* vertices)
{
    const auto box = NativeBox(*this);
    for (unsigned i = 0; i < 8; ++i)
        box.Vertex(i, vertices[i]);
}

void BSMultiBoundNode::UpdateDownwardPass(NiUpdateData& data, unsigned flags)
{
    UpdateDownwardPass_00c3a5b0(data, flags);
}

void BSMultiBoundNode::UpdateWorldBound() // 00c47250
{
    auto* shape = spMultiBound.m_pObject ? spMultiBound->GetShape() : nullptr;
    if (shape)
    {
        EnsureWorldBound();
        auto& result = *reinterpret_cast<NiBound*>(m_kWorldBound);
#if defined(_M_IX86)
        shape->GetNiBound(result);
#else
        if (auto* box = dynamic_cast<BSMultiBoundAABB*>(shape))
        {
            result.m_kCenter = box->Center;
            result.m_fRadius = box->GetRadius();
            return;
        }
        if (auto* sphere = dynamic_cast<BSMultiBoundSphere*>(shape))
        {
            result.m_kCenter = sphere->Center;
            result.m_fRadius = sphere->Radius;
            return;
        }
        shape->va4(reinterpret_cast<SphereBound*>(&result));
#endif
        return;
    }
    NiNode::UpdateWorldBound();
}

bool BSMultiBoundNode::QPointWithin(const NiPoint3& point)
{
    return spMultiBound.m_pObject && spMultiBound->QPointWithin(point);
}

int BSMultiBoundNode::CheckBound(const NiBound& target)
{
    auto* shape = spMultiBound.m_pObject ? spMultiBound->GetShape() : nullptr;
#if defined(_M_IX86)
    return shape ? shape->CheckBound(target) : 0;
#else
    if (auto* box = dynamic_cast<BSMultiBoundAABB*>(shape))
        return NativeBox(*box).Classify(target.m_kCenter, target.m_fRadius);
    return shape ? shape->v98(reinterpret_cast<SphereBound*>(const_cast<NiBound*>(&target))) : 0;
#endif
}

int BSMultiBoundNode::CheckBound(BSMultiBound* target)
{
    auto* shape = spMultiBound.m_pObject ? spMultiBound->GetShape() : nullptr;
    auto* other = target ? target->GetShape() : nullptr;
    if (!shape || !other)
        return 0;
    if (auto* box = dynamic_cast<BSMultiBoundAABB*>(shape))
    {
        if (auto* b = dynamic_cast<BSMultiBoundAABB*>(other))
            return NativeBox(*box).Contains(NativeBox(*b)) ? 2 : 0;
        if (auto* s = dynamic_cast<BSMultiBoundSphere*>(other))
            return NativeBox(*box).Classify(s->Center, s->Radius);
        return 0;
    }
    return shape->BSMultiBoundOBB_CheckBound_00c369b0(target);
}

// 00c46f60. Only the derived culler owns the mode. Reuse a cached result
// unless mode 4 explicitly requests a fresh test without overwriting it.
void BSMultiBoundNode::OnVisible(NiCullingProcess& culler)
{
    if (!m_kChildren.m_usESize)
        return;
    auto* bs = dynamic_cast<BSCullingProcess*>(&culler);
    const int old = bs ? bs->unk90 : 0;
    auto* shape = spMultiBound.m_pObject ? spMultiBound->GetShape() : nullptr;
    if (old != 3 && old != 1 && shape)
    {
        if (shape->flags && old != 4)
        {
            if (shape->flags != 1)
                return;
        }
        else
        {
#if defined(_M_IX86)
            // The culler spells out this packet locally. Both PC paths pass
            // its six planes and mask at +2C to slot 39, not the stricter 40.
            using Packet = decltype(culler.m_kPlanes);
            static_assert(offsetof(NiCullingProcess, m_kPlanes) == 0x2c);
            static_assert(sizeof(Packet) == sizeof(NiFrustumPlanes));
            static_assert(offsetof(Packet, m_uiActivePlaneMask) == 0x60);
            static_assert(std::is_trivially_copyable_v<NiFrustumPlanes>);
            NiFrustumPlanes planes;
            std::memcpy(&planes, &culler.m_kPlanes, sizeof planes);
            const bool visible = shape->WithinFrustum(planes);
#else
            bool visible = true;
            if (auto* box = dynamic_cast<BSMultiBoundAABB*>(shape))
                visible = NativeBox(*box).Visible(culler.m_kPlanes);
            else if (auto* sphere = dynamic_cast<BSMultiBoundSphere*>(shape))
            {
                const auto& c = sphere->Center;
                for (unsigned i = 0; i < 6; ++i)
                {
                    const auto& plane = culler.m_kPlanes.m_akPlanes[i];
                    const auto& n = plane.m_kNormal;
                    if ((culler.m_kPlanes.m_uiActivePlaneMask & (1u << i)) &&
                        n.x*c.x + n.y*c.y + n.z*c.z - plane.m_fConstant < -sphere->Radius)
                        visible = false;
                }
            }
#endif
            if (old != 4)
                shape->flags = visible ? 1 : 2;
            if (!visible)
                return;
        }
    }
    struct Restore
    {
        BSCullingProcess* culler;
        int mode;
        ~Restore() { if (culler) culler->unk90 = mode; }
    } restore{bs, old};
    if (bs && old != 3)
        bs->unk90 = static_cast<int>(unkB0);
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
        if (auto* child = GetChildAt(i))
            if (!(child->m_uFlags & NiAVObject::APP_CULLED))
                culler.Process(child);
}

void BSMultiBoundNode::LoadBinary(NiStream& stream)
{
    NiNode::LoadBinary(stream);
    stream.ReadLinkID();
}
void BSMultiBoundNode::LinkObject(NiStream& stream)
{
    NiNode::LinkObject(stream);
    spMultiBound = ReadCellLink<BSMultiBound>(stream);
}
bool BSMultiBoundNode::RegisterStreamables(NiStream& stream)
{
    if (!NiNode::RegisterStreamables(stream))
        return false;
    if (spMultiBound.m_pObject)
        spMultiBound->RegisterStreamables(stream);
    return true;
}
void BSMultiBoundNode::SaveBinary(NiStream& stream)
{
    NiNode::SaveBinary(stream);
    stream.SaveLinkID(spMultiBound.m_pObject);
}

void BSMultiBound::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    stream.ReadLinkID();
}
void BSMultiBound::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
    spShape = ReadCellLink<BSMultiBoundShape>(stream);
}
void BSMultiBound::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    stream.SaveLinkID(spShape.m_pObject);
}

void BSMultiBoundCapsule::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    FnvStartup::ReadStreamBytes(stream, &PointA, sizeof PointA, sizeof(float));
    FnvStartup::ReadStreamBytes(stream, &PointB, sizeof PointB, sizeof(float));
    FnvStartup::ReadStreamValue(stream, Radius);
    flags = 0;
}
void BSMultiBoundCapsule::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    FnvStartup::WriteStreamBytes(stream, &PointA, sizeof PointA, sizeof(float));
    FnvStartup::WriteStreamBytes(stream, &PointB, sizeof PointB, sizeof(float));
    FnvStartup::WriteStreamValue(stream, Radius);
}
bool BSMultiBoundNode::IsEqual(NiObject* object) const
{
    auto* other = object ? object->IsMultiBoundNode() : nullptr;
    return other && other->spMultiBound.m_pObject == spMultiBound.m_pObject;
}
bool BSMultiBound::IsEqual(NiObject* object) const
{
    auto* other = dynamic_cast<BSMultiBound*>(object);
    return other && other->uiBoundFrameCount == uiBoundFrameCount &&
           other->spShape.m_pObject == spShape.m_pObject;
}
void BSMultiBoundNode::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiNode::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, cellBoundNodeType);
}
void BSMultiBound::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, cellBoundType);
}
NiObject* BSMultiBoundNode::MakeClone(CloningProcess& context)
{
    auto copy = std::make_unique<BSMultiBoundNode>();
    NiNode::CopyMemberData(copy.get(), context);
    if (spMultiBound.m_pObject)
        copy->spMultiBound = static_cast<BSMultiBound*>(spMultiBound->MakeClone(context));
    copy->unkB0 = unkB0;
    return copy.release();
}
NiObject* BSMultiBound::MakeClone(CloningProcess& context)
{
    auto copy = std::make_unique<BSMultiBound>();
    NiObject::CopyMemberData(copy.get(), context);
    if (spShape.m_pObject)
        copy->spShape = static_cast<BSMultiBoundShape*>(spShape->MakeClone(context));
    return copy.release();
}
NiObject* BSMultiBoundSphere::MakeClone(CloningProcess& context)
{
    auto copy = std::make_unique<BSMultiBoundSphere>(Center, Radius);
    NiObject::CopyMemberData(copy.get(), context);
    copy->flags = flags;
    return copy.release();
}
NiObject* BSMultiBoundCapsule::MakeClone(CloningProcess& context)
{
    auto copy = std::make_unique<BSMultiBoundCapsule>();
    NiObject::CopyMemberData(copy.get(), context);
    copy->flags = flags;
    copy->PointA = PointA;
    copy->PointB = PointB;
    copy->Radius = Radius;
    return copy.release();
}
NiObject* BSMultiBoundAABB::MakeClone(CloningProcess& context)
{
    auto copy = std::make_unique<BSMultiBoundAABB>();
    NiObject::CopyMemberData(copy.get(), context);
    copy->Center = Center;
    copy->HalfExtents = HalfExtents;
    return copy.release();
}
NiObject* BSMultiBoundOBB::MakeClone(CloningProcess& context)
{
    auto copy = std::make_unique<BSMultiBoundOBB>();
    NiObject::CopyMemberData(copy.get(), context);
    copy->Center = Center;
    copy->HalfExtents = HalfExtents;
    std::memcpy(copy->axis, axis, sizeof axis);
    return copy.release();
}
