// Exercise the exact AMD64 archive, BSFile, FileFinder and zlib objects
// that the strict game link uses, including the production AMD64 engine heap.
#define FNV64_NIPOINTER_INLINE_BODIES
#if defined(_M_IX86)
#define FNV64_NITARRAY_INLINE_BODIES
#endif
#include "NiStream.h"
#include "BSStream.h"
#include "fnv_animation_keys.h"
#include "NiFloatData.h"
#include <cmath>
#include "Archive.h"
#include "ArchiveFile.h"
#include "CompressedArchiveFile.h"
#pragma warning(push)
#pragma warning(disable:4201) // The original MemoryManager uses anonymous unions.
#include "MemoryManager.h"
#pragma warning(pop)
#include "fnv_file_finder.h"
#include "fnv_bsa_hash.h"
#include "fnv_bsa_record.h"
#include "fnv_native_archive_decls.h"
#include "fnv_native_allocator.h"
#include "fnv_native_sdm.h"
#include "fnv_native_nistream.h"
#include "fnv_native_extradata.h"
#include "BSXFlags.h"
#include "BSFadeNode.h"
#include "NiBooleanExtraData.h"
#include "NiFloatExtraData.h"
#include "NiStringExtraData.h"
#include "NiBinaryExtraData.h"
#include "NiColorExtraData.h"
#include "NiFloatsExtraData.h"
#include "fnv_shader_attributes.h"
#include "NiIntegersExtraData.h"
#include "NiStringsExtraData.h"
#include "NiUpdateData.h"
#include "hkPackedNiTriStripsData.h"
#include "zlib.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <direct.h>
#include <fstream>
#include <memory>
#include <new>
#include <mutex>
#include <string>
#include <vector>

#include "fnv_native_nirefobject.inl" // Same refcount implementation, without the unrelated task queue.
#include "archive_nif_test_stream.inl"
#if defined(_M_IX86)
#include "fnv_win32_bswarray.h"
#include "fnv_win32_switch_strings.h"
#include "archive_clone_map_test.h"
#include "fnv_native_tes_array.inl"
#endif

void ArchiveManager_Init(bool, const char*, const char*, unsigned);
void ArchiveManager_SetInvalidation(bool, const char*);
void ArchiveManager_SetCheckRuntimeCollisions(bool);
void SetRetainStringAndOffsetTables(int, int, int);
void ClearArchiveTables();
void NiStream__SDMInit();
void NiStream__SDMShutdown();
NiObject* NiNode_CreateObject();
// Only clones whose PC implementations register a copy get a destination
// map. The separate processed map must remain unused by these payloads.
class CloningProcess {
public:
    void* clones = nullptr;
    void* processed = nullptr;
};
namespace fnv_00af5320 { Archive* FindArchiveByName(const char*); }

namespace {
using Bytes = std::vector<unsigned char>;
using FnvStartup::BsaRecord;

bool Expect(bool ok, const char* condition, unsigned line)
{
    if (!ok)
        std::fprintf(stderr, "archive stream check line %u failed: %s\n", line, condition);
    return ok;
}
#define CHECK(condition) if (!Expect((condition), #condition, __LINE__)) return false

void Put32(Bytes& output, unsigned value)
{
    for (unsigned i = 0; i != 4; ++i)
        output.push_back(static_cast<unsigned char>(value >> (i * 8)));
}

// Small byte source for table edge cases. The retail path below uses ArchiveFile.
class NifTestStream final : public NiBinaryStream {
public:
    explicit NifTestStream(const Bytes& data) : bytes(data) { m_pfnRead = ReadBytes; }

private:
    const Bytes& bytes;
    static unsigned ReadBytes(NiBinaryStream* input, void* buffer, unsigned size, unsigned*, unsigned)
    {
        auto& self = *static_cast<NifTestStream*>(input);
        const size_t available = self.bytes.size() - self.m_uiAbsoluteCurrentPos;
        const auto read = static_cast<unsigned>((std::min)(available, static_cast<size_t>(size)));
        if (read)
            std::memcpy(buffer, self.bytes.data() + self.m_uiAbsoluteCurrentPos, read);
        return read;
    }
};

class NifTestOutput final : public NiBinaryStream {
public:
    Bytes bytes;
    NifTestOutput() { m_pfnWrite = Write; }

private:
    static unsigned Write(NiBinaryStream* output, const void* buffer, unsigned size, unsigned*, unsigned)
    {
        auto& dst = static_cast<NifTestOutput*>(output)->bytes;
        auto* src = static_cast<const unsigned char*>(buffer);
        dst.insert(dst.end(), src, src + size);
        return size;
    }
};

bool CheckAnimationTracks()
{
    using namespace FnvKeys;
    for (unsigned mode : {1u, 2u, 3u, 5u, 16u}) {
        CHECK(RegisterTrack(mode) == 1);
        CHECK(RegisterTrack(mode) == 0);
    }
    CHECK(registry.sizes[16] == sizeof(EulerKey));
    auto load = View<void*(*)(NiStream&, unsigned)>{Create, 0}[16];
    auto save = View<void(*)(NiStream&, const void*, unsigned)>{Save, 0}[16];
    auto alloc = View<void*(*)(unsigned)>{Allocate, 0}[16];
    auto release = View<void(*)(void*)>{Delete, 0}[16];
    auto copy = View<void(*)(void*, const void*)>{Copy, 0}[16];
    auto equal = View<bool(*)(const void*, const void*)>{Equal, 0}[16];
    auto fill = View<void(*)(void*, unsigned, unsigned char)>{Fill, 0}[16];
    auto insert = View<bool(*)(float, void**, unsigned*)>{Insert, 0}[16];
    auto sample = View<void(*)(float, const void*, const void*, void*)>{Interpolate, 0}[16];

    Bytes payload;
    auto track = [&](unsigned mode, std::initializer_list<float> values) {
        Put32(payload, 2);
        Put32(payload, mode);
        for (float v : values) {
            unsigned bits;
            std::memcpy(&bits, &v, sizeof(bits));
            Put32(payload, bits);
        }
    };
    track(1, {0,0, 1,1});
    track(2, {0,0,0,0, 1,0,0,0});
    track(5, {0,0, 1,2});
    track(3, {0,0,0,0,0, 1,1,0,0,0});
    Put32(payload, 0);
    Put32(payload, 0);
    NiStream stream;
    stream.m_uiNifFileVersion = 0x14020007;
    NifTestStream input(payload);
    stream.m_pkIstr = &input;
    using Owner = std::unique_ptr<EulerKey, decltype(release)>;
    Owner keys(static_cast<EulerKey*>(load(stream, 2)), release);
    stream.m_pkIstr = nullptr;
    CHECK(input.GetPosition() == payload.size());
    fill(keys.get(), 2, sizeof(EulerKey));
    CHECK(keys.get()[1].strides[0] == 28 && keys.get()[1].keys[1] == nullptr);
    NifTestOutput output;
    stream.m_pkOstr = &output;
    save(stream, keys.get(), 2);
    stream.m_pkOstr = nullptr;
    CHECK(output.bytes == payload);
    Owner clone(static_cast<EulerKey*>(alloc(2)), release);
    for (unsigned i = 0; i < 2; ++i) {
        copy(clone.get()+i, keys.get()+i);
        CHECK(equal(clone.get()+i, keys.get()+i));
        CHECK(clone.get()[i].keys[0] != keys.get()[i].keys[0]);
    }
    keys.reset();
    float q[4];
    for (unsigned i = 0; i < 2; ++i) {
        sample(0.25f, clone.get()+i, nullptr, q);
        CHECK(std::abs(q[0] - std::cos(0.125f)) < 1e-6f);
        CHECK(std::abs(q[1] - std::sin(0.125f)) < 1e-6f);
        CHECK(q[2] == 0 && q[3] == 0);
    }
    void* ptr = clone.get();
    unsigned count = 2;
    CHECK(insert(0.5f, &ptr, &count) && !insert(0.5f, &ptr, &count));
    CHECK(clone->counts[0] == 3 && clone.get()[1].counts[0] == 2);
    for (unsigned i = 0; i < 2; ++i) {
        auto bad = payload;
        if (i == 0)
            bad.pop_back();
        else
            bad[4] = 6; // invalid float interpolation type
        NifTestStream malformed(bad);
        stream.m_pkIstr = &malformed;
        bool rejected = false;
        try { Owner invalid(static_cast<EulerKey*>(load(stream, 2)), release); }
        catch (const std::exception&) { rejected = true; }
        stream.m_pkIstr = nullptr;
        CHECK(rejected);
    }
    std::puts("Animation tracks: two Euler records, four float modes, copy, interpolation, insertion and invalid inputs passed.");
    return true;
}

unsigned g_testFactoriesCalled = 0;
NiObject* FactoryA() { ++g_testFactoriesCalled; return nullptr; }
NiObject* FactoryB() { g_testFactoriesCalled += 2; return nullptr; }

void PutName(Bytes& bytes, const char* name)
{
    const auto length = std::strlen(name);
    Put32(bytes, static_cast<unsigned>(length));
    bytes.insert(bytes.end(), name, name + length);
}

bool NifRegistry()
{
    constexpr unsigned version = 0x14020007;
    NiStream__SDMInit();
    char alias[] = "NiTest";
    CHECK(NiStream::RegisterObjectLoader(alias, &FactoryA) == 0);
    alias[0] = 'n';
    CHECK(FnvNif::FindFactory("NiTest") == &FactoryA);
    CHECK(!FnvNif::FindFactory(alias) && !FnvNif::FindFactory(nullptr));
    CHECK(NiStream::RegisterObjectLoader("", &FactoryA) != 0);
    CHECK(NiStream::RegisterObjectLoader("NiTest", nullptr) != 0);
    CHECK(NiStream::RegisterObjectLoader("NiTest", &FactoryB) == 0);
    CHECK(FnvNif::FindFactory("NiTest") == &FactoryB);

    Bytes bytes{2, 0};
    PutName(bytes, "NiTest");
    PutName(bytes, "NotRegistered");
    bytes.insert(bytes.end(), {0, 0, 1, 128});
    FnvNif::TypeTable table;
    FnvNif::Error error;
    NifTestStream input(bytes);
    CHECK(FnvNif::ReadTypeTable(input, 2, version, table, error));
    CHECK(input.GetPosition() == bytes.size());
    CHECK(table.names == std::vector<std::string>({"NiTest", "NotRegistered"}));
    CHECK(table.references == std::vector<std::uint16_t>({0, 0x8001}));
    std::vector<FnvNif::Factory> factories;
    CHECK(FnvNif::ResolveTypes(table, version, factories, error));
    CHECK(factories.size() == 2 && factories[0] == &FactoryB && factories[1] == nullptr);
    CHECK(g_testFactoriesCalled == 0);
    factories[0]();
    CHECK(g_testFactoriesCalled == 2);
    table.references[0] = 0x8000;
    CHECK(FnvNif::ResolveTypes(table, version, factories, error) && factories[0] == &FactoryB);
    table.references[1] = 1;
    CHECK(!FnvNif::ResolveTypes(table, version, factories, error));
    CHECK(error.code == 5 && error.message.find("NotRegistered") == 0 && g_testFactoriesCalled == 2);
    CHECK(factories[0] == &FactoryB && factories[1] == nullptr);

    for (size_t n = 0; n < bytes.size(); ++n) {
        const Bytes truncated(bytes.begin(), bytes.begin() + n);
        NifTestStream shortInput(truncated);
        CHECK(!FnvNif::ReadTypeTable(shortInput, 2, version, table, error));
        CHECK(error.code == 2 && table.references[1] == 1);
    }
    NifTestStream oldInput(bytes);
    CHECK(!FnvNif::ReadTypeTable(oldInput, 2, 0x14020004, table, error));
    bytes.back() = 0;
    bytes[bytes.size() - 2] = 2;
    NifTestStream badIndex(bytes);
    CHECK(!FnvNif::ReadTypeTable(badIndex, 2, version, table, error));
    const Bytes tooLong{0, 1, 0, 0};
    NifTestStream longName(tooLong);
    char name[256];
    CHECK(!FnvNif::ReadTypeName(longName, name, sizeof(name)));
    const Bytes embeddedNull{3, 0, 0, 0, 'a', 0, 'b'};
    NifTestStream badName(embeddedNull);
    CHECK(!FnvNif::ReadTypeName(badName, name, sizeof(name)));
    CHECK(!FnvNif::ResolveTypes({{"NiControllerManager"}, {0}}, 0x14000005, factories, error) && error.code == 3);
    CHECK(NiStream::RegisterObjectLoader("bhkConvexListShape", &FactoryA) == 0);
    CHECK(!FnvNif::ResolveTypes({{"bhkConvexListShape"}, {0}}, version, factories, error) && error.code == 5);
    CHECK(FnvNif::ResolveTypes({{"bhkConvexListShape"}, {0x8000}}, version, factories, error) && factories[0] == nullptr);
    NiStream::UnregisterObjectLoader("NiTest");
    CHECK(!FnvNif::FindFactory("NiTest"));
    NiStream__SDMShutdown();
    NiStream__SDMInit();
    CHECK(!FnvNif::FindFactory("bhkConvexListShape"));
    NiStream__SDMShutdown();
    std::puts("Native NIF dispatch: owned names, replacement, optional and required types, and truncated/index checks passed.");
    return true;
}

bool CheckExtraData(NiStream& stream, NiBinaryStream& input, const char* name, const Bytes& payload,
                    bool checkClone = false)
{
    const auto live = NiRefObject::ms_lObjectCount;
    auto factory = FnvNif::FindFactory(name);
    CHECK(factory != nullptr);
    {
        NiPointer<NiObject> object(factory());
        CHECK(object.m_pObject && object->GetRefCount() == 1);
        CHECK(std::strcmp(object->GetRTTI()->m_pcName, name) == 0);
        stream.m_pkIstr = &input;
        object->LoadBinary(stream);
        NifTestOutput output;
        stream.m_pkOstr = &output;
        object->SaveBinary(stream);
        stream.m_pkOstr = nullptr;
        CHECK(output.bytes == payload);
        if (checkClone) {
            CloningProcess context;
#if defined(_M_IX86)
            CloneTestTable destinations;
            auto* sw = dynamic_cast<NiSwitchStringExtraData*>(object.m_pObject);
            if (sw)
                context.clones = &destinations;
#endif
            NiPointer<NiObject> copy(object->MakeClone(context));
            CHECK(copy.m_pObject && copy.m_pObject != object.m_pObject);
            CHECK(copy->IsEqual(object.m_pObject) && object->IsEqual(copy.m_pObject));
            // A deep copy must survive mutation and destruction of the source.
#if defined(_M_IX86)
            if (sw) {
                CHECK(destinations.assigned == 1 && destinations.entries[0].m_key == sw);
                CHECK(destinations.entries[0].m_val == copy.m_pObject);
                sw->m_ppcValue[0][0] = '#';
                CHECK(!sw->IsEqual(copy.m_pObject));
            }
#endif
            if (auto* raw = dynamic_cast<NiBinaryExtraData*>(object.m_pObject))
                raw->m_pData[0] ^= 1;
            if (auto* numbers = dynamic_cast<NiIntegersExtraData*>(object.m_pObject))
                numbers->m_piValue[0] ^= 1;
            if (auto* floats = dynamic_cast<NiFloatsExtraData*>(object.m_pObject))
                floats->m_pfValue[0] *= -1;
            if (auto* strings = dynamic_cast<NiStringsExtraData*>(object.m_pObject))
                strings->m_ppcValue[0][0] = '#';
            object = nullptr;
            NifTestOutput cloned;
            stream.m_pkOstr = &cloned;
            copy->SaveBinary(stream);
            stream.m_pkOstr = nullptr;
            CHECK(cloned.bytes == payload);
        }
    }
    CHECK(NiRefObject::ms_lObjectCount == live);
    return true;
}

void PostProcessFirst(NiStream& stream, NiObject*) { stream.m_uiLastError = stream.m_uiLastError * 10 + 1; }
void PostProcessSecond(NiStream& stream, NiObject*) { stream.m_uiLastError = stream.m_uiLastError * 10 + 2; }
void PostProcessThird(NiStream& stream, NiObject*) { stream.m_uiLastError = stream.m_uiLastError * 10 + 3; }

#if defined(_M_IX86)
template<size_t N>
bool CheckExtraViewer(NiObject& object, const char* const (&expected)[N])
{
    NiViewerStringsArray lines;
    object.GetViewerStrings(&lines);
    bool match = lines.m_usSize == N;
    for (unsigned i = 0; i < lines.m_usSize; ++i) {
        match = match && lines.m_pBase[i] && !std::strcmp(lines.m_pBase[i], expected[i]);
        _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[i]));
    }
    return match;
}

