#include <cassert>
#include <cstdio>
#include "fnv_sphere_init.h"
#include "NiSphereBV.h"

// Test only: sentinel for the table address. The table remains a strict
// link dependency. This fixture neither defines nor calls virtual methods.
int DAT_010f1854 = 123;

// Explicit test records for the two extra-data lookups. Exercise the
// generated getter body, without bringing in the game object registry.
struct DTDH {
    NiPoint3 position;
    const NiPoint3& GetPosition() { return position; }
};
struct Fn568fa0;
struct Flt : DTDH {
    Fn568fa0* destination = nullptr;
    operator Fn568fa0*() const { return destination; }
};
struct Fn568fa0 {
    Flt* data = nullptr;
    Flt* GetExtraRadioData() { return data; }
    const NiPoint3& TESObjectREFR_GetLinkedDoorTeleportPosition();
};
#include "point_zero_bodies.inl"

int main()
{
    Fn568fa0 door, other;
    Flt link, target;
    auto read = [&]() { return &door.TESObjectREFR_GetLinkedDoorTeleportPosition(); };
    assert(read() == &NiPoint3::ZERO);
    door.data = &link;
    assert(read() == &NiPoint3::ZERO);
    link.destination = &other;
    assert(read() == &NiPoint3::ZERO);
    other.data = &target;
    target.position.x = 17.0f;
    assert(read() == &target.position && read()->x == 17.0f);
    std::puts("Win32 linked-door position: shared fallback and borrowed target passed.");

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
