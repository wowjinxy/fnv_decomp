// PC NiDefaultAVObjectPalette, 01096284. Owns interned keys, not scene objects.
#include "NiDefaultAVObjectPalette.h"
#include "NiNode.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "NiTPointerMap.h"
#include "fnv_native_nistream.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_native_allocator.h"
#include "MemoryManager.h"
#include <cstddef>
#include <cstring>
#include <memory>

static_assert(sizeof(NiAVObjectPalette) == 8 && sizeof(NiDefaultAVObjectPalette) == 0x1c);
static_assert(offsetof(NiDefaultAVObjectPalette, m_kObjectMap) == 8);
static_assert(offsetof(NiDefaultAVObjectPalette, m_pkScene) == 0x18);

const NiRTTI NiDefaultAVObjectPalette::ms_RTTI("NiDefaultAVObjectPalette", &NiAVObjectPalette::ms_RTTI);
const NiRTTI* NiDefaultAVObjectPalette::GetRTTI() const { return &ms_RTTI; }

NiDefaultAVObjectPalette::NiDefaultAVObjectPalette(NiAVObject* scene, unsigned size)
    : m_kObjectMap(size), m_pkScene(scene)
{
    ResetAndFillFromScenegraph();
}

NiDefaultAVObjectPalette::~NiDefaultAVObjectPalette() = default;

NiObject* __cdecl NiDefaultAVObjectPalette_CreateObject()
{
    return new NiDefaultAVObjectPalette();
}

NiAVObject* NiDefaultAVObjectPalette::FindAVObject(const NiFixedString& name)
{
    NiAVObject* result = nullptr;
    if (name.m_kHandle)
        m_kObjectMap.GetAt(name, result);
    return result;
}

void NiDefaultAVObjectPalette::AddNamedAVObject(const NiFixedString& name, NiAVObject* object)
{
    if (object)
        m_kObjectMap.SetAt(name, object);
    else
        m_kObjectMap.RemoveAt(name);
}

void NiDefaultAVObjectPalette::SetScene(NiAVObject* scene) { m_pkScene = scene; }
NiAVObject* NiDefaultAVObjectPalette::GetScene() { return m_pkScene; }

namespace {
template<bool Remove>
void WalkPalette(NiAVObject* object, NiDefaultAVObjectPalette* palette)
{
    if (!object || !palette)
        return;
    if (object->m_kName.m_kHandle)
        palette->AddNamedAVObject(object->m_kName, Remove ? nullptr : object);
    if (auto* node = object->IsSceneNode()) {
        auto& children = node->m_kChildren;
        for (unsigned i = 0; i < children.m_usSize; ++i)
            WalkPalette<Remove>(children.m_pBase[i].m_pObject, palette);
    }
}

template<class V, class F>
void ForPaletteEntries(const NiTFixedStringMap<V>& map, F visit)
{
    NiFixedString key;
    for (auto pos = map.GetFirstPos(); pos;) {
        V value;
        map.GetNext(pos, key, value);
        visit(key, value);
    }
}
}

// @fnv 0x00a6e870
void AddObjectToPalette(NiAVObject* object, NiDefaultAVObjectPalette* palette)
{
    WalkPalette<false>(object, palette);
}

void AddObjectToPaletteRecursive(NiAVObject* object, NiDefaultAVObjectPalette* palette)
{
    AddObjectToPalette(object, palette);
}

void RecurseAndRemoveObjectsFromPalette(NiAVObject* object, NiDefaultAVObjectPalette* palette)
{
    WalkPalette<true>(object, palette);
}

// @fnv 0x00a6e960
void NiDefaultAVObjectPalette::ResetAndFillFromScenegraph()
{
    if (m_pkScene) {
        m_kObjectMap.RemoveAll();
        AddObjectToPalette(m_pkScene, this);
    }
}

// @fnv 0x00a6ea40
void NiDefaultAVObjectPalette::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    m_pkScene = static_cast<NiAVObject*>(stream.DeserializeObject());
    unsigned count;
    FnvStartup::ReadStreamValue(stream, count);
    for (unsigned i = 0; i < count; ++i) {
        char* raw = nullptr;
        stream.ReadStreamString(raw);
        std::unique_ptr<char, decltype(&_NiFree_00aa10f0)> name(raw, _NiFree_00aa10f0);
        auto* object = static_cast<NiAVObject*>(stream.DeserializeObject());
        if (raw && object)
            AddNamedAVObject(NiFixedString(static_cast<const char*>(raw)), object);
    }
}