bool CheckSwitchStrings(NiStream& stream)
{
    {
        const Bytes empty{255,255,255,255, 0,0,0,0, 0,0,0,0};
        NifTestStream input(empty);
        NiPointer<NiObject> original(NiSwitchStringExtraData_CreateObject());
        stream.m_pkIstr = &input;
        original->LoadBinary(stream);
        stream.m_pkIstr = nullptr;
        CloneTestTable table;
        CloningProcess cloning{&table, nullptr};
        NiPointer<NiObject> owner(original->MakeClone(cloning));
        auto* copy = dynamic_cast<NiSwitchStringExtraData*>(owner.m_pObject);
        CHECK(copy && !copy->m_uiSize && !copy->m_ppcValue && copy->m_iIndex == -1);
        CHECK(!copy->IsEqual(original.m_pObject));
        const Bytes negative{255,255,255,255, 1,0,0,0, 'X'};
        NifTestStream strings(negative);
        stream.m_pkIstr = &strings;
        char* text = nullptr;
        stream.ReadStreamString(text);
        CHECK(!text && strings.GetPosition() == 4);
        stream.ReadStreamString(text);
        CHECK(text && !std::strcmp(text, "X") && strings.GetPosition() == negative.size());
        _NiFree_00aa10f0(text);
        stream.m_pkIstr = nullptr;
    }
    for (int index : {-2, -1, 0, 1, 2}) {
        Bytes data{0,0,0,0, 2,0,0,0, 2,0,0,0,'A','B', 0,0,0,0};
        Put32(data, static_cast<unsigned>(index));
        NifTestStream input(data);
        NiPointer<NiObject> original(NiSwitchStringExtraData_CreateObject());
        auto* sw = dynamic_cast<NiSwitchStringExtraData*>(original.m_pObject);
        CHECK(sw && !sw->m_ppcValue && !sw->m_uiSize && sw->m_iIndex == -1);
        CHECK(!std::strcmp(sw->GetRTTI()->m_pkBaseRTTI->m_pcName, "NiExtraData"));
        stream.m_pkIstr = &input;
        sw->LoadBinary(stream);
        stream.m_pkIstr = nullptr;
        CHECK(sw->m_iIndex == index && sw->m_uiSize == 2 && !sw->m_ppcValue[1]);
        NifTestOutput out;
        stream.m_pkOstr = &out;
        sw->SaveBinary(stream);
        stream.m_pkOstr = nullptr;
        CHECK(out.bytes == data);
        CloneTestTable table;
        CloningProcess cloning{&table, nullptr};
        NiPointer<NiObject> owner(sw->MakeClone(cloning));
        auto* copy = dynamic_cast<NiSwitchStringExtraData*>(owner.m_pObject);
        CHECK(copy && table.assigned == 1 && table.entries[0].m_val == copy);
        CHECK(copy->m_iIndex == ((index >= 0 && index < 2) ? index : -1));
        CHECK(copy->m_kName.m_kHandle == sw->m_kName.m_kHandle);
        CHECK(copy->m_ppcValue != sw->m_ppcValue && copy->m_ppcValue[0] != sw->m_ppcValue[0]);
        CHECK(!copy->m_ppcValue[1] && !std::strcmp(copy->m_ppcValue[0], "AB"));
        CHECK(copy->IsEqual(sw) == (index == copy->m_iIndex));
        if (index == -2) {
            const char* const lines[] = {
                "--- NiExtraData ---", "m_pcName = Name", "--- NiSwitchStringExtraData ---",
                "m_uiSize = 2", "m_ppcValue[i] = AB", "m_ppcValue[i] = NULL", "m_iIndex = -2"
            };
            CHECK(CheckExtraViewer(*sw, lines));
        }
        sw->m_iIndex = copy->m_iIndex;
        sw->SetName(NiFixedString("Different"));
        CHECK(sw->IsEqual(copy));
    }
    std::puts("Switch strings: signed selections, name, viewer, nullable entries and independent copies passed.");
    return true;
}

