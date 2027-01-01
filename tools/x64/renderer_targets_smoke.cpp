#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <limits>
#include <utility>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "fnv_d3d9_device.h"
#include "fnv_dx9_default_view.h"
#include "fnv_dx9_texture_formats.h"
#include "fnv_dx9_texture_upload.h"
#ifdef FNV64_TEXTURE_SMOKE
#pragma warning(push)
#pragma warning(disable: 4099 4201 4273 4458) // stock Gamebryo typedefs and legacy inlines
#define FNV64_NIPOINTER_INLINE_BODIES
#endif
#pragma warning(push)
#pragma warning(disable: 4099 4201) // Legacy class/struct spellings and union fields.
#include "NiRenderer.h"
#include "NiRTTI.h"
#include "NiColorA.h"

// Only the allocator is substituted here, as in the string-table smoke.
// The buffer, target group, ref counts, pixel-format and DX9 data classes
// are exactly the code compiled into the native game object files.
void* NiMemObject::operator new(size_t size) { return ::operator new(size); }
void NiMemObject::operator delete(void* address, size_t) { ::operator delete(address); }
void* _NiMalloc_00aa1070(unsigned count) { return std::malloc(count); }
void _NiFree_00aa10f0(void* p) { std::free(p); }
NiRenderer* NiRenderer::ms_pRenderer = nullptr;
NiColorA::NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}

#include "fnv_native_dx9_targets.inl"
#include "fnv_native_dx9_index_buffers.inl"
#include "fnv_native_dx9_vertex_buffers.inl"
#include "fnv_native_nipixelformat.inl"
#include "fnv_native_nirtti.inl"
#include "fnv_native_nistream_group.inl"
#include "fnv_native_nirefobject.inl"
#include "fnv_native_niobject.inl"
#include "../../src/gamebryo2.2/corelibs/nimain/niviewerstrings.cpp"
#include "fnv_native_ni_targets.inl"
#if defined(_M_IX86)
#include "fnv_backbuffer_format.inl"
#endif
#include "fnv_native_ni2dbuffer_ops.inl"
#pragma warning(pop)

// This smoke doesn't create extra depth surfaces.
bool FnvStartup::CreateAdditionalDepthBuffer(NiDepthStencilBuffer&, const NiPixelFormat&, unsigned)
{
    std::abort();
}

#ifdef FNV64_TEXTURE_SMOKE
#include "NiSourceTexture.h"
#include "NiFile.h"
#include "NiImageConverter.h"
#include "NiRTTI.h"
#include "NiExtraData.h"
#include "NiTimeController.h"
#include "NiPersistentSrcTextureRendererData.h"
#if defined(_M_IX86)
#include <algorithm>
#include "NiNode.h"
#include "NiProperty.h"
#include "NiCollisionObject.h"
#include "NiTListItem.h"
#include "fnv_scene_equal.inl"
#endif
#include "fnv_startup_scene.h"
#include "../../src/gamebryo2.2/corelibs/nimain/nipixelformat.inl"
#include <mutex>
#include <vector>

// The probe covers the generated images. If an unrelated stock NIF,
// persistent-texture, or file loader is entered, fail instead of faking it.
bool DAT_011a9594 = false;
void NiObjectNET::LoadBinary(NiStream&) { std::abort(); }
void NiObjectNET::LinkObject(NiStream&) { std::abort(); }
#if defined(_M_IX86)
void NiObjectNET::PostLinkObject(NiStream&) { std::abort(); }
#endif
void NiObjectNET::ProcessClone(CloningProcess&) { std::abort(); }
void NiTexture::LoadBinary(NiStream&) { std::abort(); }
void NiSourceTexture::LoadBinary(NiStream&) { std::abort(); }
NiObject* NiStream::GetLoadedObject() { std::abort(); }
unsigned NiStream::GetLinkID() { std::abort(); }
void NiStream::ReadLinkID() { std::abort(); }
void NiStream::WriteFixedString(const NiFixedString&) { std::abort(); }
void ConvertLegacyPixelFormat(NiPixelFormat&, NiPixelFormat::Format, unsigned char, unsigned*) { std::abort(); }
NiImageConverter* NiImageConverter::GetSharedImageConverter() { std::abort(); }
#if defined(_M_IX86)
// This in-memory renderer test never opens a deferred texture.
NiFile* NiFile::GetFile(const char*, OpenMode, unsigned) { std::abort(); }
#endif
unsigned NiPersistentSrcTextureRendererData::GetWidth(unsigned) const { std::abort(); }
unsigned NiPersistentSrcTextureRendererData::GetHeight(unsigned) const { std::abort(); }
namespace FnvStartup { bool UploadSourceTextureOnCurrentRenderer(NiSourceTexture&) { std::abort(); } }
void NiStandardizeFilePath(NiFixedString* name)
{
    if (std::strcmp(name->m_kHandle, "Clipper Image")) // no normalization required for this generated name
        std::abort();
}
namespace fnv_00a76960 {
void NiImageConverter_ConvertFilenameToPlatformSpecific(char** path, char** platform)
{
    *platform = *path; // Windows flavor with no forced file extension
    NiGlobalStringTable::IncRefCount(*platform);
}
}

