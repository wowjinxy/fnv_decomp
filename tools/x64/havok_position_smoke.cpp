#include <cassert>
#include <cstring>
#include "fnv_win32_controller_position.h"
#include "fnv_native_havok_rotate.inl"
#include "fnv_win32_proxy_position.inl"
#include "fnv_win32_havok_assign.h"
#include "fnv_win32_shape_info.inl"
#include "fnv_win32_rigid_velocity.inl"
#include "proxy_methods.inl"
#ifdef FNV_TEST_VELOCITY
#include "fnv_win32_rigid_point.inl"
#endif

using namespace FnvCharacter;

#ifdef FNV_TEST_IDENTITY
namespace fnv_00cc4500 {
    float DAT_0101e2bc = 0.1f;
    float DAT_01013ea4 = 0.01f;
}
#endif

// Fixture for the controller's slot 37. The second callback changes
// the borrowed translation to detect an early copy between calls.
static PositionFields* expected;
static int reads;
static void __fastcall observe(PositionFields* controller)
{
    assert(controller == expected);
    if (++reads == 2) {
        auto* point = controller->proxy->phantom->transform + 0x30;
        const __m128 changed = _mm_setr_ps(100, 200, 300, 400);
        std::memcpy(point, &changed, sizeof(changed));
    }
}

