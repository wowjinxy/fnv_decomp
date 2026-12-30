"""Test Win32 key-array deallocation via the real erased dispatch records."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_key_release import OWNER, SLOTS


def run():
    writes = []
    for path, slots in SLOTS.items():
        code = source(path)
        lines = [line.strip() for line in code.splitlines() if '&::NiStepPosKey_DeleteArray)' in line]
        assert len(lines) == len(slots)
        assert all(f'[FnvKeys::Delete][{slot}]' in line for slot, line in zip(slots, lines))
        writes.extend(lines)
    check('key_release', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include "fnv_animation_keys.h"
#include "fnv_win32_key_release.h"
FnvKeys::Registry FnvKeys::registry{};
struct Memory {
    unsigned calls = 0;
    void* last = nullptr;
    void Deallocate(void* allocation) { ++calls; last = allocation; }
} g_memoryManager;
''', method(source(OWNER), 'void __cdecl NiStepPosKey_DeleteArray('),
        'int main() {', *writes, r'''
    unsigned called=0;
    for (unsigned slot=0; slot<FnvKeys::Entries; ++slot) {
        auto fn=FnvKeys::registry.functions[FnvKeys::Delete][slot];
        if (!fn) continue;
        auto release=reinterpret_cast<void (__cdecl*)(void*)>(fn);
        assert(release==&NiStepPosKey_DeleteArray);
        release(nullptr);
        assert(g_memoryManager.calls==called);
        unsigned storage[]={2,0x11223344,0x55667788};
        release(storage+1);
        ++called;
        assert(g_memoryManager.calls==called && g_memoryManager.last==storage);
        assert(storage[0]==2 && storage[1]==0x11223344 && storage[2]==0x55667788);
    }
    assert(called==11);
}
''']))


if __name__ == '__main__':
    run()
