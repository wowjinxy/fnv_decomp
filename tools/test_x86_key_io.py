"""Read and write real Win32 Boolean keys via the registered handlers."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_key_io import BOOL, CRT, OWNER, READ


def run():
    owner, crt, reader = map(source, (OWNER, CRT, READ))
    writes = [line for line in crt.splitlines() if '[35] =' in line and '&FnvKeyIO::' in line]
    assert len(writes) == 2
    check('key_io', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include "fnv_animation_keys.h"
#include "fnv_win32_key_io.h"
#include "fnv_win32_bool_keys.h"
#include "fnv_win32_key_release.h"
FnvKeys::Registry FnvKeys::registry{};
struct Memory {
    alignas(8) unsigned char storage[32];
    unsigned allocs = 0, frees = 0;
    void* Allocate(size_t bytes) {
        ++allocs;
        assert(bytes == 4 || bytes == 28);
        memset(storage,0xcd,sizeof storage);
        return storage;
    }
    void Deallocate(void* mem) { assert(mem==storage); ++frees; }
} g_memoryManager;

struct NiBinaryStream {
    unsigned pad, m_uiAbsoluteCurrentPos;
    unsigned (__cdecl* m_pfnRead)(NiBinaryStream*,void*,unsigned,unsigned*,unsigned);
    unsigned (__cdecl* m_pfnWrite)(NiBinaryStream*,const void*,unsigned,unsigned*,unsigned);
};
struct NiStream { char pad[0x24c]; NiBinaryStream* m_pkIstr; NiBinaryStream* m_pkOstr; };
static unsigned char wire[16];
static unsigned reads, writes;
unsigned __cdecl read(NiBinaryStream* in, void* ptr, unsigned n, unsigned* size, unsigned count) {
    assert(size && *size==n && count==1 && n==((reads++%2)?1u:4u));
    unsigned pos=in->m_uiAbsoluteCurrentPos;
    assert(pos+n<=15);
    memcpy(ptr,wire+pos,n);
    return n;
}
unsigned __cdecl write(NiBinaryStream* out, const void* ptr, unsigned n, unsigned* size, unsigned count) {
    assert(size && *size==n && count==1 && n==((writes++%2)?1u:4u));
    unsigned pos=out->m_uiAbsoluteCurrentPos;
    assert(pos+n<=15);
    memcpy(wire+pos,ptr,n);
    return n;
}
unsigned __cdecl shortWrite(NiBinaryStream*, const void*, unsigned n, unsigned* size, unsigned count) {
    assert(*size==n && count==1);
    return n-1;
}
''', owner[owner.index('struct Arr8 {'):owner.index('struct FUN_00a2cf20_Payload')],
        method(owner, 'void __cdecl NiStepPosKey_DeleteArray('),
        method(owner, 'void __cdecl FnvKeyIO::WriteWord('),
        method(source(BOOL), 'void __cdecl FnvKeyIO::WriteStep('),
        method(owner, 'void __cdecl FnvKeyIO::WriteSteps('),
        method(reader, 'static void ReadBoolStep('),
        method(reader, 'NiAnimationKey* __cdecl FnvKeyIO::ReadSteps('),
        'int main() {', *writes, r'''
    using namespace FnvKeys;
    NiBinaryStream in{0,0,read,nullptr}, out{0,0,nullptr,write};
    NiStream stream{{},&in,&out};
    auto save=reinterpret_cast<decltype(&FnvKeyIO::WriteSteps)>(registry.functions[Save][35]);
    auto load=reinterpret_cast<decltype(&FnvKeyIO::ReadSteps)>(registry.functions[Create][35]);
    save(stream,nullptr,0);
    auto empty=load(stream,0);
    assert(reads==0 && writes==0);
    NiStepPosKey_DeleteArray(empty);
    BoolKeyA291 track[]={{1,0},{2,0x80},{-4,1}};
    wire[15]=0xbb;
    save(stream,track,3);
    const unsigned char expected[]={0,0,128,63,0, 0,0,0,64,1, 0,0,128,192,1, 0xbb};
    assert(writes==6 && out.m_uiAbsoluteCurrentPos==15 && !memcmp(wire,expected,16));
    wire[9]=0xa7;
    auto keys=reinterpret_cast<BoolKeyA291*>(load(stream,3));
    assert(in.m_uiAbsoluteCurrentPos==15 && reads==6);
    for(unsigned i=0;i<3;++i) {
        assert(keys[i].time==track[i].time && keys[i].b==(track[i].b!=0));
        for(unsigned j=5;j<8;++j) assert(reinterpret_cast<unsigned char*>(&keys[i])[j]==0xcd);
    }
    NiStepPosKey_DeleteArray(keys);
    assert(g_memoryManager.allocs==2 && g_memoryManager.frees==2);
    out.m_pfnWrite=shortWrite;
    save(stream,track,1);
    assert(out.m_uiAbsoluteCurrentPos==18);
}
''']))


if __name__ == '__main__':
    run()
