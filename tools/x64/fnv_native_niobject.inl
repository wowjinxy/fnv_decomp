// Common Gamebryo object base, implemented in the niLODData matching unit.
#include "NiBinaryStream.h"
#include "NiFixedString.h"
#include "NiPointer.h"
#include "NiAlphaAccumulator.h"
#include "NiRTTI.h"
#include "NiStream.h"
#include "NiTPrimitiveArray.h"
#include "NiTPointerMap.h"
#include "NiViewerStrings.h"
#include "NiShadeProperty.h"
#include "fnv_startup_scene.h"
#include "fnv_native_allocator.h"
#include <cstring>

void AppendViewerString(NiViewerStringsArray& strings, const char* text)
{
    const unsigned size = strings.m_usSize;
    if (size == strings.m_usMaxSize)
    {
        const unsigned requested = size + (strings.m_usGrowBy ? strings.m_usGrowBy : 1);
        const auto capacity = requested > 0xffffu ? 0xffffu : requested;
        if (capacity == size)
        {
            _NiFree_00aa10f0(const_cast<char*>(text));
            return;
        }
        auto* next = static_cast<const char**>(_NiMalloc_00aa1070(static_cast<unsigned>(capacity * sizeof(const char*))));
        if (!next)
        {
            _NiFree_00aa10f0(const_cast<char*>(text));
            return;
        }
        if (size)
            std::memcpy(next, strings.m_pBase, size * sizeof(*next));
        _NiFree_00aa10f0(strings.m_pBase);
        strings.m_pBase = next;
        strings.m_usMaxSize = static_cast<unsigned short>(capacity);
    }
    strings.m_pBase[strings.m_usSize++] = text;
    if (text)
        ++strings.m_usESize;
}

const NiRTTI NiObject::ms_RTTI("NiObject", nullptr);
// PC initialization: 00fb6680, 00fb6660, 00fb65b0. Keep the descriptors
// together with NiObject so every consumer sees one chain of type identities.
const NiRTTI NiAccumulator::ms_kRTTI("NiAccumulator", &NiObject::ms_RTTI);
const NiRTTI NiBackToFrontAccumulator::ms_kRTTI("NiBackToFrontAccumulator", &NiAccumulator::ms_kRTTI);
const NiRTTI NiAlphaAccumulator::ms_kRTTI("NiAlphaAccumulator", &NiBackToFrontAccumulator::ms_kRTTI);
// PC descriptors 0x011f4304, 0x011f4420 and 0x011f5ae0.
const NiRTTI FnvStartup::NiObjectNETRTTI("NiObjectNET", &NiObject::ms_RTTI);
const NiRTTI NiProperty::ms_RTTI("NiProperty", &FnvStartup::NiObjectNETRTTI);
const NiRTTI NiShadeProperty::ms_RTTI("NiShadeProperty", &NiProperty::ms_RTTI);

NiObject::NiObject() = default; // 0x00a5d3a0: use the compiler's native vtable.
NiObject::~NiObject() = default; // 0x00a5d3d0: only the refcounted base needs teardown.
void NiObject::FUN_00a5d3d0() { NiObject::~NiObject(); }
const NiRTTI* NiObject::GetRTTI() const { return &ms_RTTI; }

// The exact same null-query body (0x00acbb70) is shared by these PC slots.
NiNode* NiObject::IsSceneNode() const { return nullptr; }
BSFadeNode* NiObject::IsFadeNode() const { return nullptr; }
BSMultiBoundNode* NiObject::IsMultiBoundNode() const { return nullptr; }
NiGeometry* NiObject::IsGeometry() const { return nullptr; }
NiTriBasedGeom* NiObject::IsTriBasedGeometry() const { return nullptr; }
NiTriStrips* NiObject::IsTriStrips() const { return nullptr; }
NiTriShape* NiObject::IsTriShape() const { return nullptr; }
BSSegmentedTriShape* NiObject::IsSegmentedTriShape() const { return nullptr; }
BSResizableTriShape* NiObject::IsResizableTriShape() const { return nullptr; }
NiParticles* NiObject::IsParticlesGeom() const { return nullptr; }
NiLines* NiObject::IsLineGeometry() const { return nullptr; }
bhkNiCollisionObject* NiObject::IsBhkNiCollisionObject() const { return nullptr; }
bhkBlendCollisionObject* NiObject::IsBhkBlendCollisionObject() const { return nullptr; }
bhkRigidBody* NiObject::IsBhkRigidBody() const { return nullptr; }
bhkLimitedHingeConstraint* NiObject::IsBhkLimitedHingeConstraint() const { return nullptr; }
NiControllerManager* NiObject::IsControllerManager() const { return nullptr; }