bool CheckWeightArray()
{
    BSWArray::InitSDM();
    struct Shutdown { ~Shutdown() { BSWArray::KillSDM(); } } shutdown;
    auto factory = FnvNif::FindFactory("BSWArray");
    CHECK(factory != nullptr);
    NiPointer<NiObject> loaded(factory());
    auto* raw = dynamic_cast<BSWArray*>(loaded.m_pObject);
    CHECK(raw && !raw->m_kName.m_kHandle && !raw->m_piValue && !raw->m_uiSize);
    CHECK(!std::strcmp(raw->GetRTTI()->m_pkBaseRTTI->m_pcName, "NiIntegersExtraData"));

    // The first word is a NaN in float storage. The second distinguishes
    // signed zeros. Equality is by word, not by float value or record name.
    int words[] = {0x7fc00001, 0};
    NiPointer<NiObject> owner(new BSWArray(2, words));
    auto* data = static_cast<BSWArray*>(owner.m_pObject);
    CHECK(data->m_piValue != words && !std::strcmp(data->m_kName.m_kHandle, "BSW"));
    words[0] = -1;
    CHECK(data->m_piValue[0] == 0x7fc00001);
    const char* const expected[] = {
        "--- NiExtraData ---", "m_pcName = BSW", "--- NiIntegersExtraData ---",
        "m_uiSize = 2", "m_piValue[i] = 2143289345", "m_piValue[i] = 0",
        "--- BSWArray ---", "m_uiSize = 2"
    };
    CHECK(CheckExtraViewer(*data, expected));
    CloningProcess context;
    CHECK(data->MakeClone(context) == data && data->GetRefCount() == 1);
    NiStream stream;
    stream.m_uiNifFileVersion = 0x14020007;
    CHECK(!data->RegisterStreamables(stream));
    CHECK(stream.GetLinkIDFromObject(data) == 0 && data->RegisterStreamables(stream));
    CHECK(stream.m_kObjects.m_uiSize == 1 && stream.m_kFixedStrings.m_uiSize == 1);
    const Bytes bytes{255,255,255,255, 2,0,0,0, 1,0,192,127, 0,0,0,0};
    NifTestStream input(bytes);
    stream.m_pkIstr = &input;
    raw->LoadBinary(stream);
    stream.m_pkIstr = nullptr;
    CHECK(raw->IsEqual(data) && data->IsEqual(raw) && !data->IsEqual(nullptr));
    raw->m_piValue[1] = INT_MIN;
    CHECK(!raw->IsEqual(data));
    raw->m_piValue[1] = 0;
    NifTestOutput output;
    stream.m_pkOstr = &output;
    raw->SaveBinary(stream);
    stream.m_pkOstr = nullptr;
    CHECK(output.bytes == bytes);

    NiPointer<NiObject> root(NiNode_CreateObject());
    auto* node = root->IsSceneNode();
    CHECK(!BSWArray::Find(nullptr) && !BSWArray::Find(node));
    NiPointer<NiObject> wrong(NiIntegersExtraData_CreateObject());
    static_cast<NiExtraData*>(wrong.m_pObject)->SetName(data->m_kName);
    CHECK(node->AddExtraData(static_cast<NiExtraData*>(wrong.m_pObject)));
    CHECK(!BSWArray::Find(node) && node->RemoveExtraDataAt(0));
    CHECK(node->AddExtraData(data));
    const auto refs = data->GetRefCount();
    CHECK(BSWArray::Find(node) == data && refs == data->GetRefCount());
    std::puts("BSWArray: shared clone, word equality, name, lookup, registration and viewer passed.");
    return true;
}
#endif

bool SyntheticExtraData()
{
    NiStream__SDMInit();
    NiGlobalStringTable__SDMInit();
    struct Shutdown {
        ~Shutdown() { NiStream__SDMShutdown(); NiGlobalStringTable__SDMShutdown(); }
    } shutdown;

    NiStream stream;
    stream.m_uiNifFileVersion = 0x14020007;
    NiFixedString name("Name");
    NiFixedString value("Value");
    CHECK(stream.RegisterFixedString(name));
    CHECK(stream.RegisterFixedString(name));
    CHECK(stream.RegisterFixedString(value));
    CHECK(stream.m_kFixedStrings.m_uiSize == 2);

    FnvNif::RegisterBSExtraData();
#if defined(_M_IX86)
    const auto beforeWeights = NiRefObject::ms_lObjectCount;
    CHECK(CheckWeightArray());
    CHECK(CheckSwitchStrings(stream));
    CHECK(beforeWeights == NiRefObject::ms_lObjectCount);
#endif
    struct Case {
        const char* name;
        FnvNif::Factory factory;
        Bytes bytes;
    };
    const Case cases[] = {
        {"NiExtraData", NiExtraData_CreateObject, {0,0,0,0}},
        {"NiBooleanExtraData", NiBooleanExtraData_CreateObject, {0,0,0,0,1}},
        {"NiFloatExtraData", NiFloatExtraData_CreateObject, {0,0,0,0,0,0,128,63}},
        {"NiIntegerExtraData", NiIntegerExtraData_CreateObject, {0,0,0,0,0x78,0x56,0x34,0x12}},
        {"NiStringExtraData", NiStringExtraData_CreateObject, {0,0,0,0,1,0,0,0}},
        {"BSXFlags", nullptr, {0,0,0,0,0x10,0,0,0}},
        {"BSBound", nullptr, {0,0,0,0, 0,0,128,63, 0,0,0,0, 0,0,0,64, 0,0,0,64, 0,0,0,64, 0,0,128,63}},
        {"BSWArray", nullptr, {0,0,0,0, 2,0,0,0, 0,0,128,63, 0,0,0,63}},
        {"BSFurnitureMarker", nullptr, {0,0,0,0, 1,0,0,0, 0,0,0,0, 0,0,128,63, 0,0,0,64, 0xe8,3, 3,3}},
        {"BSDecalPlacementVectorExtraData", nullptr, {0,0,0,0, 9,0,0,0, 1,0, 1,0,
            0,0,128,63, 0,0,0,0, 0,0,0,64, 0,0,0,0, 0,0,0,0, 0,0,128,63}},
    };
    for (const auto& test : cases) {
        if (test.factory)
            CHECK(NiStream::RegisterObjectLoader(test.name, test.factory) == 0);
        NifTestStream input(test.bytes);
        CHECK(CheckExtraData(stream, input, test.name, test.bytes));
        CHECK(input.GetPosition() == test.bytes.size());
    }
    const Case arrays[] = {
        {"NiBinaryExtraData", NiBinaryExtraData_CreateObject, {0,0,0,0, 3,0,0,0, 0,255,42}},
        {"NiFloatsExtraData", NiFloatsExtraData_CreateObject, {0,0,0,0, 2,0,0,0, 0,0,128,63, 0,0,0,192}},
        {"NiIntegersExtraData", NiIntegersExtraData_CreateObject, {0,0,0,0, 2,0,0,0, 255,255,255,255, 1,2,3,4}},
        {"NiStringsExtraData", NiStringsExtraData_CreateObject,
            {0,0,0,0, 3,0,0,0, 2,0,0,0,'A','B', 0,0,0,0, 1,0,0,0,'C'}},
        {"NiSwitchStringExtraData", NiSwitchStringExtraData_CreateObject,
            {0,0,0,0, 2,0,0,0, 1,0,0,0,'A', 1,0,0,0,'B', 1,0,0,0}},
        {"NiColorExtraData", NiColorExtraData_CreateObject, {0,0,0,0, 0,0,0,0, 0,0,128,63, 0,0,0,64, 0,0,0,63}},
        {"NiVectorExtraData", NiVectorExtraData_CreateObject, {0,0,0,0, 0,0,128,63, 0,0,0,192, 0,0,0,0, 0,0,0,63}},
        {"NiVertWeightsExtraData", NiVertWeightsExtraData_CreateObject, {}},
    };
    for (const auto& test : arrays) {
        CHECK(NiStream::RegisterObjectLoader(test.name, test.factory) == 0);
        NifTestStream input(test.bytes);
        CHECK(CheckExtraData(stream, input, test.name, test.bytes, true));
        CHECK(input.GetPosition() == test.bytes.size());
        if (test.bytes.empty())
            continue;
        const auto live = NiRefObject::ms_lObjectCount;
        // Fail each non-empty payload one byte short, including the last
        // string after earlier entries have already been allocated.
        Bytes shortInput = test.bytes;
        shortInput.pop_back();
        try {
            NifTestStream truncated(shortInput);
            NiPointer<NiObject> object(test.factory());
            stream.m_pkIstr = &truncated;
            object->LoadBinary(stream);
            CHECK(false);
        } catch (const std::runtime_error&) {}
        CHECK(NiRefObject::ms_lObjectCount == live);
    }
    // Attributes are serialized as floats, not as opaque binary data.
    for (unsigned count : {8u, 9u, 15u, 16u}) {
        Bytes bytes;
        Put32(bytes, 0);
        Put32(bytes, count);
        for (unsigned i = 0; i < count; ++i) {
            const float element = static_cast<float>(i + 1);
            unsigned bits;
            std::memcpy(&bits, &element, sizeof(bits));
            Put32(bytes, bits);
        }
        NifTestStream input(bytes);
        stream.m_pkIstr = &input;
        NiPointer<NiObject> object(NiFloatsExtraData_CreateObject());
        object->LoadBinary(stream);
        auto* extra = static_cast<NiFloatsExtraData*>(object.m_pObject);
        auto* rows3 = static_cast<const float*>(FnvShader::AttributeValue(0x30000008, extra));
        CHECK((rows3 != nullptr) == (count >= 9));
        if (rows3) {
            for (unsigned i = 0; i < 12; ++i)
                CHECK(rows3[i] == (i % 4 == 3 ? 0.f : static_cast<float>(i - i / 4 + 1)));
        }
        auto* rows4 = static_cast<const float*>(FnvShader::AttributeValue(9, extra));
        CHECK((rows4 != nullptr) == (count == 16));
        if (rows4)
            CHECK(rows4[0] == 1.f && rows4[15] == 16.f);
        CHECK(!FnvShader::AttributeValue(3, extra));
        CHECK(!FnvShader::AttributeValue(9, nullptr));
        NiSCMExtraData cache(1, 1);
        cache.Add(7, 0, 0, extra, true);
        cache.Add(8, 0, 2, extra, false);
        cache.Reset();
        CHECK(!cache.Find(7, 0, 0, true));
        CHECK(cache.Find(7, 255, 0, true) == extra);
        CHECK(!cache.Find(7, 255, 0, true));
        CHECK(!cache.Find(8, 0, 1, false));
        CHECK(cache.Find(8, 0, 2, false) == extra);
    }
    std::puts("Shader bindings: matrix strides, short arrays, cache lanes and reset passed.");
    const Bytes oversized{0,0,0,0, 255,255,255,255};
    for (auto factory : {NiBinaryExtraData_CreateObject, NiFloatsExtraData_CreateObject,
                         NiIntegersExtraData_CreateObject, NiStringsExtraData_CreateObject,
                         NiSwitchStringExtraData_CreateObject}) {
        NiPointer<NiObject> object(factory());
        NifTestStream overflow(oversized);
        stream.m_pkIstr = &overflow;
        try {
            object->LoadBinary(stream);
            CHECK(false);
        } catch (const std::runtime_error&) {}
    }

    // Failed reads must leave the previous handle intact.
    // The original normalizes negative milliradians and repeats the type byte.
    Bytes legacy{0,0,0,0, 1,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0x18,0xfc,7,2};
    NifTestStream legacyInput(legacy);
    auto normalized = legacy;
    normalized[20] = 0xa3; normalized[21] = 0x14; normalized[23] = 7;
    CHECK(CheckExtraData(stream, legacyInput, "BSFurnitureMarker", normalized));
    const Bytes invalidIndex{2,0,0,0};
    NifTestStream bad(invalidIndex);
    stream.m_pkIstr = &bad;
    FnvNif::AssignFixedString(value, name);
    bool threw = false;
    try {
        stream.ReadStringTableEntry(value);
    } catch (const std::runtime_error&) {
        threw = true;
    }
    CHECK(threw && value.m_kHandle == name.m_kHandle);
    const Bytes nullIndex{255,255,255,255};
    NifTestStream nullField(nullIndex);
    stream.m_pkIstr = &nullField;
    stream.ReadStringTableEntry(value);
    CHECK(value.m_kHandle == nullptr);

    Bytes inlineString;
    PutName(inlineString, "OldInlineName");
    NifTestStream inlineInput(inlineString);
    stream.m_pkIstr = &inlineInput;
    stream.ReadFixedString(value);
    CHECK(value.m_kHandle && std::strcmp(value.m_kHandle, "OldInlineName") == 0);
    CHECK(inlineInput.GetPosition() == inlineString.size());
    Bytes truncatedTable;
    Put32(truncatedTable, 1);
    Put32(truncatedTable, 5);
    Put32(truncatedTable, 6);
    NifTestStream truncated(truncatedTable);
    stream.m_pkIstr = &truncated;
    CHECK(!stream.LoadFixedStrings());
    CHECK(stream.m_uiLastError == 2 && stream.m_kFixedStrings.m_uiSize == 2);

    NiStream::RegisterPostProcess(PostProcessFirst);
    NiStream::RegisterPostProcess(PostProcessSecond);
    NiStream::RemovePostProcess(PostProcessFirst);
    NiStream::RegisterPostProcess(PostProcessThird);
    NiPointer<NiObject> root(NiExtraData_CreateObject());
    stream.m_uiLastError = 0;
    FnvNif::RunPostProcess(stream, root.m_pObject);
    CHECK(stream.m_uiLastError == 32);
    NiStream__SDMShutdown();
    FnvNif::RunPostProcess(stream, root.m_pObject);
    CHECK(stream.m_uiLastError == 32);

    std::puts("Native extra-data factories: 18 round trips, independent clones, fixed-string lifetime and callback order passed.");
    return true;
}

