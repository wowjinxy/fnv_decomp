#include <cassert>
#include <cstdlib>
#include <initializer_list>
#include <xmmintrin.h>
#include "hkStringPtr.h"
#include <climits>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
#include "fnv_win32_hk_text.h"
#include "fnv_win32_hk_format.h"
#include "hkErrStream.h"
#include "fnv_win32_hk_pack.h"
#include "fnv_win32_hk_dup.h"
#include "fnv_native_havok_memory.h"
#include "hkMemoryRouter.h"
#include "hkArray.h"
#include "hkResourceBase.h"
#include <hkClass.h>
#include <new>
#include "hk_text_methods.inl"
#include <intrin.h>
#include <fnv_native_havok_services.h>
#include <hkError.h>
#include <cmath>
#include <fnv_win32_hk_hull_view.h>
#include <hkVector4.h>
#include <hkgpMesh_IConvexOverlap.h>

// Record the request instead of entering a debugger in the test process.
static int breaks;
#define __debugbreak() (++breaks)
#include <fnv_win32_hk_error.inl>
#include "hk_mass.inl"
#undef __debugbreak

static int format(char* buf, int n, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int result = hkString_vsnprintf(buf, n, fmt, args);
    va_end(args);
    return result;
}

// Test-only writer: the PC dispatches at +10h, with no prefix or trailing NUL.
static int calls;
static const char* expected;
static void* receiver;
static int __fastcall capture(void* self, void*, const void* buf, int count) {
    assert(self == receiver);
    assert(count == static_cast<int>(std::strlen(expected)));
    assert(!std::memcmp(buf, expected, count));
    ++calls;
    return count;
}

namespace HullTest {
static int reports;
struct TestError {
    int message(int kind, int id, const char* text, const char* file, int line) {
        assert(kind == 3);
        assert(!std::strcmp(file, ".\\GeometryProcessing\\ConvexHull\\hkgpConvexHull.cpp"));
        assert(id == (reports ? 0x79f9d887 : 0x79f9d886));
        assert(line == (reports ? 334 : 328));
        assert(!std::strcmp(text, reports ? "No mass properties available (0)" :
                                           "No index available (4294967295)"));
        ++reports;
        return 0;
    }
};
static TestError sink;
static TestError* DAT_01268360 = &sink;
#include "hk_report.inl"
}

#include "hk_attribute_test.inl"

namespace MatrixTest {
void check() {
    alignas(16) char text[512] = {};
    alignas(2) static const char borrowed[] = "name%";
    hkErrStream stream(text, sizeof(text));
    hkStringPtr name;
    assert(&stream.WriteName(name) == &stream);
    name.m_stringAndFlag = borrowed;
    assert(&stream.WriteName(name) == &stream);
    assert(!std::strcmp(text, "(null)name%") && name.m_stringAndFlag == borrowed);
}
}

#include <hkaSkeleton.h>
namespace BindingTest {
struct Receiver {
    int count = 0;
    int expectedLine;
    unsigned expectedId;
    const char* text;
    void message(int type, unsigned id, const char* msg, const char* file, int line) {
        assert(type == 1 && id == expectedId && line == expectedLine);
        assert(!std::strcmp(file, ".\\Rig\\hkaSkeletonUtils.cpp") && !std::strcmp(text, msg));
        ++count;
    }
};
static Receiver receiver;
static Receiver* DAT_01268360 = &receiver;
#include "hk_binding.inl"
static int __cdecl compare(unsigned a, unsigned b) {
    assert(!(a & 1) && !(b & 1));
    return std::strcmp(reinterpret_cast<const char*>(a), reinterpret_cast<const char*>(b));
}
void check() {
    alignas(hkaSkeleton) unsigned char skeletonBytes[sizeof(hkaSkeleton)]{};
    alignas(hkaBone) unsigned char bones[sizeof(hkaBone) * 3]{};
    auto* skeleton = reinterpret_cast<hkaSkeleton*>(skeletonBytes);
    auto* data = reinterpret_cast<hkaBone*>(bones);
    skeleton->m_bones.m_data = data;
    skeleton->m_bones.m_iElementCount = 3;
    alignas(2) static const char arm[] = "Arm";
    alignas(2) static const char leg[] = "Leg";
    alignas(2) static const char missing[] = "Missing%s";
    data[0].m_name.m_stringAndFlag = arm + 1;
    data[2].m_name.m_stringAndFlag = arm;
    unsigned names[8]{};
    names[0] = reinterpret_cast<unsigned>(arm) | 1;
    names[4] = reinterpret_cast<unsigned>(missing) | 1;
    short indices[] = {-1, -1};
    Src src{};
    src.arr = names;
    src.n = 2;
    Dst dst{};
    dst.out = indices;
    auto warn = [&](int line, unsigned id, const char* text) {
        receiver = {0, line, id, text};
        assert(hkaSkeletonUtils_bindByName(skeleton, &src, compare, &dst) == 1);
        assert(receiver.count == 1);
    };
    warn(439, 0x654e3435, "Binding is not initiialized");
    dst.cnt = 2;
    warn(446, 0x654e3437, "No track names present in animation");
    src.f20 = 2;
    warn(456, 0x654e3437, "No bone name for bone 1");
    data[1].m_name.m_stringAndFlag = leg;
    warn(478, 0x654e3438, "No match for track Missing%s");
    assert(indices[0] == 2 && indices[1] == -1);
    names[4] = reinterpret_cast<unsigned>(leg);
    assert(!hkaSkeletonUtils_bindByName(skeleton, &src, compare, &dst));
    assert(indices[0] == 2 && indices[1] == 1 && receiver.count == 1);
}
}

namespace QueueTest {
struct Receiver {
    int count = 0;
    void message(int level, unsigned code, const char* message, const char* path, int line) {
        assert(level == 1 && code == 0xf0323454 && line == 1015);
        assert(!std::strcmp(path, ".\\World\\Simulation\\Multithreaded\\hkpMultithreadedSimulation.cpp"));
        assert(!std::strcmp(message, "Toi event queue full, consider using HK_COLLIDABLE_QUALITY_DEBRIS"
                                     " for some objects or increase hkpWorldCinfo::m_sizeOfToiEventQueue"));
        ++count;
    }
};
static Receiver receiver;
static Receiver* DAT_01268360 = &receiver;
static int traces;
static void WriteTrace(const char* name) {
    assert(!std::strcmp(name, traces == 0 ? "TtAgentJob.addToi" : "Et"));
    ++traces;
}
using CRITICAL_SECTION = void;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
#include <fnv_win32_hk_toi.h>
#include "hk_queue_full.inl"
void check() {
    FnvToiSimulation sim{};
    sim.count34 = 3;
    sim.capacity38 = 0xc0000003;
    sim.addToiEventWithCriticalSectionLock(nullptr, nullptr, nullptr);
    assert(receiver.count == 1 && !traces && sim.count34 == 3);
    alignas(16) char output[0x3080]{};
    char table[0x1d00]{}, body[96]{};
    ObjectLink owner{};
    owner.subTable80 = table;
    table[0x1c34 + 64] = 17;
    EventMeta agent{};
    agent.unk0c = 1;
    agent.resource08 = 73;
    agent.begin10 = body + 16;
    agent.begin14 = body + 48;
    agent.begin10[16] = -8;
    agent.begin14[16] = 4;
    Event events[3];
    std::memset(events, 0xa5, sizeof events);
    for (int i = 0; i < 0x70; ++i) output[0x3010 + i] = static_cast<char>(i);
    sim.items30 = events;
    sim.owner0c = &owner;
    sim.count34 = 2;
    alignas(4) char lock[24];
    InitializeCriticalSection(lock);
    sim.addToiEventWithCriticalSectionLock(output, &agent, lock);
    DeleteCriticalSection(lock);
    assert(receiver.count == 1 && traces == 2 && sim.count34 == 3);
    const auto& e = events[2];
    assert(e.kind == 17 && e.flags == 0xa5 && e.count14 == 73);
    assert(e.ptr0c == body + 8 && e.ptr10 == body + 52);
    assert(!std::memcmp(&e.x, output + 0x3030, 8));
    assert(!std::memcmp(&e.mat50, output + 0x3010, 32));
    assert(!std::memcmp(&e.u, output + 0x3050, 48));
    for (int i = 0; i < 2 * sizeof(Event); ++i)
        assert(reinterpret_cast<unsigned char*>(events)[i] == 0xa5);
}
}

struct Heap : bhkMemoryAllocator {
    int pending = 0;
    void* blockAlloc(int bytes) override {
        assert(!pending);
        pending = bytes;
        return bhkMemoryAllocator::blockAlloc(bytes);
    }
    void blockFree(void* raw, int bytes) override {
        assert(pending == bytes && raw);
        pending = 0;
        bhkMemoryAllocator::blockFree(raw, bytes);
    }
};

struct Sink : hkStreamWriter {
    int allowance = 2, position = 0, flushes = 0;
    char log[32] = {};
    Sink() { m_memSizeAndFlags = sizeof(Sink); }
    int write(const void* memory, int bytes) override {
        const int n = allowance < bytes ? allowance : bytes;
        assert(position + n <= sizeof(log));
        std::memcpy(log + position, memory, n);
        position += n;
        allowance -= n;
        return n;
    }
    void flush() override { ++flushes; }
    int tell() const override { return position; }
    hkResult seek(int offset, SeekWhence whence) override {
        assert(whence == STREAM_SET && position == 7);
        position = offset;
        return HK_SUCCESS;
    }
};

struct Reports {
    char first[2048] = {};
    char rows[14][160] = {};
    int count = 0;
    static void record(const char* text, void* data) {
        auto& self = *static_cast<Reports*>(data);
        if (self.count < 14 && std::strlen(text) < sizeof(self.rows[0]))
            strcpy_s(self.rows[self.count], text);
        if (!self.count++)
            strcpy_s(self.first, text);
    }
};

#include "hk_resource.inl"
// Only getParent is dispatched by E2E790. Trap unexpected virtual calls.
void hkMemoryResourceContainer::v0c() { assert(false); }
void hkMemoryResourceContainer::v10() { assert(false); }
void hkMemoryResourceContainer::v14() { assert(false); }
void hkMemoryResourceContainer::v18() { assert(false); }
void hkMemoryResourceContainer::v1c() { assert(false); }
void hkMemoryResourceContainer::v20() { assert(false); }
hkMemoryResourceContainer* hkMemoryResourceContainer::getParent() throw() { return m_parent; }

// No real registry is constructed by the loader. Trap any dispatch
// except the recording fixture's +10 lookup below.
namespace fnv_00e05030 {
void Registry::unk0() { std::abort(); }
void Registry::unk1() { std::abort(); }
void Registry::unk2() { std::abort(); }
void Registry::unk3() { std::abort(); }
const hkClass* Registry::GetClassByName(const char*) { std::abort(); }
}

// Record CF6920's arguments without pulling in the downstream collector.
static int reports;
static const hkClass* reported;
static void* reportedObject;
void hkStatisticsCollectorUtil_addClassContentsAll(void* object, const hkClass* type, void*) {
    ++reports;
    reported = type;
    reportedObject = object;
}

