"""Win32 43B460 and its real 4491C0, 40FBF0 and 78D200 callers."""
from collections import Counter

from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA, MODEL, TRY, SIGNATURE, DECLS, THREAD, POOL_LOCK
from x86_compare_swap import SIGNATURE as SWAP_DECL, RESUME
from x86_scene_lock import AV, GEOMETRY, CLONE, HEADER, STORAGE, LOCK, UNLOCK


def run():
    owner = source(OWNER)
    callers = {path: source(path) for path in DECLS}
    for text in callers.values():
        assert text.count(SIGNATURE + ';') == 1
    model, extra = callers[MODEL], callers[EXTRA]
    assert extra.count('void RecursiveSpinLock::Lock(const char* apName)') == 1
    assert 'RecursiveSpinLock::Lock(' not in callers[POOL_LOCK]
    # The native pool serializes returns internally; it doesn't use the scene lock.
    assert 'g_scenePropertyLock' not in callers[POOL_LOCK]
    assert 'NiTPointerAllocator<unsigned int>*>(&this->m_kItemCount)->Deallocate(pkNode);' in callers[POOL_LOCK]
    # Check the final generated callers. Task-map removal now shares
    # Mark/Unlink; the two already typed 44D3F0 calls do not need casts.
    for text, expected in (
        (model, {'(char*)this + 0xc': 1, 'link': 1, 'previous': 2,
                 '&current.ClearLowBit_Thunk()->state': 1, 'state': 3,
                 '&queue->tail': 1, '&queue->head': 1}),
        (source(RESUME), {'&queue->tail': 2, '&tail->next': 1, 'lock': 1, 'previous': 1}),
    ):
        assert text.count(SWAP_DECL) == 1
        prefix = '::CompareAndSwapEx(reinterpret_cast<volatile long*>('
        assert Counter(part.split('),', 1)[0] for part in text.split(prefix)[1:]) == expected
    assert model.count('CompareAndSwapEx(&unk14.GetEntry()->unk08, second, first2)') == 1
    assert model.count('CompareAndSwapEx(unk10, first2, third)') == 1
    for path, count in ((AV, 2), (GEOMETRY, 2), (CLONE, 1)):
        text = source(path)
        assert HEADER in text and text.count(STORAGE) == int(path == AV)
        assert text.count(LOCK) == text.count(UNLOCK) == count
        assert 'DAT_011f42a0' not in text and 'DAT_011f42a4' not in text
    check('atomic_exchange', '\n'.join([
        lock_support(owner, extra),
        STORAGE,
        method(model, 'bool __cdecl CompareAndSwapEx(long volatile*'),
        model[model.index('struct FUN_00449190_cls'):model.index('// Exe 0x004491c0:')],
        callers[TRY],
        TEST,
    ]))


def lock_support(owner, extra):
    """Build production spin lock dependencies for isolated runtime tests."""
    flow = source('src/fallout/interface/interface.cpp')
    sleep = source('src/unmapped/sleep.cpp')
    return '\n'.join([
        '#include "fnv_x64.h"\n#include "fnv_program_flow.h"\n#include "RecursiveSpinLock.h"',
        '#include <cassert>\n#include <thread>',
        owner[owner.index('typedef long(__stdcall* InterlockedCompareExchange_t)'):owner.index('struct ObjB4037')],
        next(s for s in flow.splitlines() if s == 'void __cdecl ProgramFlow() {}'),
        sleep[sleep.index('extern "C" __declspec(dllimport) void __stdcall Sleep('):],
        'extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();',
        method(source(THREAD), 'unsigned int __cdecl gm_GetCurrentThreadId()'),
        extra[extra.index(HEADER):extra.index('namespace fnv_0040fe20')],
    ])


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

    auto& lock = g_scenePropertyLock;
    assert(lock.m_uiOwningThreadID == 0 && lock.m_uiRecursionCount == 0);
    assert(reinterpret_cast<unsigned int>(&lock) % 32 == 0);
    const auto id = GetCurrentThreadId();
    assert(gm_GetCurrentThreadId()==id);
    lock.Lock(nullptr);
    lock.Lock("nested");
    RecursiveSpinLock separate;
    separate.Lock("pool");
    assert(separate.m_uiOwningThreadID == id && separate.m_uiRecursionCount == 1);
    separate.Unlock();
    assert(!separate.m_uiOwningThreadID && !separate.m_uiRecursionCount);
    assert(lock.m_uiOwningThreadID == id && lock.m_uiRecursionCount == 2);
    lock.Unlock();
    assert(lock.m_uiOwningThreadID == id && lock.m_uiRecursionCount == 1);
    lock.Unlock();
    assert(lock.m_uiOwningThreadID == 0 && lock.m_uiRecursionCount == 0);

    int protectedTotal = 0;
    auto nested = [&] {
        for (int i=0; i<1000; ++i) {
            g_scenePropertyLock.Lock(nullptr);
            g_scenePropertyLock.Lock(nullptr);
            ++protectedTotal;
            g_scenePropertyLock.Unlock();
            assert(lock.m_uiOwningThreadID == GetCurrentThreadId() && lock.m_uiRecursionCount == 1);
            g_scenePropertyLock.Unlock();
        }
    };
    std::thread contender(nested);
    nested();
    contender.join();
    assert(protectedTotal == 2000 && !lock.m_uiOwningThreadID && !lock.m_uiRecursionCount);

    RecursiveSpinLock attempt;
    assert(attempt.BSSpinLock_TryLock() && attempt.m_uiRecursionCount == 1);
    std::thread other([&] {
        assert(gm_GetCurrentThreadId()==GetCurrentThreadId() && gm_GetCurrentThreadId()!=id);
        assert(!attempt.BSSpinLock_TryLock());
    });
    other.join();
    assert(attempt.m_uiOwningThreadID == id && attempt.m_uiRecursionCount == 1);
    assert(attempt.BSSpinLock_TryLock() && attempt.m_uiRecursionCount == 2);
    attempt.Unlock();
    attempt.Unlock();
    assert(!attempt.m_uiOwningThreadID && !attempt.m_uiRecursionCount);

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