#include "fnv_native_string_table.inl"
#include "fnv_native_pixel_storage.inl"
#include "fnv_native_pixel_stream.inl"
#include "fnv_native_niobjectnet.inl"
#include "fnv_native_nitexture.inl"
#include "fnv_native_nisourcetexture.inl"
#include "fnv_native_texture_name.inl"
#include "fnv_native_dx9_source_textures.inl"
#include "fnv_native_rendered_texture.inl"
#pragma warning(pop)
#endif

namespace {
#ifdef FNV64_TEXTURE_SMOKE
template <class Release>
int ReadClipperPixels(IDirect3DDevice9& device, IDirect3DTexture9& texture, Release releaseSurface,
                      bool reversed = false)
{
    auto* backRaw = static_cast<IDirect3DSurface9*>(nullptr);
    auto* readRaw = static_cast<IDirect3DSurface9*>(nullptr);
    if (FAILED(device.GetRenderTarget(0, &backRaw)))
        return 40;
    std::unique_ptr<IDirect3DSurface9, Release> back(backRaw, releaseSurface);
    D3DSURFACE_DESC surface{};
    if (FAILED(back->GetDesc(&surface)) || FAILED(device.CreateOffscreenPlainSurface(surface.Width, surface.Height,
            surface.Format, D3DPOOL_SYSTEMMEM, &readRaw, nullptr)))
        return 41;
    std::unique_ptr<IDirect3DSurface9, Release> read(readRaw, releaseSurface);
    const float width = static_cast<float>(surface.Width);
    const float height = static_cast<float>(surface.Height);
    NiPoint2 vertices[4];
    vertices[0].x = vertices[3].x = -0.5f;
    vertices[1].x = vertices[2].x = width - 0.5f;
    vertices[0].y = vertices[1].y = -0.5f;
    vertices[2].y = vertices[3].y = height - 0.5f;
    NiPoint2 uv[4];
    uv[0].x = uv[3].x = uv[0].y = uv[1].y = 0;
    uv[1].x = uv[2].x = uv[2].y = uv[3].y = 1;
    NiDX9VertexBufferManager vertexBuffers(device);
    NiDX9IndexBufferManager indexBuffers(&device);
    NiPoint2 degenerate[4];
    for (auto& pt : degenerate)
        pt.x = pt.y = 0;
    const auto first = vertexBuffers.PackTransformedVB(4, degenerate, nullptr, uv);
    const auto second = vertexBuffers.PackTransformedVB(4, vertices, nullptr, uv);
    auto* indices = indexBuffers.GetQuadBuffer(1, 1, true, D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT);
    if (!first || first.BaseVertex() || first.LockFlags() != D3DLOCK_DISCARD ||
        !second || second.BaseVertex() != 4 || second.LockFlags() != D3DLOCK_NOOVERWRITE ||
        !vertexBuffers.BindDynamic(second) || !indices || FAILED(device.SetIndices(indices)) ||
        FAILED(device.Clear(0, nullptr, D3DCLEAR_TARGET, 0xff1a6bcc, 1.0f, 0)) ||
        FAILED(device.SetTexture(0, &texture)) ||
        FAILED(device.SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE)) || FAILED(device.SetRenderState(D3DRS_ZENABLE, FALSE)) ||
        FAILED(device.SetRenderState(D3DRS_LIGHTING, FALSE)) || FAILED(device.SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT)) ||
        FAILED(device.SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT)) ||
        FAILED(device.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1)) ||
        FAILED(device.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE)) ||
        FAILED(device.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE)) || FAILED(device.BeginScene()))
        return 42;
    const HRESULT draw = device.DrawIndexedPrimitive(D3DPT_TRIANGLELIST, static_cast<INT>(second.BaseVertex()), 0, 4, 0, 2);
    const HRESULT end = device.EndScene();
    device.SetTexture(0, nullptr);
    if (FAILED(draw) || FAILED(end) || FAILED(device.GetRenderTargetData(back.get(), read.get())))
        return 43;
    D3DLOCKED_RECT lock{};
    if (FAILED(read->LockRect(&lock, nullptr, D3DLOCK_READONLY)))
        return 44;
    unsigned left = 0, right = 0;
    const auto* row = static_cast<const unsigned char*>(lock.pBits) + (surface.Height / 2) * lock.Pitch;
    std::memcpy(&left, row + (surface.Width / 4) * sizeof(left), sizeof(left));
    std::memcpy(&right, row + (surface.Width * 3 / 4) * sizeof(right), sizeof(right));
    if (FAILED(read->UnlockRect()) || (left & 0xffffff) != (reversed ? 0xffffffu : 0u) ||
        (right & 0xffffff) != (reversed ? 0u : 0xffffffu))
        return 45;
    return 0;
}