static void checkRootTypes() {
    const auto& ref = g_01268748;
    const auto& base = g_012691c8;
    assert(Runtime_GetDAT01268748Address() == &ref);
    assert(!std::strcmp(ref.getName(), "hkReferencedObject") && GetObjectSize(&ref) == 8);
    assert(!std::strcmp(base.getName(), "hkBaseObject") && GetObjectSize(&base) == 4);
    assert(!GetParent(&base) && GetParent(&ref) == &base);
    assert(base.m_numImplementedInterfaces == 1 && !ref.m_numImplementedInterfaces);
    assert(ref.GetLastNodeFlag() && base.GetLastNodeFlag());
    assert(ref.GetNumDeclaredMembers() == 2 && !base.GetNumDeclaredMembers());
    const auto* fields = ref.m_declaredMembers.m_data;
    assert(!std::strcmp(fields[0].m_name, "memSizeAndFlags"));
    assert(!std::strcmp(fields[1].m_name, "referenceCount"));
    assert(fields[0].m_type == 6 && fields[0].m_offset == 4);
    assert(fields[1].m_type == 5 && fields[1].m_offset == 6);
    assert(fields[0].m_flags == 1024 && fields[1].m_flags == 1024);
    assert(hkpSimpleConstraintContactMgr_getClassType() == &hkpSimpleConstraintContactMgrClass);
    assert(hkpSimulationIsland_GetField012687ccAddress() == &hkpSimulationIslandClass);
    assert(Object_GetGlobalObjectAddress_00d9fc60() == &hkpDefaultToiResourceMgrClass);
    assert(Runtime_GetDAT0126ad00Address() == &hkaKeyFrameHierarchyUtilityClass);
    assert(hkpSimpleConstraintContactMgrClass.m_objectSize == 128);
    assert(hkpSimulationIslandClass.m_objectSize == 108);
    assert(hkpDefaultToiResourceMgrClass.m_objectSize == 16);
    assert(hkaKeyFrameHierarchyUtilityClass.m_objectSize == 1);
    int inherited = 0, interfaces = 0, versioned = 0;
    for (auto* type : simpleTypes) {
        assert(type->m_name && *type->m_name);
        assert(!type->m_defaults && !type->m_attributes && !type->m_flags);
        assert(!type->m_declaredMembers.m_data && !type->GetNumDeclaredMembers());
        assert(!type->m_declaredEnums.m_data && !type->m_declaredEnums.m_iElementCount);
        if (type->m_parent) {
            assert(type->m_parent == &ref && ref.hkClass_isSuperClass(*type));
            ++inherited;
        }
        if (type->m_numImplementedInterfaces) {
            assert(type->m_numImplementedInterfaces == 1 && !type->m_parent && type->m_objectSize == 4);
            ++interfaces;
        }
        if (type->m_describedVersion) {
            assert(type->m_describedVersion == 1 && !std::strcmp(type->m_name, "hkWorldMemoryAvailableWatchDog"));
            ++versioned;
        }
        assert(bool(type->GetLastNodeFlag()) == bool(type->m_parent || type->m_numImplementedInterfaces));
    }
    assert(inherited == 17 && interfaces == 5 && versioned == 1);
    unsigned total = 0;
    unsigned links = 0;
    unsigned enums = 0, items = 0;
    unsigned enumLinks = 0;
    static_assert(sizeof(fieldTypes) / sizeof(*fieldTypes) == 215);
    for (const auto* type : fieldTypes) {
        assert(type->m_name && *type->m_name && type->m_objectSize > 0);
        assert(bool(type->m_defaults) == (type == &hkpWorldCinfoClass) && !type->m_attributes);
        assert(bool(type->m_declaredEnums.m_data) == (type->m_declaredEnums.m_iElementCount > 0));
        for (int j = 0; j < type->m_declaredEnums.m_iElementCount; ++j) {
            ++enums;
            const auto& e = type->m_declaredEnums.m_data[j];
            assert(e.m_name && *e.m_name && !e.m_attributes && !e.m_flags);
            assert(e.m_items.m_data && e.m_items.m_iElementCount > 0);
            for (int i = 0; i < e.m_items.m_iElementCount; ++i) {
                assert(e.m_items.m_data[i].name && *e.m_items.m_data[i].name);
                ++items;
            }
        }
        for (int i = 0; i < type->GetNumDeclaredMembers(); ++i) {
            const auto& member = type->m_declaredMembers.m_data[i];
            assert(member.m_name && *member.m_name);
            assert(!member.m_attributes);
            if (member.m_enum) {
                assert(member.m_enum->m_name && member.m_enum->m_items.m_iElementCount > 0);
                ++enumLinks;
            }
            if (member.m_class) {
                assert(member.m_class->m_name && member.m_class->m_objectSize > 0);
                ++links;
            }
            assert(member.m_offset < type->m_objectSize);
            assert(member.m_type < hkClassMember::TYPE_MAX && member.m_subtype < hkClassMember::TYPE_MAX);
            ++total;
        }
    }
    assert(total == 754 && links == 91 && enums == 48 && items == 413 && enumLinks == 37);
    {
        const auto* world = Object_GetGlobalObjectAddress_00d6aee0();
        assert(world == &hkpWorldCinfoClass && world->m_parent == &ref);
        assert(world->m_objectSize == 240 && world->m_describedVersion == 8);
        assert(world->GetNumDeclaredMembers() == 54 && GetNumMembers(world) == 56);
        assert(!HasDefault(world, nullptr, 0) && !HasDefault(world, nullptr, 1));
        int present = 0;
        for (int i = 0; i < 54; ++i) {
            const int offset = static_cast<const int*>(world->m_defaults)[i];
            const bool found = offset >= 0;
            char sentinel;
            char* value = &sentinel;
            const hkClassMember* member = nullptr;
            assert(HasDeclaredDefault(world, nullptr, i) == int(found));
            assert(HasDefault(world, nullptr, i + 2) == int(found));
            assert(GetDefaultValue(world, nullptr, i + 2, &value, &member) == !found);
            Sink local, inherited;
            local.allowance = inherited.allowance = 32;
            assert(WriteDeclaredDefaultValue(world, nullptr, i, &local) == !found);
            assert(WriteDefaultValue(world, nullptr, i + 2, &inherited) == !found);
            if (!found) {
                assert(value == &sentinel && !member && !local.position && !inherited.position);
                continue;
            }
            ++present;
            assert(value == static_cast<char*>(world->m_defaults) + offset);
            assert(member == &world->m_declaredMembers.m_data[i]);
            const int size = i == 0 ? 16 : member->m_type == hkClassMember::TYPE_BOOL ? 1 : 4;
            assert(local.position == size && inherited.position == size);
            assert(!memcmp(local.log, value, size) && !memcmp(inherited.log, value, size));
            if (i == 40) {
                assert(!strcmp(member->m_name, "maxEntriesPerToiCollideTask"));
                assert(offset == 308 && *reinterpret_cast<int*>(value) == 1);
            }
        }
        assert(present == 31);
        Sink shortWrite;
        assert(WriteDefaultValue(world, nullptr, 2, &shortWrite) == 0 && shortWrite.position == 2);
        hkClass copy = *world;
        int missing[] = {-2};
        copy.m_defaults = missing;
        assert(!HasDeclaredDefault(&copy, nullptr, 0) && !HasDefault(&copy, nullptr, 2));
    }
    const auto& chains = g_0126a2b8.m_declaredEnums.m_data[0].m_items;
    assert(chains.m_iElementCount == 22 && chains.m_data[4].value == 6);
    assert(chains.m_data[18].value == 100 && chains.m_data[19].value == 100);
    assert(std::strcmp(chains.m_data[18].name, chains.m_data[19].name));
    assert(g_0126a318.m_parent == &ref && g_0126a318.m_objectSize == 8);
    assert(g_0126a318.m_declaredEnums.m_data[0].m_items.m_iElementCount == 3);
    assert(g_0126a348.m_numImplementedInterfaces == 4 && g_0126a348.m_objectSize == 48);
    const auto& filterType = g_0126a348.m_declaredMembers.m_data[1];
    assert(filterType.m_enum == g_0126a348.m_declaredEnums.m_data && filterType.m_offset == 32);
    assert(!std::strcmp(filterType.m_enum->m_items.m_data[6].name, "HK_FILTER_CONSTRAINT"));
    assert(g_0126cae8.GetDeclaredMember(1).m_class == &g_0126cae8);
    assert(g_0126cae8.GetDeclaredMember(5).m_class == &g_0126ca58);
    assert(g_0126cab8.GetDeclaredMember(1).m_class == &g_0126ca88);
    assert(&g_0126ca88 != &g_0126ee20 && !std::strcmp(g_0126ca88.getName(), g_0126ee20.getName()));
    assert(g_0126ca58.getMember(4).m_offset == offsetof(hkClassMember, m_subtype));
    hkClassMember legacyFields[3]{}, expectedFields[3]{};
    hkClass descriptor{};
    descriptor.m_declaredMembers = {legacyFields, 3};
    expectedFields[2].m_subtype = hkClassMember::TYPE_STRUCT;
    updateConstraintSubtype(&descriptor);
    assert(!std::memcmp(legacyFields, expectedFields, sizeof(legacyFields)));
    assert(hkpMassChangerModifierConstraintAtomClass.m_parent == &g_0126a168);
    assert(g_0126a168.m_parent == &g_01269ce8);
    const auto& childField = g_0126a168.m_declaredMembers.m_data[2];
    assert(childField.m_offset == 20 && childField.m_class == &g_01269ce8);
    const auto* spring = hkpStiffSpringConstraintDataAtomsClass.m_declaredMembers.m_data;
    assert(spring[0].m_class == &hkpSetLocalTranslationsConstraintAtomClass);
    assert(spring[1].m_class == &hkpStiffSpringConstraintAtomClass && spring[1].m_offset == 48);
    assert(hkxVertexBufferClass.m_declaredMembers.m_data[1].m_class == &hkxVertexDescriptionClass);
    const auto& welding = hkpWeldingUtilityClass.m_declaredEnums;
    assert(welding.m_iElementCount == 3);
    const int sectors[] = {1, 0, 2, 4, 3};
    assert(welding.m_data[1].m_items.m_iElementCount == 5);
    for (int i = 0; i < 5; ++i)
        assert(welding.m_data[1].m_items.m_data[i].value == sectors[i]);
    assert(welding.m_data[2].m_items.m_data[0].value == 31);
    const auto& frame = hkMonitorStreamFrameInfoClass;
    assert(frame.m_declaredMembers.m_data[3].m_enum == frame.m_declaredEnums.m_data);
    assert(frame.m_declaredEnums.m_data->m_items.m_data[2].value == -1);
    const auto* vertex = hkxVertexDescriptionElementDeclClass.m_declaredMembers.m_data;
    assert(vertex[1].m_enum == hkxVertexDescriptionClass.m_declaredEnums.m_data);
    assert(vertex[2].m_enum == vertex[1].m_enum + 1);
    assert(hkxAnimatedVectorClass.m_declaredMembers.m_data[1].m_enum == hkxAttributeClass.m_declaredEnums.m_data);
    assert(hkxNodeSelectionSetClass.m_declaredMembers.m_data[0].m_class == &hkxNodeClass);
    assert(hkxMeshUserChannelInfoClass.m_parent == &g_0126e9f0);
    assert(!std::strcmp(hkxMaterialShaderClass.m_declaredEnums.m_data->m_items.m_data[4].name,
                        "EFFECT_TYPE_HLSL_FILENAME"));
    assert(!std::strcmp(hkxMaterialEffectClass.m_declaredEnums.m_data->m_items.m_data[4].name,
                        "EFFECT_TYPE_HLSL_FX_FILENAME"));
    assert(hkxNodeClass.m_declaredMembers.m_data[3].m_class == &hkxNodeClass);
    assert(hkxNodeClass.m_declaredMembers.m_data[4].m_class == &hkxNodeAnnotationDataClass);
    assert(hkxNodeClass.m_parent == &g_0126e9f0 && g_0126e9f0.m_parent == &g_01268748);
    assert(g_0126e9f0.m_declaredMembers.m_data[0].m_class == &hkxAttributeGroupClass);
    assert(hkxAttributeGroupClass.m_declaredMembers.m_data[1].m_class == &hkxAttributeClass);
    assert(hkxAttributeClass.m_declaredEnums.m_iElementCount == 1);
    auto& hint = hkxAttributeClass.m_declaredEnums.m_data[0];
    assert(!std::strcmp(hint.m_name, "Hint") && !hint.m_flags && !hint.m_attributes);
    assert(hint.m_items.m_iElementCount == 6);
    const int hints[] = {0, 1, 2, 4, 6, 8};
    for (int i = 0; i < 6; ++i)
        assert(hint.m_items.m_data[i].value == hints[i]);
    assert(!std::strcmp(hint.m_items.m_data[4].name, "HINT_TRANSFORM_AND_SCALE"));
    assert(hkpSerializedSubTrack1nInfoClass.m_parent == &g_0126b528);
    assert(g_0126b528.m_declaredMembers.m_data[1].m_class == &hkpSerializedSubTrack1nInfoClass);
    const auto& bodyParent = g_0126c2a8.m_declaredMembers.m_data[3];
    assert(bodyParent.m_class == &g_0126c2a8 && bodyParent.m_offset == 12);
    assert(bodyParent.m_flags == hkClassMember::SERIALIZE_IGNORED);
    assert(hkRootLevelContainerClass.m_declaredMembers.m_data[0].m_class == &hkRootLevelContainerNamedVariantClass);
    assert(hkaSkeletonClass.m_declaredMembers.m_data[2].m_class == &hkaBoneClass);
    assert(hkaSkeletonClass.m_declaredMembers.m_data[5].m_class == &hkaSkeletonLocalFrameOnBoneClass);
    assert(hkpStorageExtendedMeshShapeMaterialClass.m_parent == &g_01269be4);
    assert(hkpNamedMeshMaterialClass.m_parent == &g_01269be4);
    assert(Runtime_GetGlobal0126B078Address() == &hkaBoneClass);
    assert(Runtime_GetDAT0126a378Address() == &hkAabbClass);
    assert(!std::strcmp(hkaBoneClass.m_declaredMembers.m_data[1].m_name, "lockTranslation"));
    assert(hkAabbClass.m_declaredMembers.m_data[1].m_offset == 16);
    assert(g_01268910.m_parent == &ref && g_01268910.m_objectSize == 16);
    assert(g_01269b84.m_parent == &g_01268910 && ref.hkClass_isSuperClass(g_01269b84));
    assert(g_01268808.m_parent == &ref && g_01268808.m_objectSize == 140);
    assert(g_0126902c.m_parent == &g_01268808 && g_0126902c.m_objectSize == 164);
    assert(g_01268808.m_declaredEnums.m_iElementCount == 2);
    const auto& broadPhase = g_01268808.m_declaredEnums.m_data[1];
    assert(broadPhase.m_items.m_iElementCount == 5);
    assert(!std::strcmp(broadPhase.m_items.m_data[2].name, "BROAD_PHASE_PHANTOM"));
    assert(g_01268808.m_declaredMembers.m_data[2].m_class == &g_0126961c);
    assert(g_01268808.m_declaredMembers.m_data[5].m_class == &g_012695bc);
    for (int i = 0; i < 2; ++i) {
        const auto& list = g_0126902c.m_declaredMembers.m_data[i];
        assert(list.m_offset == 140 + i * 12 && list.m_flags == hkClassMember::SERIALIZE_IGNORED);
        assert(list.m_type == hkClassMember::TYPE_ARRAY && list.m_subtype == hkClassMember::TYPE_POINTER);
    }

    hkClass empty{}, child{};
    empty.m_parent = &g_01268748;
    child.m_parent = &empty;
    child.m_declaredMembers = ref.m_declaredMembers;
    hkReferencedObject sample;
    for (auto* type : {static_cast<const hkClass*>(nullptr), &ref, &base, static_cast<const hkClass*>(&empty)})
        sample.calcContentStatistics(nullptr, type);
    assert(reports == 0);
    sample.calcContentStatistics(nullptr, &child);
    assert(reports == 1 && reported == &child && reportedObject == &sample);
    empty.m_parent = nullptr;
    child.m_numImplementedInterfaces = 1;
    assert(!child.GetLastNodeFlag());
}

