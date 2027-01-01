// PC NiObjectNET stream slots 19 and 20: the extra-data link array comes
// before the single controller link.
#include "NiExtraData.h"
#include "NiAlphaProperty.h"
#include "NiShadeProperty.h"
#include "NiTimeController.h"
#include "NiRTTI.h"
#include "fnv_native_extradata.h"
#include "fnv_native_stream_bytes.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <new>

void* _NiMalloc_00aa1070(unsigned);
void _NiFree_00aa10f0(void*);

namespace {
#if defined(_M_IX86)
// A5BFA0 holds the extra-data lock across calls to A5B990.
using ExtraDataMutex = std::recursive_mutex;
#else
using ExtraDataMutex = std::mutex;
#endif
ExtraDataMutex& ExtraDataLock()
{
    static ExtraDataMutex lock;
    return lock;
}

// The list is sorted on the native-width interned-name address, not text.
NiExtraData* LookupExtraData(const NiObjectNET& object, const NiFixedString& key)
{
    if (key.m_kHandle == NiGlobalStringTable::ms_pcEmptyString)
        return nullptr;
    const auto target = reinterpret_cast<std::uintptr_t>(key.m_kHandle);
    unsigned first = 0;
    unsigned last = object.m_usExtraDataSize;
    while (first < last) {
        const auto middle = first + (last - first) / 2;
        auto* extra = object.m_ppkExtra[middle];
        const auto name = reinterpret_cast<std::uintptr_t>(extra->m_kName.m_kHandle);
        if (name == target)
            return extra;
        if (name < target)
            first = middle + 1;
        else
            last = middle;
    }
    return nullptr;
}
}

NiExtraData* NiObjectNET::GetExtraData(const NiFixedString& key)
{
    std::lock_guard<ExtraDataMutex> lock(ExtraDataLock());
    return LookupExtraData(*this, key);
}

NiPointer<NiExtraData> NiObjectNET::FindExtraData(const NiFixedString& key)
{
    std::lock_guard<ExtraDataMutex> lock(ExtraDataLock());
    // Pin the reference before unlocking so removal cannot free it while
    // the Tile helper reads the payload.
    return NiPointer<NiExtraData>(LookupExtraData(*this, key));
}

NiExtraData* NiAVObject::GetExtraData(const NiFixedString& key)
{
    return NiObjectNET::GetExtraData(key);
}

NiExtraData* NiAVObject::FUN_00a5bdd0(const NiFixedString& key)
{
    return NiObjectNET::GetExtraData(key);
}

void NiObjectNET::DeleteExtraData(unsigned short index)
{
    RemoveExtraDataAt(index);
}

bool NiObjectNET::RemoveExtraDataAt(unsigned short index)
{
    NiExtraData* extra;
    {
        std::lock_guard<ExtraDataMutex> lock(ExtraDataLock());
        if (index >= m_usExtraDataSize)
            return false;
        extra = m_ppkExtra[index];
        for (unsigned i = index + 1; i < m_usExtraDataSize; ++i)
            m_ppkExtra[i - 1] = m_ppkExtra[i];
        m_ppkExtra[--m_usExtraDataSize] = nullptr;
    }
    // A Tile::Extra destructor can look up another node.
    if (extra)
        extra->NiRefObject::DecRefCount();
    return true;
}

#if defined(_M_IX86)
// A5B990, called through A5BF50 for the first text key, then directly for
// the remaining entries. Release while the element is still in its slot.
void RemoveSequenceHelperExtra(NiObjectNET& object, unsigned short index)
{
    std::lock_guard<ExtraDataMutex> lock(ExtraDataLock());
    if (index >= object.m_usExtraDataSize)
        return;
    if (auto* extra = object.m_ppkExtra[index])
        extra->NiRefObject::DecRefCount();
    for (unsigned i = index + 1; i < object.m_usExtraDataSize; ++i)
        object.m_ppkExtra[i - 1] = object.m_ppkExtra[i];
    object.m_ppkExtra[--object.m_usExtraDataSize] = nullptr;
}

void ClearSequenceHelperExtras(NiObjectNET& object)
{
    std::lock_guard<ExtraDataMutex> lock(ExtraDataLock());
    for (short i = static_cast<short>(object.m_usExtraDataSize - 1); i >= 0; --i)
        RemoveSequenceHelperExtra(object, i);
    _NiFree_00aa10f0(object.m_ppkExtra);
    object.m_ppkExtra = nullptr;
    object.m_usExtraDataSize = object.m_usMaxSize = 0;
}
#endif

void NiObjectNET::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0500000b)
        throw std::runtime_error("Legacy linked-list NIF metadata is not ported");
    if (stream.m_uiNifFileVersion < 0x14010001)
        stream.ReadFixedString(m_kName);
    else
        stream.ReadStringTableEntry(m_kName);
    stream.ReadLinkArray();
    stream.ReadLinkID();
}

// PC 0x00a5d7f0. Before 10.0.1.2 the property owns the flags word.
// It is distinct from the time controller word at the previous offset.
void NiProperty::LoadBinary(NiStream& stream)
{
    NiObjectNET::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a000102)
        FnvStartup::ReadStreamValue(stream, stream.m_usNiPropertyFlags);
}

// PC 0x00a5cf90. Mask only the legacy, inherited flags; newer NIFs
// store the entire word and the test reference together on the alpha block.
void NiAlphaProperty::LoadBinary(NiStream& stream)
{
    NiProperty::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a000102)
        m_uFlags = stream.m_usNiPropertyFlags & 0x3fff;
    else
        FnvStartup::ReadStreamValue(stream, m_uFlags);
    FnvStartup::ReadStreamValue(stream, m_ucAlphaTestRef);
}