bool CheckTextureNames()
{
    struct DerivedSource : NiSourceTexture {
        const NiRTTI* GetRTTI() const override
        {
            static const NiRTTI derived("DerivedSource", &NiSourceTexture::ms_RTTI);
            return &derived;
        }
    };
    NiSourceTexture source;
    DerivedSource child;
    NiRenderedTexture rendered;
    if (BSUtilities_GetTextureName(nullptr) || BSUtilities_GetTextureName(&rendered))
        return false;
    for (NiSourceTexture* texture : {&source, static_cast<NiSourceTexture*>(&child)})
    {
        texture->m_kFilename.m_kHandle = NiGlobalStringTable::AddString("source.tga");
        if (BSUtilities_GetTextureName(texture))
            return false;
        auto* platform = NiGlobalStringTable::AddString("platform.dds");
        texture->m_kPlatformFilename.m_kHandle = platform;
        const auto refs = StringRecord(platform)->refs;
        if (BSUtilities_GetTextureName(texture) != platform || StringRecord(platform)->refs != refs)
            return false;
    }
    return true;
}

bool CheckRenderedTextures(IDirect3DDevice9& device)
{
    const auto initialObjects = NiRefObject::ms_lObjectCount;
    const auto initialTexture = NiTexture::GetFirstTexture();
    const auto validSurface = [](Ni2DBuffer* buffer, unsigned width, unsigned height) {
        auto* data = static_cast<NiDX92DBufferData*>(buffer->m_spRendererData);
#if defined(_M_IX86)
        if (!data || !data->m_pkPixelFormat) return false;
        const auto refs = data->GetRefCount();
        if (FnvTexture::BackBufferFormat(buffer) != data->m_pkPixelFormat ||
            data->GetRefCount() != refs) return false;
#endif
        D3DSURFACE_DESC desc{};
        return data && data->m_pkBuffer == buffer && data->m_pkSurface &&
               SUCCEEDED(data->m_pkSurface->GetDesc(&desc)) && desc.Width == width && desc.Height == height &&
               desc.Format == D3DFMT_A8R8G8B8 && (desc.Usage & D3DUSAGE_RENDERTARGET);
    };
    {
        NiRenderedTexture image;
        if (BindNativeTexture(device, &image, Ni2DBuffer::MULTISAMPLE_NONE, nullptr))
            return false;
        image.m_spRenderTargetBuffer = Ni2DBuffer::Create(8, 4);
#if defined(_M_IX86)
        if (!image.m_spRenderTargetBuffer.m_pObject ||
            FnvTexture::BackBufferFormat(image.m_spRenderTargetBuffer.m_pObject)) return false;
#endif
        if (!BindNativeTexture(device, &image, Ni2DBuffer::MULTISAMPLE_NONE, nullptr) ||
            !validSurface(image.m_spRenderTargetBuffer.m_pObject, 8, 4))
            return false;
        NiRenderedCubeMap cube;
        for (auto& face : cube.m_ppCubeMapFaces)
            face = Ni2DBuffer::Create(8, 8);
        if (!BindNativeTexture(device, &cube, Ni2DBuffer::MULTISAMPLE_NONE, &cube))
            return false;
        for (const auto& face : cube.m_ppCubeMapFaces)
            if (!validSurface(face.m_pObject, 8, 8))
                return false;
        const auto firstData = cube.m_ppCubeMapFaces[0]->m_spRendererData;
        cube.m_ppCubeMapFaces[5] = static_cast<Ni2DBuffer*>(nullptr);
        if (BindNativeTexture(device, &cube, Ni2DBuffer::MULTISAMPLE_NONE, &cube) ||
            cube.m_ppCubeMapFaces[0]->m_spRendererData != firstData ||
            !validSurface(cube.m_ppCubeMapFaces[0].m_pObject, 8, 8))
            return false;
    }
    return NiRefObject::ms_lObjectCount == initialObjects && NiTexture::GetFirstTexture() == initialTexture;
}

