// Included by fnv_native_extradata.cpp. These objects keep the fields used
// by scene controllers. Only the data on disk is packed into 32-bit words.
#include "NiBinaryExtraData.h"
#include "NiColorExtraData.h"
#include "NiFloatsExtraData.h"
#include "NiIntegersExtraData.h"
#include "NiStringsExtraData.h"
#include "fnv_native_allocator.h"
#if defined(_M_IX86)
#include "fnv_win32_switch_strings.h"
#include "NiViewerStrings.h"
#include "NiAVObject.h"
#endif
#include <algorithm>
#include <cstring>
#include <climits>
#include <cstdio>
#include <type_traits>

void AppendNativeViewerTitle(NiViewerStringsArray*, const NiRTTI&);
void AppendNativeViewerText(NiViewerStringsArray*, const char*, const char*);

namespace {
const NiRTTI kBinary("NiBinaryExtraData", &kExtra);
const NiRTTI kColor("NiColorExtraData", &kExtra);
#if !defined(_M_IX86)
const NiRTTI kIntegers("NiIntegersExtraData", &kExtra);
#endif
const NiRTTI kStrings("NiStringsExtraData", &kExtra);
#if defined(_M_IX86)
const NiRTTI kSwitchStrings("NiSwitchStringExtraData", &kExtra); // 00FB62A0
#else
const NiRTTI kSwitchStrings("NiSwitchStringExtraData", &kStrings);
#endif
const NiRTTI kVector("NiVectorExtraData", &kExtra);
const NiRTTI kVertWeights("NiVertWeightsExtraData", &kExtra);

// Old NIFs without a sized block still need a bound before allocating.
// Use the same guard for elements and the array of native string pointers.
template<class T>
T* AllocateExtra(unsigned count)
{
    if (!count)
        return nullptr;
    if (count > 0x10000000u / sizeof(T))
        throw std::runtime_error("NIF extra data exceeds allocation limit");
    auto* result = static_cast<T*>(FnvMemory::Allocate(sizeof(T) * count));
    if (!result)
        throw std::bad_alloc();
    return result;
}

template<class T>
void ReadExtraArray(NiStream& stream, T*& data, unsigned& size, unsigned limit = 0x10000000u / sizeof(T))
{
    unsigned count;
    ReadStreamValue(stream, count);
    CheckStreamCount(stream, count, sizeof(T), limit);
    std::unique_ptr<T, decltype(&FnvMemory::Free)> next(AllocateExtra<T>(count), FnvMemory::Free);
    ReadStreamBytes(stream, next.get(), static_cast<unsigned>(count * sizeof(T)), sizeof(T));
    FnvMemory::Free(data);
    data = next.release();
    size = count;
}

template<class T>
void WriteExtraArray(NiStream& stream, const T* data, unsigned count)
{
    if (count > UINT_MAX / sizeof(T) || (count && !data))
        throw std::runtime_error("Invalid NIF extra-data array");
    WriteStreamValue(stream, count);
    WriteStreamBytes(stream, data, static_cast<unsigned>(count * sizeof(T)), sizeof(T));
}

template<class T, class Value>
T* CloneArray(const T& from, Value* T::*field)
{
    auto copy = std::make_unique<T>();
    copy->SetName(from.m_kName);
    copy.get()->*field = AllocateExtra<Value>(from.m_uiSize);
    if (from.m_uiSize)
        std::copy_n(from.*field, from.m_uiSize, copy.get()->*field);
    copy->m_uiSize = from.m_uiSize;
    return copy.release();
}

template<class T, class Value>
bool EqualArrays(const T& a, NiObject* other, Value* T::*field)
{
    if (!other || a.GetRTTI() != other->GetRTTI())
        return false;
    auto& b = *static_cast<T*>(other);
    return a.m_uiSize == b.m_uiSize &&
        (!a.m_uiSize || std::equal(a.*field, (a.*field) + a.m_uiSize, b.*field));
}

template<class T>
void ViewExtraArray(T& object, NiViewerStringsArray* strings, const char* name)
{
    object.NiObject::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, *object.GetRTTI());
    char value[64];
    sprintf_s(value, "%u", object.m_uiSize);
    AppendNativeViewerText(strings, "m_uiSize", value);
    for (unsigned i = 0; i < object.m_uiSize; ++i) {
        if constexpr (std::is_same_v<T, NiStringsExtraData>)
            AppendNativeViewerText(strings, name, object.m_ppcValue[i] ? object.m_ppcValue[i] : "");
        else {
            if constexpr (std::is_same_v<T, NiFloatsExtraData>)
                sprintf_s(value, "%g", object.m_pfValue[i]);
            else
                sprintf_s(value, "%d", object.m_piValue[i]);
            AppendNativeViewerText(strings, name, value);
        }
    }
}
}

