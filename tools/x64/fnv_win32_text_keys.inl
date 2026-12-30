#include "NiTextKeyExtraData.h"
#include "NiViewerStrings.h"
#include "MemoryManager.h"
#include "fnv_native_allocator.h"
#include "fnv_native_nistream.h"
#include "fnv_native_stream_bytes.h"
#include <cstdio>
#include <cstring>
#include <memory>

// A46C20 / A46E00 use AA3E40 and A46D50 uses AA4060. This is not
// NiMemObject[]; let the compiler manage the cookie and reverse teardown.
void* TimedTextEntry::operator new[](size_t bytes)
{
    if (void* memory = MemoryManager::Instance().Allocate(bytes))
        return memory;
    throw std::bad_alloc();
}

void TimedTextEntry::operator delete[](void* storage) noexcept
{
    MemoryManager::Instance().Deallocate(storage);
}

NiTextKeyExtraData::~NiTextKeyExtraData() { delete[] m_pKeys; }

// A46B70 / A46DA0
NiObject* __cdecl NiTextKeyExtraData_CreateObject()
{
    return new NiTextKeyExtraData;
}

NiObject* NiTextKeyExtraData::MakeClone(CloningProcess& process)
{
    std::unique_ptr<NiTextKeyExtraData> copy(new NiTextKeyExtraData);
    if (copy)
        CopyMembers(copy.get(), process);
    return copy.release();
}

// A46E00. Keep this in the exception-enabled unit so a short read
// destroys already constructed strings before the error propagates.
void NiTextKeyExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    unsigned count;
    FnvStartup::ReadStreamValue(stream, count);
    if (!count)
        return;
    if (count > FnvNif::RemainingBlockBytes(stream) / 8)
        throw std::runtime_error("Invalid NIF text-key count");
    std::unique_ptr<TimedTextEntry[]> keys(new TimedTextEntry[count]);
    for (unsigned i = 0; i < count; ++i)
        keys[i].LoadBinary(stream);
    m_uiNumKeys = count;
    m_pKeys = keys.release();
}

// A46B10 / A57850
bool NiTextKeyExtraData::RegisterStreamables(NiStream& stream)
{
    if (!NiExtraData::RegisterStreamables(stream))
        return false;
    for (unsigned i = 0; i < m_uiNumKeys; ++i)
        stream.RegisterFixedString(m_pKeys[i].m_kText);
    return true;
}

void NiTextKeyExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uiNumKeys);
    for (unsigned i = 0; i < m_uiNumKeys; ++i)
        m_pKeys[i].SaveBinary(stream);
}

// A46BB0 calls A5D470, bypassing the NiExtraData name comparison.
bool NiTextKeyExtraData::IsEqual(NiObject* other) const
{
    if (!other || !NiObject::IsEqual(other))
        return false;
    const auto& rhs = *static_cast<NiTextKeyExtraData*>(other);
    if (m_uiNumKeys != rhs.m_uiNumKeys)
        return false;
    for (unsigned i = 0; i < m_uiNumKeys; ++i)
        if (m_pKeys[i].m_fTime != rhs.m_pKeys[i].m_fTime ||
            m_pKeys[i].m_kText.m_kHandle != rhs.m_pKeys[i].m_kText.m_kHandle)
            return false;
    return true;
}

// A7B580 appends the base title and name, but not NiObject's address.
void NiTextKeyExtraData::GetViewerStrings(NiViewerStringsArray* strings)
{
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(NiExtraData::GetRTTI()->m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("m_pcName", m_kName.m_kHandle));
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiNumKeys", m_uiNumKeys));
    using Buffer = std::unique_ptr<char, decltype(&_NiFree_00aa10f0)>;
    for (unsigned i = 0; i < m_uiNumKeys; ++i) {
        Buffer time(NiGetViewerString_00a7d550("Time", m_pKeys[i].GetTime()), _NiFree_00aa10f0);
        Buffer text(NiGetViewerString_00a7d5e0("Text", m_pKeys[i].GetText()), _NiFree_00aa10f0);
        if (!time || !text)
            continue;
        unsigned size = std::strlen(time.get()) + std::strlen(text.get()) + 4;
        Buffer joined(static_cast<char*>(_NiMalloc_00aa1070(size)), _NiFree_00aa10f0);
        if (joined) {
            sprintf_s(joined.get(), size, "%s : %s", time.get(), text.get());
            AppendViewerString(*strings, NiGetViewerString_00a7d5e0("TextKey", joined.get()));
        }
    }
}
