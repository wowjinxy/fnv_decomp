// Keep the native scene storage and streaming separate from the VC9
// reconstruction. Both the engine and archive smoke link this object.
#include "NiStream.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "BSFadeNode.h"
#include "NiBound.h"
#include "NiDefaultBound.h"
#if defined(_M_IX86)
#include "fnv_scene_bounds.h"
#endif
#include "NiCollisionObject.h"
#include "NiExtraData.h"
#include "NiProperty.h"
#include "NiTimeController.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_startup_scene.h"
#include "fnv_native_allocator.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_native_animation_tracks.inl"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <new>

// The minimal transform stores three rows, translation, and scale. Its
// non-default constructors in the matching units initialize those directly.
NiTransform::NiTransform() {}

#include "fnv_native_niobjectnet.inl"
#include "fnv_native_objectnet_stream.inl"
#include "fnv_native_avobject.inl"
#include "fnv_native_avobject_stream.inl"
#include "fnv_native_node.inl"
#include "fnv_native_node_stream.inl"
#include "fnv_native_fadenode.inl"
#if defined(_M_IX86)
#include "fnv_win32_scene_clones.inl"
#endif
#include "fnv_native_scene_names.inl"

NiObject* BSFadeNode::CreateObject() { return new BSFadeNode; }

// On this path the typed NiProperty, NiCollisionObject and controller
// references all use their common NiRefObject lifetime.
unsigned NiAVObject::GetRefCount() const { return NiRefObject::GetRefCount(); }
#if !defined(FNV_TEST_COMPILED_NIOBJECT) && !defined(FNV_SEPARATE_SCENE_PROVIDERS)
#include "fnv_native_scene_handles.inl"
#endif
#include "fnv_native_scene_updates.inl"

#if defined(_M_IX86)
#include "NiTPointerMap.h"
namespace {
// A53C30 and B63170 both search the bucket via the map's key policy.
// Neither of these callers consumes the value, only the latter uses the
// hit/miss result. Keep both searches (even on a childless node).
template<class K, class V>
bool HasCloneKey(CloningProcess& context, unsigned offset, NiObject* key)
{
    NiTPointerMap<K, V>* map;
    std::memcpy(&map, reinterpret_cast<const char*>(&context) + offset, sizeof(map));
    const auto bucket = map->KeyToHashIndex(key);
    for (auto* entry = map->m_ppkHashTable[bucket]; entry; entry = entry->m_pkNext)
        if (map->IsKeysEqual(key, entry->m_key))
            return true;
    return false;
}
}
#endif

void NiAVObject::ProcessClone(CloningProcess& context)
{
    NiObjectNET::ProcessClone(context);
#if defined(_M_IX86)
    // A59EC0 -> A59E70: advance the reverse iterator before dispatch.
    if (m_kPropertyList.m_kItemCount.m_uiCount) {
        auto* link = m_kPropertyList.m_pkTail;
        while (link) {
            auto* property = link->m_element.m_pObject;
            link = link->m_pkPrev;
            if (!HasCloneKey<const NiObject*, bool>(context, 4, property))
                property->ProcessClone(context);
        }
    }
#else
    for (auto* link = m_kPropertyList.m_pkHead; link; link = link->m_pkNext)
        if (auto* property = link->m_element.m_pObject)
            property->ProcessClone(context);
#endif
    if (auto* collision = m_spCollisionObject.m_pObject)
        collision->ProcessClone(context);
}

void NiNode::ProcessClone(CloningProcess& context)
{
    NiAVObject::ProcessClone(context);
#if defined(_M_IX86)
    HasCloneKey<NiObject*, NiObject*>(context, 0, this); // A5DCE0
#endif
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
        if (auto* child = m_kChildren.m_pBase[i].m_pObject)
            child->ProcessClone(context);
}

#if defined(_M_IX86)
#include "fnv_scene_equal.inl"
#else
bool NiAVObject::IsEqual(NiObject* other) const
{
    auto* object = dynamic_cast<NiAVObject*>(other);
    if (!object || object->GetRTTI() != GetRTTI() || m_kName.m_kHandle != object->m_kName.m_kHandle ||
        m_uFlags != object->m_uFlags || m_kLocal.m_fScale != object->m_kLocal.m_fScale ||
        m_kLocal.m_Translate.x != object->m_kLocal.m_Translate.x ||
        m_kLocal.m_Translate.y != object->m_kLocal.m_Translate.y ||
        m_kLocal.m_Translate.z != object->m_kLocal.m_Translate.z)
        return false;
    for (unsigned row = 0; row < 3; ++row)
        for (unsigned column = 0; column < 3; ++column)
            if (m_kLocal.m_Rotate.m_pEntry[row][column] != object->m_kLocal.m_Rotate.m_pEntry[row][column])
                return false;
    return true;
}
#endif