// NiShadeProperty vtable 0x0109e274, slots 19-22 on the PC.
// 0x00a95190 is shared with NiDitherProperty, but reads this object's flags.
void NiShadeProperty::LoadBinary(NiStream& stream)
{
    NiProperty::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a000102)
        m_uFlags = stream.m_usNiPropertyFlags & 1;
    else
        FnvStartup::ReadStreamValue(stream, m_uFlags);
}

void NiShadeProperty::LinkObject(NiStream& stream)
{
    // 0x00a950c0 -> 0x00a47360 -> 0x00a5c0e0
    NiObjectNET::LinkObject(stream);
}

bool NiShadeProperty::RegisterStreamables(NiStream& stream)
{
    // 0x00a99e40 -> 0x00a62130 -> 0x00a5c180
    return NiObjectNET::RegisterStreamables(stream);
}

void NiShadeProperty::SaveBinary(NiStream& stream)
{
    // 0x00a815c0: the output format always has a separate word.
    NiObjectNET::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uFlags);
}

void NiObjectNET::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
    const auto count = stream.GetLinkID();
    if (count > 0xffffu)
        throw std::length_error("NIF extra-data array exceeds the object layout");
    for (unsigned i = 0; i < count; ++i)
        if (auto* reference = stream.GetLoadedObject()) {
            auto* extra = dynamic_cast<NiExtraData*>(reference);
            if (!extra)
                throw std::runtime_error("NIF extra-data reference has the wrong type");
            AddExtraData(extra);
        }
    auto* reference = stream.GetLoadedObject();
    auto* controller = dynamic_cast<NiTimeController*>(reference);
    if (reference && !controller)
        throw std::runtime_error("NIF controller reference has the wrong type");
    if (controller != m_spControllers) {
        if (controller)
            controller->NiRefObject::IncRefCount();
        if (m_spControllers)
            m_spControllers->NiRefObject::DecRefCount();
        m_spControllers = controller;
    }
}

#if defined(_M_IX86)
// PC 00A5C6A0, slot 27. Old streams use the extra array field for the
// head and the name field for the next link until post-link conversion.
void NiObjectNET::PostLinkObject(NiStream& stream)
{
    NiObject::PostLinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0500000b && m_ppkExtra) {
        auto* extra = reinterpret_cast<NiExtraData*>(m_ppkExtra);
        m_ppkExtra = nullptr;
        while (extra) {
            auto* next = reinterpret_cast<NiExtraData*>(extra->m_kName.m_kHandle);
            extra->m_kName.m_kHandle = nullptr; // borrowed link, not an interned string
            AddExtraData(extra);
            extra = next;
        }
    }

    // Match the exact descriptor registered by the factory. Deleting an
    // entry compacts the array; the PC starts the scan over at index zero.
    for (unsigned short i = 0; i < m_usExtraDataSize;) {
        const auto* extra = m_ppkExtra[i];
        if (extra && extra->GetRTTI() == NiVertWeightsExtraDataRTTI()) {
            RemoveExtraDataAt(i);
            i = 0;
        } else {
            ++i;
        }
    }
}
#endif

bool NiObjectNET::SetExtraDataSize(unsigned short capacity)
{
    if (capacity <= m_usMaxSize)
        return true;
    auto** slots = static_cast<NiExtraData**>(_NiMalloc_00aa1070(
        static_cast<unsigned>(sizeof(*m_ppkExtra) * capacity)));
    if (!slots)
        throw std::bad_alloc();
    for (unsigned i = 0; i < m_usExtraDataSize; ++i)
        slots[i] = m_ppkExtra[i];
    _NiFree_00aa10f0(m_ppkExtra);
    m_ppkExtra = slots;
    m_usMaxSize = capacity;
    return true;
}

bool NiObjectNET::AddExtraData(NiExtraData* extra)
{
    std::lock_guard<ExtraDataMutex> lock(ExtraDataLock());
    if (!extra || m_usExtraDataSize == 0xffffu)
        return false;
    // Retail sorts the array by interned name address. Preserve that order
    // because legacy lookup callers binary-search the handle, not the text.
    if (!extra->m_kName.m_kHandle) {
        const char* className = extra->GetRTTI()->m_pcName;
        char name[256];
        unsigned length = 0;
        const char* suffix = std::strstr(className, "ExtraData");
        if (suffix)
            length = static_cast<unsigned>(suffix - className);
        const int result = std::snprintf(name, sizeof(name), "%.*sED%03u",
                                         static_cast<int>(length), className,
                                         static_cast<unsigned>(m_usExtraDataSize));
        if (result < 0 || static_cast<size_t>(result) >= sizeof(name))
            return false;
        extra->SetName(NiFixedString(static_cast<const char*>(name)));
    }
    const auto key = reinterpret_cast<std::uintptr_t>(extra->m_kName.m_kHandle);
    unsigned index = 0;
    while (index < m_usExtraDataSize) {
        const auto current = reinterpret_cast<std::uintptr_t>(m_ppkExtra[index]->m_kName.m_kHandle);
        if (current >= key)
            break;
        ++index;
    }
    if (index < m_usExtraDataSize && m_ppkExtra[index]->m_kName.m_kHandle == extra->m_kName.m_kHandle)
        return false;
    if (m_usExtraDataSize == m_usMaxSize) {
        const unsigned next = (std::min)(0xffffu, m_usMaxSize ? 2u * m_usMaxSize : 1u);
        SetExtraDataSize(static_cast<unsigned short>(next));
    }
    for (unsigned i = m_usExtraDataSize; i > index; --i)
        m_ppkExtra[i] = m_ppkExtra[i - 1];
    extra->NiRefObject::IncRefCount();
    m_ppkExtra[index] = extra;
    ++m_usExtraDataSize;
    return true;
}