const NiRTTI kSmokeLinkType("SmokeLinkObject", &NiObject::ms_RTTI);
unsigned g_graphCallbacks = 0;

class SmokeLinkObject final : public NiObject {
public:
    const NiRTTI* GetRTTI() const override { return &kSmokeLinkType; }
    bool RegisterStreamables(NiStream& stream) override
    {
        if (!NiObject::RegisterStreamables(stream))
            return false;
        if (child.m_pObject)
            child->RegisterStreamables(stream);
        return true;
    }
    void LoadBinary(NiStream& stream) override { stream.ReadLinkID(); }
    void LinkObject(NiStream& stream) override { child = stream.GetLoadedObject(); }
    void PostLinkObject(NiStream&) override { linked = true; }
    void SaveBinary(NiStream& stream) override { stream.SaveLinkID(child.m_pObject); }
    NiPointer<NiObject> child;
    bool linked = false;
};

NiObject* SmokeLinkFactory() { return new SmokeLinkObject; }

void GraphPostProcess(NiStream& stream, NiObject* root)
{
    if (root->GetRTTI() != &kSmokeLinkType)
        return;
    const auto& node = *static_cast<SmokeLinkObject*>(root);
    if (node.child.m_pObject && node.linked && stream.GetRootObject(0) == root)
        ++g_graphCallbacks;
}

bool RoundTripObjectGraph()
{
    const auto liveBefore = NiRefObject::ms_lObjectCount;
    NiStream__SDMInit();
    CHECK(NiStream::RegisterObjectLoader("SmokeLinkObject", SmokeLinkFactory) == 0);
    CHECK(NiStream::RegisterObjectLoader("NiStringExtraData", NiStringExtraData_CreateObject) == 0);
    NiStream::RegisterPostProcess(GraphPostProcess);
    {
        NiPointer<SmokeLinkObject> root(new SmokeLinkObject);
        auto* name = new NiStringExtraData;
        name->SetName(NiFixedString("XTestName"));
        FnvNif::AssignFixedString(name->m_kString, NiFixedString("XTestValue"));
        root->child = name;
        NiStream output;
        output.InsertObject(root.m_pObject);
        output.InsertObject(root.m_pObject);
        output.InsertObject(nullptr);
        for (const bool littleEndian : {true, false}) {
            output.m_bSaveLittleEndian = littleEndian;
            char* buffer = nullptr;
            int size = 0;
            CHECK(output.Save(buffer, size));
            std::unique_ptr<char, decltype(&FnvMemory::Free)> memory(buffer, FnvMemory::Free);
            CHECK(buffer && size > 0);

            NiStream restored;
            CHECK(restored.Load(buffer, size));
            CHECK(restored.m_bSourceIsLittleEndian == littleEndian);
            CHECK(restored.GetObjectCount() == 3 && restored.GetRootObject(0) == restored.GetRootObject(1));
            CHECK(!restored.GetRootObject(2) && !restored.GetRootObject(3));
            const auto* loadedRoot = static_cast<SmokeLinkObject*>(restored.GetRootObject(0));
            CHECK(loadedRoot && loadedRoot->linked && loadedRoot->child.m_pObject);
            const auto* text = static_cast<NiStringExtraData*>(loadedRoot->child.m_pObject);
            CHECK(std::strcmp(text->m_kName.m_kHandle, "XTestName") == 0);
            CHECK(std::strcmp(text->m_kString.m_kHandle, "XTestValue") == 0);
            CHECK(restored.m_kObjects.m_uiSize == 0 && restored.m_pkIstr == nullptr);
            CHECK(!restored.Load(buffer, size - 1));
            CHECK(restored.GetObjectCount() == 0 && restored.m_pkIstr == nullptr);
        }
        CHECK(g_graphCallbacks == 4);
    }
    CHECK(NiRefObject::ms_lObjectCount == liveBefore);
    NiStream__SDMShutdown();
    NiGlobalStringTable__SDMShutdown();
    std::puts("Native NiStream: little- and big-endian graphs saved, loaded, linked and released.");
    return true;
}

Bytes ObjectFixture(const Bytes& payload, unsigned declared, const char* type, bool optional = false)
{
    const std::string header = "Gamebryo File Format, Version 20.2.0.7\n";
    Bytes bytes(header.begin(), header.end());
    Put32(bytes, 0x14020007);
    bytes.push_back(1);  // little endian
    Put32(bytes, 11);    // user version
    Put32(bytes, 1);     // block count
    Put32(bytes, 34);    // Bethesda version
    bytes.insert(bytes.end(), {0, 0, 0, 1, 0}); // metadata lengths, type count
    PutName(bytes, type);
    bytes.insert(bytes.end(), {0, static_cast<unsigned char>(optional ? 0x80 : 0)});
    Put32(bytes, declared);
    Put32(bytes, 0); // fixed-string count
    Put32(bytes, 0); // fixed-string max length
    Put32(bytes, 0); // group count
    bytes.insert(bytes.end(), payload.begin(), payload.end());
    Put32(bytes, 1); // root count
    Put32(bytes, 0); // root link, which can be null when the type is optional
    return bytes;
}