#if defined(_M_IX86)
// The PC getters borrow fields, not copies. World rotation starts at
// the beginning of the transform, which some callers use in full.
static_assert(offsetof(NiAVObject, m_kLocal) + offsetof(NiTransform, m_Rotate) == 0x34);
static_assert(offsetof(NiAVObject, m_kWorld) == 0x68);
static_assert(offsetof(NiAVObject, m_kWorld) + offsetof(NiTransform, m_Translate) == 0x8c);
// 006A9540
NiMatrix3& NiAVObject::NiAVObject_GetRotate_006a9540() { return m_kLocal.m_Rotate; }
const NiMatrix3& NiAVObject::GetRotate() const { return m_kLocal.m_Rotate; }
const NiMatrix3& NiAVObject::GetLocalRotateStub() { return m_kLocal.m_Rotate; }
// 00461130
const NiTransform& NiAVObject::NiAVObject_GetWorldRotate() const { return m_kWorld; }
// 0045BB80
const NiPoint3& NiAVObject::NiAVObject_GetWorldTranslate() { return m_kWorld.m_Translate; }
// 004F00E0 copies only xyz, without recomputing the scene or changing flags.
void NiAVObject::NiAVObject_SetWorldTranslate(void* value)
{
    m_kWorld.m_Translate = *static_cast<const NiPoint3*>(value);
}

// PC 0043D450: borrow the record at +20, without allocating or attaching.
// The const GetBoundingVolume overload also exists in the accumulator.
static_assert(offsetof(NiAVObject, m_kWorldBound) == 0x20);
NiBound& NiAVObject::GetBoundingVolume()
{
    return *FnvScene::BoundOrDefault(reinterpret_cast<NiBound*>(m_kWorldBound));
}

const NiBound& NiAVObject::NiAVObject_GetWorldBound() const
{
    return *FnvScene::BoundOrDefault(reinterpret_cast<NiBound*>(m_kWorldBound));
}

// PC 006815C0 returns this: the center is the first member, not a
// pointer slot. Keep these typed methods distinct from other receivers.
NiPoint3& NiBound::GetNavMeshData() { return m_kCenter; }
NiPoint3* NiBound::FUN_006815c0() { return &m_kCenter; }

// PC 0084D030 returns the single float at +0C in ST(0).
float NiBound::GetRadius() { return m_fRadius; }
float NiBound::GetRadius() const { return m_fRadius; }
float NiBound::FUN_0084d030() { return m_fRadius; }
float NiBound::FUN_0084d030() const { return m_fRadius; }

NiBound* NiNode::NiAVObject_GetWorldBound() { return &GetBoundingVolume(); }

// 0087CE50 directly calls 0043D450 followed by 0084D030.
float NiAVObject::GetWorldBoundRadius() { return GetBoundingVolume().GetRadius(); }
#endif

// @fnv 0x00a5ad00
// pdb: NiAVObject::GetViewerStrings | NiAVObject.obj | retail, string-set bridge, high
void NiAVObject::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObjectNET::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvStartup::NiAVObjectRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString("m_bAppCulled", (m_uFlags & APP_CULLED) != 0));
    if (m_uFlags & 0x800)
        AppendViewerString(*strings, NiGetViewerString("AlwaysDraw", true));

    AppendViewerString(*strings, m_kLocal.m_Translate.GetViewerString_00a59af0("m_localTranslate"));
    AppendViewerString(*strings, m_kLocal.m_Rotate.GetViewerString("m_localRotate"));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fLocalScale", m_kLocal.m_fScale));
    AppendViewerString(*strings, m_kWorld.m_Translate.GetViewerString_00a59af0("m_worldTranslate"));
    AppendViewerString(*strings, m_kWorld.m_Rotate.GetViewerString("m_worldRotate"));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_worldScale", m_kWorld.m_fScale));
    auto* bound = m_kWorldBound ? reinterpret_cast<NiBound*>(m_kWorldBound) : &DAT_011f4288;
    AppendViewerString(*strings, bound->GetViewerString_00a7fb20("WorldBound"));

    AppendViewerString(*strings, NiGetViewerString("SelUpdate", (m_uFlags & 0x2) != 0));
    AppendViewerString(*strings, NiGetViewerString("SelUpdateTransforms", (m_uFlags & 0x4) != 0));
    AppendViewerString(*strings, NiGetViewerString("SelUpdateRigid", (m_uFlags & 0x10) != 0));
    AppendViewerString(*strings, NiGetViewerString("SelUpdatePropControllers", (m_uFlags & 0x8) != 0));
    if (m_kPropertyList.m_kItemCount.m_uiCount)
    {
        for (auto* link = m_kPropertyList.m_pkHead; link; link = link->m_pkNext)
            if (auto* property = link->m_element.m_pObject)
                AppendViewerString(*strings, NiGetViewerString_00a7d5a0(property->GetRTTI()->m_pcName, property));
    }
    if (auto* collision = m_spCollisionObject.m_pObject)
        AppendViewerString(*strings, NiGetViewerString_00a7d5a0("m_spCollisionObject", collision));
    if (m_uFlags & 0x400)
        AppendViewerString(*strings, NiGetViewerString("No Decals", true));
    if (m_uFlags & 0x2000)
        AppendViewerString(*strings, NiGetViewerString("Fixed Bound", true));
}

