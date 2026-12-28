"""Exercise the production Win32 owner, TLS manager and real thread slots."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_atomic_exchange import THREAD
from x86_thread_interface import MANAGER, LOADER


def bodies():
    manager = source(MANAGER)
    return '\n'.join([
        method(source(THREAD), 'unsigned int __cdecl gm_GetCurrentThreadId()\n{'),
        method(manager, 'void* __cdecl TlsGetValue_('),
        method(manager, 'int _TlsSetValue(unsigned long index, void* value)\n{'),
        method(manager, 'void* FnvThreadInterface::Manager::Add('),
        method(manager, 'void* FnvThreadInterface::Manager::Get('),
        method(source(LOADER), 'void* __fastcall LockFreeMap_GetInterface_0('),
    ])


def run():
    check('thread_interface', r'''
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cassert>
#include <thread>
#include "fnv_win32_thread_interface.h"
''' + bodies() + r'''
using namespace FnvThreadInterface;
struct Fixture final : Owner {
    unsigned calls = 0;
    bool nullResult = false;
    int data[3]{};
    void Reserved() override { assert(false); }
    void* CreateInterface(unsigned index) override {
        assert(index == calls && index < 3);
        assert(manager->claimed == long(index + 1));
        ++calls;
        return nullResult ? nullptr : &data[index];
    }
};

int main() {
    DWORD key = TlsAlloc();
    assert(key != TLS_OUT_OF_INDEXES);
    Entry entries[3]{};
    Manager manager{2, key, entries, 0};
    Fixture owner;
    owner.manager = &manager;
    assert(Get<int>(&owner) == &owner.data[0]);
    assert(TlsGetValue(key) == entries[0].value);
    assert(entries[0].threadId == GetCurrentThreadId());
    assert(Get<int>(&owner) == &owner.data[0] && manager.claimed == 1);
    std::thread other([&] {
        assert(!TlsGetValue(key));
        assert(Get<int>(&owner) == &owner.data[1]);
        assert(entries[1].threadId == GetCurrentThreadId());
        assert(entries[1].value == &owner.data[1]);
        assert(Get<int>(&owner) == &owner.data[1] && owner.calls == 2);
    });
    other.join();
    assert(Get<int>(&owner) == &owner.data[0]);
    assert(TlsSetValue(key, nullptr));
    assert(Get<int>(&owner) == nullptr && manager.claimed == 3);
    assert(owner.calls == 2 && !entries[2].value && !entries[2].threadId);
    manager.claimed = 2;
    manager.capacity = 3;
    owner.nullResult = true;
    entries[2].value = &owner;
    assert(!Get<int>(&owner) && !entries[2].value);
    assert(entries[2].threadId == GetCurrentThreadId() && owner.calls == 3);
    manager.claimed = 255;
    assert(!Get<int>(&owner) && manager.claimed == 256);
    assert(TlsFree(key));
}
''')


if __name__ == '__main__':
    run()
