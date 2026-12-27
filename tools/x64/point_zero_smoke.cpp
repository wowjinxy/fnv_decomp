#include <cassert>
#include <cmath>
#include <limits>
#include <cstdio>
#include <cstring>
#include "fnv_sphere_init.h"
#include "fnv_door_point.h"
#include "NiSphereBV.h"
#include "NiMatrix3.h"

// Test only: sentinel for the table address. The table remains a strict
// link dependency. This fixture neither defines nor calls virtual methods.
int DAT_010f1854 = 123;

#include <mutex>

// Test-only records. The generated wrappers, list walk and two-hop
// lookup are production bodies. No game registry; instrument world slot 78.
template<class T> struct BSStringT {
    const T* value = nullptr;
    void Set(const T* text, int length) { assert(length == 0); value = text; }
};
struct TESFullName { const char* GetFullName() { return "Interior"; } };
struct TESWorldSpace { void** table; };
struct TESObjectCELL;
struct TESObjectREFR;
struct TeleportableReference {
    TESObjectREFR* m_pLinkedDoorReference = nullptr;
    NiPoint3 position, rotation;
    unsigned char flags = 0;
    void* GetTeleportSpace();
    TESObjectCELL* GetTeleportCell();
    void SetConnectedCellsPublic(TESObjectREFR*, bool);
    void GetTeleportCellMapName(BSStringT<char>&);
};
struct BSExtraData {
    virtual ~BSExtraData() = default;
    unsigned char cEtype;
    BSExtraData* pNext = nullptr;
    explicit BSExtraData(unsigned char id) : cEtype(id) {}
};
struct ExtraTeleport : BSExtraData {
    TeleportableReference* data;
    explicit ExtraTeleport(TeleportableReference*);
};
struct ExtraRandomTeleportMarker : BSExtraData {
    TESObjectREFR* pTeleportMarker = nullptr;
    ExtraRandomTeleportMarker() : BSExtraData(0x3B) {}
};
struct RadioReferenceData { int channels[4]; };
struct Radio : BSExtraData {
    RadioReferenceData data{};
    Radio() : BSExtraData(0x68) {}
};
static int writes;
struct TESObjectCELL : TESFullName {
    void* world = nullptr;
    void* GetParentWorldSpace() { return world; }
    bool IsInterior() { return !world; }
    bool owned = false;
    unsigned char cCellFlags = 0x25;
    int order = 0;
    bool GetOwner() { return owned; }
    void MarkAsModified(int flag) { assert(flag == 2); order = ++writes; }
    void SetTempPublic(bool);
};
using Cell = TESObjectCELL;
struct BaseExtraList {
    BSExtraData* pHead = nullptr;
    BSExtraData* GetExtraData(unsigned char);
    BSExtraData* GetExtraData(unsigned char) const;
};
struct ExtraDataList : BaseExtraList {
    BSExtraData* GetExtraData(unsigned char);
    Cell* persistent = nullptr;
    Cell* GetPersistentCell() const { return persistent; }
    TESObjectREFR* GetRandomTeleportMarker();
    TeleportableReference* GetTeleport();
};
struct FUN_004182e0_shell : ExtraDataList {
    RadioReferenceData* ExtraDataList_GetRadioData();
};
struct TestForm { virtual ~TestForm() = default; };
struct TESObjectDOOR : TestForm {
    bool automatic = false;
    bool IsAutomaticDoor() const { return automatic; }
};
struct TESObjectREFR {
    unsigned char prefix[0x40];
    Cell* pParentCell = nullptr;
    FUN_004182e0_shell m_Extra;
    ExtraDataList* GetExtraData();
    TeleportableReference* GetTeleport();
    const NiPoint3& GetLinkedDoorTeleportPosition();
    const NiPoint3& GetLinkedDoorTeleportRotation();
    void* GetSpace();
    Cell* GetParentCell() { return pParentCell; }
    TESWorldSpace* GetParentWorldSpace() {
        return pParentCell ? static_cast<TESWorldSpace*>(pParentCell->world) : nullptr;
    }
    NiPoint3 pos;
    const NiPoint3* GetPos() const { return &pos; }
    TestForm* base = nullptr;
    TestForm* BGSSaveFormBuffer_GetForm() { return base; }
    NiPoint3 angles;
    const NiPoint3& GetAngleOnReference() const { return angles; }
    NiPoint3 GetDeltaForAngle(float);
    TESObjectREFR* GetRandomTeleportMarker();
    TeleportableReference* output = nullptr;
    void GetMapNameForLocation(BSStringT<char>&);
};
#include "point_zero_bodies.inl"
#include "fnv_extra_teleport.inl"
#include "fnv_linked_door.inl"
#include "fnv_reference_space.inl"
#include "fnv_reference_map_name.inl"
#include "fnv_teleport_map_name.inl"