// @fnv 0x00a5ea70
// pdb: NiNode::GetViewerStrings | NiNode.obj | retail, string-set bridge, high
void NiNode::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiAVObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    const auto* bound = reinterpret_cast<const NiBound*>(m_kWorldBound);
    AppendViewerString(*strings, NiGetViewerString("m_bVisual", bound && bound->m_fRadius != 0.0f));
}

void NiAVObject::SetObjectBound(NiBound* bound)
{
    if (m_kWorldBound != reinterpret_cast<FourComponentFloatVector*>(bound))
        FnvMemory::Free(m_kWorldBound);
    m_kWorldBound = reinterpret_cast<FourComponentFloatVector*>(bound);
    FnvStartup::SetSceneBits(m_uFlags, 0x80000, bound != nullptr);
}

void NiAVObject::EnsureWorldBound()
{
    if (m_kWorldBound)
        return;
    auto* bytes = FnvMemory::Allocate(sizeof(NiBound));
#if defined(_M_IX86)
    // 005467E0 dispatches +78 first, then initializes the bound selected
    // by the receiver, not necessarily the allocation passed to it.
    SetObjectBound(bytes ? ::new (bytes) NiBound : nullptr);
    auto* bound = reinterpret_cast<NiBound*>(m_kWorldBound);
    bound->m_kCenter.x = bound->m_kCenter.y = bound->m_kCenter.z = 0.0f;
    bound->m_fRadius = 0.0f;
#else
    if (!bytes)
        throw std::bad_alloc();
    // Establish an empty bound before publishing it to the scene node.
    auto* bound = ::new (bytes) NiBound;
    bound->m_kCenter.x = bound->m_kCenter.y = bound->m_kCenter.z = 0.0f;
    bound->m_fRadius = 0;
    SetObjectBound(bound);
#endif
}

namespace {
void MultiplyRotation(NiMatrix3& output, const NiMatrix3& left, const NiMatrix3& right)
{
    NiMatrix3 result;
    for (unsigned row = 0; row < 3; ++row)
        for (unsigned column = 0; column < 3; ++column) {
            float value = 0;
            for (unsigned i = 0; i < 3; ++i)
                value += left.m_pEntry[row][i] * right.m_pEntry[i][column];
            result.m_pEntry[row][column] = value;
        }
    output = result;
}

void RotatePoint(NiPoint3& output, const NiMatrix3& rot, const NiPoint3& input)
{
    auto row = [&](unsigned n) {
        return rot.m_pEntry[n][0] * input.x + rot.m_pEntry[n][1] * input.y + rot.m_pEntry[n][2] * input.z;
    };
    const auto x = row(0), y = row(1), z = row(2);
    output.x = x;
    output.y = y;
    output.z = z;
}
}

void NiAVObject::UpdateWorldData(NiUpdateData& update)
{
    if (auto* collision = m_spCollisionObject.m_pObject)
        collision->Unk_24(update);
    else
        UpdateWorldLoc();
}

void NiAVObject::UpdateWorldLoc()
{
    if (!m_pkParent) {
        m_kWorld = m_kLocal;
        return;
    }
    const auto& parent = m_pkParent->m_kWorld;
    if (m_uFlags & 0x200) {
        m_kWorld = parent;
        return;
    }
    MultiplyRotation(m_kWorld.m_Rotate, parent.m_Rotate, m_kLocal.m_Rotate);
    m_kWorld.m_fScale = parent.m_fScale * m_kLocal.m_fScale;
    auto& out = m_kWorld.m_Translate;
    RotatePoint(out, parent.m_Rotate, m_kLocal.m_Translate);
    out.x = out.x * parent.m_fScale + parent.m_Translate.x;
    out.y = out.y * parent.m_fScale + parent.m_Translate.y;
    out.z = out.z * parent.m_fScale + parent.m_Translate.z;
}

void NiAVObject::ApplyTransform(const NiMatrix3& rotation, const NiPoint3& translation, bool onLeft)
{
    auto& local = m_kLocal.m_Translate;
    if (onLeft) {
        RotatePoint(local, rotation, local);
        local.x += translation.x;
        local.y += translation.y;
        local.z += translation.z;
        MultiplyRotation(m_kLocal.m_Rotate, rotation, m_kLocal.m_Rotate);
    } else {
        NiPoint3 delta;
        RotatePoint(delta, m_kLocal.m_Rotate, translation);
        local.x += delta.x; local.y += delta.y; local.z += delta.z;
        MultiplyRotation(m_kLocal.m_Rotate, m_kLocal.m_Rotate, rotation);
    }
}

