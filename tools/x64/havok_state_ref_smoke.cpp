#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#undef CreateProcess
#include <cassert>
#pragma warning(push)
#pragma warning(disable: 4458) // matched hkVector4 locals shadow vector components
#include "hkpcharactercontext.cpp"
#pragma warning(pop)
#include "fnv_native_allocator.h"
#include "MemoryManagerGlobals.h"
#include "fnv_native_binary_stream.inl"
#include "fnv_native_file_streams.inl"
#include "fnv_native_havok_ref.h"
#include "fnv_native_havok_memory.h"
#include "hkMemoryRouter.h"
#include "hkpcharacterstatemanager.cpp"
#include "state_ref.inl"
#include "fnv_win32_character_states.inl"
using LocalM128 = __m128;
#include "state_update.inl"
#ifdef FNV_TEST_FALL_TIME
#include "fnv_win32_fall_state.h"
#include "fall_time.inl"

static void checkFallTimer()
{
    FnvCharacter::FallStateView state{};
    std::memset(&state, 0x5a, sizeof(state));
    state.startHeight = -50.0f;
    state.elapsed = 0.25f;
    for (float step : {0.0f, 0.125f, 0.25f, -0.125f}) {
        state.step = step;
        auto expected = state;
        expected.elapsed += step;
        state.updateFalling();
        assert(state.fallTime() == expected.elapsed);
        assert(!std::memcmp(&state, &expected, sizeof(state)));
    }
}
#endif
#ifdef FNV_TEST_CONTROLLER_ID
#include "fnv_win32_controller_id.h"
#include "state_id.inl"

static void checkControllerId()
{
    auto* manager = new hkpCharacterStateManager;
    {
        FnvCharacter::ControllerView controller{{}, {manager, 0}};
        controller.context.unk14 = 77;
        for (int id = 0; id <= 11; ++id) {
            controller.context.unk10 = id;
            assert(FnvCharacter::controllerStateId(&controller) == id);
            assert(controller.context.unk14 == 77 && manager->getReferenceCount() == 2);
        }
    }
    assert(manager->getReferenceCount() == 1);
    manager->removeReference();
}
#endif

static int released;
struct TestState final : hkReferencedObject {
    ~TestState() override { ++released; }
};

struct ProbeState final : hkReferencedObject {
    int changes = 0;
    int updates = 0;
    int entered = -1;
    int left = -1;
    int next = -1;
    ProbeState* replacement = nullptr;
    virtual int id() { return 2; }
    virtual void enter(hkpCharacterContext&, int previous, const PhysicsDataBlock&, Vector4Data&) { entered = previous; }
    virtual void leave(hkpCharacterContext&, int target, const PhysicsDataBlock&, Vector4Data&) { left = target; }
    virtual void change(hkpCharacterContext*, const PhysicsDataBlock&, Vector4Data&) { ++changes; }
    virtual void update(hkpCharacterContext* ctx, const PhysicsDataBlock& input, Vector4Data& output) {
        ++updates;
        assert(output.m_fVelocity.elements[0] == input.m_fVelocity.elements[0]);
        if (replacement)
            static_cast<hkpCharacterStateManager*>(ctx->unk0C)->registerState(replacement, ctx->unk10);
        if (next >= 0)
            ctx->unk10 = next;
    }
};

static void checkControllerStates()
{
    auto* manager = new hkpCharacterStateManager;
    // Match 00C6DA50's value-initialization, including the parentheses.
    auto* climb = new bhkCharacterStateClimbing();
    auto* fly = new bhkCharacterStateFlying();
    assert(climb->getAllocatedSize() == sizeof(*climb) && climb->getReferenceCount() == 1);
    assert(fly->getAllocatedSize() == sizeof(*fly) && fly->getReferenceCount() == 1);
    manager->registerState(climb, 3);
    manager->registerState(fly, 4);
    climb->removeReference();
    fly->removeReference();
    S_00cd3c20_Obj body{};
    body.unk3f0 = 3;
    body.unk414 = 0x21;
    body.unk4f0 = _mm_set1_ps(-1.0f);
    body.unk514 = 3.25f;
    body.unk520 = 2;
    auto* state = static_cast<FnvSimpleCharacterState*>(manager->getState(3));
    assert(state->stateId() == 3 && state->getAllocatedSize() == 8);
    state->updateController(&body);
    assert(body.unk3f0 == 2 && body.unk520 == 11 && body.unk414 == 0x21);
    assert(body.unk4f0.m128_f32[2] == -1.0f);
    state->updateController(&body);
    assert(body.unk414 == 0x421 && body.unk3f0 == 2 && body.unk520 == 11);
    float expected[] = {0, 0, 3.25f, 0};
    assert(!std::memcmp(&body.unk4f0, expected, sizeof(expected)));
    body.unk520 = 0;
    auto before = body;
    state = static_cast<FnvSimpleCharacterState*>(manager->getState(4));
    assert(state->stateId() == 4 && state->getAllocatedSize() == 8);
    state->updateController(&body);
    assert(!std::memcmp(&body, &before, sizeof(body)));
    reinterpret_cast<FnvCharacter::PendingStateView*>(&body)->applyPending();
    assert(!body.unk3f0 && body.unk520 == 11);
    manager->removeReference();
}