Bytes NamedNodeFixture()
{
    const std::string header = "Gamebryo File Format, Version 20.2.0.7\n";
    Bytes data(header.begin(), header.end());
    Put32(data, 0x14020007);
    data.push_back(1);
    Put32(data, 11);
    Put32(data, 3);
    Put32(data, 34);
    data.insert(data.end(), {0,0,0, 2,0});
    PutName(data, "BSReference");
    PutName(data, "BSNodeReferences");
    data.insert(data.end(), {0,0, 0,0, 1,0});
    Put32(data, 10);
    Put32(data, 9);
    Put32(data, 12);
    Put32(data, 0);
    Put32(data, 0);
    Put32(data, 0);
    PutName(data, "Parent");
    PutName(data, "Child");
    Put32(data, 2); // one pair of IDs
    Put32(data, 0);
    Put32(data, 1);
    Put32(data, 1); // root
    Put32(data, 0);
    return data;
}

bool CheckBSReferences()
{
    NiStream__SDMInit();
    NiGlobalStringTable__SDMInit();
    struct Shutdown {
        ~Shutdown() { NiStream__SDMShutdown(); NiGlobalStringTable__SDMShutdown(); }
    } shutdown;
    FnvNif::RegisterBSReferences();
    FnvNif::RegisterBSExtraData();
    const auto live = NiRefObject::ms_lObjectCount;
    {
        BSStream stream;
        CHECK(!stream.m_pObjectNameMap && !stream.m_spNodeReferences.m_pObject);
        auto* parent = NiNode_CreateObject()->IsSceneNode();
        auto* child = NiNode_CreateObject()->IsSceneNode();
        stream.RegisterNamedObject("Parent", parent);
        stream.RegisterNamedObject("Child", child);
        stream.RegisterNamedObject("Parent", child);
        CHECK(stream.FindNamedObject("Parent") == parent && !stream.FindNamedObject("Missing"));
        auto nodes = NamedNodeFixture();
        for (unsigned run = 0; run < 2; ++run) {
            CHECK(stream.Load(reinterpret_cast<char*>(nodes.data()), static_cast<int>(nodes.size())));
            CHECK(stream.GetRootObject(0) == parent && parent->GetNumChildren() == 1);
            CHECK(child->m_pkParent == parent && parent->GetChildAt(0) == child);
        }
        stream.DestroyObject();
        stream.DestroyObject();
        CHECK(!stream.FindNamedObject("Parent"));
        CHECK(parent->GetRefCount() == 1 && child->GetRefCount() == 1);
        Bytes missing;
        PutName(missing, "Missing");
        auto unresolved = ObjectFixture(missing, static_cast<unsigned>(missing.size()), "BSReference");
        CHECK(stream.Load(reinterpret_cast<char*>(unresolved.data()), static_cast<int>(unresolved.size())));
        CHECK(stream.GetRootObject(0) && !std::strcmp(stream.GetRootObject(0)->GetRTTI()->m_pcName, "BSReference"));
        NifTestOutput output;
        stream.m_pkOstr = &output;
        stream.GetRootObject(0)->SaveBinary(stream);
        stream.m_pkOstr = nullptr;
        CHECK(output.bytes == missing);
        const auto rejects = [&stream](const char* type, const Bytes& payload) {
            auto data = ObjectFixture(payload, static_cast<unsigned>(payload.size()), type);
            return !stream.Load(reinterpret_cast<char*>(data.data()), static_cast<int>(data.size())) &&
                !stream.GetObjectCount() && stream.m_uiLastError != 0;
        };
        CHECK(rejects("BSReference", {3,0,0,0,'A',0,'B'}));
        CHECK(rejects("BSReference", {64,0,0,0,'X'}));
        CHECK(rejects("BSNodeReferences", {1,0,0,0, 0xff,0xff,0xff,0xff}));
        CHECK(rejects("BSBound", {255,255,255,255, 0,0,0,0}));
        CHECK(rejects("BSWArray", {255,255,255,255, 255,255,255,255}));
        CHECK(rejects("BSFurnitureMarker", {255,255,255,255, 1,0,0,0}));
        CHECK(rejects("BSDecalPlacementVectorExtraData", {255,255,255,255, 0,0,0,0, 9,0}));
    }
    CHECK(NiRefObject::ms_lObjectCount == live);
    std::puts("BSStream: named references, child links, reload, cleanup and malformed blocks passed.");
    return true;
}

Bytes BoundaryFixture(unsigned available, unsigned declared, bool optional)
{
    return ObjectFixture(Bytes(available, 0xff), declared, optional ? "UnportedOptionalType" : "SmokeLinkObject", optional);
}

bool CheckBlockBoundaries()
{
    NiStream__SDMInit();
    CHECK(NiStream::RegisterObjectLoader("SmokeLinkObject", SmokeLinkFactory) == 0);
    const auto live = NiRefObject::ms_lObjectCount;
    NiStream stream;
    auto overread = BoundaryFixture(2, 2, false);
    CHECK(!stream.Load(reinterpret_cast<char*>(overread.data()), static_cast<int>(overread.size())));
    CHECK(std::strstr(stream.m_acLastErrorMessage, "read past its block"));
    CHECK(stream.GetObjectCount() == 0 && NiRefObject::ms_lObjectCount == live);
    auto underread = BoundaryFixture(5, 5, false);
    CHECK(!stream.Load(reinterpret_cast<char*>(underread.data()), static_cast<int>(underread.size())));
    CHECK(std::strstr(stream.m_acLastErrorMessage, "block size mismatch"));
    CHECK(stream.GetObjectCount() == 0 && NiRefObject::ms_lObjectCount == live);
    auto optional = BoundaryFixture(7, 7, true);
    CHECK(stream.Load(reinterpret_cast<char*>(optional.data()), static_cast<int>(optional.size())));
    CHECK(stream.GetObjectCount() == 1 && !stream.GetRootObject(0));
    NiStream__SDMShutdown();
    std::puts("Native NiStream: bounded payload reads, underreads, and optional block skipping passed.");
    return true;
}

bool RoundTripSceneNodes()
{
    const auto liveBefore = NiRefObject::ms_lObjectCount;
    NiStream__SDMInit();
    CHECK(NiStream::RegisterObjectLoader("BSFadeNode", &BSFadeNode::CreateObject) == 0);
    CHECK(NiStream::RegisterObjectLoader("NiNode", &NiNode_CreateObject) == 0);
    CHECK(NiStream::RegisterObjectLoader("BSXFlags", &BSXFlags_CreateObject) == 0);
    {
        NiPointer<NiObject> root(FnvNif::FindFactory("BSFadeNode")());
        auto* fade = root->IsFadeNode();
        CHECK(fade && root->IsSceneNode() == fade && fade->GetRTTI()->m_pkBaseRTTI == &NiNode::ms_kRTTI);
        auto* child = NiNode_CreateObject()->IsSceneNode();
        fade->SetName(NiFixedString("SceneRoot"));
        child->SetName(NiFixedString("SceneChild"));
        fade->m_kLocal.m_Translate.x = 10;
        fade->m_kLocal.m_Rotate.m_pEntry[0][0] = fade->m_kLocal.m_Rotate.m_pEntry[1][1] = 0;
        fade->m_kLocal.m_Rotate.m_pEntry[0][1] = -1;
        fade->m_kLocal.m_Rotate.m_pEntry[1][0] = 1;
        child->m_kLocal.m_Translate.x = 4;
        fade->m_kLocal.m_fScale = 2;
        fade->AddObjectAt(1, child);
        CHECK(fade->AddExtraData(static_cast<NiExtraData*>(BSXFlags_CreateObject())));

        NiStream output;
        output.InsertObject(fade);
        char* raw = nullptr;
        int length = 0;
        CHECK(output.Save(raw, length));
        std::unique_ptr<char, decltype(&FnvMemory::Free)> buffer(raw, FnvMemory::Free);
        NiStream loaded;
        CHECK(loaded.Load(raw, length));
        auto* rootLoaded = loaded.GetRootObject(0);
        CHECK(rootLoaded && rootLoaded->IsFadeNode());
        auto* fadeLoaded = rootLoaded->IsFadeNode();
        CHECK(fadeLoaded->GetNumChildren() == 2 && !fadeLoaded->GetChildAt(0));
        auto* childLoaded = fadeLoaded->GetObjectByName(NiFixedString("SceneChild"));
        CHECK(childLoaded && childLoaded == fadeLoaded->GetChildAt(1) && childLoaded->m_pkParent == fadeLoaded);
        CHECK(fadeLoaded->m_usExtraDataSize == 1 && std::strcmp(fadeLoaded->m_ppkExtra[0]->m_kName.m_kHandle, "BSX") == 0);
        NiUpdateData update;
        fadeLoaded->UpdateWorldData(update);
        childLoaded->UpdateWorldData(update);
        CHECK(childLoaded->m_kWorld.m_Translate.x == 10 && childLoaded->m_kWorld.m_Translate.y == 8);
        CHECK(childLoaded->m_kWorld.m_Rotate.m_pEntry[0][1] == -1 && childLoaded->m_kWorld.m_fScale == 2);
        childLoaded->m_uFlags |= 0x200; // Inherit the parent's transform directly.
        childLoaded->UpdateWorldData(update);
        CHECK(childLoaded->m_kWorld.m_Translate.x == 10 && childLoaded->m_kWorld.m_Translate.y == 0);
    }
    CHECK(NiRefObject::ms_lObjectCount == liveBefore);
    NiStream__SDMShutdown();
    NiGlobalStringTable__SDMShutdown();
    std::puts("Native NiNode/BSFadeNode: factory, children, metadata, lifetime and transforms passed.");
    return true;
}