#if defined(_M_IX86)
// PC 00A7F3F0. Test containment before the square root. For nearly
// coincident centers only the radius changes (011AB3C0 = 1e-6f).
void NiBound::Merge(const NiBound* other)
{
    static_assert(sizeof(NiBound) == 16 && offsetof(NiBound, m_fRadius) == 12);
    const auto& b = other->m_kCenter;
    const float x = m_kCenter.x - b.x, y = m_kCenter.y - b.y, z = m_kCenter.z - b.z;
    const float squared = x*x + y*y + z*z;
    const float delta = other->m_fRadius - m_fRadius;
    const float differenceSquared = delta * delta;
    if (delta >= 0.0f) {
        if (differenceSquared >= squared) {
            m_kCenter = b;
            m_fRadius = other->m_fRadius;
            return;
        }
    } else if (!(differenceSquared < squared)) {
        return;
    }
    const float distance = std::sqrt(squared);
    if (distance > 1.0e-6f) {
        const float t = (distance - delta) / (distance + distance);
        m_kCenter.x = b.x + x*t;
        m_kCenter.y = b.y + y*t;
        m_kCenter.z = b.z + z*t;
    }
    m_fRadius = (distance + other->m_fRadius + m_fRadius) * 0.5f;
}
#endif

void NiNode::UpdateWorldBound()
{
    if ((m_uFlags & 0x82000U) != 0x80000U)
        return;
#if defined(_M_IX86)
    // PC 00A5E2D0: seed from the first nonzero child, preserving the
    // previous bound if there are none. Only the first needs allocation.
    const unsigned count = m_kChildren.m_usSize;
    NiBound* result = nullptr;
    for (unsigned i = 0; i < count; ++i) {
        const auto* child = m_kChildren.m_pBase[i].m_pObject;
        auto* from = child ? reinterpret_cast<const NiBound*>(child->m_kWorldBound) : nullptr;
        if (!from || from->m_fRadius == 0.0f)
            continue;
        if (!result) {
            EnsureWorldBound();
            result = reinterpret_cast<NiBound*>(m_kWorldBound);
            from = reinterpret_cast<const NiBound*>(child->m_kWorldBound);
            if (!from)
                from = &DAT_011f4288;
            result->m_kCenter = from->m_kCenter;
            result->m_fRadius = from->m_fRadius;
        } else {
            result->Merge(from);
        }
    }
#else
    bool found = false;
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i) {
        const auto* child = GetChildAt(i);
        const auto* from = child ? reinterpret_cast<const NiBound*>(child->m_kWorldBound) : nullptr;
        if (!from || from->m_fRadius <= 0)
            continue;
        EnsureWorldBound();
        auto& bound = *reinterpret_cast<NiBound*>(m_kWorldBound);
        auto& center = bound.m_kCenter;
        const auto& next = from->m_kCenter;
        if (!found) {
            center = next;
            bound.m_fRadius = from->m_fRadius;
            found = true;
            continue;
        }
        const float x = next.x - center.x, y = next.y - center.y, z = next.z - center.z;
        const float distance = std::sqrt(x*x + y*y + z*z);
        if (bound.m_fRadius >= distance + from->m_fRadius)
            continue;
        if (from->m_fRadius >= distance + bound.m_fRadius) {
            center = next;
            bound.m_fRadius = from->m_fRadius;
            continue;
        }
        const float radius = 0.5f * (distance + bound.m_fRadius + from->m_fRadius);
        const float fraction = (radius - bound.m_fRadius) / distance;
        center.x += x * fraction;
        center.y += y * fraction;
        center.z += z * fraction;
        bound.m_fRadius = radius;
    }
#endif
}

unsigned NiNode::GetNumChildren() { return m_kChildren.m_usSize; }
unsigned NiNode::NiNode_GetChildCount() { return GetNumChildren(); }
NiAVObject* NiNode::GetChildAt(unsigned index)
{
    return index < m_kChildren.m_usSize ? m_kChildren.m_pBase[index].m_pObject : nullptr;
}
NiAVObject* NiNode::NiNode_GetAtChecked(unsigned index) { return GetChildAt(index); }

NiAVObject* NiNode::GetObjectByName(const NiFixedString& name) const
{
    if (auto* self = NiAVObject::GetObjectByName(name))
        return self;
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
        if (const auto* child = m_kChildren.m_pBase[i].m_pObject)
            if (auto* found = child->GetObjectByName(name))
                return found;
    return nullptr;
}