static void checkClassLookup() {
    checkRootTypes();
    using namespace fnv_00e05030;
    struct Lookup : Registry {
        const hkClass* actual;
        const hkClass* expected;
        int calls = 0;
        const hkClass* GetClassByName(const char* name) override {
            assert(!std::strcmp(name, calls % 2 ? "Root" : "Leaf"));
            return calls++ % 2 ? expected : actual;
        }
    } registry;
    hkClass root{}, equal{}, middle{}, leaf{};
    char a[] = "Root", b[] = "Root", c[] = "Middle", d[] = "Leaf";
    root.m_name = a;
    equal.m_name = b;
    middle.m_name = c;
    middle.m_parent = &equal;
    leaf.m_name = d;
    leaf.m_parent = &middle;
    assert(root.hkClass_isSuperClass(root));
    assert(root.hkClass_isSuperClass(equal));
    assert(root.hkClass_isSuperClass(leaf));
    assert(!leaf.hkClass_isSuperClass(root));
    int payload = 42;
    MyClass resource{0, 0, &payload, &leaf, &registry};
    registry.actual = &leaf;
    registry.expected = &root;
    assert(resource.LookupByName(nullptr, false) == &payload && registry.calls == 0);
    assert(resource.LookupByName("Root", false) == &payload);
    b[0] = 'r';
    assert(!resource.LookupByName("Root", true));
    registry.actual = nullptr;
    assert(!resource.LookupByName("Root", true) && registry.calls == 6);
}

static void checkResources(Reports& log) {
    using Pair = S00e2e3f0_Pair;
    struct PairStorage { Pair pairs[2]; };
    alignas(PairStorage) unsigned char storage[sizeof(PairStorage)] = {};
    auto* pairs = (::new (storage) PairStorage)->pairs;
    alignas(2) static const char borrowed[] = "borrowed";
    pairs[0].m_kPointA = "first";
    pairs[0].m_kPointB.m_stringAndFlag = borrowed;
    pairs[1].m_kPointB = "second";
    S00e2e3f0_Obj links{};
    links.m_aiIndexedValues = pairs;
    links.m_uiItemCount = 2;
    links.hkMemoryResourceHandle_clearExternalLinks();
    assert(links.m_aiIndexedValues == pairs && !links.m_uiItemCount);
    links.hkMemoryResourceHandle_clearExternalLinks();
    assert(!std::strcmp(borrowed, "borrowed"));

    hkMemoryResourceContainer old{}, next{}, child{};
    using Ref = hkRefPtrE2E<hkMemoryResourceContainer>;
    child.m_memSizeAndFlags = sizeof(child);
    child.m_name = "child";
    next.m_name = "next";
    child.m_parent = &old;
    alignas(Ref) unsigned char slot[sizeof(Ref)];
    old.m_children = {::new (slot) Ref(&child), 1, int(0x80000001u)};
    next.m_children = {nullptr, 0, int(0x80000000u)};
    next.m_parent = &child;
    log.count = 0;
    assert(child.parentTo(&next) == 1);
    assert(log.count == 1 && std::strstr(log.first, "Cannot parent 'child' to 'next'"));
    assert(child.m_parent == &old && old.m_children.m_iElementCount == 1);
    assert(!next.m_children.m_iElementCount && child.m_referenceCount == 2);
    next.m_parent = nullptr;
    assert(child.parentTo(&next) == 0);
    assert(!old.m_children.m_iElementCount && child.m_parent == &next);
    auto& items = next.m_children;
    assert(items.m_iElementCount == 1 && items.m_data->m_pRetainedObject == &child);
    assert(child.m_referenceCount == 2 && log.count == 1);
    items.removeAtAndCopy(0);
    assert(child.m_referenceCount == 1);
    hkMemoryRouter::getInstance().heap().bufFree(items.m_data, items.m_iCapacityState * sizeof(Ref));
}

#include "hk_attribute_smoke.inl"
#include <fnv_win32_hk_symbols.h>

// Supply deterministic debug records, not machine-dependent PDB paths.
static int __stdcall traceName(void* process, unsigned pc, unsigned* offset, FnvHkTrace::Symbol* out) {
    assert(process && *offset == 0 && out->size == 24 && out->maxNameLength == 2024);
    assert(pc != 4); // dump must stop before visiting the frame after WinMain
    if (pc == 2)
        return 0;
    strcpy_s(out->name, pc == 3 ? "WinMain" : "Frame");
    return 1;
}

static int __stdcall traceLine(void*, unsigned __int64 pc, unsigned*, FnvHkTrace::Line* out) {
    assert(out->size == 24 && !out->fileName && !out->lineNumber);
    out->fileName = "source";
    out->lineNumber = static_cast<unsigned>(pc);
    return 1;
}

static void checkSymbolOutput() {
    using namespace FnvHkTrace;
    Tracer* tracer = instance;
    auto* table = tracer->functions;
    assert(table->module && table->initialize && table->cleanup && table->symbol && table->line);
    tracer->refresh();
    auto original = *table;
    table->symbol = traceName;
    table->line = traceLine;
    table->refresh = nullptr;
    tracer->refresh();
    Reports log;
    unsigned pcs[] = {1, 2, 2, 3, 4};
    tracer->dump(pcs, 5, Reports::record, &log);
    assert(log.count == 4 && !strcmp(log.first, "source(1):'Frame'\n"));
    assert(!strcmp(log.rows[2], "source(2):'(unknown)'\n") && !strcmp(log.rows[2], log.rows[3]));
    *table = original;
    unpublish(nullptr);
    assert(!instance && tracer->m_referenceCount == 1 && table->module == original.module);
    // Explicit destruction for the test process only; the PC lazy slot is static.
    tracer->~Tracer();
    assert(!table->module && table->state == 1 && !table->symbol && !table->cleanup);
    assert(!table->line && !table->refresh && !table->getOptions && !table->setOptions);
    assert(!table->walk && !table->functionTable && !table->moduleBase && !table->initialize);
}

static void checkFiniteBound() {
    int range[2] = {0, 0};
    float limit = FindMinFloat(range);
    unsigned bits;
    std::memcpy(&bits, &limit, sizeof(bits));
    assert(bits == 0x7f7fffee && limit == DAT_0104da48 && limit == -DAT_0104e148);
    float samples[] = {8, 6, -1, 5, -2, 3, -7, 9};
    const float expected[] = {8, 6, -1, -1, -2, -2, -7, -7};
    range[0] = reinterpret_cast<int>(samples);
    for (int n = 1; n <= 8; ++n) {
        range[1] = n;
        assert(FindMinFloat(range) == expected[n - 1]);
    }
}

static void checkMassReads(Reports& log) {
    alignas(16) FnvHavok::HullStateView state{};
    FnvHavok::HullView hull{{}, &state};
    hkgpMesh_IConvexOverlap mesh{};
    mesh.pConvexHull = reinterpret_cast<hkgpConvexHull*>(&hull);
    state.hasMass = 1;
    state.diagnosticId = UINT_MAX;
    state.volume = 8;
    state.surfaceArea = 24;
    state.centerOfMass[0] = -4;
    state.centerOfMass[3] = 17;
    log.count = 0;
    const int before = breaks;
    assert(mesh.volume_00e114b0() == 8 && hull.surfaceArea() == 24);
    assert(hull.centerOfMass() == state.centerOfMass);
    float score = hull.sphericity();
    unsigned bits;
    std::memcpy(&bits, &score, sizeof(bits));
    assert(bits == 0x3f4e55c0 && !log.count && breaks == before);
    alignas(16) hkVector4 planes[2];
    planes[0].m_vComponents = _mm_set_ps(1,2,3,4);
    planes[1].m_vComponents = _mm_set_ps(5,6,7,8);
    state.planes = reinterpret_cast<const unsigned char*>(planes);
    state.vertexCount = 7;
    state.planeCount = 2;
    for (int i = 0; i < 2; ++i) {
        log.count = 0;
        if (i == 0) assert(hull.planeCount() == 2);
        if (i == 1) assert(hull.plane(1) == planes + 1);
        assert(log.count && breaks == before + i + 1);
        assert(!std::strcmp(log.first, ".\\GeometryProcessing\\ConvexHull\\hkgpConvexHull.cpp(328): "
            "[0x79F9D886] Error : No index available (4294967295)\n"));
    }
    log.count = 0;
    state.hasIndices = 1;
    state.worldInertia[2][3] = -12;
    assert(hull.worldInertia() == state.worldInertia);
    assert(static_cast<const float(*)[4]>(hull.worldInertia())[2][3] == -12);
    state.hasMass = 0;
    alignas(16) hkVector4 prefix[1];
    prefix[0].m_vComponents = _mm_set1_ps(23);
    hkArrayBase<hkVector4> out(prefix, 1, 1);
    hull.appendPlanes(out);
    assert(out.m_iElementCount == 3 && out.m_data != prefix);
    assert(!std::memcmp(out.m_data, prefix, sizeof(prefix)));
    assert(!std::memcmp(out.m_data + 1, planes, sizeof(planes)));
    assert(!log.count && breaks == before + 2);
    hkMemoryRouter::getInstance().heap().bufFree(out.m_data, out.getCapacity() * sizeof(hkVector4));
    state.planeCount = -1;
    assert(hull.planeCount() == -1);
    auto* distances = reinterpret_cast<PlaneHull*>(&hull);
    state.planeCount = 0;
    const float empty = distances->hkgpConvexHull_maximumDistanceToPlanes(nullptr);
    std::memcpy(&bits, &empty, sizeof(bits));
    assert(bits == 0xff7fffee);
    const PlaneVector point{_mm_set_ps(99, 1, 2, 3)};
    state.planeCount = 2;
    // xyz dot plus plane.w, independent of point.w.
    assert(distances->hkgpConvexHull_maximumDistanceToPlanes(&point) == 49);
    assert(!log.count && breaks == before + 2);
    for (int i = 0; i < 4; ++i) {
        log.count = 0;
        if (i == 0) assert(hull.volume() == 8);
        if (i == 1) assert(hull.surfaceArea() == 24);
        if (i == 2) assert(hull.centerOfMass() == state.centerOfMass);
        if (i == 3) assert(hull.worldInertia() == state.worldInertia);
        assert(log.count && breaks == before + i + 3);
        assert(!std::strcmp(log.first, ".\\GeometryProcessing\\ConvexHull\\hkgpConvexHull.cpp(334): "
            "[0x79F9D887] Error : No mass properties available (4294967295)\n"));
    }
    assert(!state.hasMass && state.centerOfMass[0] == -4 && state.centerOfMass[3] == 17);
    assert(mesh.pConvexHull == reinterpret_cast<hkgpConvexHull*>(&hull));
    log.count = 0;
}