NiObject* NiObject::MakeClone(CloningProcess&) { return this; } // 0x00a44840
bool NiObject::RegisterStreamables(NiStream& stream) { return stream.RegisterSaveObject(this); } // 0x00a5d2f0
void NiObject::LoadBinary(NiStream& stream)
{
    // PC 0x00a5d610. Only these older NIF versions store a base group ID.
    if (stream.m_uiNifFileVersion >= 0x05000006 && stream.m_uiNifFileVersion < 0x0a010072)
    {
        auto* input = stream.m_pkIstr;
        unsigned groupId = 0;
        unsigned width = sizeof(groupId);
        const auto read = input->m_pfnRead(input, &groupId, width, &width, 1);
        input->m_uiAbsoluteCurrentPos += read;
        if (read == sizeof(groupId) && groupId < stream.m_kGroups.m_usSize)
            SetGroup(stream.GetObjectGroup(groupId));
    }
}

void NiObject::LinkObject(NiStream&) {}     // 0x00a89af0
void NiObject::SaveBinary(NiStream&) {}     // 0x00a89af0
void NiObject::PostLinkObject(NiStream&) {} // 0x00a89af0
void NiObject::SetGroup(NiObjectGroup*) {}  // 0x00a89af0
void NiObject::SetObjectBound(NiBound*) {}  // 0x004534f0
void NiObject::AddViewerStrings(NiViewerStringsArray*) {} // 0x004534f0
bool NiObject::StreamCanSkip() { return false; } // 0x00ee8990
const NiRTTI* NiObject::GetStreamableRTTI() { return GetRTTI(); } // 0x00a5d310
const NiRTTI* NiObject::QueryRTTI() { return GetRTTI(); }
NiObjectGroup* NiObject::GetGroup() { return nullptr; } // 0x00e7cd40
unsigned NiObject::GetBlockAllocationSize() { return 0; } // 0x00e7cd40

bool NiObject::IsEqual(NiObject* other) const
{
    return other && std::strcmp(GetRTTI()->m_pcName, other->GetRTTI()->m_pcName) == 0;
}

void NiObject::GetViewerStrings(NiViewerStringsArray* strings)
{
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("this", this));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiRefCount", m_uiRefCount));
}

void AppendNativeViewerTitle(NiViewerStringsArray* strings, const NiRTTI& type)
{
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(type.m_pcName));
}

void AppendNativeViewerText(NiViewerStringsArray* strings, const char* field, const char* value)
{
    if (auto* text = NiGetViewerString_00a7d5e0(field, value))
        AppendViewerString(*strings, text);
}

namespace {
// 0x00a5d430: the first two native members of the clone context are its
// destination map and processed map (also named in the NiCamera unit).
using ProcessedMap = NiTPointerMap<const NiObject*, bool>;
struct CloneMapPrefix { void* clones; ProcessedMap* processed; };
}

#if defined(_M_IX86)
void NiObject::CopyMemberData(NiObject* destination, CloningProcess& cloning)
{
    // 00A5D450 -> 00B57EA0. Record the mapping before copying derived
    // fields. A shared property can register itself as the destination.
    using CloneMap = NiTPointerMap<NiObject*, NiObject*>;
    static_assert(sizeof(CloneMap) == 16 && sizeof(CloneMap::EntryType) == 12);
    CloneMap* clones;
    std::memcpy(&clones, &cloning, sizeof(clones));
    const auto bucket = clones->KeyToHashIndex(this);
    for (auto* item = clones->m_ppkHashTable[bucket]; item; item = item->m_pkNext)
        if (clones->IsKeysEqual(this, item->m_key))
        {
            item->m_val = destination;
            return;
        }

    auto* item = clones->NewItem();
    clones->SetValue(item, this, destination);
    item->m_pkNext = clones->m_ppkHashTable[bucket];
    clones->m_ppkHashTable[bucket] = item;
    ++clones->m_kItemCount.m_uiCount;
}
#endif

void NiObject::ProcessClone(CloningProcess& cloning)
{
    // 0x00a5d320: update the existing key or allocate from the map's own pool.
    ProcessedMap* processed = nullptr;
    std::memcpy(&processed, reinterpret_cast<const char*>(&cloning) + offsetof(CloneMapPrefix, processed),
                sizeof(processed));
    const auto bucket = processed->KeyToHashIndex(this);
    for (auto* item = processed->m_ppkHashTable[bucket]; item; item = item->m_pkNext)
        if (processed->IsKeysEqual(item->m_key, this))
        {
            item->m_val = true;
            return;
        }
    auto* item = processed->NewItem();
    processed->SetValue(item, this, true);
    item->m_pkNext = processed->m_ppkHashTable[bucket];
    processed->m_ppkHashTable[bucket] = item;
    ++processed->m_kItemCount.m_uiCount;
}
