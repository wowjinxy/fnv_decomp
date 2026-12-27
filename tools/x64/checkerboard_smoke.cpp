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

#include "NiDevImageConverter.h"
#include "NiImageReader.h"
#include "fnv_ni_stricmp.h"
#include <cstdio>
#include "fnv_native_binary_stream.inl"
#include "fnv_image_reader_lock.h"
#include "fnv_file_origin.h"
#include "fnv_tga_reader.h"
#include "NiDDSReader.h"
#include "NiBMPReader.h"
#include "fnv_tga_palette.h"
#include "fnv_ni_stream_reads.h"
#include "MemoryManagerGlobals.h"
#include "MemoryManager.h"
using BmpColor = NiPalette::PaletteColorEntry;
void* NiMalloc(unsigned);
void NiFree(void*);
// Not testing palette registration or renderer callbacks here. Fail if
// any direct-color input attempts to create a palette.
NiPalette::NiPalette(bool, unsigned, const PaletteColorEntry*) throw() { std::abort(); }
NiPalette::~NiPalette() = default;
void NiPalette::DeleteThis() { std::abort(); }
#include "fnv_native_pointer_pool.inl"
#include "checkerboard_bodies.inl"
#include "texture_codec_smoke.inl"
#include "tga_rows_smoke.inl"
#include "image_readers_smoke.inl"

// PC slot 0 is the scalar deleting destructor, called with flags=1.
struct ReaderProbe : NiBMPReader {
    FnvReaders::List* list;
    FnvReaders::Node* slot;
    unsigned remaining;
    bool* destroyed;
    ~ReaderProbe() override {
        assert(!*destroyed && list->m_kItemCount.m_uiCount == remaining);
        assert(!list->m_pkHead || !list->m_pkHead->m_pkPrev);
        assert(bool(list->m_pkTail) == bool(remaining));
        void* recycled = list->m_kItemCount.Allocate();
        assert(recycled == slot);
        list->m_kItemCount.Deallocate(recycled);
        *destroyed = true;
    }
};

static void CheckReaders()
{
    FnvReaders::List list{};
    ReaderProbe* probes[3];
    bool destroyed[3]{};
    for (unsigned i = 0; i != 3; ++i) {
        probes[i] = ::new(g_memoryManager.Game_DoHeapAlloc(sizeof(ReaderProbe))) ReaderProbe;
        auto& reader = *probes[i];
        reader.destroyed = &destroyed[i];
        reader.remaining = i;
        reader.list = &list;
        FnvReaders::Push(list, &reader);
        reader.slot = list.m_pkHead;
        assert(list.m_pkTail == probes[0]->slot && !list.m_pkTail->m_pkNext);
        assert(!i || probes[i-1]->slot->m_pkPrev == reader.slot);
    }
    FnvReaders::Push(list, nullptr);
    FnvReaders::Clear(list);
    for (bool released : destroyed)
        assert(released);
    FnvReaders::Clear(list);
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
    // The final non-owning sweep never dispatches to a reader.
    NiBMPReader borrowed;
    FnvReaders::Push(list, &borrowed);
    list.m_kItemCount.m_uiCount = 0;
    FnvReaders::Clear(list);
    assert(!list.m_pkHead && !list.m_pkTail);
}

static void CheckDdsConversion()
{
    auto check = [](FnvDds::Convert* convert, const NiPixelFormat& source, const NiPixelFormat& destination,
                    std::initializer_list<unsigned char> bytes, std::initializer_list<unsigned char> expected) {
        TgaInput stream;
        stream.size = static_cast<unsigned>(bytes.size());
        std::memcpy(stream.data, bytes.begin(), bytes.size());
        NiPixelData data(4, 2, destination, 2, 6);
        const unsigned total = data.m_puiOffsetInBytes[2] * 6;
        std::memset(data.m_pucPixels, 0xcc, total);
        convert(&stream, &data, source, destination, 1, 4, 0);
        assert(stream.GetPosition() == bytes.size());
        const unsigned offset = data.m_puiOffsetInBytes[2] * 4 + data.m_puiOffsetInBytes[1];
        assert(data.GetSizeInBytes(1) == expected.size());
        assert(!std::memcmp(data.m_pucPixels + offset, expected.begin(), expected.size()));
        for (unsigned i = 0; i < total; ++i)
            if (i < offset || i >= offset + expected.size())
                assert(data.m_pucPixels[i] == 0xcc);
    };
    auto masks = &NiPixelFormatMasks::CreateFromMasks;
    check(FnvDds::Read16, masks(16, 0xf800, 0x7e0, 31, 0), FnvPixel::Rgb24,
          {0,248,224,7}, {255,0,0,0,255,0});
    check(FnvDds::Read24, masks(24, 0xff0000, 0xff00, 255, 0), FnvPixel::Rgb24,
          {1,2,3,4,5,6}, {3,2,1,6,5,4});
    check(FnvDds::Read32, masks(32, 0xff0000, 0xff00, 255, 0), FnvPixel::Rgba32,
          {1,2,3,0,4,5,6,99}, {3,2,1,255,6,5,4,255});
    check(FnvDds::Read32, masks(32, 0xff0000, 0xff00, 255, 0xff000000), FnvPixel::Rgba32,
          {1,2,3,0,4,5,6,99}, {3,2,1,0,6,5,4,99});
    NiPixelFormat alphaFirst = FnvPixel::Rgba32;
    std::swap(alphaFirst.m_akComponents[0], alphaFirst.m_akComponents[3]);
    check(FnvDds::Read32, alphaFirst, FnvPixel::Rgba32,
          {0,2,3,1,99,5,6,4}, {1,2,3,0,4,5,6,99});
}