static void checkDiagnostics() {
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    Reports log;
    assert(!DAT_01268360);
    DAT_01268360 = FnvHavok::CreateDefaultError(Reports::record, &log);
    DAT_01268360->setEnabled(0x2636fe25, false);
    _hkErrorMessage("filtered");
    assert(!breaks && !log.count);
    DAT_01268360->enableAll();
    _hkErrorMessage("literal %s");
    assert(breaks == 1 && log.count == 1);
    assert(FnvHkTrace::instance && FnvHkTrace::instance->m_memSizeAndFlags == 0);
    assert(!std::strcmp(log.first, ".\\System\\Error\\hkError.cpp(40): [0x2636FE25] Error : literal %s\n"));
    hkReferencedObject object;
    object.m_memSizeAndFlags = 0xabcd;
    for (short count : {SHRT_MIN, -1, 0, SHRT_MAX}) {
        log.count = 0;
        object.m_referenceCount = count;
        int before = breaks;
        hkReferenceCountError(&object, "test");
        char prefix[256];
        sprintf_s(prefix, ".\\System\\Error\\hkError.cpp(33): [0x2C66F2D8] Error : "
                          "Reference count error on object %p with ref count of %d in test.\n", &object, count);
        assert(!std::strncmp(log.first, prefix, std::strlen(prefix)));
        assert(std::strstr(log.first, "32768 references? (unlikely)\n\n"));
        assert(breaks == before + 1 && object.m_referenceCount == count && object.m_memSizeAndFlags == 0xabcd);
    }
    TrackStatistics stats{1,2,3,4,5,6,7,8,9,10,-1,INT_MAX,2,0.25f};
    log.count = 0;
    DAT_01268360->beginSection(0x1234, "outer");
    DAT_01268360->setEnabled(0x432434a4, false);
    stats.hkaTrackAnalysis_AnalysisStats_displayReport();
    assert(!log.count);
    DAT_01268360->enableAll();
    stats.hkaTrackAnalysis_AnalysisStats_displayReport();
    assert(log.count == 13);
    const char* entries[] = {
        "Total DOFs 2147483649", "Static position DOFs 1", "Static rotation DOFs 2",
        "Static scale DOFs 3", "Static float DOFs 4", "Clear position DOFs 5",
        "Clear rotation DOFs 6", "Clear scale DOFs 7", "Dynamic position DOFs 8",
        "Dynamic rotation DOFs 9", "Dynamic scale DOFs 10", "Dynamic float DOFs 4294967295",
        "Redundancy 0.250000"
    };
    for (int i = 0; i < 13; ++i) {
        char expectedRow[160];
        sprintf_s(expectedRow, ".\\Animation\\Util\\hkaTrackAnalysis.cpp(%d): [0x432434A4] Report : %s\n",
                  i + 47, entries[i]);
        assert(!std::strcmp(log.rows[i], expectedRow));
    }
    DAT_01268360->message(0, -1, "check", "outer", 7);
    assert(!std::strcmp(log.rows[13], "outer(7): [0x00001234] Report : check\n"));
    DAT_01268360->endSection();
    checkFiniteBound();
    checkMassReads(log);
    checkAttributes(log);
    log.count = 0;
    checkResources(log);
    DAT_01268360->removeReference();
    DAT_01268360 = nullptr;
    hkMemoryRouter::replaceInstance(nullptr);
}

#include "hk_deep_smoke.inl"

static void checkFrames() {
    using namespace FnvHkStats;
    using Monitor::Record;
    struct Tracked : bhkMemoryAllocator {
        int outstanding=0,spills=0;
        void* blockAlloc(int size) override {
            outstanding+=size;
            if (size==32*sizeof(Record)) ++spills;
            return bhkMemoryAllocator::blockAlloc(size);
        }
        void blockFree(void* p,int size) override {
            outstanding-=size;
            assert(outstanding>=0);
            bhkMemoryAllocator::blockFree(p,size);
        }
    } heap, debugFrames;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.setTemp(&heap);
    router.setDebug(&debugFrames);
    hkMemoryRouter::replaceInstance(&router);
    {
        monitorFrameTime=1;
        Analyzer analyzer(512,2,0);
        assert(monitorFrameTime==16666.6f && !std::strcmp(analyzer.overview,"Physics"));
        assert(debugFrames.outstanding==analyzer.stream.getCapacity() && debugFrames.outstanding>=512);
        assert(heap.outstanding==analyzer.threads.getCapacity()*sizeof(Frames));
        Frames* threads=analyzer.threads.m_data;
        analyzer.overview="Tick";
        alignas(128) unsigned char scratch[128];
        router.m_stack.m_next=scratch;
        char* stream=analyzer.stream.m_data;
        FrameInfo f;
        assert(!std::strcmp(f.heading,"Unknown Heading") && f.xIndex==0 && f.yIndex==1 && f.xScale==1);
        Record ticks[]={{"T:Tick",0xfffffffeu,3},{"E:Tick",4,11},{"T:Tick",5,7},{"E:",10,9}};
        const char* start=reinterpret_cast<const char*>(ticks);
        f.heading="Main";
        f.xScale=0.5f;
        f.yScale=2;
        f.mode=1;
        assert(analyzer.captureFrameDetails(start,start+sizeof(ticks),f));
        assert(threads[0].getSize()==1 && threads[0].m_data[0].end==sizeof(ticks));
        Node* root=makeStatisticsTreeForMultipleFrames(&analyzer,0,false);
        assert(!std::strcmp(root->name,"/") && root->children.getSize()==1);
        Node* frame=root->children.m_data[0];
        assert(!frame->parent && frame->name==f.heading && frame->children.getSize()==2);
        Node* tick=frame->children.m_data[0];
        assert(tick->parent==frame && tick->values[0]==3 && tick->values[1]==16 && tick->time==6);
        root->destroy(1);
        root=makeStatisticsTreeForMultipleFrames(&analyzer,0,true);
        frame=root->children.m_data[0];
        tick=frame->children.m_data[0];
        assert(frame->children.getSize()==1 && tick->values[0]==5.5f && tick->values[1]==20);
        assert(tick->counts[1]==2 && tick->time==14);
        root->destroy(1);
        f.thread=1;
        f.heading="Worker";
        f.mode=0;
        f.xIndex=7;
        f.yIndex=8;
        assert(analyzer.captureFrameDetails(start,start+sizeof(ticks),f));
        assert(threads[1].m_data[0].begin==sizeof(ticks) && f.begin==0 && f.end==0);
        root=makeStatisticsTreeForMultipleFrames(&analyzer,1,false);
        tick=root->children.m_data[0]->children.m_data[0];
        assert(tick->time==2147483647.0 && tick->values[7]==3 && tick->counts[7]==1 && tick->counts[0]==0);
        root->destroy(1);
        int savedCapacity=analyzer.stream.m_iCapacityState;
        analyzer.stream.m_iCapacityState=0x80000000u|analyzer.stream.getSize();
        assert(!analyzer.captureFrameDetails(start,start+12,f) && threads[1].getSize()==1);
        analyzer.stream.m_iCapacityState=savedCapacity;
        {
            hkArray<char> text;
            hkOstream out(text);
            analyzer.writeStatistics(reinterpret_cast<int>(&out),31);
            std::string report(text.m_data,text.getSize());
            assert(report.find("Main")!=std::string::npos && report.find("Worker")!=std::string::npos);
            assert(report.find("Tick")!=std::string::npos && report.find("5.500000")!=std::string::npos);
            assert(router.m_stack.m_next.val()==scratch);
        }
        auto* first=threads[0].m_data;
        int savedBytes=heap.outstanding;
        int secondBytes=threads[1].getCapacity()*sizeof(FrameInfo);
        analyzer.reset();
        assert(!analyzer.stream.getSize() && !threads[0].getSize() && !threads[1].getSize());
        assert(first==threads[0].m_data && heap.outstanding==savedBytes);
        analyzer.resetNumThreads(1,0);
        assert(heap.outstanding==savedBytes-secondBytes && threads[0].m_data==first);
        analyzer.resetNumThreads(2,3);
        assert(analyzer.threads.getSize()==5 && analyzer.cpus==2 && analyzer.spus==3);
        assert(analyzer.threads.m_data[0].m_data==first && analyzer.stream.m_data==stream);
        FrameInfo borrowed;
        Frames& last=analyzer.threads.m_data[4];
        assert(last.m_data==nullptr && !last.getSize() && last.m_iCapacityState==0x80000000u);
        last.m_data=&borrowed;
        last.m_iCapacityState=0x80000001u;
        analyzer.resetNumThreads(0,0);
        assert(!analyzer.threads.getSize() && !last.m_data && borrowed.xScale==1);
        heap.bufFree(analyzer.threads.m_data,analyzer.threads.getCapacity()*sizeof(Frames));
        debugFrames.bufFree(stream,analyzer.stream.getCapacity());
        assert(!heap.outstanding && !debugFrames.outstanding);
    }
    FrameInfo f;
    auto parse=[&](const void* p,int size,bool reuse=false) {
        const char* begin=static_cast<const char*>(p);
        return Monitor::makeStatisticsTreeForSingleFrame(begin,begin+size,&f,"Root",reuse);
    };
    Record deep[19]{};
    for (int i=0;i<18;++i) deep[i]={"T:deep",1,2};
    deep[18]={"E:mismatch",3,4};
    Node* root=parse(deep,sizeof(deep));
    assert(heap.spills==2);
    Node* leaf=root;
    for (int i=0;i<18;++i) leaf=leaf->children.m_data[0];
    assert(leaf->counts[0]==0);
    root->destroy(1);
    assert(!heap.outstanding);
    struct Sections { Record list; const char* first; Record next, stop; };
    Sections span{{"L:List",5,11},"S:First",{"S:Second",8,13},{"l:",14,22}};
    root=parse(&span,sizeof(span));
    Node* group=root->children.m_data[0];
    assert(group->values[0]==9 && group->children.getSize()==2);
    assert(group->children.m_data[0]->values[0]==3 && group->children.m_data[1]->values[0]==6);
    root->destroy(1);
    struct Mixed { const char* dir; const char* metric; float value; Record timer,stop; const char* up; };
    Mixed mixed{"P:Dir","M:count",3,{"T:count",4,7},{"E:count",6,8},"p:"};
    root=parse(&mixed,sizeof(mixed),true);
    group=root->children.m_data[0];
    assert(group->type==1 && group->children.getSize()==1);
    assert(group->children.m_data[0]->type==2 && group->children.m_data[0]->values[0]==5);
    root->destroy(1);
    struct ObjectEvent {
        unsigned marker;
        const char* noop;
        Record memory,object;
        const char* label;
        Record stop;
    };
    ObjectEvent object{9,"N",{"m:",0,0},{"O:",3,6},"Named",{"E:",8,13}};
    root=parse(&object,sizeof(object));
    assert(root->children.getSize()==1);
    Node* named=root->children.m_data[0];
    assert(named->name==object.label && named->values[0]==5 && named->values[1]==7);
    root->destroy(1);
    Record early[]={{"E:",2,4},{"T:invalid",3,5}};
    root=parse(early,sizeof(early));
    assert(!root->children.getSize());
    root->destroy(1);
    assert(!heap.outstanding);
    hkMemoryRouter::replaceInstance(nullptr);
}

static void checkDetails() {
    using namespace FnvHkStats;
    bhkMemoryAllocator heap, temp, debug;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.setTemp(&temp);
    router.setDebug(&debug);
    alignas(128) unsigned char scratch[256]{};
    scratch[128]=0x5a;
    router.m_stack.m_next=scratch;
    hkMemoryRouter::replaceInstance(&router);
    Node cpu(nullptr,"CPU",1),spu(nullptr,"SPU",1),first(&cpu,"FrameA",1),other(&spu,"FrameB",1);
    Node task(&first,"Tick",1),parallel(&other,"Tick",1);
    task.values[0]=2; task.counts[0]=1; parallel.values[0]=4; parallel.counts[0]=3;
    Node* data[]={&cpu,&spu};
    Array_e10630 roots{data,1,0x80000002u};
    auto run=[&](int flags,bool combine,const char* key) {
        hkArray<char> text;
        hkOstream out(text);
        fnv_00e0fec0::hkMonitorStreamAnalyzer_writeStatisticsDetails(
            reinterpret_cast<int>(&out), &roots, 1, roots.m_iElementCount-1, flags, reinterpret_cast<int>(key), combine);
        assert(router.m_stack.m_next.val()==scratch && scratch[128]==0x5a);
        return std::string(text.m_data,text.getSize());
    };
    assert(run(0,true,"Tick")=="Havok version: Havok-7.1.0-r1\n");
    auto one=run(31,true,"Missing");
    assert(one.find("Total Times")!=std::string::npos && one.find("Ascii Art all frames overview")!=std::string::npos);
    assert(one.find("2.000000")!=std::string::npos && one.find('#')!=std::string::npos);
    assert(one.find("Summary Frame:0 Thread:0")!=std::string::npos);
    assert(one.find("Details Frame-0 Thread:0")!=std::string::npos && one.find("FrameA")!=std::string::npos);
    roots.m_iElementCount=2;
    auto both=run(28,true,"Tick");
    assert(both.find("Summary Frame:0 ******")!=std::string::npos);
    assert(both.find("Thread 0")!=std::string::npos && both.find("Spu 0")!=std::string::npos);
    assert(both.find("Tick (4)")!=std::string::npos && both.find("Details Frame-0 Spu:0")!=std::string::npos);
    auto split=run(4,false,"Tick");
    assert(split.find("Summary Frame:0 Thread:1")!=std::string::npos);
    assert(task.values[0]==2 && parallel.values[0]==4 && first.children.m_data[0]==&task);
    releaseBuffer(first.children);
    releaseBuffer(other.children);
    releaseBuffer(cpu.children);
    releaseBuffer(spu.children);
    hkMemoryRouter::replaceInstance(nullptr);
}

