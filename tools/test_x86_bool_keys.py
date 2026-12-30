"""Exercise the real Boolean step registrations using their erased Win32 ABI."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_bool_keys import BOOL, CRT, HANDLERS, INSERT, OWNER


def run():
    owner, crt = source(OWNER), source(CRT)
    interp = source(BOOL)
    writes = [line for line in crt.splitlines() if '[35] =' in line and
              any(f'&::{name})' in line for name in (*HANDLERS.values(), 'NiStepPosKey_DeleteArray'))]
    assert len(writes) == len(HANDLERS) + 1
    check('bool_keys', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <limits>
#include <cmath>
#include <initializer_list>
#include "NiAnimationKey.h"
#include "fnv_animation_keys.h"
#include "fnv_win32_bool_keys.h"
#include "fnv_win32_key_release.h"
FnvKeys::Registry FnvKeys::registry{};
struct Memory {
    alignas(8) unsigned char storage[2][56];
    unsigned char* buf;
    unsigned bytes = 0, frees = 0, allocations = 0;
    BoolKeyA291** watch = nullptr;
    unsigned* count = nullptr;
    unsigned expected = 0;
    void* Allocate(size_t n) {
        buf=storage[allocations++ % 2];
        assert(n <= 56);
        memset(buf,0xbd,56);
        bytes=n;
        return buf;
    }
    void Deallocate(void* p) {
        if (watch) {
            assert(*count==expected);
            assert(*watch==reinterpret_cast<BoolKeyA291*>(static_cast<unsigned char*>(p)+4));
            assert(p!=buf);
        } else assert(p==buf);
        ++frees;
        memset(p,0xdd,56);
    }
} g_memoryManager;
''', owner[owner.index('struct Arr8 {'):owner.index('struct FUN_00a2cf20_Payload')],
        method(owner, 'void __cdecl NiStepBoolKey_Copy('),
        method(owner, 'void __cdecl SelectByteByThreshold('),
        method(owner, 'void __cdecl NiStepPosKey_DeleteArray('),
        method(owner, 'bool NiAnimationKey::FindKeyIndex('),
        interp[interp.index('struct BooleanKey :'):interp.index('namespace sa27320')],
        owner[owner.index('extern "C" { unsigned char DAT_011f367d'):owner.index('// @fnv 0x00a291d0')],
        method(owner, 'extern "C" unsigned char __cdecl NiBoolKey_GenInterpDefault('),
        method(source(INSERT), 'bool __cdecl Runtime_AllocateStorage_00a2ccd0('),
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
    auto insert = reinterpret_cast<decltype(&Runtime_AllocateStorage_00a2ccd0)>(registry.functions[Insert][35]);
    BoolKeyA291* keys=nullptr;
    unsigned n=0;
    auto& mm=g_memoryManager;
    mm.watch=&keys;
    mm.count=&n;
    assert(insert(2, keys, n) && n==1 && keys[0].b==0 && keys[0].time==2);
    keys[0].b=1;
    mm.expected=2;
    assert(insert(8, keys, n) && keys[1].b==1);
    keys[1].b=0;
    auto saved=keys;
    assert(!insert(8,keys,n));
    assert(!insert(std::numeric_limits<float>::quiet_NaN(),keys,n));
    assert(n==2 && saved==keys && mm.allocations==5 && mm.frees==4);
    mm.expected=3;
    assert(insert(4,keys,n) && keys[1].b==1 && keys[2].time==8 && keys[2].b==0);
    mm.expected=4;
    assert(insert(-1,keys,n) && keys[0].b==1 && keys[1].time==2 && keys[2].time==4);
    unsigned cursor=0;
    auto track=reinterpret_cast<const NiAnimationKey*>(keys);
    assert(!NiBoolKey_GenInterp(8,track,5,n,&cursor,8) && cursor==2);
    assert(NiBoolKey_GenInterp(1,track,5,n,&cursor,8) && cursor==0);
    assert(NiBoolKey_GenInterpDefault(-2,keys,5,n,8)==1);
    assert(NiBoolKey_GenInterpDefault(9,keys,5,n,8)==0);
    mm.watch=nullptr;
    release(keys);
    assert(mm.frees==mm.allocations);
}
''']))


if __name__ == '__main__':
    run()
