"""Win32: run the five production loader entries against a recording allocator."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_controller_loaders import ANIM, SDM


def run():
    sdm = source(SDM)
    bodies, registrations = [], []
    for index, cls, factory in (
        (8, 'NiBoneLODController', 'CreateBoneLODController'),
        (39, 'NiLookAtController', 'NiLookAtController_CreateObject'),
        (44, 'NiPathController', 'NiPathController_CreateObject'),
        (49, 'NiRollController', 'NiRollController_CreateObject'),
        (59, 'NiUVController', 'NiUVController_CreateObject'),
    ):
        unit = source(ANIM + cls.lower() + '.cpp')
        key = f's_sz{index:02d}'
        assert f'static const char {key}[] = "{cls}";' in sdm
        call = f'NiStream::RegisterObjectLoader({key}, {factory});'
        assert sdm.count(call) == 1
        registrations.append(f'const char {key}[] = "{cls}";\n' + call)
        if index == 39:
            bodies.append(method(unit, 'inline NiLookAtController* AllocateLookAtController()'))
        if index == 59:
            bodies.append(method(unit, 'NiUVController::NiUVController()'))
        bodies.append(method(unit, 'NiObject* __cdecl ' + factory + '()'))
    check('controller_loaders', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <cstddef>
#include <intrin.h>
#include <new>
alignas(16) static unsigned char bytes[0x70];
static size_t requested;
static bool fail;
struct NiMemObject {
    static void* operator new(size_t n) noexcept {
        requested = n;
        return fail ? nullptr : bytes;
    }
    static void* operator new(size_t, void* p) noexcept { return p; }
};
struct NiObject : NiMemObject { virtual bool IsGeometryController() const { return false; } unsigned refs; };
struct NiTimeController : NiObject {
    unsigned short m_uiObjectFlags;
    char clock[0x2a];
    NiTimeController() : m_uiObjectFlags(0x4c) { refs = 0; }
};
void __fastcall FnvConstructTimeController(void* p) { new (p) NiTimeController; }
struct NiBoneLODController : NiTimeController {
    int lod = -1;
    char arrays[0x30];
};
struct NiLookAtController : NiTimeController { char m_uFlags[4]; void* m_pkLookAt; };
struct NiRollController : NiTimeController { int tail[2]; };
struct Ref { void* m_pObject; };
struct NiPathController : NiTimeController {
    unsigned short m34, pad;
    int m38, m3c;
    Ref m_spPathData, m_spPctData;
    int m48;
    float m4c, m50, m54;
    unsigned short m58, pad2;
    float m5c;
    int m60;
};
struct NiUVController : NiTimeController {
    NiUVController();
    bool IsGeometryController() const override { return true; }
    unsigned m_uiLastUOffsetIdx, m_uiLastUTilingIdx, m_uiLastVOffsetIdx, m_uiLastVTilingIdx;
    unsigned short m_usTextureSet;
    Ref m_spUVData;
    bool m_bChanged;
};
static int DAT_01098634, DAT_0109893c, DAT_01098c14;
using Loader = NiObject* (__cdecl*)();
struct NiStream {
    static inline Loader loaders[5];
    static inline int count;
    static void RegisterObjectLoader(const char* name, Loader loader) {
        const char* names[] = {"NiBoneLODController","NiLookAtController","NiPathController",
                               "NiRollController","NiUVController"};
        assert(count < 5 && !strcmp(name,names[count]));
        loaders[count++] = loader;
    }
};
''', *bodies, 'int main() {', *registrations, r'''
    assert(NiStream::count == 5);
    size_t sizes[] = {0x68,0x3c,0x64,0x3c,0x50};
    void* tables[] = {nullptr,&DAT_01098c14,&DAT_0109893c,&DAT_01098634};
    for (int i=0; i<5; ++i) {
        fail=true;
        assert(!NiStream::loaders[i]() && requested==sizes[i]);
        fail=false;
        memset(bytes,0xa5,sizeof bytes);
        auto* obj = NiStream::loaders[i]();
        assert(obj==(void*)bytes && requested==sizes[i] && !obj->refs);
        if (i==4) assert(obj->IsGeometryController());
        else if (i) assert(*reinterpret_cast<void**>(obj)==tables[i]);
        for(size_t j=sizes[i]; j<sizeof bytes; ++j) assert(bytes[j]==0xa5);
        auto* c = static_cast<NiTimeController*>(obj);
        assert(c->m_uiObjectFlags == (i==1 ? 0xc : 0x4c));
        if (i==0) assert(static_cast<NiBoneLODController*>(obj)->lod==-1);
        if (i==1) assert(!static_cast<NiLookAtController*>(obj)->m_pkLookAt && bytes[0x36]==0xa5);
        if (i==2) {
            auto* p=static_cast<NiPathController*>(obj);
            assert(p->m4c==-1 && p->m34==3 && p->m60==1 && !p->m58);
            assert(!p->m_spPctData.m_pObject && !p->m_spPathData.m_pObject);
        }
        if (i==3) assert(!bytes[0x34] && !bytes[0x38]);
        if (i==4) {
            for (int j=0x34; j<0x50; ++j)
                assert(bytes[j]==((j==0x46 || j==0x47 || j>0x4c) ? 0xa5 : 0));
        }
    }
}
''']))


if __name__ == '__main__':
    run()