static bool __fastcall WorldLabel(TESWorldSpace* world, void*, BSStringT<char>* out, NiPoint3 pos)
{
    assert(world->table[78] == reinterpret_cast<void*>(&WorldLabel));
    assert(pos.x == 3 && pos.y == -7 && pos.z == 9);
    out->Set("Exterior", 0);
    return true;
}

static void CheckCells()
{
    TESObjectREFR origin, dest;
    TeleportableReference data;
    BSStringT<char> name;
    data.GetTeleportCellMapName(name);
    assert(!*name.value);
    data.m_pLinkedDoorReference = &dest;
    name.value = "old";
    data.GetTeleportCellMapName(name);
    assert(!*name.value);
    Cell a, b;
    origin.pParentCell = &a;
    dest.pParentCell = &b;
    data.GetTeleportCellMapName(name);
    assert(!strcmp(name.value, "Interior"));
    void* table[79]{};
    table[78] = reinterpret_cast<void*>(&WorldLabel);
    TESWorldSpace world{table};
    b.world = &world;
    dest.pos.x = 3; dest.pos.y = -7; dest.pos.z = 9;
    data.GetTeleportCellMapName(name);
    assert(!strcmp(name.value, "Exterior"));
    a.owned = b.owned = true;
    data.SetConnectedCellsPublic(nullptr, true);
    assert(!writes);
    data.SetConnectedCellsPublic(&origin, true);
    assert(b.order == 1 && a.order == 2 && a.cCellFlags == 0x65 && b.cCellFlags == 0x65);
    b.owned = false;
    data.SetConnectedCellsPublic(&origin, false);
    assert(writes == 3 && b.cCellFlags == 0x65 && a.cCellFlags == 0x25);
    data.m_pLinkedDoorReference = nullptr;
    data.SetConnectedCellsPublic(&origin, false);
    assert(writes == 4);
    std::puts("Win32 map labels, slot 78, owned-cell flags and notification order passed.");
}

static void CheckDoor()
{
    TESObjectREFR door, other;
    TeleportableReference link, target;
    Radio radio;
    ExtraTeleport a(nullptr), b(&target);
    auto missing = [&] {
        assert(&door.GetLinkedDoorTeleportPosition() == &NiPoint3::ZERO);
        assert(&door.GetLinkedDoorTeleportRotation() == &NiPoint3::ZERO);
    };
    missing();
    door.m_Extra.pHead = &radio;
    assert(door.m_Extra.ExtraDataList_GetRadioData() == &radio.data);
    assert(!door.GetTeleport());
    radio.pNext = &a;
    missing();
    a.data = &link;
    assert(!link.GetTeleportSpace());
    missing();
    link.m_pLinkedDoorReference = &other;
    missing();
    other.m_Extra.pHead = &b;
    link.position.x = 12;
    target.position.x = 17;
    target.position.y = -0.0f;
    target.position.z = -73.25f;
    target.rotation.x = -23;
    struct RoutePoint { float x, y, z; };
    const auto saved = fnvDoorPoint<RoutePoint>(door.GetLinkedDoorTeleportPosition());
    assert(memcmp(&saved, &target.position, sizeof(saved)) == 0);
    target.position.x = 99;
    assert(saved.x == 17 && door.GetLinkedDoorTeleportPosition().x == 99);
    target.position.x = 17;
    assert(&door.GetLinkedDoorTeleportPosition() == &target.position);
    assert(&door.GetLinkedDoorTeleportRotation() == &target.rotation);
    assert(door.GetTeleport() == &link && door.GetTeleport()->position.x == 12);
    assert(radio.pNext == &a && a.data == &link && b.data == &target);
    Cell interior, exterior;
    int world = 0;
    exterior.world = &world;
    assert(!link.GetTeleportSpace());
    other.m_Extra.persistent = &interior;
    assert(!link.GetTeleportSpace());
    other.m_Extra.persistent = &exterior;
    assert(link.GetTeleportSpace() == &world);
    other.pParentCell = &interior;
    assert(link.GetTeleportSpace() == &interior);
    other.pParentCell = &exterior;
    assert(link.GetTeleportSpace() == &world);
    std::puts("Win32 radio/teleport chain, position, rotation, missing records and space passed.");
}