int CheckTextureDefaults(HWND window, bool ex)
{
    const auto initialObjects = NiRefObject::ms_lObjectCount;
    const FnvStartup::DeviceRequest request{64, 64, 1, window, window,
        D3DADAPTER_DEFAULT, 0, 3, D3DFMT_UNKNOWN, 3, 0, 0, 0, 60, ex};
    FnvStartup::NativeRenderDevice device;
    if (FAILED(FnvStartup::CreateD3D9Device(request, device)))
        return 46;
    if (!CheckRenderedTextures(*device.device))
        return 68;
    // The generated image must go to this device, even if global preloading is on.
    DAT_011a9594 = true;
    auto defaults = FnvStartup::CreateRendererTextureDefaults(*device.api, *device.device, request.adapter,
        device.caps.DeviceType, device.presentation.BackBufferFormat, device.isEx);
    DAT_011a9594 = false;
    if (!defaults || !defaults->clipper || !defaults->white[0] || defaults->fallbackSlot > 5 ||
        NiTexture::GetFirstTexture() != defaults->clipper.get() ||
        defaults->clipper->GetRTTI()->m_pkBaseRTTI != &NiTexture::ms_RTTI ||
        defaults->clipper->GetWidth() != 2 || defaults->clipper->GetHeight() != 1 ||
        std::strcmp(defaults->clipper->GetPath().m_kHandle, "Clipper Image"))
        return 47;
    for (unsigned table = 0; table < defaults->formats.tables.size(); ++table)
    {
        const auto& data = defaults->formats.tables[table];
        for (unsigned slot = 0; slot < data.formats.size(); ++slot)
        {
            const auto format = FnvStartup::TextureFormatOrder[slot];
            const auto support = format != D3DFMT_UNKNOWN && device.api->CheckDeviceFormat(request.adapter,
                device.caps.DeviceType, device.presentation.BackBufferFormat, 0,
                table < 2 ? D3DRTYPE_TEXTURE : D3DRTYPE_CUBETEXTURE, format) == D3D_OK;
            const auto* descriptor = data.Find(slot);
            if (support != (descriptor != nullptr) ||
                (descriptor && (descriptor->m_uiRendererHint != unsigned(format) || descriptor->m_uiExtraData != slot)))
                return 48;
        }
        if (const auto& white = defaults->white[table])
        {
            if (white->GetWidth() != 4 || white->GetHeight() != 4)
                return 49;
            for (unsigned byte = 0; byte < white->GetSizeInBytes(0); ++byte)
                if (white->GetPixels()[byte] != 0xff)
                    return 49;
        }
    }
    auto* data = static_cast<FnvStartup::NativeDX9SourceTextureData*>(defaults->clipper->m_pkRendererData);
    D3DSURFACE_DESC tex{};
    if (!data || !data->Texture() || FAILED(data->Texture()->GetLevelDesc(0, &tex)) ||
        tex.Format != D3DFORMAT(defaults->white[0]->m_kPixelFormat.m_uiRendererHint) ||
        tex.Pool != (ex ? D3DPOOL_DEFAULT : D3DPOOL_MANAGED))
        return 50;
    auto* original = data->Texture();
    auto checkPixels = [&](bool reversed) {
        return ReadClipperPixels(*device.device, *original, [](auto* surface) { surface->Release(); }, reversed);
    };
    if (const auto status = checkPixels(false))
        return status;

    auto& source = *defaults->clipper;
    auto* pixels = source.m_spSrcPixelData.m_pObject;
    if (!source.m_bStatic || !pixels)
        return 69;
    auto* first = pixels->GetPixels();
    std::memset(first, 0xff, pixels->m_uiPixelStride);
    std::memset(first + pixels->m_uiPixelStride, 0, pixels->m_uiPixelStride);
    source.m_bStatic = false;
    if (!data->Refresh(*device.device, source) || checkPixels(false))
        return 70; // unchanged revision
    ++pixels->m_uiRevID;
    source.m_bStatic = true;
    if (!data->Refresh(*device.device, source) || checkPixels(false))
        return 71;
    source.m_bStatic = false;
    const auto format = pixels->m_kPixelFormat.m_uiRendererHint;
    pixels->m_kPixelFormat.m_uiRendererHint = D3DFMT_UNKNOWN;
    if (data->Refresh(*device.device, source))
        return 72;
    pixels->m_kPixelFormat.m_uiRendererHint = format;
    if (!data->Refresh(*device.device, source) || data->Texture() != original || checkPixels(true))
        return 73;
    source.DestroyAppPixelData();
    if (!data->Refresh(*device.device, source) || checkPixels(true))
        return 74;

    // Check compressed and multi-face layouts without pretending the upload path supports cubes.
    NiPixelFormat dxt;
    FnvStartup::InitTextureFormat(8, dxt);
    NiPixelData mip(8, 4, dxt, 3, 6);
    if (mip.GetSizeInBytes(0) != 16 || mip.GetSizeInBytes(1) != 8 || mip.GetSizeInBytes(2) != 8 ||
        mip.GetPixels(2, 5) - mip.GetPixels(0, 0) != 184 ||
        FnvStartup::UploadDX9Texture(*device.device, ex, mip))
        return 51;
    try
    {
        const auto max = (std::numeric_limits<unsigned>::max)();
        NiPixelData impossible(max, max, dxt, 1, 1);
        return 52;
    }
    catch (const std::length_error&) {}
    defaults.reset();
    if (NiTexture::GetFirstTexture() || NiRefObject::ms_lObjectCount != initialObjects + 1)
        return 53;
    std::printf("D3D9%s textures: 4 format tables, white defaults, Clipper GPU readback, revision refresh and cleanup passed\n",
                ex ? "Ex" : "");
    return 0;
}
#endif