// @fnv 0x00a6e6c0
void NiDefaultAVObjectPalette::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    stream.SaveLinkID(m_pkScene);
    FnvStartup::WriteStreamValue(stream, m_kObjectMap.m_kItemCount.m_uiCount);
    ForPaletteEntries(m_kObjectMap, [&](const NiFixedString& key, NiAVObject* object) {
        stream.WriteStreamString(key.m_kHandle);
        stream.SaveLinkID(object);
    });
}

// @fnv 0x00a6eb60
void NiDefaultAVObjectPalette::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
    // 0109CA18. Stage renames before changing any of the chains we walk.
    NiTFixedStringMap<const char*> changes(37);
    ForPaletteEntries(m_kObjectMap, [&](const NiFixedString& key, NiAVObject* object) {
        if (key.m_kHandle && object && object->m_kName.m_kHandle &&
            std::strcmp(key.m_kHandle, object->m_kName.m_kHandle) != 0)
            changes.SetAt(key, object->m_kName.m_kHandle);
    });
    ForPaletteEntries(changes, [&](const NiFixedString& key, const char* name) {
        NiFixedString next(name);
        NiAVObject* object = nullptr;
        m_kObjectMap.GetAt(key, object);
        m_kObjectMap.SetAt(next, object);
        m_kObjectMap.RemoveAt(key);
    });
}

// @fnv 0x00a6e7b0
bool NiDefaultAVObjectPalette::IsEqual(NiObject* other) const
{
    if (!NiObject::IsEqual(other))
        return false;
    auto* rhs = static_cast<NiDefaultAVObjectPalette*>(other);
    if (m_kObjectMap.m_kItemCount.m_uiCount != rhs->m_kObjectMap.m_kItemCount.m_uiCount)
        return false;
    NiFixedString key;
    for (auto pos = m_kObjectMap.GetFirstPos(); pos;) {
        NiAVObject* unused;
        m_kObjectMap.GetNext(pos, key, unused);
        if (!rhs->FindAVObject(key))
            return false;
    }
    return true;
}

// @fnv 0x00a6ed90
void NiDefaultAVObjectPalette::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiAVObjectPalette::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    auto append = [&](const char* prefix, const char* text) {
        const auto offset = std::strlen(prefix);
        const auto bytes = offset + std::strlen(text) + 1;
        auto* line = static_cast<char*>(MemoryManager::Instance().Allocate(bytes < 96 ? 96 : bytes));
        std::memcpy(line, prefix, offset);
        std::memcpy(line + offset, text, bytes - offset);
        AppendViewerString(*strings, line);
    };
    const char* name = m_pkScene->m_kName.m_kHandle;
    append("m_pkScene = ", name ? name : "UNKNOWN");
    ForPaletteEntries(m_kObjectMap, [&](const NiFixedString& key, NiAVObject*) {
        append("", key.m_kHandle);
    });
}

// @fnv 0x00a6ef70
NiObject* NiDefaultAVObjectPalette::MakeClone(CloningProcess& cloning)
{
    auto* destination = new NiDefaultAVObjectPalette;
    NiObject::CopyMemberData(destination, cloning);
    return destination;
}

// @fnv 0x00a6e5b0
void NiDefaultAVObjectPalette::ProcessClone(CloningProcess& cloning)
{
    NiObject::ProcessClone(cloning);
    NiTPointerMap<NiObject*, NiObject*>* clones;
    std::memcpy(&clones, &cloning, sizeof(clones));
    // 00A53C30: the out parameter is unchanged on a miss.
    NiObject* mapped = nullptr;
    auto lookup = [&](NiObject* source) {
        auto bucket = clones->KeyToHashIndex(source);
        for (auto* item = clones->m_ppkHashTable[bucket]; item; item = item->m_pkNext)
            if (clones->IsKeysEqual(source, item->m_key)) {
                mapped = item->m_val;
                return true;
            }
        return false;
    };
    lookup(this);
    auto* destination = static_cast<NiDefaultAVObjectPalette*>(mapped);
    if (m_pkScene) {
        lookup(m_pkScene);
        destination->m_pkScene = reinterpret_cast<NiAVObject*>(mapped);
    }
    ForPaletteEntries(m_kObjectMap, [&](const NiFixedString& key, NiAVObject* object) {
        if (key.m_kHandle && object && lookup(object))
            destination->AddNamedAVObject(key, static_cast<NiAVObject*>(mapped));
    });
}
