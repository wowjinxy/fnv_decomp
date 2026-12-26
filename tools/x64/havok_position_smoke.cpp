#include <cassert>
#include <cstring>
#include "fnv_win32_controller_position.h"
#include "fnv_native_havok_rotate.inl"
#include "fnv_win32_proxy_position.inl"
#include "proxy_methods.inl"

using namespace FnvCharacter;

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
    ProxyPosition proxy{{}, &phantom};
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
}