static void checkByType() {
    using namespace FnvHkStats;
    struct Counts : bhkMemoryAllocator {
        int outstanding=0, totals=0, temps=0, rows=0;
        void* blockAlloc(int size) override {
            outstanding+=size;
            if (size==112) ++totals;
            if (size==12) ++temps;
            if (size==88) ++rows;
            return bhkMemoryAllocator::blockAlloc(size);
        }
        void blockFree(void* p,int size) override {
            outstanding-=size;
            assert(outstanding>=0);
            bhkMemoryAllocator::blockFree(p,size);
        }
    } heap, debug, temp;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.setDebug(&debug);
    router.setTemp(&temp);
    hkMemoryRouter::replaceInstance(&router);
    {
        Node root(nullptr,"Root",1);
        char otherName[]="Aa";
        Node first(&root,"Aa",1), second(&root,otherName,1), lower(&root,"BB",1);
        root.values[1]=16; root.counts[1]=5;
        first.values[1]=3; first.counts[1]=1; first.counts[7]=65535;
        second.values[1]=5; second.counts[1]=2; second.counts[7]=2;
        lower.values[1]=4; lower.counts[1]=9;
        auto report=[&](float threshold) {
            hkArray<char> out;
            hkOstream os(out);
            printByType(&os,&root,threshold);
            return std::string(out.m_data,out.getSize());
        };
        auto text=report(0.25f);
        assert(debug.totals==3 && debug.rows==3 && temp.temps==1);
        assert(!debug.outstanding && !temp.outstanding);
        auto rootRow=text.find("Root (5) 100.0%");
        auto childRow=text.find("\t\tAa (3) ");
        auto parentRow=text.find("\t\tRoot (10) ");
        auto total=text.find("\nAa (3) 50.0%");
        assert(rootRow<childRow && childRow<parentRow && parentRow<total && total!=std::string::npos);
        assert(text.find("       8.000:        0.000: ",total)!=std::string::npos);
        assert(text.find("BB (9) 25.0%")==std::string::npos);
        assert(report(0).find("BB (9) 25.0%")!=std::string::npos);
        assert(report(1).find("Root")==std::string::npos);
        assert(root.children.getSize()==3 && first.counts[7]==65535 && second.name==otherName);
        releaseBuffer(root.children);
        assert(!debug.outstanding && !temp.outstanding);
    }
    assert(!heap.outstanding);
    ByType a,b,c,d;
    ByType* items[]={&a,&b,&c,&d};
    fnvHkSortPointers(items,0,3,lessBySize);
    assert(items[0]==&c && items[1]==&d && items[2]==&a && items[3]==&b);
    struct Entity { unsigned char padding[0xd4]; unsigned key; };
    Entity high{{},0x80000000u}, low{{},1}, last{{},0xffffffffu};
    Entity* entities[]={&last,&low,&high};
    fnvHkSortPointers(entities,0,2,CompareByOffsetD4);
    assert(entities[0]==&low && entities[1]==&high && entities[2]==&last);
    hkMemoryRouter::replaceInstance(nullptr);
}

static void checkSummary() {
    using namespace FnvHkStats;
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    Node root(nullptr, "Root", 1), group(&root, "Group", 1), leaf(&group, "Nested", 1);
    group.values[0]=1; group.values[1]=3; group.values[2]=4; group.values[3]=8;
    for (int i=0;i<4;++i) group.counts[i]=i+1;
    SummaryOptions opt{0,16,4,2,false,&group,'+','-',true};
    auto run = [&](int cpus, int spus) {
        hkArray<char> output;
        hkOstream stream(output);
        showFrame(&root, cpus, spus, &stream, &opt);
        return std::string(output.m_data,output.getSize());
    };
    auto all = run(2,2);
    assert(opt.width==22 && all.find("Timer Name\tThread 0\tThread 1\tSpu 0\tSpu 1\tAverage Cpu\tAverage Spu\n\nGroup (10) ")==0);
    assert(all.find("\t2.000  (3)\t6.000  (7)\n    Nested (0) ")!=std::string::npos);
    opt.partial=true;
    opt.tabs=false;
    assert(run(1,0)=="Timer Name\n\n" && opt.width==12);
    root.flags=1;
    assert(run(1,0)=="Timer Name\n\n++Group (1)      1.000  (1)\n" && opt.width==17);
    group.flags=1;
    auto open=run(1,0);
    assert(opt.width==22 && open.find("+-Group (1) ")!=std::string::npos && open.find("Nested (0)")!=std::string::npos);
    char duplicateName[]="Group";
    Node duplicate(&root, duplicateName, 3), separate(&root,"Nested",2);
    Node total(nullptr,"Sum",1);
    duplicate.values[0]=3;
    duplicate.counts[0]=1;
    group.counts[7]=65535;
    duplicate.counts[7]=2;
    duplicate.values[7]=5;
    sumChildren(&total,&root);
    assert(total.children.getSize()==2 && total.children.m_data[1]->type==2);
    auto* merged=total.children.m_data[0];
    assert(merged->parent==&total && merged->type==1 && merged->name==group.name);
    assert(merged->children.getSize()==1 && merged->children.m_data[0]!=total.children.m_data[1]);
    assert(merged->values[0]==4 && merged->counts[0]==2 && merged->values[7]==5 && merged->counts[7]==1);
    auto tree = [&](float scale) {
        hkArray<char> output;
        hkOstream stream(output);
        writeTree(&stream,&total,0,scale);
        return std::string(output.m_data,output.getSize());
    };
    auto values=tree(0.5f);
    assert(values.find("Group ( 2.0)")==0 && values.find("\t\t\t       4.000: ")!=std::string::npos);
    assert(values.find("      10.000\n\tNested")!=std::string::npos && values.find("       0.000\nNested")!=std::string::npos);
    assert(tree(1).find("Group (4)")==0);
    total.clearChildren();
    assert(!total.children.getSize() && root.children.getSize()==3 && group.counts[7]==65535);
    // Hint 1 must choose the second "Group", not the first. The
    // unmatched Nested node is appended, never borrowed from root.
    Node target(nullptr,"Target",1);
    auto child = [&](const char* name) {
        return ::new (heap.blockAlloc(sizeof(Node))) Node(&target, name, 1);
    };
    auto* first=child("Group");
    auto* second=child("Group");
    auto* absent=child("Other");
    first->values[3]=10; second->values[3]=20;
    absent->values[3]=8; absent->counts[3]=2;
    target.values[3]=4; target.counts[3]=5;
    leaf.values[0]=6; leaf.counts[0]=5;
    mergeTrees(&target,&root,3,0,0.25f);
    assert(target.values[3]==1 && !target.counts[3] && target.children.getSize()==4);
    assert(first->values[3]==3.25f && second->values[3]==7.25f);
    assert(first->counts[3]==1 && second->counts[3]==1 && !second->children.getSize());
    assert(absent->values[3]==2 && !absent->counts[3]);
    auto* nested=first->children.m_data[0];
    assert(nested!=&leaf && nested->parent==first && nested->values[3]==4.5f && nested->counts[3]==5);
    assert(target.children.m_data[3]!=&separate && target.children.m_data[3]->type==2);
    first->values[7]=8; first->counts[7]=22; first->values[6]=10;
    mergeTrees(&target,&root,7,1,0.5f);
    assert(first->values[7]==4 && first->counts[7]==0 && first->values[6]==11.5f && first->counts[6]==2);
    assert(first->values[3]==3.25f && target.children.getSize()==4);
    target.clearChildren();
    assert(root.children.getSize()==3 && group.children.m_data[0]==&leaf);
    releaseBuffer(group.children);
    releaseBuffer(root.children);
    hkMemoryRouter::replaceInstance(nullptr);
}

static void checkMonitorIndent() {
    struct DebugHeap : bhkMemoryAllocator {
        int allocations=0, growth=0, releases=0;
        void* bufAlloc(int& bytes) override {
            ++allocations;
            return bhkMemoryAllocator::bufAlloc(bytes);
        }
        void* bufRealloc(void* p, int before, int& bytes) override {
            assert(before==64 && bytes==128);
            ++growth;
            return bhkMemoryAllocator::bufRealloc(p,before,bytes);
        }
        void bufFree(void* p, int bytes) override {
            assert(bytes==64 || bytes==128);
            ++releases;
            bhkMemoryAllocator::bufFree(p,bytes);
        }
    } debug;
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.setDebug(&debug);
    hkMemoryRouter::replaceInstance(&router);
    FUN_00e108b0 initial;
    assert(initial.data && !initial.data[0] && initial.size==1 && initial.capacity==64);
    initial.clearAndFree();
    assert(debug.allocations==1 && debug.releases==1 && !debug.growth);
    for (bool early : {false,true}) {
        struct Timer { const char* tag; unsigned a,b; };
        static_assert(sizeof(Timer)==12);
        Timer commands[66]{};
        for (int i=0;i<66;++i) commands[i]={i<33 ? "T x" : "E x",1,2};
        if (early) commands[33].tag="?";
        DumpFrame frame{};
        frame.heading="test";
        frame.end=sizeof(commands);
        DumpFrames frames{&frame,1,1};
        DumpState state{&frames,1,1,reinterpret_cast<char*>(commands),sizeof(commands),sizeof(commands),1,0};
        int before=debug.releases;
        hkArray<char> result;
        {
            hkOstream out(result);
            state.hkMonitorStreamAnalyzer_writeRawStatistics(&out);
        }
        assert(debug.releases>before && debug.allocations==debug.releases);
        assert(debug.growth==(early ? 2 : 1));
        assert(result.getSize()>0 && std::strstr(result.m_data,"StatisticsDumpInfo("));
        char spaces[65];
        std::memset(spaces,' ',64);
        spaces[64]=0;
        const char* deepest=std::strstr(result.m_data,spaces);
        assert(deepest && !std::strncmp(deepest+64,"TimerBegin(",11));
        assert((std::strstr(result.m_data,"\nTimerEnd(")==nullptr)==early);
    }
    hkMemoryRouter::replaceInstance(nullptr);
}

static void checkArrayWriter() {
    struct WriterHeap : bhkMemoryAllocator {
        int headers = 0, writers = 0, buffers = 0;
        void blockFree(void* p, int n) override {
            if (n == 12) ++headers;
            if (n == 20) ++writers;
            bhkMemoryAllocator::blockFree(p, n);
        }
        void bufFree(void* p, int n) override {
            ++buffers;
            bhkMemoryAllocator::bufFree(p, n);
        }
    } heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    {
        char bytes[] = "abc!?";
        hkArray<char> buffer(bytes, 3, 4);
        {
            hkOstream stream(buffer);
            hkStreamWriter* w = stream.m_writer;
            assert(w->getClassType() == &g_01268ad8 && w->isOk() && w->seekTellSupported());
            assert(w->getReferenceCount() == 1 && w->m_memSizeAndFlags == 20);
            assert(w->tell() == 3 && !bytes[3] && bytes[4] == '?');
            assert(w->write("de", 2) == 2 && buffer.getSize() == 5 && buffer.m_data != bytes);
            assert(w->seek(3, hkStreamWriter::STREAM_END) == HK_SUCCESS && w->tell() == 2);
            assert(w->write("X", 1) == 1 && !std::strcmp(buffer.m_data, "abXde"));
            assert(w->seek(-4, hkStreamWriter::STREAM_CUR) == HK_FAILURE && w->tell() == 3);
            assert(w->seek(12, hkStreamWriter::STREAM_SET) == HK_SUCCESS && w->tell() == 12);
            assert(buffer.getSize() == 12 && buffer.getCapacity() >= 13);
            for (int i = 5; i <= 12; ++i) assert(!buffer.m_data[i]);
        }
        assert(heap.writers == 1 && !heap.headers && buffer.getSize() == 12);
        hkArrayStreamWriter writer(&buffer, 1);
        assert(writer.tell() == 12);
        writer.Reset();
        assert(!writer.tell() && !buffer.getSize() && !buffer.m_data[0]);
    }
    int released = heap.buffers;
    {
        auto* owned = ::new (heap.blockAlloc(12)) hkArray<char>();
        hkArrayStreamWriter writer(owned, 0);
        assert(!writer.tell() && !owned->getSize() && !owned->m_data[0]);
    }
    assert(heap.headers == 1 && heap.buffers == released + 1);
    hkMemoryRouter::replaceInstance(nullptr);
}

