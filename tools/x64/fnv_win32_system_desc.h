#pragma once
#include "fnv_win32_adapter_formats.h"
#include "NiMemObject.h"
#include "NiTMallocInterface.h"
#include "NiTPrimitiveArray.h"

struct FnvDeviceDesc;
struct AdapterApi;
struct DisplayMode;

struct FnvModeDesc : NiMemObject {
    unsigned Width, Height, bitsPerPixel, Format;
    FnvAdapterFormats rates;
    explicit FnvModeDesc(const DisplayMode& mode);
    void AppendRate(unsigned value);
};
static_assert(sizeof(FnvModeDesc) == 0x1c && offsetof(FnvModeDesc, rates) == 0x10);
static_assert(offsetof(FnvModeDesc, bitsPerPixel) == 8 && offsetof(FnvModeDesc, Format) == 12);

struct FnvAdapterDesc : NiMemObject {
    int handle;
    unsigned char identifier[0x44c];
    NiTPrimitiveArray<FnvModeDesc*> modes;
    FnvDeviceDesc* hardware;
    FnvDeviceDesc* reference;

    FnvAdapterDesc(AdapterApi*, int index, FnvAdapterFormats&);
    ~FnvAdapterDesc();
    FnvAdapterDesc(const FnvAdapterDesc&) = delete;
    FnvAdapterDesc& operator=(const FnvAdapterDesc&) = delete;
    FnvDeviceDesc* GetDevice(unsigned type) const;
    const void* GetDeviceCaps(unsigned type) const;
    unsigned char CanRenderWindowed(unsigned type) const;
    unsigned ModeCount() const { return modes.m_usSize; }
    FnvModeDesc* GetMode(unsigned i) const { return modes.m_pBase[i]; }
};
static_assert(sizeof(FnvAdapterDesc) == 0x468 && offsetof(FnvAdapterDesc, identifier) == 4);
static_assert(offsetof(FnvAdapterDesc, modes) == 0x450 && offsetof(FnvAdapterDesc, hardware) == 0x460);
static_assert(offsetof(FnvAdapterDesc, reference) == 0x464);

struct FnvSystemDesc : NiMemObject {
    unsigned adapterCount;
    NiTPrimitiveArray<FnvAdapterDesc*> adapters;

    FnvSystemDesc(AdapterApi*, FnvAdapterFormats&);
    ~FnvSystemDesc();
    FnvSystemDesc(const FnvSystemDesc&) = delete;
    FnvSystemDesc& operator=(const FnvSystemDesc&) = delete;
    FnvAdapterDesc* GetAt(unsigned i) const {
        return i < adapters.m_usSize ? adapters.m_pBase[i] : nullptr;
    }
};
static_assert(sizeof(FnvSystemDesc) == 0x14 && offsetof(FnvSystemDesc, adapters) == 4);
using FnvAdapterSlots = NiTPrimitiveArray<FnvAdapterDesc*>;
static_assert(sizeof(FnvAdapterSlots) == 16 && offsetof(FnvAdapterSlots, m_pBase) == 4);
static_assert(offsetof(FnvAdapterSlots, m_usMaxSize) == 8 && offsetof(FnvAdapterSlots, m_usSize) == 10);
static_assert(offsetof(FnvAdapterSlots, m_usESize) == 12 && offsetof(FnvAdapterSlots, m_usGrowBy) == 14);

namespace FnvD3D9 { extern FnvSystemDesc* system; } // 0126F0E8, sole owner
void* __cdecl NiDX9SystemDesc_Get();
void* __cdecl TESRenderer_GetSystemDesc();
FnvAdapterDesc* __cdecl TESRenderer_GetAdapter(unsigned index);
