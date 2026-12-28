// CPU boundary probes for the Win32 task producer, consumer and scene gate.
#if !defined(_M_IX86) || defined(NDEBUG)
#error This test requires Win32 and active assertions
#endif
#include "fnv_x64.h"
#include "BSBatchRendererIndex.h"
#include "NiLayoutCheck.h"
#include <windows.h>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <thread>
#include <vector>

static bool DAT_011f94b4;
static volatile long DAT_012000ac;
static HANDLE DAT_012000b0;
static int stages, accumulatorCalls, rendererChanges;
static std::vector<unsigned> slots, stageSlots;
static std::vector<int> cullModes;

struct NiRefObject {
    long m_uiRefCount = 1;
    void IncRefCount() { ++m_uiRefCount; }
    void DecRefCount() { assert(--m_uiRefCount > 0); }
    void DeleteThis() { assert(false); }
};
using NiAccumulator = NiRefObject;
static NiRefObject camera, scene, accumulator;
struct AccumulatorContext {
    NiRefObject* object = nullptr;
    void NiTexturingProperty_Map_SetTexture(NiRefObject* p) {
        assert(p == &accumulator);
        ++rendererChanges;
    }
};
static AccumulatorContext context;
static auto* DAT_011f4748 = &context;
struct NiNodeHolder_bsshaderutil_decl_variant {
    explicit NiNodeHolder_bsshaderutil_decl_variant(NiRefObject* p) { assert(!p); }
};
static void BSShaderManager_SetAccumulator(NiRefObject* p) {
    assert(p == &accumulator);
    ++accumulatorCalls;
}

struct TaskThreadManager {};
struct Class0xa4 {};
struct TaskArg1 { void FUN_00c477f0(Class0xa4*) { assert(false); } };
static TaskArg1 immediateFrustum;
struct SubObjMt { void FUN_00c47770() { assert(false); } };
struct Memory { void Deallocate(SubObjMt*) { assert(false); } } g_memoryManager;
struct MTRenderingSystem_Helper {
    void MTRenderingSystem_WaitOnThreadStage(int worker, int stage) {
        assert(worker == 0 && stage == ++stages);
        stageSlots.push_back(BSBatchRendererIndex);
    }
} DAT_01200088;
struct BSShaderAccumulatorView {
    NiRefObject* texture = nullptr;
    void vfn_48(void* cam, void* object, int mode) {
        assert(cam == &camera && object == &scene && !mode);
        slots.push_back(BSBatchRendererIndex);
    }
};
struct BSCullingProcess : BSShaderAccumulatorView {
    struct { NiAccumulator* m_pObject = nullptr; } m_acRendererDataA;
    int unk90 = 0, unkC0 = 0;
    void SetAccumulator(NiRefObject* p) {
        p->IncRefCount();
        m_acRendererDataA.m_pObject = texture = p;
    }
    void SetCullMode(unsigned mode) { unk90 = mode; }
};
struct CullingProcessScope {
    BSCullingProcess cull;
    BSCullingProcess& Get() { return cull; }
    ~CullingProcessScope() {
        assert(cull.unkC0 == (cull.unk90 == 102 ? reinterpret_cast<int>(&immediateFrustum) : 0));
        cull.m_acRendererDataA.m_pObject->DecRefCount();
    }
};
void BSShaderUtil_AccumulateScene(void*, void*, BSShaderAccumulatorView*);
static void AddB(NiRefObject* cam, NiRefObject* obj, BSCullingProcess* cull) {
    cull->texture = cull->m_acRendererDataA.m_pObject;
    cullModes.push_back(cull->unk90);
    BSShaderUtil_AccumulateScene(cam, obj, cull);
}
static void AddC(NiRefObject*, void*, BSCullingProcess*) { assert(false); }
static void BSShaderUtil_AccumulateSceneList(void*, void*, BSCullingProcess*) { assert(false); }
#include "batch_index_bodies.inl"

int main()
{
    using namespace AccumTaskDetail;
    static_assert(offsetof(AccumTaskReceiver, tasks) == 0x3c, "PC stage table");
    static_assert(sizeof(TaskItem) == sizeof(TaskRecordMt), "producer/consumer stride");
    AccumTaskReceiver owner{};
    auto submit = [&](unsigned stage, unsigned slot) {
        auto* frustum = !DAT_011f94b4 && stage == 2 ? &immediateFrustum : nullptr;
        MTRenderingSystem_AddAccumTask(&owner, nullptr, &camera, frustum, &scene, nullptr,
            nullptr, &accumulator, stage + 100, stage, reinterpret_cast<void*>(slot));
    };

    // Immediate mode uses the calling thread's slot, not the queued argument.
    assert(BSBatchRendererIndex == 0);
    submit(1, 1);
    BSBatchRendererIndex = 7;
    submit(2, 0);
    assert((slots == std::vector<unsigned>{0, 7}));
    assert(accumulatorCalls == 2 && rendererChanges == 1);

    DAT_011f94b4 = true;
    DAT_012000b0 = CreateSemaphoreW(nullptr, 0, 23, nullptr);
    assert(DAT_012000b0);
    submit(1, 1);
    submit(12, 0);
    submit(23, 3);
    assert(accumulatorCalls == 2 && BSBatchRendererIndex == 7);
    // The worker's array begins at stage 1 (PC 012000e4), not stage 0.
    // Transfer the queue byte-for-byte so mismatched offsets fail the test.
    std::memcpy(DAT_012000e4, &owner.tasks[1], sizeof(DAT_012000e4));
    std::thread worker([] {
        assert(BSBatchRendererIndex == 0);
        MTRenderingSystem_TaskThreadCallback();
        assert(BSBatchRendererIndex == 3);
    });
    worker.join();
    assert(BSBatchRendererIndex == 7);
    assert((slots == std::vector<unsigned>{0, 7, 1, 0, 3}));
    assert((cullModes == std::vector<int>{101, 112, 123}));
    assert(stages == 23 && DAT_012000ac == 23);
    assert(accumulatorCalls == 5 && rendererChanges == 2);
    for (int i = 0; i < 23; ++i) {
        assert(stageSlots[i] == (i && i < 12 ? 1u : 0u));
        assert(WaitForSingleObject(DAT_012000b0, 0) == WAIT_OBJECT_0);
        const auto& task = DAT_012000e4[i];
        assert(!task.batchRendererIndex && !task.unk00 && !task.unk08 && !task.unk14);
    }
    assert(CloseHandle(DAT_012000b0));
    for (auto* object : {&camera, &scene, &accumulator})
        assert(object->m_uiRefCount == 1);
    std::puts("Win32 batch TLS: immediate and queued modes, 23 worker stages, 5 scene calls, "
              "2 renderer changes, isolated slots and balanced references passed");
}