// Supply only the unresolved collaborators for 00519810 in this fixture.
// Plain C++ hooks test the generated control flow, not the hook ABI.
namespace FnvGame {
struct Setting { float v; float* Float() { return &v; } };
Setting Float34{5}, Float35{2};
}
static int allocations;
static TeleportableReference* ReferenceGetTeleportData(TESObjectREFR* door)
{
    ++allocations;
    return door->output;
}
using GetTeleportDataFn = decltype(&ReferenceGetTeleportData);
struct TestRollMatrix {
    float m_pEntry[3][3];
    void MakeZRotation(float);
};
#include "door_pair.inl"

static void CheckPair()
{
    TESObjectREFR a, b, marker;
    constexpr float pi = 3.1415927f;
    static_assert(sizeof(TestRollMatrix) == sizeof(NiMatrix3));
    for (int i = -512; i <= 512; ++i) {
        const float angle = i * (pi / 128);
        NiMatrix3 shared;
        TestRollMatrix roll;
        shared.MakeZRotation(angle);
        roll.MakeZRotation(angle);
        assert(!memcmp(&shared, &roll, sizeof(shared)));
    }
    a.angles = NiPoint3(4, 6, pi / 2);
    auto direction = [&](float angle, float x, float y) {
        NiPoint3 delta = a.GetDeltaForAngle(angle);
        assert(std::abs(delta.x - x) < 1e-6f && std::abs(delta.y - y) < 1e-6f);
        assert(delta.z == 0 && a.angles.z == pi / 2);
    };
    direction(0, 1, 0);
    direction(pi / 2, 0, -1);
    direction(pi, -1, 0);
    direction(pi * 1.5f, 0, 1);
    direction(-pi, -1, 0);
    direction(2 * pi, 1, 0);
    TESObjectDOOR normal, automatic;
    automatic.automatic = true;
    a.base = &normal;
    b.base = &automatic;
    a.pos = NiPoint3(9, 8, 7);
    b.pos = NiPoint3(1, 2, 3);
    marker.pos = NiPoint3(-3, -2, -1);
    a.angles = NiPoint3(4, 6, 0);
    b.angles = NiPoint3(5, 7, pi / 2);
    marker.angles = NiPoint3(-0.0f, -6, 2);
    TeleportableReference x, y;
    x.flags = 0x57; y.flags = 0xa9;
    ExtraTeleport attached(&x);
    auto link = [&] { TESObjectDOOR_LinkRandomTeleportDoors(&a, &b); };
    a.m_Extra.pHead = &attached;
    link();
    a.m_Extra.pHead = nullptr;
    b.m_Extra.pHead = &attached;
    link();
    assert(allocations == 0);
    b.m_Extra.pHead = nullptr;
    a.output = &x;
    link();
    assert(allocations == 2 && !x.m_pLinkedDoorReference);
    b.output = &y;
    ExtraRandomTeleportMarker tag;
    Radio radio;
    radio.pNext = &tag;
    b.m_Extra.pHead = &radio;
    assert(!b.GetRandomTeleportMarker());
    tag.pTeleportMarker = &marker;
    assert(b.GetRandomTeleportMarker() == &marker && !b.GetTeleport());
    link();
    assert(allocations == 4 && x.m_pLinkedDoorReference == &b && y.m_pLinkedDoorReference == &a);
    assert(!memcmp(&x.position, &marker.pos, 12) && !memcmp(&x.rotation, &marker.angles, 12));
    assert(std::abs(y.position.x - 9) < 1e-5f && y.position.y == 3 && y.position.z == 7);
    assert(y.rotation.x == 0 && y.rotation.y == 0 && y.rotation.z == pi);
    b.m_Extra.pHead = nullptr;
    a.m_Extra.pHead = &radio;
    link();
    assert(!memcmp(&y.position, &marker.pos, 12) && !memcmp(&y.rotation, &marker.angles, 12));
    assert(x.position.x == -101 && std::abs(x.position.y - 2) < 1e-5f && x.position.z == 3);
    assert(x.rotation.x == 0 && x.rotation.y == 0 && x.rotation.z == pi + pi / 2);
    assert(x.flags == 0x57 && y.flags == 0xa9);
    assert(radio.pNext == &tag && tag.pTeleportMarker == &marker);
    std::puts("Win32 paired doors: existing links, failed allocation, marker and offset paths passed.");
}

