"""Win32: real BSMain key/count methods and bucket / manager initialization."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_reference_reset import LIBRARY
from x86_thread_interface import MANAGER


def run():
    text = source(LIBRARY)
    impl = text[text.index('#include "fnv_win32_task_map_keys.inl"'):text.index('template<>\n// @fnv 0x0044B750')]
    check('task_map_keys', '\n'.join([
        PREAMBLE, method(source(MANAGER), 'unsigned int __cdecl _TlsAlloc()'), impl, TEST,
    ]), ('include/LockFreeMap.h', 'include/InterfacedClass.h', 'include/NiPointer.h', 'include/RecursiveSpinLock.h'))


PREAMBLE = r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cassert>
#include <new>
#include "fnv_x64.h"
#include "MEM_CONTEXT.h"
#include "AutoMemContext.h"
#include "fnv_win32_interface_manager.h"
#include "LockFreeMap.h"
#include "NiPointer.h"
class TESObjectREFR;
class AnimIdle;
class Animation;
class QueuedReference;
class QueuedAnimIdle;
class QueuedReplacementKFList;
class QueuedHelmet;
const char kThreadSafeStructuresSourceFile[] = "ThreadSafeStructures.inl";
static int entries;
AutoMemContext::AutoMemContext(MEM_CONTEXT c, bool track, const char* file, int line)
{
    assert(c == 6 && track && file == kThreadSafeStructuresSourceFile && line == 20);
    ++entries;
}
AutoMemContext::~AutoMemContext() { --entries; }
'''


TEST = r'''
// Test only the concrete methods by qualified call. No fake vtable entries
// for the unimplemented map operations are linked into the fixture.
template<class M, class K> void verify()
{
    alignas(M) unsigned char storage[sizeof(M)]{};
    auto& map = *reinterpret_cast<M*>(storage);
    map.uiNumBuckets = 5039;
    auto low = reinterpret_cast<K>(0x7fffffffU);
    auto high = reinterpret_cast<K>(0x80000000U);
    auto last = reinterpret_cast<K>(0xffffffffU);
    assert(map.M::GetBucketForKey(last) == 0xffffffffU % 5039);
    assert(!map.M::GetBucketForKey(nullptr));
    assert(map.M::IsKeyGreaterOrEqual(high, low) && !map.M::IsKeyGreaterOrEqual(low, high));
    assert(map.M::IsKeyGreaterOrEqual(high, high) && map.M::IsKeyEqual(high, high));
    assert(!map.M::IsKeyEqual(high, low));
    K copy = nullptr;
    map.M::CopyKeyDirect(high, copy);
    assert(copy == high && map.M::CopyKey(last) == last);
    map.M::DeleteKey(copy);
    assert(copy == high);
    map.M::IncrementCount();
    assert(map.M::GetCount() == 1);
    map.M::DecrementCount();
    assert(!map.M::GetCount() && map.uiNumBuckets == 5039);
    typename M::template ThreadSafePointer<typename M::ThreadSafeHashTableNode> bucket;
    assert(!bucket.pPointer);
    typename M::Manager manager(10);
    assert(!entries && manager.uiMaxThreads == 10 && !manager.uiThreadCount);
    for (unsigned i = 0; i < manager.uiMaxThreads; ++i) {
        auto& slot = manager.m_pThreadInterfaceEntries[i];
        assert(!slot.uiThreadID && !slot.pInterface);
    }
    assert(TlsFree(manager.uiTLSIndex));
    delete[] manager.m_pThreadInterfaceEntries;
}
int main()
{
    verify<ReferenceTaskMap, TESObjectREFR*>();
    verify<IdleTaskMap, AnimIdle*>();
    verify<ReplacementTaskMap, Animation*>();
    verify<HelmetTaskMap, TESObjectREFR*>();
}
'''


if __name__ == '__main__':
    run()
