// PC 0102DB4C: the base provides clone, link and registration.
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_win32_color_keys.h"
#include "fnv_win32_key_ranges.h"
#include "fnv_win32_key_release.h"
#include "MemoryManager.h"
#include <cstddef>
#include <cstring>
#include <new>

static_assert(sizeof(NiColorData) == 0x18);
static_assert(offsetof(NiColorData, m_uiNumKeys) == 8 && offsetof(NiColorData, m_pkKeys) == 0xc);
static_assert(offsetof(NiColorData, m_eType) == 0x10 && offsetof(NiColorData, m_ucKeySize) == 0x14);
static_assert(NiAnimationKey::COLORKEY * FnvKeys::Modes == 18);

// 00FB4C70: descriptor 011F3750, parent 011F4418.
const NiRTTI NiColorData::ms_RTTI("NiColorData", &NiObject::ms_RTTI);

extern MemoryManager g_memoryManager;

// 00A2A1B0 / 00A2CED0. Both constructors clear only RGBA, leaving time
// untouched. 00A2A600 frees the preceding four-byte count with this heap.
static ColorKeyA299* AllocateColors(unsigned count)
{
    if (count > (0xffffffffu - 4) / sizeof(ColorKeyA299))
        throw std::bad_array_new_length();
    auto* block = static_cast<unsigned*>(g_memoryManager.Allocate(4 + count * sizeof(ColorKeyA299)));
    if (!block)
        return nullptr;
    *block = count;
    auto* keys = ::new (block + 1) ColorKeyA299[count];
    for (unsigned i = 0; i < count; ++i)
        for (float& value : keys[i].rgba)
            value = 0.0f;
    return keys;
}

void* __cdecl AllocateLinearColors(unsigned count) { return AllocateColors(count); }
void* __cdecl AllocateStepColors(unsigned count) { return AllocateColors(count); }

// 00A29640/60: one timestamp then four independent color components.
static ColorAnimationKey* ReadColors(NiStream& stream, unsigned count)
{
    auto* keys = AllocateColors(count);
    if (!keys)
        return nullptr;
    try
    {
        for (unsigned i = 0; i < count; ++i)
        {
            FnvStartup::ReadStreamValue(stream, keys[i].time);
            for (auto& value : keys[i].rgba)
                FnvStartup::ReadStreamValue(stream, value);
        }
    }
    catch (...)
    {
        NiStepPosKey_DeleteArray(keys);
        throw;
    }
    return reinterpret_cast<ColorAnimationKey*>(keys);
}

// 00A2A320, 00A2CF60 and their shared 00A2CFD0 writer.
ColorAnimationKey* __cdecl ReadLinearColors(NiStream& s, unsigned count) { return ReadColors(s, count); }
ColorAnimationKey* __cdecl ReadStepColors(NiStream& s, unsigned count) { return ReadColors(s, count); }

void __cdecl WriteColors(NiStream& stream, ColorAnimationKey* raw, unsigned count)
{
    auto* keys = reinterpret_cast<const ColorKeyA299*>(raw);
    for (unsigned i = 0; i < count; ++i)
    {
        FnvStartup::WriteStreamValue(stream, keys[i].time);
        for (float value : keys[i].rgba)
            FnvStartup::WriteStreamValue(stream, value);
    }
}

// 00A3D150 / 00A3D120
NiObject* __cdecl CreateNiColorData() { return new NiColorData; }

NiColorData::~NiColorData()
{
    if (m_pkKeys)
        DAT_011f38e8[m_eType](m_pkKeys);
}

// 00A3D370: an empty stream record leaves an existing track alone.
void NiColorData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    unsigned count;
    FnvStartup::ReadStreamValue(stream, count);
    if (!count)
        return;
    NiAnimationKey::KeyType type;
    FnvStartup::ReadStreamValue(stream, type);
    constexpr FnvKeys::View<decltype(&ReadLinearColors)> create{FnvKeys::Create, 18};
    if (static_cast<unsigned>(type) >= FnvKeys::Modes || !create[type])
        throw std::runtime_error("Unsupported color key mode");
    ReplaceAnim(create[type](stream, count), count, type);
}

// 00A3D410
void NiColorData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uiNumKeys);
    if (m_uiNumKeys)
    {
        FnvStartup::WriteStreamValue(stream, m_eType);
        constexpr FnvKeys::View<decltype(&WriteColors)> save{FnvKeys::Save, 18};
        save[m_eType](stream, m_pkKeys, m_uiNumKeys);
    }
}

// 00A3D190: compare the stride byte even for empty tracks. The PC
// constructor initializes the count, pointer and type but not the stride.
bool NiColorData::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<const NiColorData*>(object);
    if (m_uiNumKeys != other->m_uiNumKeys || m_eType != other->m_eType ||
        std::memcmp(&m_ucKeySize, &other->m_ucKeySize, 1))
        return false;
    constexpr FnvKeys::View<decltype(&Object_CompareHelpers_Thunk)> equal{FnvKeys::Equal, 18};
    for (unsigned i = 0; i < m_uiNumKeys; ++i)
    {
        const unsigned offset = i * m_ucKeySize;
        auto key = [offset](const ColorAnimationKey* p) {
            return reinterpret_cast<const ColorKeyA299*>(reinterpret_cast<const char*>(p) + offset);
        };
        if (!equal[m_eType](key(m_pkKeys), key(other->m_pkKeys)))
            return false;
    }
    return true;
}

// 00A3D490
void NiColorData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiNumKeys", m_uiNumKeys));
}

// 00A3D0E0
void NiColorData::GuaranteeKeysAtStartAndEnd(float first, float last)
{
    void* keys = m_pkKeys;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::COLORKEY, m_eType, &keys,
                                             &m_uiNumKeys, first, last);
    m_pkKeys = static_cast<ColorAnimationKey*>(keys);
}

// 00A3D270: start with the streamed copy, not a reference to the input.
void NiColorData::GetSequenceData(float first, float last, NiPointer<NiColorData>& output)
{
    NiPointer<NiObject> copy;
    ResolveObjectPointer(copy);
    NiPointer<NiColorData> track(static_cast<NiColorData*>(copy.m_pObject));
    if (m_uiNumKeys)
    {
        void* keys = nullptr;
        unsigned count = 0;
        NiAnimationKey_CopySequence(NiAnimationKey::COLORKEY, m_eType, m_pkKeys, m_uiNumKeys,
                                    first, last, &keys, &count);
        track->ReplaceAnim(static_cast<ColorAnimationKey*>(keys), count, m_eType);
    }
    output = track;
}