template <size_t N>
bool CheckIndices(IDirect3DIndexBuffer9* buffer, const unsigned short (&expected)[N])
{
    void* data = nullptr;
    if (!buffer || FAILED(buffer->Lock(0, sizeof(expected), &data, D3DLOCK_READONLY)))
        return false;
    const bool equal = data && std::memcmp(data, expected, sizeof(expected)) == 0;
    return SUCCEEDED(buffer->Unlock()) && equal;
}

int CheckIndexBuffers(HWND window, bool ex)
{
    using FnvStartup::IndexBuffers::Buffer;
    const FnvStartup::DeviceRequest request{64, 64, 1, window, window, D3DADAPTER_DEFAULT,
        0, 3, D3DFMT_UNKNOWN, 3, 0, 0, 0, 60, ex};
    FnvStartup::NativeRenderDevice device;
    if (FAILED(FnvStartup::CreateD3D9Device(request, device)))
        return 20;
    const auto initialObjects = NiRefObject::ms_lObjectCount;
    {
        NiDX9IndexBufferManager manager(device.device);
        D3DINDEXBUFFER_DESC desc{};
        Buffer raw(manager.CreateIndexBuffer(12, 0, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM, &desc));
        if (!raw || desc.Size != 12 || desc.Pool != D3DPOOL_SYSTEMMEM || desc.Format != D3DFMT_INDEX16 ||
            desc.Type != D3DRTYPE_INDEXBUFFER || manager.CreateIndexBuffer(0, 0, D3DFMT_INDEX16, D3DPOOL_DEFAULT))
            return 21;

        unsigned capacityBytes = desc.Size;
        const unsigned short strip[]{2, 1, 0, 3};
        if (manager.Upload(strip, 4, raw.get(), 6, 0, D3DPOOL_SYSTEMMEM, capacityBytes) != raw.get() ||
            capacityBytes != 12 || !CheckIndices(raw.get(), strip))
            return 22;
        const unsigned short larger[]{3, 0, 1, 4, 2, 5, 6};
        Buffer replacement(manager.Upload(larger, 7, raw.get(), 8, 0, D3DPOOL_SYSTEMMEM, capacityBytes));
        if (!replacement || replacement.get() == raw.get() || capacityBytes != 16 ||
            !CheckIndices(replacement.get(), larger) || !CheckIndices(raw.get(), strip))
            return 23;

        const unsigned short quadIndices[]{0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7};
        auto* quad = manager.GetQuadBuffer(1, 2, false, 0, D3DPOOL_SYSTEMMEM);
        if (!quad || manager.GetQuadBuffer(2, 2, true, 0, D3DPOOL_SYSTEMMEM) != quad ||
            !CheckIndices(quad, quadIndices) || manager.GetQuadBuffer(1, 1, true, 0, D3DPOOL_SYSTEMMEM) != quad ||
            manager.GetQuadBuffer(16385, 16385, true, 0, D3DPOOL_SYSTEMMEM))
            return 24;

        const unsigned char connect[]{1, 0, 3, 1};
        const unsigned short lineIndices[]{0, 1, 2, 3, 3, 0};
        unsigned indexCount = 0;
        auto* line = manager.ResizeTempLineConnectivityIB(4, connect, &indexCount, 0, D3DPOOL_SYSTEMMEM);
        const unsigned char open[]{0, 1, 0, 0};
        const unsigned short openIndices[]{1, 2};
        if (indexCount != 6 || !CheckIndices(line, lineIndices) ||
            manager.ResizeTempLineConnectivityIB(4, open, &indexCount, 0, D3DPOOL_SYSTEMMEM) != line ||
            indexCount != 2 || !CheckIndices(line, openIndices))
            return 25;

        IDirect3DIndexBuffer9* ring[5]{};
        for (unsigned i = 0; i < 5; ++i)
        {
            ring[i] = manager.AcquireCachedBuffer(24, 0, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM);
            if (!ring[i])
                return 26;
            for (unsigned j = 0; j < i; ++j)
                if (ring[i] == ring[j])
                    return 27;
        }
        if (manager.AcquireCachedBuffer(12, 0, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM) != ring[0])
            return 28;
        auto* grown = manager.AcquireCachedBuffer(64, 0, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM);
        if (!grown || FAILED(grown->GetDesc(&desc)) || desc.Size != 64)
            return 29;

        auto* transient = manager.AcquireCachedBuffer(24, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT);
        if (!transient || FAILED(device.device->SetIndices(transient)))
            return 30;
        // Retain explicit references so the driver cannot reuse addresses when
        // we verify that the manager discarded each of its transient slots.
        transient->AddRef(); quad->AddRef(); line->AddRef();
        Buffer oldDefault(transient), oldQuad(quad), oldLine(line);
        manager.DestroyDefaultBuffers();
        IDirect3DIndexBuffer9* bound = nullptr;
        const HRESULT binding = device.device->GetIndices(&bound);
        const Buffer boundOwner(bound);
        auto* newDefault = manager.AcquireCachedBuffer(24, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT);
        auto* newQuad = manager.GetQuadBuffer(2, 2, true, 0, D3DPOOL_SYSTEMMEM);
        auto* newLine = manager.ResizeTempLineConnectivityIB(4, connect, &indexCount, 0, D3DPOOL_SYSTEMMEM);
        if (FAILED(binding) || bound || !newDefault || newDefault == transient || !newQuad || newQuad == quad ||
            !newLine || newLine == line ||
            manager.AcquireCachedBuffer(12, 0, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM) != ring[2])
            return 31;

        if (FAILED(device.device->SetIndices(newDefault)))
            return 32;
        manager.DestroyDefaultBuffers();
        oldDefault.reset(); // every external ref to a default-pool buffer must be gone
        auto presentation = device.presentation;
        const HRESULT reset = ex ? static_cast<IDirect3DDevice9Ex*>(device.device)->ResetEx(&presentation, nullptr)
                                 : device.device->Reset(&presentation);
        if (FAILED(reset) || manager.AcquireCachedBuffer(24, 0, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM) != ring[3])
            return 33;
        auto* afterReset = manager.AcquireCachedBuffer(24, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT);
        if (!afterReset || FAILED(afterReset->GetDesc(&desc)) || desc.Size != 24 ||
            FAILED(device.device->SetIndices(afterReset)))
            return 34;
    }
    if (NiRefObject::ms_lObjectCount != initialObjects)
        return 35;
    std::printf("D3D9%s index buffers: uploads, quads, lines, cache reuse and device reset passed\n",
                ex ? "Ex" : "");
    return 0;
}