static void CheckPackedColors()
{
    using F = NiPixelFormat;
    const F* floating[] = {&FnvPixel::R16F, &FnvPixel::Rg16F, &FnvPixel::Rgba16F,
                           &FnvPixel::R32F, &FnvPixel::Rg32F, &FnvPixel::Rgba32F};
    for (unsigned i = 0; i < 6; ++i) {
        const auto& f = *floating[i];
        const unsigned channels = 1u << (i % 3);
        const unsigned bits = i < 3 ? 16 : 32;
        assert(f.m_ucBitsPerPixel == bits * channels);
        assert(f.m_eFormat == (channels == 4 ? F::FORMAT_RGBA :
                               channels == 2 ? F::FORMAT_TWO_CHANNEL : F::FORMAT_ONE_CHANNEL));
        assert(f.m_uiRendererHint == 0xffffffffu && f.m_uiExtraData == 0);
        for (unsigned c = 0; c < 4; ++c) {
            const auto& channel = f.m_akComponents[c];
            assert(channel.m_eComponent == (c < channels ? static_cast<F::Component>(c) : F::COMP_EMPTY));
            assert(channel.m_eRepresentation == (c >= channels ? F::REP_UNKNOWN :
                                                  bits == 16 ? F::REP_HALF : F::REP_FLOAT));
            assert(channel.m_ucBits == (c < channels ? bits : 0) && channel.m_bSigned);
        }
    }
    F rgb565{F::FORMAT_RGB, 16, {F::COMP_BLUE, F::REP_FIXED, 5, true, 0},
        {F::COMP_GREEN, F::REP_FIXED, 6, true, 0}, {F::COMP_RED, F::REP_FIXED, 5, true, 0},
        {F::COMP_EMPTY, F::REP_UNKNOWN, 0, true, 0}};
    F argb1555 = rgb565;
    argb1555.m_eFormat = F::FORMAT_RGBA;
    argb1555.m_akComponents[1].m_ucBits = 5;
    argb1555.m_akComponents[3] = {F::COMP_ALPHA, F::REP_FIXED, 1, true, 0};
    NiDDSReader dds;
    assert(dds.NormalizePixelFormat(rgb565).m_ucBitsPerPixel == 24);
    assert(dds.NormalizePixelFormat(argb1555).m_ucBitsPerPixel == 32);
    assert(dds.NormalizePixelFormat(FnvPixel::Pal4).m_ucBitsPerPixel == 4);
    const ChannelInfo rgb(rgb565), rgba(argb1555);
    assert(!rgb.m_uiAlphaMask && rgb.m_ucAlphaSourceShift == 8);
    auto five = [](unsigned n) { return ((n & 31) << 3) | ((n & 31) >> 2); };
    for (unsigned p = 0; p < 65536; ++p) {
        const unsigned g = (p >> 5) & 63;
        assert(Expand<0>(p, rgb) == five(p >> 11));
        assert(Expand<1>(p, rgb) == ((g << 2) | (g >> 4)));
        assert(Expand<2>(p, rgb) == five(p));
        assert(Expand<0>(p, rgba) == five(p >> 10));
        assert(Expand<1>(p, rgba) == five(p >> 5));
        assert(Expand<2>(p, rgba) == five(p));
        assert(Expand<3>(p, rgba) == ((p & 0x8000) ? 255 : 0));
    }
}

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
    CheckPackedColors();
    CheckTgaRows();
    CheckDdsConversion();
    CheckTextureCodec();
    CheckReaders();
    CheckReaderDispatch();
    assert(IsNifExtension(".NiF") && !IsNifExtension("file.nif"));
    assert(NiDDSReader().CanReadFile(".Dds") && !NiDDSReader().CanReadFile(".dds1"));
    assert(ClsReader().CanReadFile(".TARGA") && ClsReader().CanReadFile(".tGa") && !ClsReader().CanReadFile(""));
    // The reconstructed name is inverted; 00A8E3F0 returns true on equality.
    assert(NiBMPReader().CanReadFile(".BMP") && !NiBMPReader().CanReadFile(".dds"));
    assert(NiStricmp("Key", "KEY") == 0 && NiStricmp("Key", "Key2") < 0);
    assert(NiStricmp("shaderB", "ShaderA") > 0);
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
