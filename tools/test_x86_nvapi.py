"""Test Win32 renderer driver dispatch against the PC branch conditions."""
from test_x86_actor_stop import source
from test_x86_pair_map import check


def run():
    renderer = source('src/fallout_shared/renderer.cpp')
    assert 'FnvStartup::Nv::ClearTargets(device.api)' in renderer
    assert 'FUN_009febd8' not in renderer
    check('nvapi', TEST)


TEST = r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d9.h>
#include <cassert>
#include <cstdio>
#include "fnv_win32_nvapi.h"
#pragma comment(lib, "d3d9.lib")

using namespace FnvStartup::Nv;
unsigned stage, numLogical, numPhysical, displays, stopDisplay, queries;
int initResult, fail;
IDirect3D9* api;
int __cdecl start() { return initResult; }
int __cdecl version(Display* display, DriverInfo* d) {
    assert(stage++ == 0 && !display && d->version == 0x1008c);
    for (unsigned i = 4; i < sizeof(*d); ++i)
        assert(!reinterpret_cast<unsigned char*>(d)[i]);
    return fail == 1;
}
int __cdecl display(unsigned i, Display** out) {
    assert(stage == 1 && i == displays++ && i < 128);
    *out = nullptr;
    return i == stopDisplay ? -7 : 0;
}
int __cdecl logical(Logical** out, unsigned* count) {
    assert(stage++ == 1);
    out[63] = nullptr;
    *count = numLogical;
    return fail == 2;
}
int __cdecl physical(Physical** out, unsigned* count) {
    assert(stage++ == 2);
    out[63] = nullptr;
    *count = numPhysical;
    return fail == 3;
}
int __cdecl sli(IUnknown* p, SliState* s) {
    assert(stage++ == 3 && p == api && s->version == 0x1001c);
    s->groups = 0;
    return fail == 4 ? -1 : 0;
}

void* __cdecl query(unsigned id) {
    ++queries;
    switch (id) {
    case 0x0150e828: return reinterpret_cast<void*>(&start);
    case 0xf951a4d1: return reinterpret_cast<void*>(&version);
    case 0x9abdd40d: return reinterpret_cast<void*>(&display);
    case 0x48b3ea59: return reinterpret_cast<void*>(&logical);
    case 0xe5ac921f: return reinterpret_cast<void*>(&physical);
    case 0x4b708b54: return reinterpret_cast<void*>(&sli);
    default: assert(false); return nullptr;
    }
}

int main() {
    api = Direct3DCreate9(D3D_SDK_VERSION);
    assert(api);
    Driver d{};
    assert(d.initialize(nullptr) == -1);
    initResult = -1;
    assert(d.initialize(query) == -1 && queries == 1 && !d.ready);
    initResult = 1;
    assert(d.initialize(query) == 0 && queries == 7 && d.ready);
    assert(d.initialize(nullptr) == 0 && queries == 7);
    for (fail = 0; fail <= 4; ++fail)
    for (numLogical = 0; numLogical < 4; ++numLogical)
    for (numPhysical = 0; numPhysical < 4; ++numPhysical) {
        stage = displays = 0;
        stopDisplay = numLogical ? 2 : 128;
        bool expected = !fail ? numPhysical != 0 : fail == 4 && numLogical < numPhysical;
        assert(d.clearTargets(api) == expected);
        assert(stage == (fail ? fail : 4));
        assert(displays == (fail == 1 ? 0 : numLogical ? 3 : 128));
    }
    d.display = nullptr;
    d.sli = nullptr;
    fail = stage = displays = 0;
    numLogical = 1;
    numPhysical = 2;
    assert(d.clearTargets(api) && !displays && stage == 3);
    d.version = nullptr;
    assert(!d.clearTargets(api));

    // Optional live path. Read only; never create a device or change settings.
    Driver live{};
    int init = live.load();
    bool expected = false;
    if (!init && live.version && live.logical && live.physical) {
        DriverInfo info{0x1008c};
        Logical* l[64];
        Physical* p[64];
        unsigned nl = 0, np = 0;
        if (!live.version(nullptr, &info) && !live.logical(l, &nl) && !live.physical(p, &np)) {
            SliState s{0x1001c};
            int result = live.sli ? live.sli(api, &s) : -3;
            std::printf("driver=%u logical=%u physical=%u sli=%d\n", info.driver, nl, np, result);
            expected = result ? nl < np : np > 0;
        }
    }
    std::printf("NVAPI init=%d expected=%d\n", init, expected);
    assert(ClearTargets(api) == expected);
    api->Release();
}
'''


if __name__ == '__main__':
    run()