bool RoundTripFloatData()
{
    const auto live = NiRefObject::ms_lObjectCount;
    NiStream__SDMInit();
    struct Shutdown { ~Shutdown() { NiStream__SDMShutdown(); } } shutdown;
    CHECK(NiStream::RegisterObjectLoader("NiFloatData", &NiFloatData::CreateObject) == 0);
    auto fixture = [](const Bytes& block) {
        return ObjectFixture(block, static_cast<unsigned>(block.size()), "NiFloatData");
    };
    for (unsigned mode : {0u, 1u, 2u, 3u, 5u}) {
        Bytes payload;
        Put32(payload, mode ? 2 : 0);
        if (mode) {
            Put32(payload, mode);
            const unsigned extra = mode == 3 ? 3 : mode == 2 ? 2 : 0;
            for (unsigned i : {0u, 1u}) {
                Put32(payload, i ? 0x3f800000u : 0);
                Put32(payload, i ? 0x40200000u : 0xc0000000u);
                for (unsigned j = 0; j < extra; ++j)
                    Put32(payload, 0x3e000000u);
            }
        }
        auto bytes = fixture(payload);
        NiStream input;
        CHECK(input.Load(reinterpret_cast<char*>(bytes.data()), static_cast<int>(bytes.size())));
        auto* data = dynamic_cast<NiFloatData*>(input.GetRootObject(0));
        CHECK(data && data->m_uiNumKeys == (mode ? 2u : 0u) && static_cast<unsigned>(data->m_eType) == mode);
        CHECK(data->m_ucKeySize == (mode == 3 ? 28 : mode == 2 ? 16 : mode ? 8 : 0));
        CHECK((data->m_pkKeys != nullptr) == (mode != 0));
        NiStream output;
        output.InsertObject(data);
        for (bool little : {true, false}) {
            output.m_bSaveLittleEndian = little;
            char* raw = nullptr;
            int size = 0;
            CHECK(output.Save(raw, size));
            std::unique_ptr<char, decltype(&FnvMemory::Free)> buffer(raw, FnvMemory::Free);
            NiStream saved;
            CHECK(saved.Load(raw, size) && saved.m_bSourceIsLittleEndian == little);
            CHECK(data->IsEqual(saved.GetRootObject(0)));
        }
    }
    for (unsigned mode : {0u, 1u, 4u, 6u, 0xffffffffu}) {
        Bytes payload;
        Put32(payload, 2);
        Put32(payload, mode);
        Put32(payload, 0); // truncated even for a linear key
        auto bytes = fixture(payload);
        NiStream input;
        CHECK(!input.Load(reinterpret_cast<char*>(bytes.data()), static_cast<int>(bytes.size())));
        CHECK(std::strstr(input.m_acLastErrorMessage, mode == 1 ? "Truncated animation" : "Unsupported float"));
        CHECK(input.GetObjectCount() == 0 && !input.m_pkIstr);
    }
    CHECK(NiRefObject::ms_lObjectCount == live);
    std::puts("NiFloatData: empty and four float modes in both byte orders, invalid input and cleanup passed.");
    return true;
}

bool RoundTripPackedCollision()
{
    const auto live = NiRefObject::ms_lObjectCount;
    NiStream__SDMInit();
    struct Shutdown { ~Shutdown() { NiStream__SDMShutdown(); } } shutdown;
    CHECK(NiStream::RegisterObjectLoader("hkPackedNiTriStripsData", &hkPackedNiTriStripsData::CreateObject) == 0);
    const Bytes triangle{
        1,0,0,0,                         // triangle count
        0,0,1,0,2,0,0x23,0x01,          // indices and welding word
        3,0,0,0,0,                       // vertex count, not compressed
        0,0,0,0,0,0,0,0,0,0,0,0,         // 0, 0, 0
        0,0,128,63,0,0,0,0,0,0,0,0,      // 1, 0, 0
        0,0,0,0,0,0,128,63,0,0,0,0,      // 0, 1, 0
        1,0,1,2,3,4,3,0,0,0,5,0,0,0      // one subpart: filter, vertices, material
    };
    auto fixture = [](const Bytes& block) {
        return ObjectFixture(block, static_cast<unsigned>(block.size()), "hkPackedNiTriStripsData");
    };
    auto check = [](NiObject* object) {
        auto* packed = dynamic_cast<hkPackedNiTriStripsData*>(object);
        return packed && packed->TriangleCount() == 1 && packed->VertexCount() == 3 && packed->SubpartCount() == 1 &&
               packed->Triangles()[0].vertices[2] == 2 && packed->Triangles()[0].weld == 0x123 &&
               packed->Vertices()[1].x == 1 && packed->Vertices()[2].y == 1 &&
               packed->Subparts()[0].filter == 0x04030201u && packed->Subparts()[0].vertexCount == 3 &&
               packed->Subparts()[0].material == 5;
    };
    {
        NiStream input;
        auto original = fixture(triangle);
        CHECK(input.Load(reinterpret_cast<char*>(original.data()), static_cast<int>(original.size())));
        CHECK(check(input.GetRootObject(0)));
        NiStream output;
        output.InsertObject(input.GetRootObject(0));
        for (bool little : {true, false}) {
            output.m_bSaveLittleEndian = little;
            char* raw = nullptr;
            int size = 0;
            CHECK(output.Save(raw, size));
            std::unique_ptr<char, decltype(&FnvMemory::Free)> buffer(raw, FnvMemory::Free);
            NiStream saved;
            CHECK(saved.Load(raw, size) && saved.m_bSourceIsLittleEndian == little && check(saved.GetRootObject(0)));
        }
    }
    for (const auto& invalid : {std::pair<size_t, const char*>{0, "exceeds its NIF block"}, {8, "invalid vertex index"},
                                {16, "Compressed packed NIF"}, {59, "subparts exceed the vertex count"}}) {
        auto block = triangle;
        block[invalid.first] = 0xff;
        auto bytes = fixture(block);
        NiStream stream;
        CHECK(!stream.Load(reinterpret_cast<char*>(bytes.data()), static_cast<int>(bytes.size())));
        CHECK(std::strstr(stream.m_acLastErrorMessage, invalid.second));
        CHECK(stream.GetObjectCount() == 0 && stream.m_pkIstr == nullptr);
    }
    CHECK(NiRefObject::ms_lObjectCount == live);
    std::puts("Native packed collision: typed geometry, both byte orders, bounded counts, bad indices, and lifetime passed.");
    return true;
}

struct RetailSceneRoot {
    unsigned index{};
    std::string name;
    unsigned flags{}, controller{}, collision{};
    std::array<float, 13> transform{};
    std::array<unsigned, 4> children{};
};

