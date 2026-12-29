"""Verify the 32-bit interlocked return, adjacent words and rollover."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_atomic_counts import LOADER, SCRIPT


def run():
    model = source(LOADER)
    package = source('src/fallout/ai/actorpackage.cpp')
    warning = source('src/fallout_shared/tesscriptfunctions.cpp')
    script = source(SCRIPT)
    assert 'static long g_scriptRunLock;' in script
    assert 'if (::FnvAtomic::Increment(&g_scriptRunLock) == 1)' in script
    assert '::FnvAtomic::Decrement(&g_scriptRunLock);' in script
    assert 'long DAT_01202d9c;' in model and 'static long DAT_01202da0;' in model
    assert '::FnvAtomic::Increment(&DAT_011c3b38)' in model
    assert '::FnvAtomic::Decrement(&DAT_011c3b38)' in model
    check('atomic_counts', '\n'.join([
        r'''
#include <cassert>
#include <thread>
#include "fnv_win32_atomic_counts.h"
struct TESPackage {
    unsigned before=42, uiRefCount=0, after=73;
    unsigned AddRef();
    int Release();
};
struct FUN_0043dc10_shell { unsigned short IOTask_GetNextCounter(); };
long DAT_01202d9c;
int DAT_01202d6c;
''',
        method(package, 'unsigned int TESPackage::AddRef()'),
        method(package, 'int TESPackage::Release()'),
        method(model, 'unsigned short FUN_0043dc10_shell::IOTask_GetNextCounter()'),
        method(warning, 'void MessageHandler_IncDisableWarningCount(bool abTF)'),
        r'''
int main() {
    TESPackage item;
    assert(item.AddRef()==1 && item.AddRef()==2);
    assert(item.Release()==1 && item.Release()==0);
    auto add = [&item] { for (int i=0; i<10000; ++i) item.AddRef(); };
    std::thread one(add), two(add), three(add);
    add();
    one.join(); two.join(); three.join();
    assert(item.uiRefCount==40000 && item.before==42 && item.after==73);
    FUN_0043dc10_shell io;
    DAT_01202d9c=65534;
    assert(io.IOTask_GetNextCounter()==65535);
    assert(io.IOTask_GetNextCounter()==0 && DAT_01202d9c==65536);
    assert(FnvAtomic::Decrement(&DAT_01202d9c)==65535);
    MessageHandler_IncDisableWarningCount(true);
    assert(DAT_01202d6c==1);
    MessageHandler_IncDisableWarningCount(false);
    MessageHandler_IncDisableWarningCount(false);
    assert(!DAT_01202d6c && DAT_01202d9c==65535);
}
''',
    ]))


if __name__ == '__main__':
    run()
