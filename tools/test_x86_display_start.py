"""Run native gamma, menu fade, display enumeration and ADL query against a fixture."""

from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    stage = source('src/staging/blk_004c0000_od.cpp')
    renderer = source('src/fallout_shared/renderer.cpp')
    menu = source('src/bsmenu/menu.cpp')
    check('display_start', '\n'.join([r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <limits>
#include "RendererAspect.h"
namespace fnv_004dc710 {
    struct DISPLAY_DEVICEA {
        unsigned long cb;
        char names[160];
        unsigned long StateFlags;
        char ids[256];
    };
    using HMODULE = void*;
    int unloaded, devices;
    int primary = 1;
    int EnumDisplayDevicesA(const char* name, int i, DISPLAY_DEVICEA* d, int flags) {
        assert(!name && !flags && d->cb == 424);
        ++devices;
        if (i == 2) return 0;
        d->StateFlags = i == primary ? 5 : 1;
        return 1;
    }
    int FreeLibrary(HMODULE p) { assert(p); ++unloaded; return 1; }
}
static int live, loads, destroyed, count = 3, width = 5760, height = 1080;
static bool fail, unavailable;
static void* LoadLibraryA(const char* name) {
    ++loads;
    return unavailable || !strcmp(name,"atiadlxx.dll") ? nullptr : &loads;
}
void ourMemset(void* dst, int value, unsigned n) { memset(dst,value,n); }
static void Deallocate(void* p) { --live; ::operator delete(p); }
''', method(stage, 'void* __stdcall Object_AllocateStorage(').replace('operator new(size)', '(++live, operator new(size))'),
        method(stage, 'void __stdcall ClearAndFreePointer(void* apPointer)'),
        method(stage, 'int __cdecl Object_ProcessAndReturnValue_004dd2a0('),
        stage[stage.index('struct EFAdapterText'):stage.index('// Loads the AMD Eyefinity DLL')], r'''
template<class T> T* alloc(int n) {
    T* p = static_cast<T*>(Object_AllocateStorage(n * sizeof(T)));
    memset(p,0,n * sizeof(T));
    return p;
}
int create(void*(__stdcall* f)(unsigned), int connected) { assert(connected && f); return 0; }
int destroy() { ++destroyed; return 0; }
int number(int* n) { *n=1; return 0; }
int info(EFAdapterInfo* out, int n) {
    assert(n == 0x624);
    out->iOSDisplayIndex = 1;
    return 0;
}
int map(int, int*, EFDisplayMap**, int* n, EFDisplayTarget** targets, int flags) {
    assert(flags==1);
    if (fail) return 1;
    *n=count; *targets=alloc<EFDisplayTarget>(count);
    for(int i=0;i<count;++i) (*targets)[i].iDisplayLogicalIndex=i;
    return 0;
}
int indexOf(int,int,EFDisplayTarget*,int* out) { *out=2; return 0; }
int config(int, int idx, EFSLSMap* m, int* n, EFSLSTarget** targets, int* modes, EFNativeMode** native,
           int*, EFBezelMode**, int*, EFTransientMode**, int*, EFSLSOffset**, int flags) {
    assert(idx==2 && flags==2);
    m->kGrid.iSLSGridRow=1; m->kGrid.iSLSGridColumn=count;
    *n=count; *targets=alloc<EFSLSTarget>(count);
    for(int i=0;i<count;++i) {
        (*targets)[i].iGridX=i;
        (*targets)[i].iDisplayLogicalIndex=i;
    }
    *modes=1; *native=alloc<EFNativeMode>(1);
    (*native)->iXResTmp=width; (*native)->iYResData=height;
    return 0;
}
int mode(int,int,int* n,EFMode** out) {
    *n=1; *out=alloc<EFMode>(1);
    (*out)->iXResTmp=width; (*out)->iYResData=height;
    return 0;
}
static void* GetProcAddress(void* mod, const char* name) {
    assert(mod==&loads);
#define IMPORT(key,type,fn) if (!strcmp(name,"ADL_" key)) return reinterpret_cast<void*>(static_cast<type>(fn))
    IMPORT("Main_Control_Create", EFMainControlCreate, create);
    IMPORT("Main_Control_Destroy", EFMainControlDestroy, destroy);
    IMPORT("Adapter_NumberOfAdapters_Get", EFNumberOfAdaptersGet, number);
    IMPORT("Adapter_AdapterInfo_Get", EFAdapterInfoGet, info);
    IMPORT("Display_SLSMapIndex_Get", EFSLSMapIndexGet, indexOf);
    IMPORT("Display_SLSMapConfig_Get", EFSLSMapConfigGet, config);
    IMPORT("Display_Modes_Get", EFModesGet, mode);
    IMPORT("Display_DisplayMapConfig_Get", EFDisplayMapConfigGet, map);
#undef IMPORT
    assert(false); return nullptr;
}
''', renderer[renderer.index('bool g_bGRGammaDirty ='):renderer.index('extern RendererSetting g_kGRGammaSetting;')],
        *[line for line in renderer.splitlines() if line.startswith(('bool DAT_011c70ed =', 'bool DAT_011c70ee =', 'float DAT_01189494 ='))],
        'float DAT_011ad83c = 1.0f;',
        method(stage, 'void __cdecl Renderer_SetGamma('),
        'float DAT_01189490 = 720.0f;',
        stage[stage.index('// PC data defaults'):stage.index('struct FUN_004de2d0_StandIn')],
        stage[stage.index('// Loads the AMD Eyefinity DLL'):], r'''
namespace Interface { enum { FADING_OUT = 8 }; }
struct Tile {
    float fade = 0;
    bool ContainsTrait(int t) { assert(t == 0xfa3); return true; }
    float GetFloat(int t) { assert(t == 0xfc1 || t == 0xfc2); return t == 0xfc1 ? fade : 9; }
};
struct Menu {
    Tile* pMenu;
    int xFadeState = 0;
    bool iIsModal = false;
    void LoadMenuData();
};
static float timer;
void Interface_NewTimer(Menu*, float value) { timer = value; }
void Interface_PopFromEnterStack(bool,int) { assert(false); }
void ClearInterfaceState(int) { assert(false); }
void Interface_UpdateAllTimers() {}
''', method(menu, 'void Menu::LoadMenuData('), r'''
int main() {
    assert(!g_bGRGammaDirty && g_fGRGamma==1 && DAT_011ad83c==1);
    Renderer_SetGamma(1); Renderer_SetGamma(0); Renderer_SetGamma(-1);
    Renderer_SetGamma(std::numeric_limits<float>::quiet_NaN());
    assert(!g_bGRGammaDirty && g_fGRGamma==1 && DAT_011ad83c==1);
    Renderer_SetGamma(1.75f);
    assert(g_bGRGammaDirty && g_fGRGamma==1.75f && DAT_011ad83c==1.75f);
    g_bGRGammaDirty=false;
    Renderer_SetGamma(1.75f);
    assert(!g_bGRGammaDirty);
    Tile t;
    Menu menu{&t};
    menu.LoadMenuData();
    assert(timer==9 && menu.xFadeState==8);
    t.fade=-2;
    menu.LoadMenuData();
    assert(timer==-2);

    using namespace fnv_004dc710;
    assert(DAT_01189484 && DAT_01189488==1280.f/720 && DAT_01189498==720);
    unavailable=true;
    InitEyefinityDisplayInfo();
    assert(loads==2 && !unloaded && devices==2);
    unavailable=false;
    primary=-1;
    InitEyefinityDisplayInfo();
    assert(devices==5 && unloaded==1 && destroyed==1 && !live && !DAT_011c70ed);
    primary=1;
    fail=true;
    InitEyefinityDisplayInfo();
    assert(!live && unloaded==2 && !DAT_011c70ed);
    fail=false;
    DAT_01189484=false;
    InitEyefinityDisplayInfo();
    assert(!live && !DAT_011c70ed && DAT_01189494==1280);
    DAT_01189484=true;
    InitEyefinityDisplayInfo();
    assert(!live && DAT_011c70ed && DAT_011c70ee && !DAT_011c70ef);
    assert(DAT_01189494==1920 && DAT_01189498==1080 && DAT_011c70f0==1920);
    assert(DAT_0118948c==5760 && DAT_01189490==1080 && DAT_01189488==5760.f/1080);
    DAT_011c70ee=false;
    count=2; width=2160; height=1920;
    InitEyefinityDisplayInfo();
    assert(DAT_011c70ef && !DAT_011c70ee && DAT_01189494==2160 && DAT_01189498==1920);
    assert(!live && destroyed==5 && unloaded==5);
}
''']), headers=['include/RendererAspect.h'])


if __name__ == '__main__':
    run()