static void checkBuffers() {
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    alignas(16) char text[512];
    std::memset(text, 0, sizeof(text));
    hkReferencedObject* owned = new hkOstream(text, sizeof(text));
    assert(heap.pending == 12 && owned->m_memSizeAndFlags == 12);
    owned->removeReferenceLockUnchecked();
    assert(!heap.pending);
    for (int pattern : {0, 0xff}) {
        std::memset(text, pattern, sizeof(text));
        {
            hkErrStream stream(text, sizeof(text));
            auto* writer = stream.m_writer;
            assert(static_cast<void*>(writer) == text + 480);
            assert(writer->getReferenceCount() == (pattern ? 2 : 1));
            assert(writer->m_memSizeAndFlags == (pattern ? 0xffff : 0));
            assert(!std::strcmp(stream.getClassType()->m_name, "hkOstream"));
            assert(stream.getClassType()->m_objectSize == 12);
            assert(!std::strcmp(writer->getClassType()->m_name, "hkBufferedStreamWriter"));
            assert(writer->getClassType()->m_objectSize == 28);
            assert(writer->isOk() && writer->seekTellSupported());
            char input[500];
            std::memset(input, 'x', sizeof(input));
            assert(writer->write(input, sizeof(input)) == 479);
            assert(!writer->isOk() && writer->tell() == 479);
            assert(!std::memcmp(input, text, 479) && !text[479]);
            assert(writer->seek(19, hkStreamWriter::STREAM_END) == HK_SUCCESS && writer->tell() == 460);
            assert(writer->seek(20, hkStreamWriter::STREAM_CUR) == HK_FAILURE && writer->tell() == 479);
            assert(writer->seek(-1, hkStreamWriter::STREAM_SET) == HK_FAILURE && writer->tell() == 0);
        }
        short refs;
        std::memcpy(&refs, text + 486, sizeof(refs));
        assert(refs == 1 && !heap.pending);
        for (int i = 508; i < 512; ++i)
            assert(static_cast<unsigned char>(text[i]) == pattern);
    }
    {
        hkOstream stream(text, 4, false);
        assert(heap.pending == 28);
        assert(stream.m_writer->write("abcd!", 5) == 4);
        assert(!std::memcmp(text, "abcd", 4));
    }
    assert(!heap.pending);
    Sink sink;
    {
        hkBufferedStreamWriter writer(&sink, 4);
        assert(heap.pending == 84 && sink.getReferenceCount() == 2);
        assert(!(reinterpret_cast<unsigned>(writer.m_buffer) & 63));
        assert(writer.write("abcdef", 6) == 4 && writer.m_position == 4);
        assert(sink.position == 2 && writer.tell() == 6);
        sink.allowance = 20;
        writer.flush();
        assert(!writer.m_position && !std::memcmp(sink.log, "ababcd", 6));
        assert(writer.write("Z", 1) == 1);
        assert(writer.seek(0, hkStreamWriter::STREAM_SET) == HK_SUCCESS);
        assert(sink.log[6] == 'Z' && writer.tell() == 0);
    }
    assert(sink.flushes == 2 && sink.getReferenceCount() == 1 && !heap.pending);
    hkMemoryRouter::replaceInstance(nullptr);
}

static void testBufferCompare() {
    Heap heap;
    hkMemoryRouter router;
    router.setTemp(&heap);
    hkMemoryRouter::replaceInstance(&router);
    {
        hkStringBuf buf;
        static_assert(sizeof(buf) == 0x8c && sizeof(CompareBuf::R) == 1);
        for (const char* left : {"", "A", "AZ", "\x7f", "\xff"}) {
            std::strcpy(buf.m_string.m_data, left);
            buf.m_string.m_iElementCount = std::strlen(left) + 1;
            for (const char* right : {"", "A", "AZ", "\x80", "\xff"}) {
                int order = std::strcmp(left, right);
                assert(CompareBuf::StringBufCompare(&buf, nullptr, reinterpret_cast<unsigned>(right))
                       == (order > 0) - (order < 0));
                struct { CompareBuf::R result; unsigned char guard; } out = {false, 0xa5};
                assert(CompareBuf::StringBufIsLessThan(&buf, nullptr, &out.result, reinterpret_cast<int>(right))
                       == &out.result);
                assert(out.result.value == (order < 0) && out.guard == 0xa5);
            }
        }
    }
    hkMemoryRouter::replaceInstance(nullptr);
}

static void testOwnedStrings() {
    struct StringHeap : Heap {
        void blockFree(void* base, int bytes) override {
            assert(*static_cast<unsigned*>(base) == 0);
            Heap::blockFree(base, bytes);
        }
    } heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    for (const char* tag : {"", "__types__", "__classnames__", "\xff" "abc"}) {
        char* copy = hkString_strDup_00cb1410(tag);
        unsigned size = std::strlen(tag) + 1;
        assert(copy != tag && !std::memcmp(copy, tag, size));
        const auto* p = reinterpret_cast<unsigned*>(copy);
        assert(p[-4] == reinterpret_cast<unsigned>(&heap) && p[-3] == size);
        assert(heap.pending == 16 + size);
        hkString_strFree(reinterpret_cast<int>(copy));
        assert(!heap.pending);
        const int length = static_cast<int>(size - 1);
        for (int limit : {0, 1, length, length + 2}) {
            const int used = limit < length ? limit : length;
            char* clipped = hkString_strNdup(tag, limit, heap);
            assert(clipped != tag && !std::memcmp(clipped, tag, used));
            assert(clipped[used] == 0 && heap.pending == 16 + used + 1);
            hkString_strFree(clipped, heap);
            assert(!heap.pending);
        }
    }
    hkMemoryRouter::easyFree(heap, nullptr);
    alignas(4) char borrowed[] = "monitor";
    unsigned slot = reinterpret_cast<unsigned>(borrowed);
    FnvHkTagged::assign(&slot, borrowed, 0);
    assert(FnvHkTagged::read(&slot) == borrowed && !heap.pending);
    FnvHkTagged::release(&slot);
    assert(!slot && !heap.pending);
    FnvHkTagged::construct(&slot, borrowed);
    const unsigned saved = slot;
    assert((slot & 1) && heap.pending == 24);
    FnvHkTagged::assign(&slot, FnvHkTagged::read(&slot), 0);
    assert(slot == saved && heap.pending == 24);
    FnvHkTagged::assign(&slot, borrowed, 3);
    assert(!std::strcmp(FnvHkTagged::read(&slot), "mon") && heap.pending == 20);
    FnvHkTagged::release(&slot);
    FnvHkTagged::release(&slot);
    assert(!slot && !heap.pending);
    struct CopyHeap : bhkMemoryAllocator {
        int live = 0;
        void* blockAlloc(int bytes) override {
            assert(bytes == 24);
            ++live;
            return bhkMemoryAllocator::blockAlloc(bytes);
        }
        void blockFree(void* ptr, int bytes) override {
            assert(bytes == 24 && live > 0);
            --live;
            bhkMemoryAllocator::blockFree(ptr, bytes);
        }
    } copies;
    router.setHeap(&copies);
    FnvHkStats::Name temp, stored;
    temp.init(borrowed);
    stored.copy(temp);
    assert(copies.live == 2 && stored.tagged != temp.tagged);
    temp.release();
    assert(!temp.tagged && copies.live == 1);
    assert(!std::strcmp(FnvHkTagged::read(&stored.tagged), borrowed));
    stored.release();
    assert(!copies.live);
    hkMemoryRouter::replaceInstance(nullptr);
}

#include "hk_statistics_smoke.inl"

static void testStringMap() {
    struct MapHeap : bhkMemoryAllocator {
        int allocs = 0, frees = 0;
        void* blockAlloc(int bytes) override {
            assert(bytes == (allocs ? 384 : 192));
            ++allocs;
            return bhkMemoryAllocator::blockAlloc(bytes);
        }
        void blockFree(void* p, int bytes) override {
            assert(bytes == (frees ? 384 : 192));
            ++frees;
            bhkMemoryAllocator::blockFree(p, bytes);
        }
    } heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    FnvHkStringMap map;
    map.operations = 0xdeadbeef;
    map.init(0);
    int result = 77;
    assert(map.first() == 16 && map.get("", &result) == 1 && result == 77);
    assert(map.remove("missing") == 1 && map.getOrDefault("", -2) == -2);
    map.insert("\xff", 1);
    map.insert("?", 2);
    map.insert("O", 3);
    assert(map.words[15] == 0x7fffffff && map.find("?") == 0 && map.find("O") == 1);
    assert(!map.remove("\xff") && map.find("?") == 15 && map.find("O") == 0);
    assert(map.getOrInsert("Aa", 4) == 4 && map.getOrInsert("Aa", 5) == 4);
    map.insert("BB", 5); // same hash as Aa
    for (const char* k : {"", "c", "d", "e"})
        map.insert(k, -1);
    assert(map.mask == 15 && map.count == 8);
    char replacement[] = "Aa";
    map.insert(replacement, 6);
    assert(map.mask == 31 && map.count == 8 && map.keyAt(map.find("Aa")) == replacement);
    assert(!map.get("Aa", &result) && result == 6);
    map.removeAt(map.find("Aa"));
    assert(map.getOrDefault("BB", 0) == 5);
    int seen = 0;
    char flag[] = {0, 42};
    for (int i = map.first(); *map.valid(flag, i); i = map.next(i)) {
        assert(map.find(map.keyAt(i)) == i);
        ++seen;
    }
    assert(!flag[0] && flag[1] == 42 && seen == 7);
    auto* before = map.words;
    map.clear();
    assert(map.words == before && map.count == 0 && map.first() == 32);
    map.release();
    assert(heap.allocs == 2 && heap.frees == 2 && map.operations == 0xdeadbeef);
    hkMemoryRouter::replaceInstance(nullptr);
}

namespace BinaryNamesTest {
unsigned __fastcall ComputeSignature(const hkClass* type, void*, int flags) {
    assert(type && !flags);
    return 0x11223344;
}
static unsigned char output[512];
static int cursor;
static int __fastcall append(void*, void*, const void* bytes, int n) {
    assert(n > 0 && n <= int(sizeof(output)) - cursor);
    std::memcpy(output + cursor, bytes, n);
    cursor += n;
    return n;
}
static int __fastcall tell(void*, void*) { return cursor; }

static void test() {
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    void* vtable[9] = {};
    vtable[4] = reinterpret_cast<void*>(&append);
    vtable[8] = reinterpret_cast<void*>(&tell);
    auto* dispatch = vtable;
    char name1[] = "Aa", name2[] = "Aa", collision[] = "BB";
    hkClass classes[3]{};
    classes[0].m_name = name1;
    classes[1].m_name = name2;
    classes[2].m_name = collision;
    ThisEntry data[] = {{0, classes}, {0, classes + 1}, {0, &g_0126ee20}, {0, classes + 2}};
    Origin start{23};
    for (unsigned char reverse : {0, 1}) {
        cursor = start.start;
        Src src{};
        src.clock1c = reinterpret_cast<ClockObj*>(&dispatch);
        src.names.init(0);
        src.flag4c = reverse;
        exercise(&src, {data, 4}, &start);
        assert(src.names.count == 6);
        int offset = 0;
        const hkClass* expected[] = {&g_0126cae8, &g_0126ca58, &g_0126cab8, &g_0126ca88, classes, classes + 2};
        for (auto* type : expected) {
            unsigned sig;
            const auto* p = output + start.start + offset;
            std::memcpy(&sig, p, sizeof(sig));
            assert(sig == (reverse ? 0x44332211u : 0x11223344u) && p[4] == 9);
            offset += 5;
            assert(src.names.getOrDefault(type->getName(), -1) == offset);
            const auto length = std::strlen(type->getName()) + 1;
            assert(!std::memcmp(p + 5, type->getName(), length));
            offset += int(length);
        }
        assert(src.names.keyAt(src.names.find(name2)) == name1);
        assert(src.names.getOrDefault("absent", -1) == -1);
        assert(start.start + offset == cursor);
        src.names.release();
    }
    hkMemoryRouter::replaceInstance(nullptr);
}
}

static __declspec(noinline) void countWithoutWriting(hkStreamWriter& stream) {
    assert(stream.isOk() && stream.seekTellSupported() && stream.tell() == 0);
    assert(stream.write(nullptr, 12) == 12 && stream.tell() == 12);
    assert(stream.seek(5, hkStreamWriter::STREAM_END) == HK_SUCCESS && stream.tell() == 7);
    assert(stream.seek(-9, hkStreamWriter::STREAM_CUR) == HK_SUCCESS && stream.tell() == -2);
    assert(stream.seek(0, hkStreamWriter::STREAM_END) == HK_SUCCESS && stream.tell() == 12);
    assert(stream.seek(43, hkStreamWriter::STREAM_SET) == HK_SUCCESS && stream.tell() == 43);
    assert(stream.seek(-4, hkStreamWriter::STREAM_END) == HK_SUCCESS && stream.tell() == 47);
    assert(stream.write(nullptr, -1) == -1 && stream.tell() == 46);
    stream.flush();
    assert(stream.seek(INT_MAX, hkStreamWriter::STREAM_SET) == HK_SUCCESS);
    assert(stream.write(nullptr, 1) == 1 && stream.tell() == INT_MIN);
    assert(stream.seek(0, hkStreamWriter::STREAM_END) == HK_SUCCESS && stream.tell() == INT_MAX);
}