int CheckVertexBuffers(HWND window, bool ex)
{
    const auto initialObjects = NiRefObject::ms_lObjectCount;
    const FnvStartup::DeviceRequest request{64, 64, 1, window, window,
        D3DADAPTER_DEFAULT, 0, 3, D3DFMT_UNKNOWN, 3, 0, 0, 0, 60, ex};
    FnvStartup::NativeRenderDevice device;
    if (FAILED(FnvStartup::CreateD3D9Device(request, device)))
        return 53;

    {
        NiDX9VertexBufferManager manager(*device.device);
        NiPoint2 vertices[64];
        for (auto& v : vertices)
            v.x = v.y = 0;
        if (manager.PackTransformedVB(0, vertices, nullptr, nullptr) ||
            manager.PackTransformedVB(4, nullptr, nullptr, nullptr) ||
            manager.PackTransformedVB(65536, vertices, nullptr, nullptr))
            return 54;
        const auto first = manager.PackTransformedVB(64, vertices, nullptr, nullptr);
        const auto second = manager.PackTransformedVB(64, vertices, nullptr, nullptr);
        if (!first || !second || first.BaseVertex() || first.LockFlags() != D3DLOCK_DISCARD ||
            second.BaseVertex() != 64 || second.LockFlags() != D3DLOCK_NOOVERWRITE ||
            !manager.BindDynamic(first) || !manager.BindDynamic(second))
            return 55;

        NiColorA colors[4] = { {1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1} };
        auto colored = manager.PackTransformedVB(4, vertices, colors, nullptr);
        if (!colored || colored.Stride() != 20 || colored.Format() != (D3DFVF_XYZRHW | D3DFVF_DIFFUSE) ||
            !manager.BindDynamic(colored))
            return 56;
        {
            IDirect3DVertexBuffer9* boundRaw = nullptr;
            UINT offset = 0, stride = 0;
            const auto result = device.device->GetStreamSource(0, &boundRaw, &offset, &stride);
            const FnvStartup::VertexBuffers::Buffer bound(boundRaw);
            D3DVERTEXBUFFER_DESC desc{};
            if (FAILED(result) || !bound || FAILED(bound->GetDesc(&desc)) || offset || stride != 20 ||
                desc.FVF != colored.Format() || desc.Pool != D3DPOOL_DEFAULT ||
                desc.Usage != (D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY))
                return 57;
        }

        const auto wrapped = manager.PackTransformedVB(1, vertices, nullptr, nullptr);
        if (!wrapped || wrapped.BaseVertex() || wrapped.LockFlags() != D3DLOCK_DISCARD ||
            manager.BindDynamic(first) || manager.BindDynamic(second) || !manager.BindDynamic(wrapped) ||
            !manager.BindDynamic(colored))
            return 58;
        manager.EndFrame();
        if (manager.BindDynamic(wrapped) || manager.BindDynamic(colored))
            return 59;
        const auto nextFrame = manager.PackTransformedVB(4, vertices, nullptr, nullptr);
        if (!nextFrame || nextFrame.BaseVertex() != 1 || !manager.BindDynamic(nextFrame))
            return 60;
        manager.DestroyDefaultBuffers();
        if (manager.BindDynamic(nextFrame))
            return 61;
        auto presentation = device.presentation;
        const auto reset = ex ? static_cast<IDirect3DDevice9Ex*>(device.device)->ResetEx(&presentation, nullptr)
                              : device.device->Reset(&presentation);
        const auto afterReset = manager.PackTransformedVB(4, vertices, nullptr, nullptr);
        if (FAILED(reset) || !afterReset || afterReset.BaseVertex() || afterReset.LockFlags() != D3DLOCK_DISCARD ||
            manager.BindDynamic(nextFrame) || !manager.BindDynamic(afterReset))
            return 62;
    }
    if (NiRefObject::ms_lObjectCount != initialObjects)
        return 63;
    std::printf("D3D9%s vertex buffers: formats, append, discard, frame lifetime and device reset passed\n",
                ex ? "Ex" : "");
    return 0;
}