static void checkUpdates()
{
    auto* manager = new hkpCharacterStateManager();
    ProbeState a, b;
    a.m_memSizeAndFlags = b.m_memSizeAndFlags = 0;
    manager->registerState(&a, 1);
    manager->registerState(&b, 2);
    {
        hkpCharacterContext context(manager, 1);
        assert(context.unk08 == 0 && context.unk10 == 1 && context.unk14 == 1);
        assert(context.unk18 && context.unk1C == 625 && context.unk20 == 20 && context.unk24 == 1);
        assert(manager->getReferenceCount() == 2);
        context.unk18 = 0; // isolate state dispatch from velocity filtering
        PhysicsDataBlock input{};
        input.m_fVelocity.v = _mm_set1_ps(5);
        Vector4Data output{};
        SetState(&context, nullptr, 2, input, output);
        assert(a.left == 2 && b.entered == 1 && hkpCharacterContext_getState(&context) == 2);
        hkpCharacterContext_UpdateFields_00ca96a0(&context, nullptr, input, output);
        assert(b.updates == 1 && !b.changes && context.unk14 == 2);
        b.replacement = &a;
        hkpCharacterContext_UpdateFields_00ca96a0(&context, nullptr, input, output);
        assert(b.updates == 2 && a.changes == 1 && !b.changes);
        a.next = 1;
        hkpCharacterContext_UpdateFields_00ca96a0(&context, nullptr, input, output);
        assert(a.updates == 1 && a.changes == 1 && context.unk14 == 1);
    }
    assert(manager->getReferenceCount() == 1);
    manager->removeReference();
}

struct TestHeap final : bhkMemoryAllocator {
    void* expected = nullptr;
    int frees = 0;
    int stateFrees = 0;
    void blockFree(void* block, int size) override {
        if (size == sizeof(bhkCharacterStateClimbing))
            ++stateFrees;
        if (block == expected) {
            assert(size == 0x34);
            ++frees;
        }
        bhkMemoryAllocator::blockFree(block, size);
    }
};

int main()
{
    static_assert(sizeof(RefPtr) == sizeof(void*));
    if (!FnvMemory::Initialize())
        return 1;
    TestHeap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    SetThreadLocalValue(&router);
    {
        TestState borrowed;
        borrowed.m_memSizeAndFlags = 0;
        RefPtr ref;
        assert(!ref.p);
        ref = &borrowed;
        assert(borrowed.getReferenceCount() == 1);
        auto* first = FnvHavok::Own(new TestState);
        ref = first;
        assert(!released && first->getReferenceCount() == 2);
        first->removeReference();
        ref = first;
        assert(!released && first->getReferenceCount() == 1);
        auto* second = FnvHavok::Own(new TestState);
        ref = second;
        assert(released == 1 && second->getReferenceCount() == 2);
        ref = nullptr;
        assert(!ref.p && second->getReferenceCount() == 1);
        ref = second;
        second->removeReference();
    }
    assert(released == 3);
    auto* manager = new hkpCharacterStateManager();
    heap.expected = manager;
    assert(manager->getReferenceCount() == 1 && manager->getAllocatedSize() == 0x34);
    for (int i = 0; i < 11; ++i)
        assert(!manager->getState(i));
    auto* shared = FnvHavok::Own(new TestState);
    manager->registerState(shared, 0);
    shared->removeReference();
    manager->registerState(shared, 0);
    assert(manager->getState(0) == shared && shared->getReferenceCount() == 1);
    manager->registerState(shared, 10);
    assert(manager->getState(10) == shared && shared->getReferenceCount() == 2);
    for (int i = 0; i < 10; ++i) {
        auto* state = FnvHavok::Own(new TestState);
        manager->registerState(state, i);
        state->removeReference();
        assert(manager->getState(i) == state && state->getReferenceCount() == 1);
    }
    assert(shared->getReferenceCount() == 1 && released == 3);
    manager->removeReference();
    assert(released == 14 && heap.frees == 1);
    heap.expected = nullptr;
    checkUpdates();
    const int before = heap.stateFrees;
    checkControllerStates();
#ifdef FNV_TEST_FALL_TIME
    checkFallTimer();
#endif
    assert(heap.stateFrees == before + 2);
#ifdef FNV_TEST_CONTROLLER_ID
    checkControllerId();
#endif
    hkMemoryRouter::replaceInstance(nullptr);
}