// 00a7f9a0 / 00a7fa20: one count followed by opaque bytes.
NiBinaryExtraData::NiBinaryExtraData() = default;
NiBinaryExtraData::NiBinaryExtraData(unsigned count, unsigned char* data) noexcept
    : m_pData(reinterpret_cast<char*>(data)), m_uiSize(count) {}
NiBinaryExtraData::~NiBinaryExtraData() { FnvMemory::Free(m_pData); }
const NiRTTI* NiBinaryExtraData::GetRTTI() const { return &kBinary; }
void NiBinaryExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    ReadExtraArray(stream, m_pData, m_uiSize);
}
void NiBinaryExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    WriteExtraArray(stream, m_pData, m_uiSize);
}
bool NiBinaryExtraData::IsEqual(NiObject* other) const { return EqualArrays(*this, other, &NiBinaryExtraData::m_pData); }
NiObject* NiBinaryExtraData::MakeClone(CloningProcess& cloning) { return CreateClone_00a7f920(cloning); }
NiExtraData* NiBinaryExtraData::CreateClone_00a7f920(CloningProcess&) { return CloneArray(*this, &NiBinaryExtraData::m_pData); }

// PC vtable 010a0c7c uses the same readers and writers as NiFloatsExtraData
// (00a99a90 / 00a89210). It does not load furniture records.
static_assert(sizeof(float) == 4 && sizeof(int) == 4);

NiFloatsExtraData::~NiFloatsExtraData() { FnvMemory::Free(m_pfValue); }
const NiRTTI* NiFloatsExtraData::GetRTTI() const { return &kFloats; }
void NiFloatsExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    ReadExtraArray(stream, m_pfValue, m_uiSize);
}
void NiFloatsExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    WriteExtraArray(stream, m_pfValue, m_uiSize);
}
bool NiFloatsExtraData::IsEqual(NiObject* other) const { return EqualArrays(*this, other, &NiFloatsExtraData::m_pfValue); }
NiObject* NiFloatsExtraData::MakeClone(CloningProcess&) { return CloneArray(*this, &NiFloatsExtraData::m_pfValue); }
void NiFloatsExtraData::GetViewerStrings(NiViewerStringsArray* strings) { ViewExtraArray(*this, strings, "m_pfValue[i]"); }

NiIntegersExtraData::~NiIntegersExtraData() { FnvMemory::Free(m_piValue); }
const NiRTTI* NiIntegersExtraData::GetRTTI() const { return &kIntegers; }
void NiIntegersExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    ReadExtraArray(stream, m_piValue, m_uiSize);
}
void NiIntegersExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    WriteExtraArray(stream, m_piValue, m_uiSize);
}
NiObject* NiIntegersExtraData::MakeClone(CloningProcess&) { return CloneArray(*this, &NiIntegersExtraData::m_piValue); }
#if defined(_M_IX86)
#include "fnv_win32_bswarray.inl"
#else
bool NiIntegersExtraData::IsEqual(NiObject* other) const { return EqualArrays(*this, other, &NiIntegersExtraData::m_piValue); }
void NiIntegersExtraData::GetViewerStrings(NiViewerStringsArray* strings) { ViewExtraArray(*this, strings, "m_piValue[i]"); }
#endif