int CheckDefaultView(IDirect3DDevice9& device, unsigned width, unsigned height)
{
    FnvStartup::DX9DefaultView state;
    if (FnvStartup::InitializeDX9DefaultView(device, 0, height, state) ||
        !FnvStartup::InitializeDX9DefaultView(device, width, height, state))
        return 64;
    D3DMATRIX view{}, projection{};
    D3DVIEWPORT9 viewport{};
    if (FAILED(device.GetTransform(D3DTS_VIEW, &view)) || FAILED(device.GetTransform(D3DTS_PROJECTION, &projection)) ||
        FAILED(device.GetViewport(&viewport)) || viewport.X || viewport.Y ||
        viewport.Width != width || viewport.Height != height || viewport.MinZ != 0 || viewport.MaxZ != 1)
        return 65;
    if (std::memcmp(&view, &state.view, sizeof(view)) ||
        std::memcmp(&projection, &state.projection, sizeof(projection)) || view._13 != 1.0f || view._31 != 1.0f ||
        view._22 != 1.0f || view._44 != 1.0f || view._11 != 0.0f || projection._34 != 1.0f || projection._44 != 0)
        return 66;
    const auto& combined = state.viewProjection;
    const auto depth = [&combined](float x) { return (x * combined._13 + combined._43) / (x * combined._14); };
    if (std::fabs(depth(0.1f)) > 0.000001f || std::fabs(depth(1.0f) - 1.0f) > 0.000001f ||
        combined._22 != 1.0f || combined._31 != 1.0f)
        return 67;
    return 0;
}

