#pragma once
#include "NiDX9RenderTargetInfo.h"
#include "NiMemObject.h"
#include "NiTPointerMap.h"
#include "NiTPointerList.h"
#include "NiTListItem.h"
#include "_D3DFORMAT.h"
#include <cstddef>

struct S00e7b590_D3D;
struct OuterNode;
using RenderFormatMapBase = NiTMapBase<NiTPointerAllocator<unsigned>, _D3DFORMAT, NiDX9RenderTargetInfo*>;
using RenderFormatMap = NiTPointerMap<_D3DFORMAT, NiDX9RenderTargetInfo*>;

// E7B260 / E7B040. The display format owns the targets, the pointer map
// owns its buckets and pooled nodes. Never shallow-copy either owner.
struct FnvDisplayFormat : NiMemObject {
    int key;
    bool windowedSupported;
    bool fullscreenSupported;
    RenderFormatMap modes;

    FnvDisplayFormat(S00e7b590_D3D*, int adapter, int type, int format, bool fullscreen, bool windowed);
    FnvDisplayFormat(const FnvDisplayFormat&) = delete;
    FnvDisplayFormat& operator=(const FnvDisplayFormat&) = delete;
    ~FnvDisplayFormat();
    int FindBestFullscreenFormat(unsigned format, int depth, int stencil);
};
static_assert(sizeof(NiDX9DepthStencilEntry) == 4 && sizeof(NiDX9RenderTargetInfo) == 0x48);
static_assert(offsetof(NiDX9RenderTargetInfo, m_akFullscreen) == 0x24);
static_assert(sizeof(RenderFormatMap) == 16 && sizeof(RenderFormatMap::EntryType) == 12);
static_assert(offsetof(RenderFormatMap, m_uiHashSize) == 4 && offsetof(RenderFormatMap, m_ppkHashTable) == 8);
static_assert(offsetof(RenderFormatMap, m_kItemCount) == 12);
static_assert(sizeof(FnvDisplayFormat) == 0x18 && offsetof(FnvDisplayFormat, key) == 0);
static_assert(offsetof(FnvDisplayFormat, windowedSupported) == 4 && offsetof(FnvDisplayFormat, fullscreenSupported) == 5);
static_assert(offsetof(FnvDisplayFormat, modes) == 8);

struct S00e7b590_Caps {
    int DeviceType;
    unsigned fields[75];
};

struct FnvDeviceDesc : NiMemObject {
    using Node = NiTListItem<FnvDisplayFormat*>;
    int m_iOwnerObjectOffset;
    S00e7b590_Caps caps;
    NiTPointerList<FnvDisplayFormat*> items{};
    unsigned char m_flag140;

    FnvDeviceDesc(S00e7b590_D3D*, int adapter, int type, int format, OuterNode**);
    FnvDeviceDesc(const FnvDeviceDesc&) = delete;
    FnvDeviceDesc& operator=(const FnvDeviceDesc&) = delete;
    ~FnvDeviceDesc();
    unsigned NiDX9SystemDesc_GetNearestDepthStencilFormat(unsigned, unsigned, unsigned, unsigned);
};
static_assert(sizeof(FnvDeviceDesc) == 0x144 && offsetof(FnvDeviceDesc, caps) == 4);
static_assert(offsetof(FnvDeviceDesc, items) == 0x134 && offsetof(FnvDeviceDesc, m_flag140) == 0x140);
static_assert(sizeof(FnvDeviceDesc::Node) == 12 && offsetof(FnvDeviceDesc::Node, m_element) == 8);
