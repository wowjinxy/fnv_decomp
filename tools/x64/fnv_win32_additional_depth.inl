// Win32 E7CEC0..E7DC5D. Extra depth surfaces are not the implicit
// swap-chain depth buffer. Their buffer owns them; the reset list borrows.
#include "fnv_win32_additional_depth.h"
#include "NiDX9AdditionalDepthStencilBufferData.h"
#include "NiTPointerList.h"
#include "NiTListItem.h"
#include <mutex>

extern int DAT_011bf400;
const char* __cdecl GetHResultName(unsigned int);

namespace FnvAdditionalDepth {
using Data = NiDX9AdditionalDepthStencilBufferData;
using List = NiTPointerList<Data*>;
using Node = NiTListItem<Data*>;
static_assert(sizeof(Data) == 0x28 && offsetof(Data, m_eCreateFormat) == 0x20 &&
              offsetof(Data, m_bDiscard) == 0x24 && offsetof(Data, m_eMSAAPref) == 0x10 &&
              offsetof(Data, m_pkSurface) == 0x14);
static_assert(sizeof(Node) == 12 && offsetof(Node, m_element) == 8);
static_assert(sizeof(List) == 12 && offsetof(List, m_kItemCount) == 8);
static_assert(offsetof(NiDX9Renderer, m_adapterIndex) == 0x5c4 &&
              offsetof(NiDX9Renderer, eDevType) == 0x5c8 &&
              offsetof(NiDX9Renderer, m_depthCheckFormat) == 0x5d0);

const NiRTTI type("NiDX9AdditionalDepthStencilBufferData", &depthType); // 0126F5C4

struct Registry {
    CRITICAL_SECTION section; // 0126F600
    List list{};              // 0126F5CC, not the RTTI parent at 0126F5C8
    Registry() { InitializeCriticalSection(&section); }
    void lock() { EnterCriticalSection(&section); }
    void unlock() { LeaveCriticalSection(&section); }
    void Unlink(Node* node) {
        if (node->m_pkPrev)
            node->m_pkPrev->m_pkNext = node->m_pkNext;
        else
            list.m_pkHead = node->m_pkNext;
        if (node->m_pkNext)
            node->m_pkNext->m_pkPrev = node->m_pkPrev;
        else
            list.m_pkTail = node->m_pkPrev;
        node->m_element = nullptr;
        list.m_kItemCount.Deallocate(node);
        --list.m_kItemCount.m_uiCount;
    }
    ~Registry() {
        // FDE340 -> B71300, then FDE330. Never release the payload.
        while (list.m_pkHead)
            Unlink(list.m_pkHead);
        DeleteCriticalSection(&section);
    }
    template<class Visit> void Walk(Visit visit) {
        const std::lock_guard<Registry> guard(*this);
        for (auto* node = list.m_pkHead; node;) {
            auto* data = node->m_element;
            node = node->m_pkNext; // PC advances before the virtual call
            visit(data);
        }
    }
};

Registry& Registered()
{
    static Registry registry;
    return registry;
}

void ShutdownAll()
{
    Registered().Walk([](Data* data) { data->Shutdown(); });
}

void RecreateAll(IDirect3DDevice9* device)
{
    Registered().Walk([device](Data* data) { data->Recreate(device); });
}
}

NiDX9AdditionalDepthStencilBufferData::NiDX9AdditionalDepthStencilBufferData() throw()
    : m_eCreateFormat(0)
{
    using namespace FnvAdditionalDepth;
    auto& registry = Registered();
    const std::lock_guard<Registry> guard(registry);
    auto& list = registry.list;
    auto* node = ::new (list.m_kItemCount.Allocate()) Node{list.m_pkHead, nullptr, this};
    if (list.m_pkHead)
        list.m_pkHead->m_pkPrev = node;
    else
        list.m_pkTail = node;
    ++list.m_kItemCount.m_uiCount;
    list.m_pkHead = node;
}

NiDX9AdditionalDepthStencilBufferData::~NiDX9AdditionalDepthStencilBufferData()
{
    using namespace FnvAdditionalDepth;
    auto& registry = Registered();
    const std::lock_guard<Registry> guard(registry);
    for (auto* node = registry.list.m_pkHead; node; node = node->m_pkNext)
        if (node->m_element == this) {
            registry.Unlink(node);
            break;
        }
    // Release the lock before the base destructor releases the surface.
}

