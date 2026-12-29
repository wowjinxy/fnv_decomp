#pragma once

// Win32 PC 009FEA2A and 004DB331. Only the five interfaces used by the
// renderer are needed. IDs: https://github.com/NVIDIA/nvapi/blob/main/nvapi_interface.h
namespace FnvStartup { namespace Nv {
struct DriverInfo {
    unsigned version;
    unsigned driver, buildChange;
    char branch[64], adapter[64];
};
struct SliState {
    unsigned version;
    unsigned maxGroups, groups, current, next, previous, currentIsNew;
};
static_assert(sizeof(DriverInfo) == 0x8c && sizeof(SliState) == 0x1c);
struct Display;
struct Logical;
struct Physical;
using Query = void* (__cdecl*)(unsigned);
using Init = int (__cdecl*)();

struct Driver {
    int (__cdecl* version)(Display*, DriverInfo*);
    int (__cdecl* display)(unsigned, Display**);
    int (__cdecl* physical)(Physical**, unsigned*);
    int (__cdecl* logical)(Logical**, unsigned*);
    int (__cdecl* sli)(IUnknown*, SliState*);

    // Keep a successful initialization for the lifetime of the renderer
    // process. A failed initialization may be retried on the next start.
    bool ready;
    int initialize(Query query) {
        if (ready) return 0;
        if (!query) return -1;
        auto init = reinterpret_cast<Init>(query(0x0150e828));
        if (!init || init() < 0) return -1;
        version = reinterpret_cast<decltype(version)>(query(0xf951a4d1));
        display = reinterpret_cast<decltype(display)>(query(0x9abdd40d));
        physical = reinterpret_cast<decltype(physical)>(query(0xe5ac921f));
        logical = reinterpret_cast<decltype(logical)>(query(0x48b3ea59));
        sli = reinterpret_cast<decltype(sli)>(query(0x4b708b54));
        ready = true;
        return 0;
    }

    int load() {
        if (ready) return 0;
        HMODULE dll = ::LoadLibraryExW(L"nvapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!dll) return -2;
        // 009FEA2A leaves the module loaded even when initialization fails.
        return initialize(reinterpret_cast<Query>(::GetProcAddress(dll, "nvapi_QueryInterface")));
    }

    // PC 004DB331..004DB4C5. 004DC040 returns the IDirect3D9 interface
    // (0126F0D8), not the renderer or the IDirect3DDevice9.
    bool clearTargets(IDirect3D9* api) const {
        DriverInfo info{0x1008c};
        if (!version || version(nullptr, &info) != 0) return false;
        Display* displays[128];
        if (display) {
            for (unsigned i = 0; i < 128; ++i)
                if (display(i, &displays[i]) != 0) break;
        }
        Logical* logicals[64];
        Physical* physicals[64];
        unsigned logicalCount, physicalCount;
        if (!logical || logical(logicals, &logicalCount) != 0) return false;
        if (!physical || physical(physicals, &physicalCount) != 0) return false;
        SliState state;
        state.version = 0x1001c;
        // A missing interface reports non-success, just like 009FEA24.
        if (!sli || sli(api, &state) != 0) return logicalCount < physicalCount;
        return physicalCount > 0;
    }
};

inline bool ClearTargets(IDirect3D9* api) {
    static Driver driver{};
    return driver.load() == 0 && driver.clearTargets(api);
}
}} // namespace FnvStartup::Nv