bool CheckRetailScene(NiFile& file, const FnvNif::Header& header, const FnvNif::TypeTable& table,
                      unsigned bethesdaVersion, RetailSceneRoot& sceneRoot)
{
    NiStream__SDMInit();
    struct Shutdown {
        ~Shutdown() { NiStream__SDMShutdown(); NiGlobalStringTable__SDMShutdown(); }
    } shutdown;
    NiGlobalStringTable__SDMInit();
    FnvNif::RegisterBSExtraData();
    CHECK(NiStream::RegisterObjectLoader("NiStringExtraData", &NiStringExtraData_CreateObject) == 0);
    CHECK(NiStream::RegisterObjectLoader("BSFadeNode", &BSFadeNode::CreateObject) == 0);
    CHECK(NiStream::RegisterObjectLoader("hkPackedNiTriStripsData", &hkPackedNiTriStripsData::CreateObject) == 0);

    NiStream stream;
    stream.m_pkIstr = &file;
    stream.m_uiNifFileVersion = header.version;
    stream.m_BSStreamHeader.uiVersion = bethesdaVersion;
    std::vector<unsigned> sizes;
    FnvNif::Error error;
    CHECK(FnvNif::ReadBlockSizes(file, header.blocks, sizes, error));
    CHECK(stream.LoadFixedStrings());
    CHECK(stream.m_kFixedStrings.m_uiSize > 0);
    unsigned groupCount = 0;
    CHECK(FnvNif::ReadBytes(file, &groupCount, 4, 4) && groupCount == 0);
    const auto fileSize = file.GetFileSize();
    unsigned offset = file.GetPosition();
    unsigned flags = 0;
    unsigned strings = 0;
    unsigned fadeNodes = 0;
    unsigned packedBlocks = 0;
    for (size_t i = 0; i < sizes.size(); ++i) {
        const auto size = sizes[i];
        CHECK(offset <= fileSize && size <= fileSize - offset);
        const char* name = table.names[table.references[i] & 0x7fffU].c_str();
        const bool isFlags = std::strcmp(name, "BSXFlags") == 0;
        const bool isString = std::strcmp(name, "NiStringExtraData") == 0;
        if (std::strcmp(name, "hkPackedNiTriStripsData") == 0) {
            file.Seek(static_cast<int>(offset), SEEK_SET);
            Bytes payload(size);
            CHECK(FnvNif::ReadBytes(file, payload.data(), size, 1));
            NifTestStream input(payload);
            NiStream block;
            block.m_pkIstr = &input;
            NiPointer<NiObject> packedObject(FnvNif::FindFactory(name)());
            auto* packed = dynamic_cast<hkPackedNiTriStripsData*>(packedObject.m_pObject);
            CHECK(packed && packed->GetRTTI()->m_pkBaseRTTI == &NiObject::ms_RTTI);
            packed->LoadBinary(block);
            CHECK(size == 407 && input.GetPosition() == size);
            CHECK(packed->TriangleCount() == 12 && packed->VertexCount() == 24 && packed->SubpartCount() == 1);
            CHECK(packed->Triangles()[0].vertices[2] == 2 && packed->Subparts()[0].vertexCount == 24 &&
                  packed->Subparts()[0].filter == 1 && packed->Subparts()[0].material == 5);
            NifTestOutput output;
            block.m_pkOstr = &output;
            packed->SaveBinary(block);
            CHECK(output.bytes == payload);
            std::fprintf(stderr, "Retail packed collision block %zu: %u bytes, %u triangles, %u vertices, %u subparts; exact round trip.\n",
                         i, size, packed->TriangleCount(), packed->VertexCount(), packed->SubpartCount());
            ++packedBlocks;
        }
        if (std::strcmp(name, "BSFadeNode") == 0) {
            file.Seek(static_cast<int>(offset), SEEK_SET);
            NiPointer<NiObject> object(FnvNif::FindFactory("BSFadeNode")());
            const auto* fade = object->IsFadeNode();
            CHECK(fade);
            object->LoadBinary(stream);
            CHECK(file.GetPosition() == offset + size);
            CHECK(stream.GetLinkID() == 2); // BSX and string extra data.
            CHECK(stream.GetLinkID() == 0); // No local property links.
            CHECK(stream.GetLinkID() == 4);
            CHECK(stream.GetLinkID() == 0); // No old effect links.
            CHECK(stream.m_kLinkIDs.m_uiUsed == 8); // 2 extras, controller, collision, 4 children.
            const auto* ids = stream.m_kLinkIDs.m_pBase;
            sceneRoot.index = static_cast<unsigned>(i);
            sceneRoot.name = fade->m_kName.m_kHandle ? fade->m_kName.m_kHandle : "";
            sceneRoot.flags = fade->m_uFlags;
            sceneRoot.controller = ids[2];
            sceneRoot.collision = ids[3];
            std::copy_n(ids + 4, sceneRoot.children.size(), sceneRoot.children.begin());
            auto value = sceneRoot.transform.begin();
            *value++ = fade->m_kLocal.m_Translate.x;
            *value++ = fade->m_kLocal.m_Translate.y;
            *value++ = fade->m_kLocal.m_Translate.z;
            for (const auto& row : fade->m_kLocal.m_Rotate.m_pEntry)
                value = std::copy_n(row, 3, value);
            *value = fade->m_kLocal.m_fScale;
            std::fprintf(stderr, "Retail BSFadeNode block %zu: %u bytes, four child slots, links",
                         i, size);
            for (unsigned link = 0; link < stream.m_kLinkIDs.m_uiUsed; ++link)
                std::fprintf(stderr, " %u", stream.m_kLinkIDs.m_pBase[link]);
            std::fputc('\n', stderr);
            stream.ResetStreamState();
            ++fadeNodes;
        }
        if (isFlags || isString) {
            CHECK(size == 8);
            file.Seek(static_cast<int>(offset), SEEK_SET);
            Bytes bytes(size);
            CHECK(FnvNif::ReadBytes(file, bytes.data(), size, 1));
            file.Seek(static_cast<int>(offset), SEEK_SET);
            CHECK(CheckExtraData(stream, file, name, bytes));
            CHECK(file.GetPosition() == offset + size);
            isFlags ? ++flags : ++strings;
        }
        offset += size;
    }
    CHECK(flags && strings && fadeNodes == 1 && packedBlocks == 1);
    file.Seek(static_cast<int>(offset), SEEK_SET);
    unsigned rootCount = 0, rootIndex = 0;
    CHECK(FnvNif::ReadBytes(file, &rootCount, 4, 4) && rootCount == 1);
    CHECK(FnvNif::ReadBytes(file, &rootIndex, 4, 4) && rootIndex == sceneRoot.index);
    // This stock mesh still needs scene, shader, geometry and collision
    // factories. Exercise the real archive-to-NiStream path: it must fail
    // on the first missing required class without returning partial roots.
    file.Seek(0, SEEK_SET);
    NiStream whole;
    CHECK(!whole.Load(&file));
    CHECK(whole.m_uiLastError == 5 && std::strstr(whole.m_acLastErrorMessage, "bhkPackedNiTriStripsShape"));
    CHECK(whole.GetObjectCount() == 0 && whole.m_pkIstr == nullptr);
    std::fprintf(stderr, "Full stock mesh load stopped cleanly: %s\n", whole.m_acLastErrorMessage);
    std::fprintf(stderr, "Decoded and byte-round-tripped %u BSXFlags and %u NiStringExtraData stock block(s).\n",
                 flags, strings);
    return true;
}

bool WriteArchive(const char* path, const Bytes& plain, bool compressEntry, bool defaultCompression,
                  bool embedded, bool corrupt = false, bool invalidIndex = false)
{
    const std::string folder = "menus";
    const std::string entry = "probe.txt";
    const std::string fullName = folder + "\\" + entry;
    Bytes payload;
    if (embedded)
    {
        payload.push_back(static_cast<unsigned char>(fullName.size()));
        payload.insert(payload.end(), fullName.begin(), fullName.end());
    }
    if (compressEntry)
    {
        Put32(payload, static_cast<unsigned>(plain.size()));
        Bytes packed(plain.size() * 2 + 100);
        unsigned long packedBytes = static_cast<unsigned long>(packed.size());
        if (compress2(packed.data(), &packedBytes, plain.data(), static_cast<unsigned>(plain.size()), 1) != Z_OK)
            return false;
        if (corrupt)
            packed[packedBytes - 1] ^= 1;
        payload.insert(payload.end(), packed.data(), packed.data() + packedBytes);
    }
    else
        payload.insert(payload.end(), plain.begin(), plain.end());

    const auto directoryWidth = static_cast<unsigned>(folder.size() + 1);
    const auto entryWidth = static_cast<unsigned>(entry.size() + 1);
    const auto payloadOffset = 36u + 16u + 1u + directoryWidth + 16u + entryWidth;
    const unsigned header[] = {0x415342, 104, 36, 3u | (defaultCompression ? 4u : 0u) | (embedded ? 0x100u : 0u),
                               1u, 1u, directoryWidth, entryWidth, 4u};
    const auto dhash = FnvStartup::BsaHashName(folder);
    const auto ehash = FnvStartup::BsaHashName("probe", ".txt");
    const BsaRecord directory{static_cast<unsigned>(dhash), static_cast<unsigned>(dhash >> 32), 1,
                              36u + 16u + entryWidth};
    const BsaRecord file{static_cast<unsigned>(ehash), static_cast<unsigned>(ehash >> 32),
                         static_cast<unsigned>(payload.size()) | (compressEntry != defaultCompression ? 0x40000000u : 0u),
                         invalidIndex ? payloadOffset - 1 : payloadOffset};
    std::ofstream output(path, std::ios::binary);
    output.write(reinterpret_cast<const char*>(header), sizeof(header));
    output.write(reinterpret_cast<const char*>(&directory), sizeof(directory));
    output.put(static_cast<char>(directoryWidth)).write(folder.c_str(), directoryWidth);
    output.write(reinterpret_cast<const char*>(&file), sizeof(file)).write(entry.c_str(), entryWidth);
    output.write(reinterpret_cast<const char*>(payload.data()), static_cast<std::streamsize>(payload.size()));
    return output.good();
}

unsigned long long Fingerprint(const Bytes& bytes)
{
    unsigned long long value = 14695981039346656037ull;
    for (const auto b : bytes)
        value = (value ^ b) * 1099511628211ull;
    return value;
}

bool ReadWhole(NiBinaryStream& stream, unsigned size, Bytes& bytes)
{
    bytes.resize(size);
    unsigned at = 0;
    while (at < size)
    {
        const auto wanted = (std::min)(size - at, 3071u);
        const auto read = stream.Read(bytes.data() + at, wanted);
        if (read != wanted || !stream)
            return false;
        at += read;
    }
    return stream.GetPosition() == size && stream.Read(bytes.data(), 1) == 0;
}

bool VerifySeek(NiFile& file, const Bytes& expected)
{
    std::array<unsigned char, 13> slice{};
    file.Seek(13, SEEK_END);
    CHECK(file.GetPosition() == expected.size() - slice.size());
    CHECK(file.Read(slice.data(), static_cast<unsigned>(slice.size())) == slice.size());
    CHECK(std::memcmp(slice.data(), expected.data() + expected.size() - slice.size(), slice.size()) == 0);
    file.Seek(17, SEEK_SET);
    CHECK(file.GetPosition() == 17);
    file.Seek(-12);
    CHECK(file.GetPosition() == 5);
    CHECK(file.Read(slice.data(), static_cast<unsigned>(slice.size())) == slice.size());
    CHECK(std::memcmp(slice.data(), expected.data() + 5, slice.size()) == 0);
    file.Seek(40, SEEK_CUR);
    CHECK(file.GetPosition() == 58);
    CHECK(file.Read(slice.data(), static_cast<unsigned>(slice.size())) == slice.size());
    CHECK(std::memcmp(slice.data(), expected.data() + 58, slice.size()) == 0);
    return true;
}