const NiRTTI* NiDX9AdditionalDepthStencilBufferData::GetRTTI() const
{
    return &FnvAdditionalDepth::type;
}

long NiDX9AdditionalDepthStencilBufferData::CheckFormat(unsigned id)
{
    auto* renderer = static_cast<NiDX9Renderer*>(NiRenderer::ms_pRenderer);
    renderer->GetDefaultRT();
    return renderer->m_nativeDevice->api->CheckDeviceFormat(renderer->m_adapterIndex,
        static_cast<D3DDEVTYPE>(renderer->eDevType), static_cast<D3DFORMAT>(renderer->m_depthCheckFormat),
        D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, static_cast<D3DFORMAT>(id));
}

long NiDX9AdditionalDepthStencilBufferData::CreateSurface(IDirect3DDevice9* device, Ni2DBuffer* buffer,
                                                       unsigned id)
{
    D3DMULTISAMPLE_TYPE samples;
    switch (m_eMSAAPref) {
    case Ni2DBuffer::MULTISAMPLE_2: samples = D3DMULTISAMPLE_2_SAMPLES; break;
    case Ni2DBuffer::MULTISAMPLE_4: samples = D3DMULTISAMPLE_4_SAMPLES; break;
    case Ni2DBuffer::MULTISAMPLE_8: samples = D3DMULTISAMPLE_8_SAMPLES; break;
    default: samples = D3DMULTISAMPLE_NONE;
    }
    return device->CreateDepthStencilSurface(buffer->GetWidth(), buffer->GetHeight(),
        static_cast<D3DFORMAT>(id), samples, 0, m_bDiscard, &m_pkSurface, nullptr);
}

bool NiDX9AdditionalDepthStencilBufferData::DescribeSurface()
{
    D3DSURFACE_DESC desc{};
    if (FAILED(m_pkSurface->GetDesc(&desc)))
        return false;
    auto format = std::make_unique<NiPixelFormat>();
    FnvStartup::InitDX9PixelFormat(desc.Format, *format);
    m_pkPixelFormat = format.release();
    return true;
}

bool NiDX9AdditionalDepthStencilBufferData::Recreate(IDirect3DDevice9* device)
{
    if (m_pkSurface)
        Shutdown();
    if (!m_eCreateFormat)
        return false;
    auto hr = CheckFormat(m_eCreateFormat);
    if (SUCCEEDED(hr))
        hr = CreateSurface(device, m_pkBuffer, m_eCreateFormat);
    if (FAILED(hr)) {
        FnvDX9::Diagnostic("NiDX9AdditionalDepthStencilBufferData::Recreate> FAILED %s",
                           GetHResultName(static_cast<unsigned>(hr)));
        return false;
    }
    if (DescribeSurface())
        return true;
    ReleaseDX9(m_pkSurface);
    return false;
}

NiDX9AdditionalDepthStencilBufferData* NiDX9AdditionalDepthStencilBufferData::Create(
    IDirect3DDevice9* device, Ni2DBuffer** buffer, const NiPixelFormat* format, unsigned preference)
{
    if (!format)
        return nullptr;
    const auto id = NiD3DTextureData::ConvertPixelFormatToD3DFormat(*format);
    if (!id)
        return nullptr;
    auto hr = CheckFormat(id);
    std::unique_ptr<NiDX9AdditionalDepthStencilBufferData> data;
    if (SUCCEEDED(hr)) {
        data.reset(new NiDX9AdditionalDepthStencilBufferData);
        data->m_bDiscard = DAT_011bf400;
        data->m_eMSAAPref = static_cast<Ni2DBuffer::MultiSamplePreference>(preference);
        hr = data->CreateSurface(device, *buffer, id);
    }
    if (FAILED(hr)) {
        FnvDX9::Diagnostic("NiDX9AdditionalDepthStencilBufferData::Create> FAILED %s",
                           GetHResultName(static_cast<unsigned>(hr)));
        return nullptr;
    }
    if (!data->DescribeSurface())
        return nullptr;
    data->m_eCreateFormat = id;
    (*buffer)->SetRendererData(data.get());
    data->m_pkBuffer = *buffer;
    return data.release();
}

bool NiDX9Renderer::CreateDepthStencilBuffer(Ni2DBuffer* buffer, const NiPixelFormat* format, unsigned preference)
{
    return buffer && NiDX9AdditionalDepthStencilBufferData::Create(pD3DDevice, &buffer, format, preference);
}