int main()
{
    {
        using namespace FnvHavok;
        ObjectFields wrapper{};
        assert(linearVelocity(nullptr) == &DAT_01267e30);
        assert(angularVelocity(nullptr) == &DAT_01267e30);
        assert(linearVelocity(&wrapper) == &DAT_01267e30);
        assert(angularVelocity(&wrapper) == &DAT_01267e30);
        alignas(16) unsigned char native[0x1d0]{};
        wrapper.object = native;
        float speed[] = {0.001f, -0.001f, 0, 0};
        std::memcpy(native + 0x1b0, speed, sizeof(speed));
        const auto* a = linearVelocity(&wrapper);
        const auto* b = angularVelocity(&wrapper);
        assert(a == native + 0x1b0 && a == nativeLinearVelocity(native));
        assert(b == native + 0x1c0 && b == nativeAngularVelocity(native));
        assert(equalLanes(a, 0, b, 0.001f));
        assert(!equalLanes(a, 0, b, 0.0009f));
        speed[3] = -0.002f;
        assert(equalXYZ(speed, 0, b, 0.001f));
        assert(!equalLanes(speed, 0, b, 0.001f));
        speed[3] = 0;
        assert(!std::memcmp(a, speed, sizeof(speed)));
        assert(!std::memcmp(b, &DAT_01267e30, sizeof(speed)));
    }
    {
        struct alignas(16) Packet { float lanes[4]; };
        const auto& borrowed = FnvHavok::zeroView<Packet>();
        assert(static_cast<const void*>(&borrowed) == &DAT_01267e30);
        const auto saved = DAT_01267e30;
        DAT_01267e30 = _mm_setr_ps(1, 2, 3, 4);
        for (int lane = 0; lane < 4; ++lane)
            assert(borrowed.lanes[lane] == lane + 1);
        DAT_01267e30 = saved;
    }
    {
        struct Info {
            unsigned int word;
            float radius;
            unsigned int untouched;
        } out{42, -1.0f, 0x12345678};
        FnvHavok::ObjectFields wrapper{};
        FnvHavok::copyShapeInfo(nullptr, 0, &out);
        assert(out.word == 0 && out.radius == -1.0f);
        FnvHavok::copyConvexInfo(nullptr, 0, &out);
        assert(out.word == 0 && out.radius == 0.1f);
        out.word = 42;
        out.radius = -1.0f;
        FnvHavok::copyConvexInfo(&wrapper, 0, &out);
        assert(out.word == 0 && out.radius == 0.1f);
        unsigned char shape[0x14]{};
        const unsigned int word = 0xfedcba98;
        const float radius = 5.75f;
        std::memcpy(shape + 8, &word, 4);
        std::memcpy(shape + 0x10, &radius, 4);
        wrapper.object = shape;
        FnvHavok::copyShapeInfo(&wrapper, 0, &out);
        assert(out.word == word && out.radius == 0.1f);
        out.word = 0;
        FnvHavok::copyConvexInfo(&wrapper, 0, &out);
        assert(out.word == word && out.radius == radius && out.untouched == 0x12345678);

        alignas(16) unsigned char capsule[0x40]{};
        const float points[] = {1, 2, 3, 4, 5, 6, 7, 8};
        std::memcpy(capsule, shape, sizeof(shape));
        std::memcpy(capsule + 0x20, points, sizeof(points));
        wrapper.object = capsule;
        struct CapsuleInfo {
            Info prefix;
            unsigned int padding;
            float endpoints[8];
            unsigned int guard;
        } record{{0, -1, 42}, 43, {}, 44};
        FnvHavok::copyCapsuleInfo(&wrapper, 0, &record);
        assert(record.prefix.word == word && record.prefix.radius == radius);
        assert(!std::memcmp(record.endpoints, points, sizeof(points)));
        wrapper.object = nullptr;
        FnvHavok::ObjectFields* missing[] = {&wrapper, nullptr};
        for (auto* object : missing) {
            std::memcpy(record.endpoints, points, sizeof(points));
            FnvHavok::copyCapsuleInfo(object, 0, &record);
            assert(record.prefix.word == 0 && record.prefix.radius == 0.1f);
            for (float lane : record.endpoints)
                assert(lane == 0);
            assert(record.prefix.untouched == 42 && record.padding == 43 && record.guard == 44);
        }
    }
    {
        alignas(16) float source[] = {-3, 2.5f, -0.0f, 11};
        alignas(16) float output[] = {111, 0, 0, 0, 0, 222};
        assert(FnvHavok::assignVector(output + 1, nullptr, source) == output + 1);
        assert(output[0] == 111 && output[5] == 222);
        assert(!std::memcmp(output + 1, source, sizeof(source)));
        assert(FnvHavok::assignVector(source, nullptr, source) == source);
        assert(!std::memcmp(output + 1, source, sizeof(source)));
        // The PC routine reloads after each write, even on partial overlap.
        alignas(16) float overlap[] = {7, 8, 9, 10, 11, 12};
        FnvHavok::assignVector(overlap + 1, nullptr, overlap);
        for (int i = 0; i < 5; ++i)
            assert(overlap[i] == 7);
        assert(overlap[5] == 12);
    }
#ifdef FNV_TEST_IDENTITY
    const auto& rotation = FnvHavok::identityRotation();
    const auto& hullRotation = hkQuaternion::GetIdentityTransform();
    const __m128 identity = _mm_setr_ps(0, 0, 0, 1);
    const __m128 zero = _mm_setzero_ps();
    assert(&rotation == &hullRotation);
    assert(static_cast<const void*>(&rotation) == &FnvHavok::identity);
    assert((reinterpret_cast<size_t>(&rotation) & 15) == 0);
    assert(!std::memcmp(&rotation, &identity, 16));
    assert(!std::memcmp(&DAT_01267e30, &zero, 16));
    assert(&FnvHavok::identity != &DAT_01267e30);
    fnv_00cc4500::FUN_00cc4500_cls dash{};
    dash.m_00 = dash.m_04 = dash.m_08 = dash.unk0C = 0xabcdef;
    FnvHavok::identity = _mm_setr_ps(1, 2, 3, 4);
    assert(dash.hkAngularDashpotActionCinfo_hkAngularDashpotActionCinfo() == &dash);
    assert(!dash.m_00 && !dash.m_04 && !dash.m_08 && dash.unk0C == 0xabcdef);
    assert(dash.m_10 == 1 && dash.m_14 == 2 && dash.m_18 == 3 && dash.m_1c == 4);
    assert(dash.m_20 == 0.1f && dash.m_24 == 0.01f);
    FnvHavok::identity = identity;
#endif
    PositionFields fields{};
    auto* controller = reinterpret_cast<PositionView*>(&fields);
    expected = &fields;
    decltype(&observe) slots[38]{};
    slots[37] = observe;
    auto* table = slots;
    std::memcpy(fields.prefix, &table, sizeof(table));
    alignas(16) unsigned char body[0xb0 + sizeof(hkRotation)]{};
    PositionFields::Holder holder{{}, body};
    fields.holder = &holder;
    __m128 basis[] = {_mm_setr_ps(1, 2, 3, 4), _mm_setr_ps(5, 6, 7, 8), _mm_setr_ps(9, 10, 11, 12)};
    std::memcpy(body + 0xb0, basis, sizeof(basis));
    fields.offset.v = _mm_setr_ps(2, -1, 3, 999);
    __m128 result;
    controller->position(&result);
    assert(!reads && _mm_movemask_ps(_mm_cmpeq_ps(result, _mm_setr_ps(-24, -28, -32, -36))) == 15);
    alignas(16) unsigned char transform[0x40]{};
    ProxyPosition::Phantom phantom{{}, transform};
    alignas(16) ProxyPosition proxy{{}, &phantom};
    fields.proxy = &proxy;
    assert(proxy.get() == transform + 0x30);
#ifdef FNV_TEST_OBJECT
    assert(FnvHavok::borrowed<ProxyPosition>(&fields) == &proxy);
    assert(!FnvHavok::borrowed(&body));
    assert(!Bipedanim_GetReferenceFlagsOrZero(nullptr));
    // Raw Win32 layout fixture: count and capacity must not be confused.
    unsigned int array[4]{0, 11, 0x80000001u, 0xffffffffu};
    auto* meshes = reinterpret_cast<NavMeshCollection*>(array);
    assert(GetNavMeshCollectionFlags(meshes) == 0x80000001u);
    assert(static_cast<unsigned>(Bipedanim_GetReferenceFlagsOrZero(array)) == array[2]);
    array[2] = 0;
    assert(!GetNavMeshCollectionFlags(meshes));
#endif
#ifdef FNV_TEST_PHANTOM
    assert(proxy.shapePhantom() == &phantom);
    ProxyPosition empty{};
    assert(empty.shapePhantom() == nullptr);
#endif
    controller->position(&result);
    assert(reads == 2 && _mm_movemask_ps(_mm_cmpeq_ps(result, _mm_setr_ps(76, 172, 268, 364))) == 15);
    controller->position(&fields.offset);
    assert(reads == 4 && !std::memcmp(&result, &fields.offset, sizeof(result)));
#ifdef FNV_TEST_VELOCITY
    hkVector4 raw;
    raw.v = _mm_setr_ps(1, -2, 3, 77);
    std::memcpy(proxy.prefix + 0x10, &raw.v, 16);
    assert(proxy.linearVelocity() == reinterpret_cast<const char*>(proxy.prefix + 0x10));
    for (int lane = -1; lane <= 4; ++lane) {
        hkSimdReal packet;
        assert(&raw.hkVector4_getSimdAt(packet, lane) == &packet);
        auto byValue = raw.getComponent(lane);
        assert(!std::memcmp(&packet, &byValue, 16));
        const __m128 want = lane == 0 ? raw.v : _mm_set1_ps(lane == 1 ? -2.f : lane == 2 ? 3.f : 77.f);
        assert(!std::memcmp(&packet, &want, 16));
    }
    auto* read = reinterpret_cast<Holder00807080*>(&fields);
    auto* write = reinterpret_cast<HolderFUN*>(&fields);
    assert(read->bhkCharacterProxy_GethkLinearVelocity() == proxy.linearVelocity() && reads == 6);
    struct { NiPoint3 point; unsigned guard; } out{};
    out.guard = 55;
    write->bhkCharacterProxy_GetLinearVelocity(&out.point);
    const float scale = 0x1.bff1acp+2f; // PC F38070: 0x40DFF8D6
    {
        alignas(16) unsigned char native[0x1d0]{};
        FnvHavok::ObjectFields rigidWrapper{};
        rigidWrapper.object = native;
        hkVector4 spin;
        spin.v = _mm_setr_ps(-4, 5, 6, 88);
        std::memcpy(native + 0x1b0, &raw, sizeof(raw));
        std::memcpy(native + 0x1c0, &spin, sizeof(spin));
        struct { NiPoint3 linear, angular; unsigned guard; } pair{};
        pair.guard = 42;
        FnvHavok::readAngularPoint(&rigidWrapper, 0, pair.angular);
        FnvHavok::readLinearPoint(&rigidWrapper, 0, pair.linear);
        assert(pair.linear.x == scale && pair.linear.y == -2 * scale && pair.linear.z == 3 * scale);
        assert(pair.angular.x == -4 && pair.angular.y == 5 && pair.angular.z == 6);
        assert(pair.guard == 42 && &HK2NINS(pair.angular, spin) == &pair.angular);
        rigidWrapper.object = nullptr;
        FnvHavok::readLinearPoint(&rigidWrapper, 0, pair.linear);
        FnvHavok::readAngularPoint(nullptr, 0, pair.angular);
        for (int i = 0; i < 3; ++i)
            assert(pair.linear.components[i] == 0 && pair.angular.components[i] == 0);
        assert(pair.guard == 42);
    }
    assert(out.point.x == scale && out.point.y == -2 * scale && out.point.z == 3 * scale);
    assert(out.guard == 55 && reads == 8);
    fields.proxy = nullptr;
    assert(read->bhkCharacterProxy_GethkLinearVelocity() == reinterpret_cast<const char*>(&DAT_01267e30));
    const auto saved = out;
    write->bhkCharacterProxy_GetLinearVelocity(&out.point);
    assert(!std::memcmp(&saved, &out, sizeof(out)) && reads == 8);
#ifdef FNV_TEST_BOX
    alignas(16) unsigned char rigid[0x1c0]{};
    FnvHavok::ObjectFields wrapper{};
    DAT_01267e30 = _mm_set1_ps(2);
    assert(&boxHalfExtents(nullptr).v == &DAT_01267e30);
    assert(&boxHalfExtents(&wrapper).v == &DAT_01267e30);
    alignas(16) unsigned char collision[sizeof(WeaponObject)]{};
    auto* weapon = reinterpret_cast<WeaponObject*>(collision);
    assert(weapon->GetTranslation(&out.point) == &out.point);
    assert(out.point.x == 0 && out.point.y == 0 && out.point.z == 0);
    auto* wrapped = &wrapper;
    std::memcpy(collision + 0x10, &wrapped, sizeof(wrapped));
    weapon->GetTranslation(&out.point);
    assert(out.point.x == scale * 2 && out.point.y == scale * 2 && out.point.z == scale * 2);
    wrapper.object = rigid;
    std::memcpy(rigid + 0x1b0, &raw.v, 16);
    weapon->GetTranslation(&out.point);
    assert(!std::memcmp(&out, &saved, sizeof(out)));
    const __m128 ext = _mm_setr_ps(3, 4, 5, 6);
    std::memcpy(rigid + 0x20, &ext, 16);
    assert(&boxHalfExtents(&wrapper).v == reinterpret_cast<__m128*>(rigid + 0x20));
    auto dims = reinterpret_cast<S5620*>(&wrapper)->GetNiPoint3();
    assert(dims.x == 3 * scale && dims.y == 4 * scale && dims.z == 5 * scale);
#endif
#endif
}
