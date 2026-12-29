"""Exercise PC 866A90 with production spin locking and controlled service calls."""
from test_x86_actor_stop import source, method
from test_x86_atomic_exchange import lock_support, OWNER, EXTRA
from test_x86_pair_map import check
from x86_memory_level import APP, TRY


def run():
    dispatch = method(source(APP), 'unsigned MemoryManager::ProcessMemoryProblem(')
    check('memory_pass', '\n'.join([
        lock_support(source(OWNER), source(EXTRA)), source(TRY),
        CONTROLS, dispatch, TEST,
    ]), ['include/MemoryManager.h'])


CONTROLS = r'''
#include "MemoryManager.h"
#include <string>
MemoryManager::~MemoryManager() = default;
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() = default;
struct { RecursiveSpinLock kUpdateLock; } g_processLists;
static std::string events;
static unsigned DAT_011de70c, depth, lane;
static bool older, cached, available;
namespace FnvStartup {
unsigned MainInstance() { return 1; }
unsigned MainThread(unsigned) { static const auto tid = gm_GetCurrentThreadId(); return tid; }
}
struct World {
    void SetTESActive(bool v) { assert(!v); events += 'a'; }
    bool TES_ClearOldestBufferedCell() { events += 'o'; return older; }
    void TES_ClearAllCells(int a, int b) { assert(a == 1 && !b); events += 'c'; }
} world, *g_TES = &world;
struct ScrapHeapManager {
    static ScrapHeapManager& Instance() { static ScrapHeapManager cache; return cache; }
    void ScrapHeapManager_FreeAllBuffers() { events += 's'; }
};
struct BSFaceGenManager {
    static BSFaceGenManager* GetModelMap() { static BSFaceGenManager m; return &m; }
    bool HasCachedData() { return cached; }
    void PurgeUnusedModels(bool all) { assert(!all && depth == 1); events += 'p'; }
};
bool BSFaceGenManager_TryLockFaceGenAccess() { events += 't'; return available; }
unsigned BSFaceGenModelMap_GetFaceGenLockCount() { return depth; }
void BSFaceGenManager_UnlockFaceGenAccess() { events += 'u'; }
void SetTlsFlag(bool v) { events += v ? '1' : '0'; }
void GarbageCollector_ClearAll(bool v) {
    assert(v);
    events += g_processLists.kUpdateLock.m_uiOwningThreadID == gm_GetCurrentThreadId() ? 'L' : 'G';
}
void NiObjectGarbage_ClearAll(unsigned char v) { assert(v == 1); events += 'n'; }
void MemoryPool_FreeUnusedPagesForAllPools_00aa7030() { events += 'f'; }
struct IO {
    unsigned CallSlotMethod(unsigned i) { events += 'r'; return i == lane ? gm_GetCurrentThreadId() : 0; }
    void IOManager_PauseThread(unsigned i) { assert(i == lane); events += 'P'; }
    void CallElementAt(unsigned i) { assert(i == lane); events += 'W'; }
} io, *DAT_01202d98 = &io;
'''

TEST = r'''
int main() {
    MemoryManager heap{};
    auto pass = [&](int index, unsigned next, const char* expect) {
        events.clear();
        bool allowed = false;
        assert(heap.ProcessMemoryProblem(nullptr, index, &allowed) == next);
        assert(allowed && events == expect);
    };
    DAT_011de70c = 32;
    pass(0, 1, "a");
    assert(DAT_011de70c == 0);
    pass(1, 2, "s");
    pass(2, 3, "");
    cached = true;
    pass(2, 3, "t");
    available = true;
    depth = 2;
    pass(2, 3, "tu");
    depth = 1;
    pass(2, 3, "tpu");
    pass(3, 4, "n");
    pass(4, 5, "Ln");
    pass(5, 6, "0oca1GLn");
    older = true;
    pass(5, 5, "0oa1GLn");
    pass(6, 7, "f");
    pass(7, 8, "");
    pass(8, 9, "");
    pass(-1, 0, "");
    assert(!heap.iMainThreadMemoryProblemPassSignal);

    auto& lock = g_processLists.kUpdateLock;
    assert(!lock.m_uiRecursionCount && !lock.m_uiOwningThreadID);
    lock.Lock("main");
    std::thread worker([&] {
        pass(0, 1, "");
        pass(4, 5, "n");
        pass(5, 6, "");
        pass(6, 7, "");
        DAT_011de70c = 14998;
        pass(7, 7, "rPWr");
        assert(heap.iMainThreadMemoryProblemPassSignal == 6);
        lane = 1;
        pass(8, 8, "rrPW");
        pass(8, 9, "");
        assert(DAT_011de70c == 15000);
    });
    worker.join();
    assert(lock.m_uiRecursionCount == 1 && lock.m_uiOwningThreadID == gm_GetCurrentThreadId());
    lock.Unlock();
}
'''


if __name__ == '__main__':
    run()