namespace TreeActivation {
static void testRecords(hkMemoryAllocator& heap) {
    FUN_00cb18f0_t map{0, 0, -1};
    map.rehash(heap, 8);
    char tags[] = "ELMNOPSTlp?X";
    static const int sizes[] = {3, 4, 2, 1, 4, 1, 3, 3, 3, 1, 1, 1};
    int records[48] = {9};
    int n = 1;
    for (int i = 0; i < 12; ++i) {
        records[n] = reinterpret_cast<int>(&tags[i]);
        if (sizes[i] == 4)
            records[n + 3] = 0x1000 + i;
        n += sizes[i];
    }
    ProcessRecords(reinterpret_cast<unsigned char*>(records),
                   reinterpret_cast<unsigned char*>(records + n), &map);
    assert(map.m_iValueAfterStandIn == 13 && map.m_iPairCount == 31);
    int out;
    for (int i = 0; i < 11; ++i) {
        int key = reinterpret_cast<int>(&tags[i]);
        assert(!LookupBucketValue(&map, 0, key, &out) && out == key);
    }
    assert(!LookupBucketValue(&map, 0, 0x1001, &out) && out == 0x1001);
    assert(!LookupBucketValue(&map, 0, 0x1004, &out) && out == 0x1004);
    assert(LookupBucketValue(&map, 0, 9, &out));
    assert(LookupBucketValue(&map, 0, reinterpret_cast<int>(&tags[11]), &out));
    map.release(heap);
}

static void test() {
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    FUN_00d08940_shell owner{};
    auto& map = owner.activated;
    map.m_iPairCount = -1;
    int out = 29;
    assert(LookupBucketValue(&map, 0, 0, &out) == 1 && out == 29);
    int words[16];
    for (int& w : words) w = -1;
    map = {reinterpret_cast<int>(words), 2, 7};
    // Hash to slot seven and wrap to zero on the second key.
    words[14] = 0x70;
    words[15] = 0;
    words[0] = 0xf0;
    words[1] = 99;
    assert(!LookupBucketValue(&map, 0, 0x70, &out) && !out);
    assert(!LookupBucketValue(&map, 0, 0xf0, &out) && out == 99);
    assert(LookupBucketValue(&map, 0, 0x170, &out) == 1 && out == 99);
    map.m_iValueAfterStandIn |= 0x80000000u;
    const auto keyToInsert = reinterpret_cast<const char*>(0x170);
    owner.hkpAabbTreeWorldManager_queueActivated(reinterpret_cast<const char*>(0x70));
    owner.hkpAabbTreeWorldManager_queueActivated(reinterpret_cast<const char*>(0xf0));
    assert(words[15] == 0 && words[1] == 99);
    owner.hkpAabbTreeWorldManager_queueActivated(keyToInsert);
    assert(!LookupBucketValue(&map, 0, 0x170, &out) && out == 1);
    assert(!map.insert(heap, 0x170, 55));
    assert(map.insert(heap, 0x1f0, 88));
    assert(map.m_iPairCount == 7);
    assert(map.insert(heap, 0x270, 9));
    assert(map.m_iPairCount == 15 && map.m_iValueAfterStandIn == 5);
    assert(!LookupBucketValue(&map, 0, 0x170, &out) && out == 55);
    assert(words[14] == 0x70 && words[1] == 99);
    map.release(heap);
    map = {reinterpret_cast<int>(words), int(0x80000004u), 7};
    map.release(heap);
    for (int i = 0; i < 16; i += 2) assert(words[i] == -1);
    assert(words[1] == 99 && map.m_iValueAfterStandIn == INT_MIN);
    testRecords(heap);
    hkMemoryRouter::replaceInstance(nullptr);
}
}

namespace OffsetTest {
struct Sink final : hkStreamWriter {
    int offset = 34;
    hkBool isOk() const override { return false; }
    int write(const void*, int length) override { offset += length; return length; }
    int tell() const override { return offset; }
};

static hkClass type{}, converted{}, source{}, copy{};

struct Record : FUN_00e04920_cls {
    Record() : FUN_00e04920_cls(fnvHkHostLayout, fnvHkHostLayout, 2) {}
    int calls = 0;
    Sink* stream;
    void* output;
    int mode;

    int hkObjectCopier_copyObject(unsigned data, unsigned klass, unsigned sink, unsigned destination, unsigned reloc) override {
        auto* w = reinterpret_cast<hkStreamWriter*>(sink);
        assert(klass == unsigned(&type) && destination == unsigned(mode ? &converted : &type));
        assert(w->tell() == 34);
        if (mode == 2 && !calls) {
            assert(data == unsigned(&copy) && w == stream && reloc != unsigned(output));
            auto* frame = reinterpret_cast<FnvHkRelocationFrame*>(reloc);
            for (const auto& lane : frame->lanes)
                assert(!lane.data && !lane.count && lane.capacity == 0x80000000u);
            assert(!frame->pool);
        } else {
            assert(data == unsigned(&source) && reloc == unsigned(output));
            assert((w != stream) == (mode == 2));
        }
        ++calls;
        return w->write(nullptr, 8);
    }
};

static void test() {
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.stack().m_next = DeepTest::stack;
    router.setTemp(&heap);
    hkMemoryRouter::replaceInstance(&router);
    char ordinary[] = "hkClassMember", special[] = "hkClass";
    auto target = fnvHkHostLayout;
    target.m_bLittleEndian ^= 1;
    for (int mode : {0, 1, 2}) {
        converted.m_name = mode == 2 ? special : ordinary;
        FnvHkRelocationFrame frame;
        fnvHkInitRelocations(&frame);
        Sink sink;
        Record rec;
        rec.mode = mode;
        rec.stream = &sink;
        rec.output = &frame;
        hkPlatformObjectWriter writer(mode ? target : fnvHkHostLayout);
        assert(writer.copier->flags == 2 && writer.copier->m_flag14 == (mode != 0));
        assert(&writer.layout() == &writer.copier->output);
        assert(bool(writer.cache) == (mode != 0));
        if (writer.cache) {
            writer.cache->copies.insert(heap, int(&type), int(&converted));
            writer.cache->copies.insert(heap, int(&source), int(&copy));
        }
        auto* original = writer.copier;
        writer.copier = &rec;
        int result = writer.writeObject(&sink, &source, &type, &frame);
        writer.copier = original;
        assert(rec.calls == 1 + int(mode == 2));
        assert(sink.offset == 42 && result == (mode != 2));
        assert(!writer.writeRaw(&sink, nullptr, 3) && sink.offset == 45);
        fnvHkReleaseRelocations(&frame);
    }
    {
        hkPlatformObjectWriter writer(target);
        auto& cache = *writer.cache;
        cache.copies.insert(heap, int(&source), 0);
        assert(!cache.resolve(&source, writer.layout()) && !cache.roots.getSize());
        auto* one = cache.resolve(&type, writer.layout());
        assert(one && one != &type && one->m_objectSize == 1 && type.m_objectSize == 0);
        one->m_objectSize = 37;
        assert(cache.resolve(&type, writer.layout()) == one && cache.roots.getSize() == 1);
        fnvHkComputeOffsets(writer.layout(), one, cache.processed, 1);
        assert(one->m_objectSize == 37);
        auto* two = cache.resolve(&converted, writer.layout());
        assert(two != one && cache.roots.getSize() == 2 && two->m_objectSize == 1);
        cache.copies.insert(heap, int(&copy), int(&two->m_objectSize));
    }
    PackPointerMap links{{0, 0, -1}};
    links.rehash(heap, 8);
    assert(links.LookupHashEntry(int(&type), -1) == -1);
    links.insert(&type, 0);
    assert(links.LookupHashEntry(int(&type), -1) == 0);
    links.release(heap);
    DeepTest::count = 0;
    chasePointers(&DeepTest::root, &DeepTest::type, nullptr);
    assert(DeepTest::count == 1);
    hkMemoryRouter::replaceInstance(nullptr);
}
}

static void testWriterSections() {
    hkOffsetOnlyStreamWriter offset;
    countWithoutWriting(offset);
    assert(offset.m_eofOffset == INT_MAX);
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    FnvHkWriterSections w{};
    w.tagIndices.init(0);
    w.classes.init(0);
    auto* base = &g_012691c8;
    auto* derived = &g_01268748;
    int original, resolved;
    char scratch[] = "__data__";
    assert(w.findSectionFor(&original, derived, scratch) == 0);
    scratch[0] = '!';
    assert(!std::strcmp(w.tags.data[0], fnvHkDataTag));
    assert(w.tagIndices.keyAt(w.tagIndices.find(fnvHkDataTag)) == w.tags.data[0]);
    assert(w.addSection(fnvHkDataTag) == 0 && w.tags.count == 1);
    w.setSectionForClass(base, fnvHkTypesTag);
    assert(w.findSectionFor(&original, derived, "unused") == 1);
    w.setSectionForClass(derived, fnvHkClassNamesTag);
    assert(w.findSectionFor(&original, derived, "unused") == 2);
    int slots[4] = {-1, -1, -1, -1};
    const int i = (reinterpret_cast<unsigned>(&original) >> 4) & 1;
    slots[2 * i] = reinterpret_cast<int>(&original);
    slots[2 * i + 1] = 0;
    w.pointers = {slots, 1, 1};
    w.addPendingWrite(&resolved, &g_0126cae8, &original, derived, "unused");
    w.addPendingWrite(&original, derived, &resolved, base, "unused");
    assert(w.pending.count == 2 && w.objectCount == 1 && w.classCount == 1);
    auto* p = w.pending.data;
    assert(p->object == &resolved && p->type == &g_0126cae8);
    assert(p->original == &original && p->originalType == derived);
    assert(p->section == 0 && p->offset == -1 && p[1].section == 1 && p[1].offset == -1);
    assert(w.tags.count == 3 && w.tagIndices.count == 3);
    for (int n = 0; n < w.tags.count; ++n)
        hkMemoryRouter::easyFree(heap, w.tags.data[n]);
    w.classes.release();
    w.tagIndices.release();
    heap.bufFree(w.tags.data, w.tags.capacity * sizeof(char*));
    heap.bufFree(w.pending.data, w.pending.capacity * sizeof(FnvHkPendingWrite));
    hkMemoryRouter::replaceInstance(nullptr);
}

static unsigned position, padding;
static unsigned __fastcall tellPosition(void*, void*) { return position; }
static void __fastcall capturePadding(void*, void*, void* p, unsigned n) {
    assert(!padding && n);
    for (unsigned i = 0; i < n; ++i)
        assert(static_cast<unsigned char*>(p)[i] == 0xff);
    padding = n;
}

static void testBinaryArrays() {
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    FUN_00dbd820_pair borrowed{1, 2};
    FUN_00dbd820_cls pairs{&borrowed, 1, 0x80000001u};
    pairs.AppendPair({3, 4});
    pairs.AppendPair({5, 6});
    assert(pairs.m_data != &borrowed && pairs.m_iElementCount == 3);
    for (unsigned i = 0; i < 3; ++i)
        assert(pairs.m_data[i].first == 2*i+1 && pairs.m_data[i].second == 2*i+2);
    heap.bufFree(pairs.m_data, pairs.m_flags * sizeof(borrowed));

    SectionTagsPrivate::Writer writer{};
    SectionTagsPrivate::Context context{};
    const char* tags[] = {"x", "0123456789abcdefghi", "0123456789abcdefghi_more"};
    writer.tags = tags;
    for (int n : {1, 2, 3, 1}) {
        writer.tagCount = n;
        writer.hkBinaryPackfileWriter_fillSectionTags(&context);
        auto& arr = context.headers;
        assert(arr.size == n && arr.getCapacity() >= n);
        for (int i = 0; i < n; ++i) {
            unsigned char expected[48];
            std::memset(expected, 0xff, sizeof(expected));
            if (i == 0) {
                expected[0] = 'x';
                std::memset(expected + 1, 0, 18);
            } else
                std::memcpy(expected, tags[i], 19);
            assert(!std::memcmp(&arr.data[i], expected, sizeof(expected)));
        }
    }
    heap.bufFree(context.headers.data, context.headers.getCapacity() * 48);
    void* slots[9] = {};
    slots[4] = reinterpret_cast<void*>(&capturePadding);
    slots[8] = reinterpret_cast<void*>(&tellPosition);
    void** table = slots;
    for (unsigned alignment : {4u, 16u, 32u, 64u, 128u}) {
        for (position = 0; position <= alignment; ++position) {
            padding = 0;
            padUp(reinterpret_cast<S00dbcdd0_Obj*>(&table), alignment);
            assert(padding == ((0u - position) & (alignment - 1)));
        }
    }
    hkMemoryRouter::replaceInstance(nullptr);
}

