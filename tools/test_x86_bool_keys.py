"""Exercise the real Boolean step registrations using their erased Win32 ABI."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_bool_keys import CRT, HANDLERS, OWNER


def run():
    owner, crt = source(OWNER), source(CRT)
    writes = [line for line in crt.splitlines() if '[35] =' in line and
              any(f'&::{name})' in line for name in (*HANDLERS.values(), 'NiStepPosKey_DeleteArray'))]
    assert len(writes) == len(HANDLERS) + 1
    check('bool_keys', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <limits>
#include <cmath>
#include <initializer_list>
#include "fnv_animation_keys.h"
#include "fnv_win32_bool_keys.h"
#include "fnv_win32_key_release.h"
FnvKeys::Registry FnvKeys::registry{};
struct Memory {
    alignas(8) unsigned char buf[56];
    unsigned bytes = 0, frees = 0;
    void* Allocate(size_t n) {
        assert(n <= sizeof buf);
        memset(buf,0xbd,sizeof buf);
        bytes=n;
        return buf;
    }
    void Deallocate(void* p) { assert(p==buf); ++frees; }
} g_memoryManager;
''', owner[owner.index('struct Arr8 {'):owner.index('struct FUN_00a2cf20_Payload')],
        method(owner, 'void __cdecl NiStepBoolKey_Copy('),
        method(owner, 'void __cdecl SelectByteByThreshold('),
        method(owner, 'void __cdecl NiStepPosKey_DeleteArray('),
        'int main() {', *writes, r'''
    using namespace FnvKeys;
    BoolKeyA291 first{-2.5f,0x3f}, second{8.0f,0x82}, out;
    memset(&out,0xaa,sizeof out);
    auto copy = reinterpret_cast<decltype(&NiStepBoolKey_Copy)>(registry.functions[Copy][35]);
    copy(&out,&first);
    assert(out.time==first.time && out.b==first.b);
    for(unsigned i=5;i<8;i++) assert(reinterpret_cast<unsigned char*>(&out)[i]==0xaa);
    auto choose = reinterpret_cast<decltype(&SelectByteByThreshold)>(registry.functions[Interpolate][35]);
    unsigned char sentinels[]={33,0,44};
    for(float ratio : { -2.0f, std::nextafter(1.0f,0.0f), 1.0f, 3.0f,
                         std::numeric_limits<float>::quiet_NaN() }) {
        choose(ratio,&first,&second,sentinels+1);
        assert(sentinels[1]==(ratio<1.0f ? 0x3f : 0x82));
        assert(sentinels[0]==33 && sentinels[2]==44);
    }
    auto alloc = reinterpret_cast<decltype(&AllocateArr8Array)>(registry.functions[Allocate][35]);
    auto release = reinterpret_cast<decltype(&NiStepPosKey_DeleteArray)>(registry.functions[Delete][35]);
    for(unsigned n : {0u,1u,5u}) {
        auto keys=alloc(n);
        assert(keys==g_memoryManager.buf+4 && g_memoryManager.bytes==4+8*n);
        unsigned cookie;
        memcpy(&cookie,g_memoryManager.buf,4);
        assert(cookie==n && g_memoryManager.buf[4+8*n]==0xbd);
        release(keys);
    }
    assert(g_memoryManager.frees==3);
}
''']))


if __name__ == '__main__':
    run()