// Strings here are length-prefixed bytes (00a64ce0 / 00a64160), not
// references into the file's NiFixedString table. A zero length loads null.
void NiStream::ReadStreamString(char*& text)
{
    unsigned size;
    ReadStreamValue(*this, size);
#if defined(_M_IX86)
    if (static_cast<int>(size) <= 0) { // 00A64CE0: signed length
#else
    if (!size) {
#endif
        text = nullptr;
        return;
    }
    CheckStreamCount(*this, size, 1, 0x0fffffff);
    std::unique_ptr<char, decltype(&FnvMemory::Free)> bytes(AllocateExtra<char>(size + 1), FnvMemory::Free);
    ReadStreamBytes(*this, bytes.get(), size, 1);
    bytes.get()[size] = '\0';
    text = bytes.release();
}

void NiStream::WriteStreamString(const char* text)
{
    const size_t size = text ? std::strlen(text) : 0;
    if (size > INT_MAX)
        throw std::runtime_error("NIF string is too long");
    WriteExtraArray(*this, text, static_cast<unsigned>(size));
}

namespace {
void FreeExtraStrings(char**& values, unsigned& count)
{
    for (unsigned i = 0; i < count; ++i)
        FnvMemory::Free(values[i]);
    FnvMemory::Free(values);
    count = 0;
    values = nullptr;
}

template<class T, class Fill>
void SetExtraStrings(T& object, unsigned count, Fill fill)
{
    auto** data = AllocateExtra<char*>(count);
    unsigned initialized = 0;
    try {
        for (; initialized < count; ++initialized)
            data[initialized] = fill(initialized);
    } catch (...) {
        while (initialized)
            FnvMemory::Free(data[--initialized]);
        FnvMemory::Free(data);
        throw;
    }
    object.FreeStrings();
    object.m_ppcValue = data;
    object.m_uiSize = count;
}

template<class T>
void LoadExtraStrings(T& object, NiStream& stream)
{
    object.NiExtraData::LoadBinary(stream);
    unsigned count;
    ReadStreamValue(stream, count);
    CheckStreamCount(stream, count, sizeof(unsigned), 0x100000);
    SetExtraStrings(object, count, [&](unsigned) {
        char* item = nullptr;
        stream.ReadStreamString(item);
        return item;
    });
}

template<class T>
void SaveExtraStrings(T& object, NiStream& stream)
{
    object.NiExtraData::SaveBinary(stream);
    WriteStreamValue(stream, object.m_uiSize);
    for (unsigned i = 0; i < object.m_uiSize; ++i)
        stream.WriteStreamString(object.m_ppcValue[i]);
}

template<class T>
bool EqualExtraStrings(const T& lhs, const T& rhs)
{
    if (lhs.m_uiSize != rhs.m_uiSize)
        return false;
    for (unsigned i = 0; i < lhs.m_uiSize; ++i) {
        const char* a = lhs.m_ppcValue[i];
        const char* b = rhs.m_ppcValue[i];
        if (a != b && (!a || !b || std::strcmp(a, b)))
            return false;
    }
    return true;
}

template<class T>
void CopyExtraStrings(T& dest, char* const* values, unsigned count)
{
    SetExtraStrings(dest, count, [&](unsigned i) -> char* {
        const auto* text = values[i];
        if (!text)
            return nullptr;
        const auto bytes = static_cast<unsigned>(std::strlen(text) + 1);
        auto* copy = AllocateExtra<char>(bytes);
        std::memcpy(copy, text, bytes);
        return copy;
    });
}
}

NiStringsExtraData::~NiStringsExtraData() { FreeStrings(); }
void NiStringsExtraData::FreeStrings() { FreeExtraStrings(m_ppcValue, m_uiSize); }
const NiRTTI* NiStringsExtraData::GetRTTI() const { return &kStrings; }
void NiStringsExtraData::LoadBinary(NiStream& stream) { LoadExtraStrings(*this, stream); }
void NiStringsExtraData::SaveBinary(NiStream& stream) { SaveExtraStrings(*this, stream); }
bool NiStringsExtraData::IsEqual(NiObject* other) const
{
    return other && other->GetRTTI() == GetRTTI() &&
        EqualExtraStrings(*this, *static_cast<NiStringsExtraData*>(other));
}
void NiStringsExtraData::CopyMembers(NiStringsExtraData* dest, void*)
{
    dest->SetName(m_kName);
    CopyExtraStrings(*dest, m_ppcValue, m_uiSize);
}
NiObject* NiStringsExtraData::MakeClone(CloningProcess& cloning) { return CreateClone_00a94990(&cloning); }
NiStringsExtraData* NiStringsExtraData::CreateClone_00a94990(void* cloning)
{
    auto copy = std::make_unique<NiStringsExtraData>();
    CopyMembers(copy.get(), cloning);
    return copy.release();
}
void NiStringsExtraData::GetViewerStrings(NiViewerStringsArray* strings)
{
    ViewExtraArray(*this, strings, "m_ppcValue[i]");
}

#if defined(_M_IX86)
NiSwitchStringExtraData::~NiSwitchStringExtraData() { FreeStrings(); }
void NiSwitchStringExtraData::FreeStrings() { FreeExtraStrings(m_ppcValue, m_uiSize); }
const NiRTTI* NiSwitchStringExtraData::GetRTTI() const { return &kSwitchStrings; }
void NiSwitchStringExtraData::LoadBinary(NiStream& stream)
{
    LoadExtraStrings(*this, stream);
    ReadStreamValue(stream, m_iIndex);
}
void NiSwitchStringExtraData::SaveBinary(NiStream& stream)
{
    SaveExtraStrings(*this, stream);
    WriteStreamValue(stream, m_iIndex);
}
bool NiSwitchStringExtraData::IsEqual(NiObject* other) const
{
    auto* rhs = SameType<NiSwitchStringExtraData>(other, kSwitchStrings);
    return rhs && m_iIndex == rhs->m_iIndex && m_uiSize == rhs->m_uiSize &&
        (m_ppcValue == rhs->m_ppcValue ||
         (m_ppcValue && rhs->m_ppcValue && EqualExtraStrings(*this, *rhs)));
}
NiObject* NiSwitchStringExtraData::MakeClone(CloningProcess& cloning)
{
    auto copy = std::make_unique<NiSwitchStringExtraData>();
    CopyMembers_00a7b330(copy.get(), &cloning);
    // 00A937A0: normalize only when cloning, never during a round trip.
    if (m_ppcValue && m_uiSize) {
        if (m_iIndex >= 0 && m_iIndex < static_cast<int>(m_uiSize))
            copy->m_iIndex = m_iIndex;
        CopyExtraStrings(*copy, m_ppcValue, m_uiSize);
    }
    return copy.release();
}
void NiSwitchStringExtraData::GetViewerStrings(NiViewerStringsArray* strings)
{
    ViewExtraName(strings, m_kName);
    AppendNativeViewerTitle(strings, kSwitchStrings);
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiSize", m_uiSize));
    for (unsigned i = 0; i < m_uiSize; ++i)
        AppendViewerString(*strings, NiGetViewerString_00a7d5e0("m_ppcValue[i]", m_ppcValue[i]));
    AppendViewerString(*strings, NiGetViewerString_00a7d4d0("m_iIndex", m_iIndex));
}
namespace {
using SwitchStrings = NiSwitchStringExtraData;
#else
namespace {
class SwitchStrings final : public NiStringsExtraData {
    unsigned selected = UINT_MAX;
public:
    const NiRTTI* GetRTTI() const override { return &kSwitchStrings; }
    void LoadBinary(NiStream& stream) override
    {
        NiStringsExtraData::LoadBinary(stream);
        ReadStreamValue(stream, selected);
    }
    void SaveBinary(NiStream& stream) override
    {
        NiStringsExtraData::SaveBinary(stream);
        WriteStreamValue(stream, selected);
    }
    bool IsEqual(NiObject* other) const override
    {
        return NiStringsExtraData::IsEqual(other) && selected == static_cast<SwitchStrings*>(other)->selected;
    }
    NiObject* MakeClone(CloningProcess& cloning) override
    {
        auto copy = std::make_unique<SwitchStrings>();
        CopyMembers(copy.get(), &cloning);
        copy->selected = selected;
        return copy.release();
    }
};

#endif
// 00a92110 and 00a894f0 read three components before 5.0.0.14.
void ReadFour(NiStream& stream, float (&values)[4])
{
    const unsigned count = stream.m_uiNifFileVersion < 0x0500000e ? 3 : 4;
    ReadStreamBytes(stream, values, count * sizeof(float), sizeof(float));
}

class VectorData final : public NiExtraData {
public:
    std::array<float, 4> data{};
    const NiRTTI* GetRTTI() const override { return &kVector; }
    NiObject* MakeClone(CloningProcess&) override { return CloneExtra(*this); }
    void LoadBinary(NiStream& stream) override
    {
        NiExtraData::LoadBinary(stream);
        float values[4]{};
        ReadFour(stream, values);
        std::copy_n(values, 4, data.begin());
    }
    void SaveBinary(NiStream& stream) override
    {
        NiExtraData::SaveBinary(stream);
        WriteStreamBytes(stream, data.data(), 4 * sizeof(float), sizeof(float));
    }
    bool IsEqual(NiObject* other) const override
    {
        const auto* rhs = SameType<VectorData>(other, kVector);
        return rhs && data == rhs->data;
    }
};

// The obsolete vertex weights class has a zero-byte payload on modern
// files. 00a89be0 consumes (and discards) only the older weight array.
class VertWeights final : public NiExtraData {
public:
    const NiRTTI* GetRTTI() const override { return &kVertWeights; }
    NiObject* MakeClone(CloningProcess&) override
    {
        auto copy = std::make_unique<VertWeights>();
        copy->SetName(m_kName);
        return copy.release();
    }
    void LoadBinary(NiStream& stream) override
    {
        if (stream.m_uiNifFileVersion < 0x05000010) {
            NiExtraData::LoadBinary(stream);
            unsigned count;
            ReadStreamValue(stream, count);
            CheckStreamCount(stream, count, sizeof(float), 0x100000);
            float ignored;
            for (unsigned i = 0; i < count; ++i)
                ReadStreamValue(stream, ignored);
        }
    }
    void SaveBinary(NiStream&) override {} // PC vtable 0109ee9c slot 22: ret 4.
};
}

const NiRTTI* NiColorExtraData::GetRTTI() const { return &kColor; }
void NiColorExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    float values[4]{0, 0, 0, 1};
    ReadFour(stream, values);
    m_kColorA = NiColorA(values[0], values[1], values[2], values[3]);
}
void NiColorExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    static_assert(sizeof(NiColorA) == sizeof(float) * 4);
    WriteStreamBytes(stream, &m_kColorA, sizeof(m_kColorA), sizeof(float));
}
bool NiColorExtraData::IsEqual(NiObject* other) const
{
    const auto* rhs = SameType<NiColorExtraData>(other, kColor);
    return rhs && m_kColorA.r == rhs->m_kColorA.r && m_kColorA.g == rhs->m_kColorA.g &&
        m_kColorA.b == rhs->m_kColorA.b && m_kColorA.a == rhs->m_kColorA.a;
}
NiObject* NiColorExtraData::MakeClone(CloningProcess&) { return CloneValue(*this, &NiColorExtraData::m_kColorA); }

NiObject* NiBinaryExtraData_CreateObject() { return new NiBinaryExtraData; }
NiObject* NiColorExtraData_CreateObject()
{
    auto* object = new NiColorExtraData;
    object->m_kColorA.a = 1.0f; // kBlackColor, 011a9bd0
    return object;
}
NiObject* NiFloatsExtraData_CreateObject() { return new NiFloatsExtraData; }
NiObject* NiIntegersExtraData_CreateObject() { return new NiIntegersExtraData; }
NiObject* NiStringsExtraData_CreateObject() { return new NiStringsExtraData; }
NiObject* NiSwitchStringExtraData_CreateObject() { return new SwitchStrings; }
NiObject* NiVectorExtraData_CreateObject() { return new VectorData; }
NiObject* NiVertWeightsExtraData_CreateObject() { return new VertWeights; }
#if defined(_M_IX86)
const NiRTTI* NiVertWeightsExtraDataRTTI() { return &kVertWeights; }
#endif