bool Synthetic()
{
    CHECK(_mkdir("game") == 0 && _mkdir("game/Data") == 0 && _mkdir("game/Data/menus") == 0);
    const auto initialCount = NiRefObject::ms_lObjectCount;
    Bytes expected(270934);
    unsigned noise = 0x6b921e09;
    for (auto& x : expected)
    {
        noise = noise * 1664525u + 1013904223u;
        x = static_cast<unsigned char>(noise >> 24);
    }
    CHECK(FnvStartup::InitializeFileFinder("game", 0, false));
    FnvStartup::RegisterSearchPath("Data");
    ArchiveManager_Init(true, "", "", 0x200000);
    ArchiveManager_SetCheckRuntimeCollisions(true);
    SetRetainStringAndOffsetTables(1, 1, 1);
    for (unsigned mode = 0; mode < 8; ++mode)
    {
        const bool compressed = (mode & 1) != 0;
        CHECK(WriteArchive("game/Data/fixture.bsa", expected, compressed, (mode & 2) != 0, (mode & 4) != 0));
        CHECK(FnvStartup::MountArchiveFile("fixture.bsa"));
        CHECK(FnvStartup::MountArchiveFile("fixture.bsa"));
        std::unique_ptr<NiFile> file(NiFile::GetFile("Data/Menus/Probe.TXT", NiFile::READ_ONLY, 203));
        std::unique_ptr<NiFile> second(NiFile::GetFile("menus\\probe.txt", NiFile::READ_ONLY, 8192));
        CHECK(file && second && *file && *second);
        CHECK(NiRefObject::ms_lObjectCount == initialCount + 1);
        CHECK(dynamic_cast<ArchiveFile*>(file.get()) != nullptr);
        CHECK((dynamic_cast<CompressedArchiveFile*>(file.get()) != nullptr) == compressed);
        CHECK(file->GetFileSize() == expected.size());
        CHECK(VerifySeek(*file, expected) && second->GetPosition() == 0);
        ClearArchiveTables();
        CHECK(NiRefObject::ms_lObjectCount == initialCount + 1);
        CHECK(!std::unique_ptr<BSFile>(FnvStartup::OpenGameFile("menus\\probe.txt", 0, 0)));
        Bytes got;
        CHECK(ReadWhole(*second, second->GetFileSize(), got) && got == expected);
        file.reset();
        second.reset();
        CHECK(NiRefObject::ms_lObjectCount == initialCount);
    }
    CHECK(WriteArchive("game/Data/badindex.bsa", expected, true, false, true, false, true));
    CHECK(!FnvStartup::MountArchiveFile("badindex.bsa"));
    CHECK(NiRefObject::ms_lObjectCount == initialCount);
    CHECK(WriteArchive("game/Data/baddata.bsa", expected, true, false, true, true));
    CHECK(FnvStartup::MountArchiveFile("baddata.bsa"));
    {
        std::unique_ptr<BSFile> bad(FnvStartup::OpenGameFile("menus/probe.txt", 0, 8192));
        CHECK(bad != nullptr && !bad->WriteRawData("x", 1));
        Bytes got;
        CHECK(!ReadWhole(*bad, bad->GetSize(), got) && !bad->IsGood());
    }
    ClearArchiveTables();
    CHECK(NiRefObject::ms_lObjectCount == initialCount);

    std::ofstream("game/Data/menus/loose.txt", std::ios::binary) << "01234567";
    std::unique_ptr<BSFile> loose(FnvStartup::OpenGameFile("menus/loose.txt", 0, 17));
    CHECK(loose != nullptr && !dynamic_cast<ArchiveFile*>(loose.get()));
    auto& binary = *static_cast<NiBinaryStream*>(loose.get());
    binary.SetEndianSwap(true);
    char swapped[8];
    unsigned sizes[] = {2, 2, 4};
    CHECK(binary.BinaryRead(swapped, 8, sizes, 3) == 8 && std::memcmp(swapped, "10327654", 8) == 0);
    // Verify that the game's stream callbacks can write and reopen an
    // entirely disposable file, not just read mounted archives.
    {
        std::unique_ptr<NiFile> created(NiFile::GetFile("written.bin", NiFile::WRITE_ONLY, 3072));
        CHECK(created && created->WriteFromBuffer("abcd", 4) == 4 && created->Flush());
    }
    {
        std::unique_ptr<NiFile> append(NiFile::GetFile("written.bin", NiFile::APPEND_ONLY, 32));
        CHECK(append && append->WriteFromBuffer("ef", 2) == 2 && append->Flush());
    }
    std::unique_ptr<NiFile> written(NiFile::GetFile("written.bin", NiFile::READ_ONLY, 32));
    CHECK(written && written->Read(swapped, 6) == 6 && std::memcmp(swapped, "abcdef", 6) == 0);
    std::puts("Native file streams: archive compression overrides, embedded names, seek, lifetime, corruption, and loose files passed.");
    return true;
}

bool Retail(const char* root, const char* archive, const char* path, bool typesOnly = false)
{
    CHECK(FnvStartup::InitializeFileFinder(root, 0, false));
    FnvStartup::RegisterSearchPath("Data");
    ArchiveManager_Init(true, "", "", 0x200000);
    ArchiveManager_SetCheckRuntimeCollisions(true);
    SetRetainStringAndOffsetTables(1, 1, 1);
    CHECK(FnvStartup::MountArchiveFile(archive));
    std::unique_ptr<NiFile> file(NiFile::GetFile(path, NiFile::READ_ONLY, 4096));
    CHECK(file != nullptr);
    CHECK(dynamic_cast<ArchiveFile*>(file.get()) != nullptr);
    if (typesOnly) {
        FnvNif::Header header;
        BSStreamHeader bethesda;
        FnvNif::Error error;
        FnvNif::TypeTable table;
        if (!FnvNif::ReadHeader(*file, true, header, bethesda, error) ||
            !FnvNif::ReadTypeTable(*file, header.blocks, header.version, table, error)) {
            std::fprintf(stderr, "%s\n", error.message.c_str());
            return false;
        }
        CHECK(header.version == 0x14020007 && header.userVersion == 11);
        CHECK(bethesda.uiVersion == 34 && header.blocks == 27 && table.names.size() == 16);
        RetailSceneRoot sceneRoot;
        CHECK(CheckRetailScene(*file, header, table, bethesda.uiVersion, sceneRoot));
        std::printf("%u\t%u\t%zu", bethesda.uiVersion, header.blocks, table.names.size());
        for (const auto& name : table.names)
            std::printf("\t%s", name.c_str());
        for (const auto index : table.references)
            std::printf("\t%u", static_cast<unsigned>(index));
        std::puts("");
        std::printf("BSFadeNode\t%u\t%s\t%u\t%u\t%u", sceneRoot.index, sceneRoot.name.c_str(), sceneRoot.flags,
                    sceneRoot.controller, sceneRoot.collision);
        for (float value : sceneRoot.transform)
            std::printf("\t%.9g", static_cast<double>(value));
        for (unsigned child : sceneRoot.children)
            std::printf("\t%u", child);
        std::puts("");
        ClearArchiveTables();
        return true;
    }
    Bytes got;
    CHECK(ReadWhole(*file, file->GetFileSize(), got));
    CHECK(VerifySeek(*file, got));
    std::printf("%s\t%s\t%zu\t%016llx\t%s\n", archive, path, got.size(), Fingerprint(got),
                dynamic_cast<CompressedArchiveFile*>(file.get()) ? "compressed" : "stored");
    ClearArchiveTables();
    return true;
}

bool MountRetailStartup(const char* root)
{
    const auto initialCount = NiRefObject::ms_lObjectCount;
    CHECK(FnvStartup::InitializeFileFinder(root, 0, false));
    FnvStartup::RegisterSearchPath("Data");
    ArchiveManager_Init(true, "", "Fallout - Textures.bsa, Fallout - Textures2.bsa, Fallout - Meshes.bsa,"
                       " Fallout - Voices1.bsa, Fallout - Sound.bsa, Fallout - Misc.bsa", 0x200000);
    ArchiveManager_SetCheckRuntimeCollisions(false);
    SetRetainStringAndOffsetTables(1, 1, 1);
    CHECK(ArchiveManager_OpenMasterArchives(nullptr));
    CHECK(NiRefObject::ms_lObjectCount == initialCount + 6);
    FnvStartup::MountUpdateArchive();
    CHECK(fnv_00af5320::FindArchiveByName("Update.bsa") != nullptr);
    constexpr const char* plugins[] = {"DeadMoney", "HonestHearts", "OldWorldBlues", "LonesomeRoad",
                                       "GunRunnersArsenal", "ClassicPack", "MercenaryPack", "CaravanPack", "TribalPack"};
    for (unsigned i = 0; i != sizeof(plugins) / sizeof(*plugins); ++i)
    {
        const std::string stem(plugins[i]);
        FnvStartup::MountPluginArchives((stem + ".esm").c_str(), true);
        CHECK(fnv_00af5320::FindArchiveByName((stem + " - Main.bsa").c_str()) != nullptr);
        if (i < 5)
            CHECK(fnv_00af5320::FindArchiveByName((stem + " - Sounds.bsa").c_str()) != nullptr);
    }
    CHECK(NiRefObject::ms_lObjectCount == initialCount + 21);
    const char* path = "meshes\\architecture\\mccarran\\mcmarranwallsdes\\walllong.nif";
    std::unique_ptr<BSFile> mesh(FnvStartup::OpenGameFile(path, NiFile::READ_ONLY, 4096));
    CHECK(mesh && mesh->GetFileSize() == 431237);
    auto* archiveFile = dynamic_cast<ArchiveFile*>(mesh.get());
    CHECK(archiveFile && archiveFile->GetArchive() == fnv_00af5320::FindArchiveByName("Update.bsa"));
    ClearArchiveTables();
    CHECK(NiRefObject::ms_lObjectCount == initialCount + 1);
    Bytes got;
    CHECK(ReadWhole(*mesh, mesh->GetSize(), got));
    mesh.reset();
    CHECK(NiRefObject::ms_lObjectCount == initialCount);
    std::puts("Mounted 21 retail archives in one process; Update.bsa supplied the mesh and remained readable after unmount.");
    return true;
}
}

int main(int argc, char** argv)
{
    static_assert(sizeof(FnvNif::Factory) == sizeof(void*) && sizeof(unsigned) == 4,
                  "native factory pointer and 32-bit NIF indices required");
    if (!FnvSdm::Start())
        return 3;
    struct Shutdown {
        ~Shutdown() { fnv_00aa2170::NiStaticDataManager_Shutdown(); }
    } shutdown;
    if (argc == 1)
        return Synthetic() && NifRegistry() && SyntheticExtraData() && RoundTripObjectGraph() &&
            CheckBlockBoundaries() && CheckBSReferences() && CheckAnimationTracks() &&
            RoundTripFloatData() && RoundTripSceneNodes() && RoundTripPackedCollision() ? 0 : 1;
    if (argc == 3 && std::strcmp(argv[1], "--mount-startup") == 0)
        return MountRetailStartup(argv[2]) ? 0 : 2;
    if (argc == 5 && std::strcmp(argv[1], "--nif-types") == 0)
        return Retail(argv[2], argv[3], argv[4], true) ? 0 : 2;
    return argc == 4 && Retail(argv[1], argv[2], argv[3]) ? 0 : 2;
}