static void CheckUnitize()
{
    constexpr float epsilon = 1.0e-6f;
    const float below = std::nextafter(epsilon, 0.0f);
    const float above = std::nextafter(epsilon, 1.0f);
    const float inputs[] = { -0.0f, below, epsilon, -epsilon, std::numeric_limits<float>::quiet_NaN() };
    for (float value : inputs) {
        NiPoint3 v(value, 0, 0);
        v.Unitize();
        assert(!memcmp(&v, &NiPoint3::ZERO, sizeof(v)));
    }
    struct Guarded { int before; NiPoint3 v; int after; } p{37, NiPoint3(0, -above, 0), 38};
    p.v.Unitize();
    assert(p.v.x == 0 && p.v.y < -0.999999f && p.v.z == 0);
    p.v = NiPoint3(-3, 0, 4);
    p.v.Unitize();
    assert(p.v.x == -0.6f && p.v.y == 0 && p.v.z == 0.8f);
    assert(p.before == 37 && p.after == 38);
    std::puts("Win32 NiPoint3::Unitize: adjacent floats, cutoff, NaN, signed vector and guards passed.");
}

int main()
{
    CheckUnitize();
    CheckPair();
    CheckDoor();
    CheckCells();

    struct Words { unsigned int x, y, z; };
    const auto words = FnvPoint::ZeroValue<Words>();
    assert((words.x | words.y | words.z) == 0);
    unsigned char guard[14];
    memset(guard, 0x55, sizeof(guard));
    FnvPoint::CopyZero(guard + 1);
    assert(guard[0] == 0x55 && guard[13] == 0x55);
    assert(memcmp(guard + 1, &words, sizeof(words)) == 0);

    struct Record {
        unsigned before;
        const void* table;
        float center[3];
        float radius;
        unsigned after;
    } s;
    static_assert(sizeof(s) == 28);
    memset(&s, 0x55, sizeof(s));
    FnvPoint::InitUnitSphere(&s.table);
    assert(s.table == &DAT_010f1854 && s.radius == 1.0f);
    assert(memcmp(s.center, &words, sizeof(words)) == 0);
    assert(s.before == 0x55555555 && s.after == 0x55555555);
    float xyz[] = {-1.25f, -0.0f, 100.0f};
    auto* ptr = reinterpret_cast<NiSphereBV*>(&s.table);
    auto* result = InitSphereFromParams(ptr, nullptr, 5.5f, reinterpret_cast<const int*>(xyz));
    assert(ptr == result && s.table == &DAT_010f1854 && s.radius == 5.5f);
    assert(memcmp(s.center, xyz, sizeof(xyz)) == 0);
    xyz[0] = 4.0f;
    assert(s.center[0] == -1.25f && s.before == 0x55555555 && s.after == 0x55555555);
    std::puts("Win32 zero-vector copies, sphere identity, xyz bits, radius and guards passed.");
}
