"""Win32 43B460 and its real 4491C0, 40FBF0 and 78D200 callers."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA, MODEL, TRY, SIGNATURE, DECLS, THREAD
from x86_compare_swap import SIGNATURE as SWAP_DECL, RESUME


def run():
    owner = source(OWNER)
    callers = {path: source(path) for path in DECLS}
    for text in callers.values():
        assert text.count(SIGNATURE + ';') == 1
    model, extra = callers[MODEL], callers[EXTRA]
    for text, count in ((model, 13), (source(RESUME), 5)):
        assert text.count(SWAP_DECL) == 1
        assert text.count('::CompareAndSwapEx(reinterpret_cast<volatile long*>(') == count
    flow = source('src/fallout/interface/interface.cpp')
    sleep = source('src/unmapped/sleep.cpp')
    check('atomic_exchange', '\n'.join([
        '#include "fnv_x64.h"\n#include "fnv_program_flow.h"\n#include "RecursiveSpinLock.h"',
        '#include <cassert>\n#include <thread>',
        owner[owner.index('typedef long(__stdcall* InterlockedCompareExchange_t)'):owner.index('struct ObjB4037')],
        next(s for s in flow.splitlines() if s == 'void __cdecl ProgramFlow() {}'),
        sleep[sleep.index('extern "C" __declspec(dllimport) void __stdcall Sleep('):],
        'extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();',
        method(source(THREAD), 'unsigned int __cdecl gm_GetCurrentThreadId()'),
        extra[extra.index('struct FUN_0040fbf0_shell :'):extra.index('namespace fnv_0040fe20')],
        method(model, 'bool __cdecl CompareAndSwapEx(long volatile*'),
        model[model.index('struct FUN_00449190_cls'):model.index('// Exe 0x004491c0:')],
        callers[TRY],
        TEST,
    ]))


TEST = r'''
int main() {
    struct Words { long left, word, right; };
    volatile Words data{42, -7, 85};
    assert(BSAtomicCompareExchange(&data.word, 17, 99) == -7 && data.word == -7);
    assert(BSAtomicCompareExchange(&data.word, -7, 17) == -7 && data.word == 17);
    assert(!CompareAndSwapEx(&data.word, -51, 18) && data.word == 17);
    assert(CompareAndSwapEx(&data.word, -51, 17) && data.word == -51);
    assert(data.left == 42 && data.right == 85);

    // Exercise 449190's state offset and argument order, including high/tag bits.
    struct Task : FUN_00449190_cls { long prefix[3]; long state, after; };
    static_assert(offsetof(Task, state) == 0x0c);
    Task task{};
    task.prefix[2] = 42;
    task.after = 85;
    task.state = -3;
    assert(!task.BSTask_int64_SwitchState(3, 5) && task.state == -3);
    assert(task.BSTask_int64_SwitchState(-3, 5) && task.state == 5);
    assert(task.BSTask_int64_SwitchState(5, -3) && task.state == -3);
    assert(task.prefix[2] == 42 && task.after == 85);

    FUN_0040fbf0_shell lock;
    const auto id = GetCurrentThreadId();
    assert(gm_GetCurrentThreadId()==id);
    lock.BSSpinLock_Lock(nullptr);
    lock.BSSpinLock_Lock(nullptr);
    assert(lock.m_uiOwningThreadID == id && lock.m_uiRecursionCount == 2);
    lock.Unlock();
    assert(lock.m_uiOwningThreadID == id && lock.m_uiRecursionCount == 1);
    lock.Unlock();
    assert(lock.m_uiOwningThreadID == 0 && lock.m_uiRecursionCount == 0);

    FUN_0078d200_cls attempt{};
    assert(attempt.BSSpinLock_TryLock() && attempt.m_uiItemCount == 1);
    std::thread other([&] {
        assert(gm_GetCurrentThreadId()==GetCurrentThreadId() && gm_GetCurrentThreadId()!=id);
        assert(!attempt.BSSpinLock_TryLock());
    });
    other.join();
    assert(attempt.m_pOwnerObject == id && attempt.m_uiItemCount == 1);
    assert(attempt.BSSpinLock_TryLock() && attempt.m_uiItemCount == 2);

    volatile long total = 0;
    auto add = [&] {
        for (int i=0;i<5000;++i) {
            long old = BSAtomicCompareExchange(&total, 0, 0);
            for (;;) {
                long seen = BSAtomicCompareExchange(&total, old, old+1);
                if (seen == old) break;
                old = seen;
            }
        }
    };
    std::thread worker(add);
    add();
    worker.join();
    assert(total == 10000);
}
'''

if __name__ == '__main__':
    run()