static void testHostHeader() {
    static_assert(sizeof(hkPackfileHeader) == 64);
    static_assert(offsetof(hkPackfileHeader, m_layoutRules) == 16);
    static_assert(offsetof(hkPackfileHeader, m_contentsVersion) == 40);
    const unsigned char rules[] = {4, 1, 0, 1};
    assert(!hkString_memCmp(fnvHkHostBytes(), rules, 4));
    assert(!std::strcmp(hkVersionUtil_getCurrentVersion(), "Havok-7.1.0-r1"));
    hkPackfileHeader header;
    auto* bytes = reinterpret_cast<unsigned char*>(&header);
    std::memcpy(bytes + 16, rules, 4);
    std::memcpy(bytes + 40, "Havok-7.1.0-r1", sizeof("Havok-7.1.0-r1"));
    const char* error = nullptr;
    assert(hkNativePackfileUtils_validatePackfileHeader(&header, &error) == 0 && !error);
    const char* messages[] = {"pointer size", "endian", "padding", "empty base"};
    for (int i = 0; i < 4; ++i) {
        bytes[16+i] ^= 1;
        assert(hkString_memCmp(fnvHkHostBytes(), bytes + 16, 4) != 0);
        assert(hkNativePackfileUtils_validatePackfileHeader(&header, &error) == 1);
        assert(std::strstr(error, messages[i]));
        bytes[16+i] ^= 1;
    }
    bytes[40] = 'X';
    assert(hkNativePackfileUtils_validatePackfileHeader(&header, &error) == 1);
    assert(std::strstr(error, "not up to date"));
    bytes[40] = 0xff;
    assert(hkNativePackfileUtils_validatePackfileHeader(&header, &error) == 1);
    assert(std::strstr(error, "too old"));
    header.m_magic = 0;
    assert(hkNativePackfileUtils_validatePackfileHeader(&header, nullptr) == 1);
    assert(hkNativePackfileUtils_validatePackfileHeader(nullptr, nullptr) == 1);
}

static void testRelocationCleanup() {
    struct Guarded {
        unsigned left;
        FnvHkRelocationFrame frame;
        unsigned right;
    } storage{0x12345678, {}, 0xbaadf00d};
    auto& frame = storage.frame;
    struct CleanupHeap : bhkMemoryAllocator {
        FnvHkRelocationFrame* frame;
        void* expected[8];
        int sizes[8];
        int frees, arrayFrees;
        void blockFree(void* p, int n) override {
            assert(frees < 8 && expected[frees] == p && sizes[frees] == n);
            ++frees;
            bhkMemoryAllocator::blockFree(p, n);
        }
        void bufFree(void* p, int n) override {
            assert(arrayFrees < 4);
            auto& lane = frame->lanes[3-arrayFrees];
            assert(lane.data == p && lane.count == 0);
            ++arrayFrees;
            bhkMemoryAllocator::bufFree(p, n);
        }
    } heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    heap.frame = &frame;
    heap.frees = heap.arrayFrees = 0;
    std::memset(&frame, 0xcc, sizeof(frame));
    fnvHkInitRelocations(&frame);
    assert(!frame.pool);
    for (const auto& lane : frame.lanes)
        assert(!lane.data && !lane.count && lane.capacity == 0x80000000u);
    unsigned borrowed[4] = {9};
    frame.lanes[1] = {borrowed, 1, 0x80000001u};
    fnvHkReleaseRelocations(&frame);
    assert(!heap.frees && !heap.arrayFrees && borrowed[0] == 9);

    fnvHkInitRelocations(&frame);
    frame.pool = ::new (heap.blockAlloc(16)) FnvHkStringMap;
    frame.pool->init(0);
    // Aa and BB collide, so the two keys are visited in insertion order.
    for (int i = 0; i < 2; ++i) {
        char* s = hkString_strDup(i ? "BB" : "Aa", heap);
        frame.pool->insert(s, 123);
        heap.expected[i] = s - 16;
        heap.sizes[i] = 19;
    }
    heap.expected[2] = frame.pool->words;
    heap.sizes[2] = 192;
    heap.expected[3] = frame.pool;
    heap.sizes[3] = 16;
    for (int i = 0; i < 4; ++i) {
        int bytes = (i + 2) * (i == 1 ? 16 : 8);
        void* p = heap.bufAlloc(bytes);
        frame.lanes[i] = {p, 1, 0x40000000u | unsigned(i + 2)};
        heap.expected[7-i] = p;
        heap.sizes[7-i] = bytes;
    }
    fnvHkReleaseRelocations(&frame);
    assert(heap.frees == 8 && heap.arrayFrees == 4);
    for (const auto& lane : frame.lanes)
        assert(!lane.count && !lane.data && lane.capacity == 0x80000000u);
    assert(storage.left == 0x12345678 && storage.right == 0xbaadf00d);
    hkMemoryRouter::replaceInstance(nullptr);
}

static void testSnapshotFileWriter() {
    hkMemoryRouter router;
    bhkMemoryAllocator heap;
    hkMemoryRouter::replaceInstance(&router);
    router.setHeap(&heap);
    DAT_01268364 = FnvHavok::CreateNativeFileSystem();
    const unsigned char contents[] = {0x57, 0xe0, 0, 0x57, 0x10};
    {
        hkOstream output("writer-test.bin");
        assert(output.m_writer && output.m_writer->getReferenceCount() == 1);
        assert(output.m_writer->write(contents, sizeof(contents)) == sizeof(contents));
    }
    auto* reader = DAT_01268364->OpenReader("writer-test.bin");
    unsigned char result[sizeof(contents) + 1]{};
    assert(reader && reader->read(result, sizeof(result)) == sizeof(contents));
    assert(!std::memcmp(contents, result, sizeof(contents)));
    reader->removeReference();
    DAT_01268364->removeReference();
    DAT_01268364 = nullptr;
    hkMemoryRouter::replaceInstance(nullptr);
}

static void testMonitorRelease() {
    struct MonitorHeap : bhkMemoryAllocator {
        int released = 0;
        InplaceArray6* expected[2] = {};
        void bufFree(void* data, int bytes) override {
            assert(released < 2);
            auto* stream = expected[released++];
            assert(stream && !stream->size && stream->data == data);
            assert(bytes == (released == 1 ? 36 : 28));
            bhkMemoryAllocator::bufFree(data, bytes);
        }
    } heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    {
        MonitorPair streams;
        streams.m_monitorStreamEnds.size = 6;
        clearMonitorArray(streams.m_monitorStreamEnds);
        assert(!streams.m_monitorStreamEnds.data && !streams.m_monitorStreamEnds.size);
        assert(streams.m_monitorStreamEnds.capacityAndFlags == 0x80000000u);
    }
    assert(heap.released == 0);
    {
        MonitorPair streams;
        heap.expected[0] = &streams.m_monitorStreamEnds;
        heap.expected[1] = &streams.m_monitorStreamBegins;
        for (int n = 0; n < 2; ++n) {
            auto* stream = heap.expected[n];
            stream->capacityAndFlags = 0x40000000u | (n ? 7 : 9);
            stream->size = 3;
            stream->data = heap.blockAlloc(n ? 28 : 36);
        }
    }
    assert(heap.released == 2);
    hkMemoryRouter::replaceInstance(nullptr);
}

static void testDebuggerTracking() {
    CD2890World physics;
    assert(physics.getType() == DAT_010cb2c0 && !strcmp(physics.getType(), "Physics"));
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    {
        TrackingTest tracker;
        struct Observer {
            TrackingTest* owner;
            int* sequence;
            int index;
            static void __cdecl notify(void* object, const hkClass* klass, hkBool add,
                                       unsigned long tag, void* handle) {
                auto& self = *static_cast<Observer*>(handle);
                const int call = (*self.sequence)++;
                assert(call % 2 == self.index);
                const int event = call / 2;
                const auto& objects = self.owner->m_trackedObjects;
                assert(objects.getSize() == (event < 3 ? event + 1 : 5 - event));
                if (event < 3) {
                    assert(add && klass == &hkpWorldCinfoClass && tag == 20u + event);
                    assert(objects[event].m_ptr == object && objects[event].m_tag == tag);
                } else {
                    assert(!add && !klass && !tag);
                    if (event == 3) assert(objects[0].m_tag == 22);
                }
            }
        };
        int count = 0, first, other, unknown;
        Observer observers[] = {{&tracker, &count, 0}, {&tracker, &count, 1}};
        for (auto& o : observers) tracker.addTrackedObjectCallback(Observer::notify, &o);
        tracker.removeTrackedObject(&unknown);
        tracker.addTrackedObject(&first, &hkpWorldCinfoClass, "hkpWorldCinfo", 20);
        tracker.addTrackedObject(&other, &hkpWorldCinfoClass, nullptr, 21);
        tracker.addTrackedObject(&first, &hkpWorldCinfoClass, nullptr, 22);
        tracker.removeTrackedObject(&unknown);
        assert(count == 6);
        tracker.removeTrackedObject(&first);
        assert(tracker.m_trackedObjects[0].m_ptr == &first);
        assert(tracker.m_trackedObjects[0].m_class == &hkpWorldCinfoClass);
        tracker.removeTrackedObject(&first);
        assert(tracker.m_trackedObjects[0].m_ptr == &other);
        tracker.removeTrackedObject(&other);
        assert(!tracker.m_trackedObjects.getSize() && count == 12);
    }
    hkMemoryRouter::replaceInstance(nullptr);
}

int main() {
    checkFrames();
    checkDetails();
    checkByType();
    checkSummary();
    checkMonitorIndent();
    testMonitorRelease();
    testDebuggerTracking();
    testSnapshotFileWriter();
    testRelocationCleanup();
    testHostHeader();
    testBinaryArrays();
    testWriterSections();
    OffsetTest::test();
    TreeActivation::test();
    BinaryNamesTest::test();
    testStringMap();
    testOwnedStrings();
    testStatisticsTree();
    testBufferCompare();
    void* slots[5] = {};
    slots[4] = reinterpret_cast<void*>(&capture);
    void** table = slots;
    receiver = &table;
    struct { unsigned int header[2]; void* writer; } object = {{0, 0}, receiver};
    static_assert(sizeof(object) == sizeof(hkOstream));
    auto* out = reinterpret_cast<hkOstream*>(&object);
    const struct { int value; const char* repr; } cases[] = {
        {INT_MIN, "-2147483648"}, {-1, "-1"}, {0, "0"}, {INT_MAX, "2147483647"}
    };
    for (const auto& entry : cases) {
        expected = entry.repr;
        assert(&out->WriteInt(entry.value) == out);
    }
    expected = "(null)";
    assert(&out->ProcessAndReturnValue_00cc01c0(nullptr) == out);
    expected = "";
    assert(&out->ProcessAndReturnValue_00cc01c0("") == out);
    expected = "a%b";
    assert(&out->ProcessAndReturnValue_00cc01c0("a%b\0c") == out);
    expected = "a: -34";
    hkOstream_printf(out, "%s: %i", "a", -34);
    assert(calls == 8);
    expected = "4294967295";
    assert(&out->operator<<(UINT_MAX) == out);
    expected = "0123ABCD";
    assert(&out->operator<<(reinterpret_cast<const void*>(0x0123abcd)) == out);
    expected = "true";
    assert(WriteOstreamBool(out, nullptr, true) == out);
    expected = "false";
    assert(WriteOstreamBool(out, nullptr, false) == out);
    expected = "-32768";
    assert(WriteOstreamShort(out, nullptr, SHRT_MIN) == out);
    expected = "65535";
    assert(WriteOstreamUInt16(out, nullptr, USHRT_MAX) == out);
    expected = "1.250000";
    assert(&out->WriteFloat(1.25f) == out);
    expected = "-9223372036854775808";
    assert(WriteOstreamInt64(out, nullptr, LLONG_MIN) == out);
    expected = "18446744073709551615";
    assert(WriteOstreamUInt64(out, nullptr, ULLONG_MAX) == out);
    assert(calls == 17);
    expected = "err";
    auto* err = reinterpret_cast<hkErrStream*>(&object);
    assert(&err->operator<<("err") == err);
    checkArrayWriter();
    DeepTest::check();
    checkMemberLayouts();
    checkBuffers();
    checkClassLookup();
    const char path[] = "x.a[2].b\"\xff";
    assert(hkString_strChr(path, '.') == path + 1);
    assert(hkString_strChr(path + 2, '.') == path + 6);
    assert(hkString_strChr(path, '[') == path + 3);
    assert(hkString_strChr(path, '"') == path + 8);
    assert(hkString_strChr(path, -1) == path + 9);
    assert(hkString_strChr(path, 0x100) == path + 10);
    assert(!hkString_strChr(path, ':'));
    assert(hkString_strCmp("", "") == 0);
    assert(hkString_strCmp("a\0x", "a\0y") == 0);
    assert(hkString_strCmp("a", "ab") == -1);
    assert(hkString_strCmp("aZ", "aA") == 1);
    assert(hkString_strCmp("aa\xff", "aa\x01") == 1);
    assert(hkString_strCmp("\x7f", "\x80") == -1);
    checkDiagnostics();
    checkSymbolOutput();
    MatrixTest::check();
    QueueTest::check();
    BindingTest::check();
    HullTest::reportHullState(UINT_MAX, false);
    HullTest::reportHullState(0, true);
    assert(calls == 18 && HullTest::reports == 2);
    char buf[5] = "xxxx";
    assert(hkString_snprintf(buf, 3, "%i", 123) == 3);
    assert(!std::memcmp(buf, "123x", 4));
    assert(hkString_snprintf(buf, 3, "%i", -123) < 0);
    assert(!std::memcmp(buf, "-12x", 4));
    assert(format(buf, 5, "%s%i", "x", -12) == 4);
    assert(!std::strcmp(buf, "x-12"));
    assert(format(buf, 2, "%i", 456) < 0);
    assert(!std::memcmp(buf, "4512", 4));
    assert(format(nullptr, 0, "%s%i", "abc", -9) == 5);
}
