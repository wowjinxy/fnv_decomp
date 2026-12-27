#include <cassert>
#include <cstdlib>
#include <cstring>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPixelData.h"
#include "NiStream.h"
#include "fnv_native_allocator.h"
#include "fnv_native_nipixelformat.inl"
#include "fnv_native_nirtti.inl"
#include "fnv_native_nistream_group.inl"
#include "fnv_native_nirefobject.inl"
#include "fnv_native_niobject.inl"
#include "../../src/gamebryo2.2/corelibs/nimain/niviewerstrings.cpp"
#include "../../src/gamebryo2.2/corelibs/nimain/nipixelformat.inl"
#include "fnv_native_pixel_storage.inl"
#include "fnv_native_pixel_stream.inl"

// No serialized input in a generated checkerboard. Reject unexpected NIF I/O.
NiObject* NiStream::GetLoadedObject() { std::abort(); }
unsigned NiStream::GetLinkID() { std::abort(); }
void NiStream::ReadLinkID() { std::abort(); }
void NiStream::WriteFixedString(const NiFixedString&) { std::abort(); }
void ConvertLegacyPixelFormat(NiPixelFormat&, NiPixelFormat::Format, unsigned char, unsigned*) { std::abort(); }

#include "checkerboard_bodies.inl"

static unsigned released;
struct Observed : NiPixelData
{
    unsigned index;
    Observed(unsigned i) : NiPixelData(1, 1, FnvTexture::activeFormat, 1, 1), index(i) {}
    void DeleteThis() override
    {
        assert(index == released++);
        assert(FnvTexture::Cached(index) == this && !GetRefCount());
        assert(FnvTexture::activeFormat.m_uiRendererHint == 1234);
        delete this;
    }
};

int main()
{
    using namespace FnvTexture;
    using F = NiPixelFormat;
    const F* indexed[] = {&FnvPixel::Pal4, &FnvPixel::Pal4Alpha, &FnvPixel::Pal8, &FnvPixel::Pal8Alpha};
    for (unsigned i = 0; i < 4; ++i) {
        const F& fmt = *indexed[i];
        assert(fmt.m_eFormat == (i & 1 ? F::FORMAT_PALALPHA : F::FORMAT_PAL));
        assert(fmt.m_ucBitsPerPixel == (i < 2 ? 4 : 8));
        assert(fmt.m_akComponents[0].m_eComponent == F::COMP_INDEX);
        assert(fmt.m_akComponents[0].m_eRepresentation == F::REP_INDEX);
        assert(fmt.m_akComponents[0].m_ucBits == fmt.m_ucBitsPerPixel);
        for (unsigned n = 1; n < 4; ++n)
            assert(fmt.m_akComponents[n].m_eComponent == F::COMP_EMPTY);
    }
    const F& rgb = FnvPixel::Rgb24;
    const F& rgba = FnvPixel::Rgba32;
    assert(rgb.m_eFormat == F::FORMAT_RGB && rgb.m_ucBitsPerPixel == 24);
    assert(rgba.m_eFormat == F::FORMAT_RGBA && rgba.m_ucBitsPerPixel == 32);
    for (int i = 0; i < 4; ++i) {
        assert(rgba.GetMask(i) == (255u << (8*i)));
        assert(rgb.GetMask(i) == (i == 3 ? 0 : rgba.GetMask(i)));
    }
    const unsigned baseline = NiRefObject::ms_lObjectCount;
    assert(activeFormat.m_ucBitsPerPixel == 8 && handler == DefaultTexture);
    InitializeFormat();
    assert(!memcmp(&activeFormat, &rgba, sizeof(rgba)));
    assert(activeFormat.m_ucBitsPerPixel == 32);
    handler = nullptr;
    assert(!Dispatch(nullptr, 2, 1) && !handler);
    assert(!Dispatch(nullptr, 0x8000000a, 1) && handler == DefaultTexture);
    constexpr unsigned pink = 0xffff00ff, cyan = 0xffffff00, yellow = 0xff00ffff;
    constexpr unsigned green = 0xff00ff00, red = 0xff0000ff, blue = 0xffff0000;
    const unsigned expected[][2] = {{pink,pink}, {blue,yellow}, {green,red},
        {cyan,yellow}, {red,yellow}, {pink,pink}, {cyan,cyan},
        {green,yellow}, {green,pink}, {green,cyan}};
    for (unsigned i = 0; i != 10; ++i) {
        const unsigned type = 0x80000000u + i;
        auto* pixel = Dispatch(nullptr, type, 1);
        assert(pixel && pixel == Cached(i) && pixel == Dispatch(nullptr, type, 1));
        Store(i, pixel);
        assert(pixel->GetRefCount() == 1 && pixel->m_uiMipmapLevels == 1);
        assert(pixel->m_uiFaces == (i == 2 || i >= 7 ? 6u : 1u));
        assert(pixel->m_puiWidth[0] == 32 && pixel->m_puiHeight[0] == 32);
        for (unsigned f = 0; f < pixel->m_uiFaces; ++f) {
            const auto* bytes = pixel->GetPixels(0, f);
            for (unsigned y = 0; y != 32; ++y)
                for (unsigned x = 0; x != 32; ++x)
                    assert(!memcmp(bytes + (32*y + x)*4, &expected[i][(x ^ y) >> 4], 4));
        }
    }
    auto* retained = Cached(3);
    retained->IncRefCount();
    ReleasePendingTable();
    ReleasePendingTable();
    assert(retained->GetRefCount() == 1 && NiRefObject::ms_lObjectCount == baseline + 1);
    retained->DecRefCount();
    for (unsigned i = 0; i != 10; ++i) {
        assert(!Cached(i));
        Store(i, new Observed(i));
    }
    auto changed = activeFormat;
    changed.m_uiRendererHint = 1234;
    ApplyFormat(changed);
    assert(released == 10 && NiRefObject::ms_lObjectCount == baseline);
    assert(!memcmp(&activeFormat, &changed, sizeof(changed)));
    InitializeFormat();
    assert(activeFormat.m_uiRendererHint == 0xffffffffu);
}
