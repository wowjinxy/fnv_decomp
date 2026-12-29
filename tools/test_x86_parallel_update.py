"""Run the mapped Win32 task-manager paths with a real render semaphore."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_parallel_update import ADD_TASK, GETTER, MENU, QUEUE


def run():
    get, menu, queue, task = map(source, (GETTER, MENU, QUEUE, ADD_TASK))
    code = [r'''
#include <cassert>
#include <windows.h>
#include <new>
#include "fnv_x64.h"
#include "fnv_win32_parallel_update.h"
''', get[get.index('unsigned char* FnvParallel::manager ='):get.index('// @fnv 0x00683a60')],
            definition(get, 'unsigned char* NiParallelUpdateTaskManager_Get()')]
    for signature in ('bool __cdecl NiParallelUpdateTaskManager_IsActive()',
                      'int FnvParallel::RenderSemaphore::Signal()',
                      'int FnvParallel::RenderSemaphore::Wait(',
                      'void NiParallelUpdateTaskManager_End()',
                      'int __cdecl NiParallelUpdateTaskManager_SignalRenderSema()',
                      'int NiParallelUpdateTaskManager_WaitRenderSema('):
        code.append(definition(menu, signature))
    code.extend([
        definition(task, 'bool FnvParallel::TaskQueue::AddTask('),
        definition(queue, 'struct FnvRing {') + ';',
        definition(queue, 'struct FnvQueueState {') + ';',
        definition(queue, 'int __thiscall FnvQueueState::Probe('),
        definition(queue, 'void __cdecl NiParallelUpdateTaskManager_BeginUpdate()'),
        definition(queue, 'void __cdecl NiParallelUpdateTaskManager_EndUpdate()'),
        definition(queue, 'struct S_a819e0_O {') + ';',
        definition(queue, 'void NiParallelUpdateTaskManager_Shutdown()'),
        TEST,
    ])
    check('parallel_update', '\n'.join(code))


TEST = r'''
using namespace FnvParallel;
static bool allowTask;
static TaskQueue* receiver;
static int requests, taskValue;
static bool __fastcall Submit(TaskQueue* q, void*, int mode, void* task, int priority, int notify) {
    assert(q == receiver && mode == 0 && task == &taskValue && priority == 2 && notify == 1);
    ++requests;
    return allowTask;
}
static int stops, releases;
static void __fastcall Stop(void* p, void*) { assert(p == manager); ++stops; }
static void* __fastcall Release(void* p, void*, unsigned flags) {
    assert(p == manager && stops == 1 && flags == 1);
    ++releases;
    return p;
}

int main() {
    assert(!NiParallelUpdateTaskManager_Get() && !NiParallelUpdateTaskManager_IsActive());
    assert(!NiParallelUpdateTaskManager_SignalRenderSema());
    assert(!NiParallelUpdateTaskManager_WaitRenderSema(0));
    NiParallelUpdateTaskManager_BeginUpdate();
    NiParallelUpdateTaskManager_EndUpdate();
    NiParallelUpdateTaskManager_Shutdown();
    assert(!timedOut);
    TaskQueue::Methods table{};
    table.submit = reinterpret_cast<decltype(table.submit)>(&Submit);
    TaskQueue q{&table};
    receiver = &q;
    assert(!q.AddTask(&taskValue, 2));
    allowTask = true;
    assert(q.AddTask(&taskValue, 2) && requests == 2);

    alignas(16) unsigned char bytes[0x200]{};
    manager = bytes;
    assert(NiParallelUpdateTaskManager_Get() == bytes);
    auto* state = reinterpret_cast<FnvQueueState*>(bytes);
    for (int i = 0; i < 4; ++i) {
        auto* ring = ::new (bytes + 8 + 16 * i) FnvRing{0, 8, 6, 1};
        assert(state->Probe(i) == 3);
        ring->m_pFirstNode = 0;
        assert(state->Probe(i) == 1);
        ring->m_pFirstNode = ~0u;
        assert(!state->Probe(i));
    }
    auto* s = ::new (bytes + 0x190) RenderSemaphore{0, 77, CreateSemaphoreA(nullptr, 0, 8, nullptr)};
    assert(s->handle);
    bytes[0x1af] = 42;
    bytes[0x1b1] = 43;
    assert(s->Wait(0) == 1 && !s->count && !timedOut);
    assert(NiParallelUpdateTaskManager_SignalRenderSema() == 1);
    NiParallelUpdateTaskManager_BeginUpdate();
    assert(!s->count && NiParallelUpdateTaskManager_IsActive());
    NiParallelUpdateTaskManager_EndUpdate();
    assert(!NiParallelUpdateTaskManager_IsActive() && s->count == 1);
    assert(bytes[0x1af] == 42 && bytes[0x1b1] == 43 && s->unknown04 == 77);
    assert(!NiParallelUpdateTaskManager_WaitRenderSema(0) && !timedOut && !s->count);
    // Wait() returns the new counter after success, too. PC retries on
    // exactly one, so two pending signals test the retry without a race.
    assert(s->Signal() == 1 && s->Signal() == 2);
    assert(!NiParallelUpdateTaskManager_WaitRenderSema(0) && timedOut == 1 && !s->count);
    assert(CloseHandle(s->handle));
    void* methods[40]{};
    methods[0] = reinterpret_cast<void*>(&Release);
    methods[39] = reinterpret_cast<void*>(&Stop);
    *reinterpret_cast<void***>(bytes) = methods;
    NiParallelUpdateTaskManager_Shutdown();
    NiParallelUpdateTaskManager_Shutdown();
    assert(!manager && stops == 1 && releases == 1);
}
'''


if __name__ == '__main__':
    run()
