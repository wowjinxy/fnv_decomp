"""Check controller entry adjustments and the real aligned-free calculation."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_listener_delete import DELETE, CONTROLLER, ENTRIES, PRIMARY, DESTRUCT


def run():
    assert PRIMARY in source(DELETE) and DESTRUCT in source(CONTROLLER)
    free = method(source('src/staging/blk_00540000_od.cpp'), 'void __cdecl ourMemalignFree(')
    entries = '\n'.join(source(path) for path in ENTRIES)
    check('listener_delete', r'''
#include <cassert>
#include <cstddef>
#include <initializer_list>
#include "fnv_win32_listener_entry.h"
static void* expected;
static void* allocation;
static unsigned events;
struct MemoryManager {
    static MemoryManager& Instance() { static MemoryManager instance; return instance; }
    void Deallocate(void* p) {
        assert(p==allocation && events==1);
        events=2;
    }
};
struct hkpCharacterContext { char prefix[12]; unsigned unk0C; char pad[32]; };
namespace fnv_00c705c0 {
struct ListenerBase { char storage[0x184]; };
struct FUN_00c705c0 {
    char prefix[0x3ec]; unsigned unk0C; char gap[32]; ListenerBase listener; void* ref594;
    ~FUN_00c705c0() { assert(this==expected && events==0); events=1; }
};
}
#include <new>
''' + free + '\n' + DESTRUCT + PRIMARY + entries + r'''
template<class T> void exercise(unsigned offset) {
    for (unsigned gap=1; gap<=16; ++gap) {
        for (unsigned flags : {0u,1u,2u,3u,0x80000000u,0xffffffffu}) {
            alignas(16) unsigned char storage[0x700];
            auto* object=::new (storage+16) fnv_00c705c0::FUN_00c705c0;
            expected=object;
            allocation=storage+16-gap;
            storage[15]=static_cast<unsigned char>(gap);
            events=0;
            auto* part=reinterpret_cast<T*>(storage+16+offset);
            assert(part->destroy(flags)==expected);
            assert(events==1+(flags&1));
        }
    }
}
int main() {
    exercise<FnvCharacter::ListenerDeletion>(0x410);
    exercise<FnvCharacter::ContextDeletion>(0x3e0);
}
''')


if __name__ == '__main__':
    run()