int CheckGroup(HWND window, bool ex, bool depth)
{
    const FnvStartup::DeviceRequest request{64, 64, depth ? 8u : 1u, window, window,
        D3DADAPTER_DEFAULT, 1, 3, D3DFMT_UNKNOWN, 3, 0, 0, 0, 60, ex}; // non-pure to read transforms back
    const auto initialObjects = NiRefObject::ms_lObjectCount;
    FnvStartup::NativeRenderDevice device;
    FnvStartup::ImplicitRenderTargets acquired;
    if (FAILED(FnvStartup::CreateD3D9Device(request, device)) || FAILED(acquired.Acquire(device)))
        return 1;

    std::unique_ptr<NiRenderTargetGroup> group(FnvStartup::CreateDefaultRenderTargetGroup(device, std::move(acquired)));
    if (!group || acquired.Color() || acquired.Depth() || group->vf41() != 1 || group->Unk_23(0) != 64 ||
        group->vf36(0) != 64 || group->GetBuffer_00ee84f0(1) || group->GetBuffer_00ee84f0(4) ||
        group->GetRTTI()->m_pkBaseRTTI != &NiObject::ms_RTTI)
        return 2;

    auto* color = group->GetBuffer_00ee84f0(0);
    auto* data = static_cast<NiDX9ImplicitBufferData*>(group->GetBufferRendererData(0));
    auto* depthData = static_cast<NiDX9ImplicitDepthStencilBufferData*>(group->vf51());
    if (!color || !data || data->m_pkBuffer != color || color->GetRefCount() != 1 || data->GetRefCount() != 1 ||
        group->vf39(0)->m_uiRendererHint != static_cast<unsigned>(device.presentation.BackBufferFormat) ||
        !data->CanDisplayFrame() || !data->SetRenderTarget(device.device, 0) || !!depthData != depth)
        return 3;
    if (depth && (!depthData->SetDepthTarget(device.device) || group->GetDepthStencilWidth() != 64 ||
                  group->GetDepthStencilHeight() != 64 ||
                  group->GetPixelFormat()->m_uiRendererHint != static_cast<unsigned>(device.presentation.AutoDepthStencilFormat)))
        return 4;
    if (!depth && (group->GetDepthStencilBuffer() || group->GetPixelFormat()))
        return 5;

    if (!data->Shutdown() || data->m_pkSurface || data->m_pkPixelFormat || data->m_pkD3DDevice9 ||
        !data->Recreate(device.device) || !data->SetRenderTarget(device.device, 0))
        return 6;
    if (depth && (!depthData->Shutdown() || depthData->m_pkSurface || depthData->m_pkPixelFormat ||
                  !depthData->Recreate(device.device) || !depthData->SetDepthTarget(device.device)))
        return 7;

    if (FAILED(device.device->Clear(0, nullptr, D3DCLEAR_TARGET | (depth ? D3DCLEAR_ZBUFFER : 0), 0xff3579bd, 1, 0)))
        return 8;
    if (const int view = CheckDefaultView(*device.device, group->Unk_23(0), group->vf36(0)))
        return view;
    group->SetResolveDepthBufferMode(true);
    if (!group->vf46())
        return 9;
    group.reset();
    if (NiRefObject::ms_lObjectCount != initialObjects)
        return 10;
    std::printf("D3D9%s Gamebryo targets: %s, bindings, recreation, default view and reference cleanup passed\n",
                ex ? "Ex" : "", depth ? "color+depth" : "color only");
    return 0;
}
}

int main()
{
#ifdef FNV64_TEXTURE_SMOKE
    if (!CheckTextureNames())
        return 81;
    NiGlobalStringTable_FreeUnusedStrings();
    std::puts("Source texture names: type chain, platform handle and borrowing passed");
#endif
    std::printf("Native Windows %u-bit renderer target test\n", unsigned(sizeof(void*) * 8));
    HWND window = ::CreateWindowExW(0, L"STATIC", L"Native target group smoke", WS_OVERLAPPEDWINDOW,
                                   0, 0, 128, 128, nullptr, nullptr, ::GetModuleHandleW(nullptr), nullptr);
    if (!window)
        return 11;
    int status = 0;
    for (bool ex : {false, true})
        for (bool depth : {false, true})
            if (!status)
            {
                status = CheckGroup(window, ex, depth);
                if (status) std::printf("Gamebryo target smoke failed: %d (Ex=%d, depth=%d)\n", status, ex, depth);
            }
    for (bool ex : {false, true})
        if (!status)
        {
            status = CheckIndexBuffers(window, ex);
            if (status) std::printf("Gamebryo index buffer smoke failed: %d (Ex=%d)\n", status, ex);
        }
    for (bool ex : {false, true})
        if (!status)
        {
            status = CheckVertexBuffers(window, ex);
            if (status) std::printf("Gamebryo vertex buffer smoke failed: %d (Ex=%d)\n", status, ex);
        }
#ifdef FNV64_TEXTURE_SMOKE
    for (bool ex : {false, true})
        if (!status)
        {
            status = CheckTextureDefaults(window, ex);
            if (status) std::printf("Gamebryo texture smoke failed: %d (Ex=%d)\n", status, ex);
        }
#endif
    ::DestroyWindow(window);
    return status;
}
