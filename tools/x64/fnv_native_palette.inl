// PC NiPalette, vtable 0109F3FC. The renderer owns the callback, not
// the palette list; in particular it runs outside the list lock.
#include "NiPalette.h"
#include "NiDX9Renderer.h"
#include "NiBinaryStream.h"
#include "NiStream.h"
#include "NiRTTI.h"
#include "MemoryManager.h"
#include "MemoryManagerGlobals.h"
#include "fnv_image_reader_lock.h"
#include <cstring>
#include <climits>

static_assert(sizeof(NiPalette) == 0x24 && sizeof(NiPalette::PaletteColorEntry) == 4);
static_assert(offsetof(NiPalette, m_bAlpha) == 8 && offsetof(NiPalette, m_uiEntries) == 0xc);
static_assert(offsetof(NiPalette, m_uiRevID) == 0x10 && offsetof(NiPalette, m_pkPalette) == 0x14);
static_assert(offsetof(NiPalette, m_pkRendererData) == 0x18);
static_assert(offsetof(NiPalette, m_pkPrev) == 0x1c && offsetof(NiPalette, m_pkNext) == 0x20);

const NiRTTI NiPalette::ms_RTTI("NiPalette", &NiObject::ms_RTTI);
const NiRTTI* NiPalette::GetRTTI() const { return &ms_RTTI; }

namespace {
// CRT startup 00FB6090 and shutdown 00FDB0C0, Win32 critical section.
struct PaletteRegistry {
    NiPalette* first = nullptr;
    NiPalette* last = nullptr;
    alignas(4) unsigned char storage[24];
    FnvImageLock* lock() { return reinterpret_cast<FnvImageLock*>(storage); }
    PaletteRegistry() { InitializeCriticalSection(lock()); }
    ~PaletteRegistry() { DeleteCriticalSection(lock()); }
} palettes;

void AddPalette(NiPalette* p) // 00A8AFC0
{
    EnterCriticalSection(palettes.lock());
    if (!palettes.first) palettes.first = p;
    if (palettes.last) palettes.last->m_pkNext = p;
    p->m_pkPrev = palettes.last;
    palettes.last = p;
    p->m_pkNext = nullptr;
    LeaveCriticalSection(palettes.lock());
}

void RemovePalette(NiPalette* p) // 00A8B010
{
    EnterCriticalSection(palettes.lock());
    if (palettes.first == p) palettes.first = p->m_pkNext;
    if (palettes.last == p) palettes.last = p->m_pkPrev;
    if (p->m_pkPrev) p->m_pkPrev->m_pkNext = p->m_pkNext;
    if (p->m_pkNext) p->m_pkNext->m_pkPrev = p->m_pkPrev;
    LeaveCriticalSection(palettes.lock());
}

NiPalette::PaletteColorEntry* AllocateColors(unsigned count)
{
    return static_cast<NiPalette::PaletteColorEntry*>(
        g_memoryManager.Game_DoHeapAlloc(count > UINT_MAX / 4 ? UINT_MAX : count * 4));
}

void ResizeColors(NiPalette& p, unsigned count)
{
    if (count == p.m_uiEntries) return;
    g_memoryManager.Deallocate(p.m_pkPalette);
    p.m_uiEntries = count;
    p.m_pkPalette = AllocateColors(count);
}

void ReleasePaletteData(void* data)
{
    if (!data) return;
    using Destroy = void* (__thiscall*)(void*, unsigned);
    (*reinterpret_cast<Destroy**>(data))[0](data, 1);
}

void NotifyPalette(NiPalette* palette)
{
    if (auto* renderer = NiRenderer::ms_pRenderer)
        static_cast<NiDX9Renderer*>(renderer)->CreatePaletteData(palette);
}
}

// PC 00A8B220: no renderer notification until the stream has loaded.
NiPalette::NiPalette()
    : m_bAlpha(false), m_uiEntries(0), m_uiRevID(1), m_pkPalette(nullptr), m_pkRendererData(nullptr)
{
    AddPalette(this);
}
NiObject* NiPalette_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(NiPalette));
    return p ? new(p) NiPalette : nullptr;
}

NiPalette::NiPalette(const NiPalette& src) // 00A8B080
    : NiPalette(src.m_bAlpha, src.m_uiEntries, src.m_pkPalette) {}

NiPalette::NiPalette(bool alpha, unsigned count, const PaletteColorEntry* colors) // 00A8B110
    : m_bAlpha(alpha), m_uiEntries(count), m_uiRevID(1), m_pkPalette(AllocateColors(count))
{
    std::memmove(m_pkPalette, colors, count * 4);
    m_pkRendererData = nullptr;
    NotifyPalette(this);
    AddPalette(this);
}

NiPalette& NiPalette::operator=(const NiPalette& src) // 00A8B190
{
    if (this == &src) return *this;
    ReleasePaletteData(m_pkRendererData);
    m_pkRendererData = nullptr;
    m_bAlpha = src.m_bAlpha;
    m_uiRevID = 1;
    ResizeColors(*this, src.m_uiEntries);
    std::memmove(m_pkPalette, src.m_pkPalette, m_uiEntries * 4);
    return *this;
}

NiPalette::~NiPalette() // 00A8B270
{
    g_memoryManager.Deallocate(m_pkPalette);
    ReleasePaletteData(m_pkRendererData);
    RemovePalette(this);
}

bool NiPalette::IsEqual(NiObject* object) const // 00A8AF40
{
    if (!NiObject::IsEqual(object)) return false;
    auto& other = *static_cast<NiPalette*>(object);
    if (m_bAlpha != other.m_bAlpha || m_uiEntries != other.m_uiEntries) return false;
    // PC 00A8AF6F: neg/sbb/neg reduces the byte count to either zero or one.
    return m_uiEntries * 4 == 0 || m_pkPalette[0].r == other.m_pkPalette[0].r;
}

void AppendNativeViewerTitle(NiViewerStringsArray*, const NiRTTI&);
void NiPalette::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, ms_RTTI);
}

void NiPalette::LoadBinary(NiStream& stream) // 00A8B2C0
{
    NiObject::LoadBinary(stream);
    auto read = [&](void* dst, unsigned bytes, unsigned width) {
        auto* file = stream.m_pkIstr;
        file->m_uiAbsoluteCurrentPos += file->m_pfnRead(file, dst, bytes, &width, 1);
    };
    unsigned char alpha;
    unsigned count;
    read(&alpha, 1, 1);
    m_bAlpha = alpha != 0;
    read(&count, 4, 4);
    ResizeColors(*this, count);
    read(m_pkPalette, count * 4, 1);
    NotifyPalette(this);
}

void NiPalette::SaveBinary(NiStream& stream) // 00A8B3C0
{
    NiObject::SaveBinary(stream);
    auto write = [&](const void* src, unsigned bytes, unsigned width) {
        auto* file = stream.m_pkOstr;
        file->m_uiAbsoluteCurrentPos += file->m_pfnWrite(file, src, bytes, &width, 1);
    };
    write(&m_bAlpha, 1, 1);
    write(&m_uiEntries, 4, 4);
    write(m_pkPalette, m_uiEntries * 4, 1);
}
