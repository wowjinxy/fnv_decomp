#include <string_view>
#include <vector>

using Persistent = NiPersistentSrcTextureRendererData;
using DX9Persistent = NiDX9PersistentSrcTextureRendererData;
static const char* const key = "NiPersistentSrcTextureRendererData";
void NiStream__SDMInit();
void NiStream__SDMShutdown();

// Independent block fixture: E91920 starts reading the pad at 20.2.0.6.
// Do not generate its bytes with the codec under test.
struct Fixture : NiBinaryStream
{
    std::vector<unsigned char> bytes;
    void word(unsigned n)
    {
        for (int i = 0; i < 4; ++i)
            bytes.push_back(static_cast<unsigned char>(n >> (8 * i)));
    }
    static unsigned read(NiBinaryStream* b, void* out, unsigned n, unsigned* widths, unsigned count)
    {
        auto& data = static_cast<Fixture&>(*b).bytes;
        assert(count == 1 && (n == 4 ? *widths == 4 : *widths == 1));
        assert(b->m_uiAbsoluteCurrentPos + n <= data.size());
        std::memcpy(out, data.data() + b->m_uiAbsoluteCurrentPos, n);
        return n;
    }
    explicit Fixture(bool hasPad)
    {
        m_pfnRead = read;
        word(2); bytes.push_back(8); word(~0u); word(0); bytes.push_back(1); word(0);
        for (int i = 0; i < 4; ++i)
        {
            word(i ? 19 : 16); word(i ? 5 : 3);
            bytes.push_back(i ? 0 : 8); bytes.push_back(1);
        }
        word(~0u); // no palette
        word(1); word(1); // level count, stride
        word(3); word(1); word(0); word(3);
        if (hasPad) word(4);
        word(1); word(3); // faces, platform
        bytes.insert(bytes.end(), {1, 2, 3});
    }
};

void checkVersions()
{
    for (unsigned version : {0x14020005u, 0x14020006u})
    {
        const bool hasPad = version == 0x14020006u;
        Fixture bytes(hasPad);
        NiStream stream;
        stream.m_uiNifFileVersion = version;
        stream.m_pkIstr = &bytes;
        Persistent data;
        data.LoadBinary(stream);
        data.LinkObject(stream);
        assert(bytes.GetPosition() == bytes.bytes.size() && !data.m_spPalette);
        assert(data.m_uiPadOffsetInBytes == (hasPad ? 4 : 3) && data.GetFaceSizeInBytes() == 3);
        assert(data.GetWidth() == 3 && data.GetHeight() == 1 && data.GetFaces() == 1);
        assert(data.m_eTargetPlatform == 3 && data.m_pucPixels[2] == 3);
        data.FreePixelData();
        assert(!data.m_pucPixels && !data.m_puiWidth && !data.m_puiHeight && !data.m_puiOffsetInBytes);
    }
}

void checkRoundTrip()
{
    auto* object = static_cast<Persistent*>(FnvNif::FindFactory(key)());
    assert(object && !object->m_uiRefCount && !object->m_spPalette && !object->m_pucPixels);
    assert(object->GetRTTI() == &DX9Persistent::ms_RTTI && object->GetStreamableRTTI() == &Persistent::ms_kRTTI);
    assert(!object->unk08 && !object->unk0C && !object->unk10 && !object->m_uiFaces);
    assert(!std::memcmp(object->DegradePriorityRange, "\xff\xff\xff\0", 4));
    assert(object->m_kPixelFormat.m_ucBitsPerPixel == 8 && !object->m_pucPristinePixels);
    object->m_uiMipmapLevels = 2;
    object->m_uiPixelStride = 1;
    object->m_uiPadOffsetInBytes = 8;
    object->m_uiFaces = 2;
    object->m_eTargetPlatform = 3;
    object->AllocateMipMap(2, 2, 5);
    assert(reinterpret_cast<unsigned char*>(object->m_puiWidth) == object->m_pucPixels + 16);
    assert(object->m_puiHeight == object->m_puiWidth + 2 && object->m_puiOffsetInBytes == object->m_puiHeight + 2);
    object->m_puiWidth[0] = object->m_puiHeight[0] = 2;
    object->m_puiWidth[1] = object->m_puiHeight[1] = 1;
    object->m_puiOffsetInBytes[0] = 0;
    object->m_puiOffsetInBytes[1] = 4;
    object->m_puiOffsetInBytes[2] = 5;
    std::memcpy(object->m_pucPixels, "abcdefghij", 10);
    object->m_spPalette = new NiPalette;
    object->m_spPalette->NiRefObject::IncRefCount();

    NiStream output;
    output.InsertObject(object);
    char* bytes = nullptr;
    int size = 0;
    assert(output.Save(bytes, size) && bytes && size > 10);
    std::string_view nif(bytes, size);
    assert(nif.find(key) != nif.npos && nif.find("NiDX9Persistent") == nif.npos);
    assert(nif.find("abcdefghij") != nif.npos);
    assert(object->m_uiRefCount == 1 && object->m_spPalette->m_uiRefCount == 1);
    NiStream input;
    assert(input.Load(bytes, size) && input.GetObjectCount() == 1);
    auto* copy = static_cast<Persistent*>(input.GetRootObject(0));
    assert(copy && copy != object && copy->GetRTTI() == object->GetRTTI() && copy->m_uiRefCount == 1);
    assert(copy->m_spPalette && copy->m_spPalette != object->m_spPalette && copy->m_spPalette->m_uiRefCount == 1);
    assert(copy->GetWidth(1) == 1 && copy->GetHeight() == 2 && copy->GetTotalSizeInBytes() == 10);
    assert(copy->m_uiPadOffsetInBytes == 8 && copy->m_eTargetPlatform == 3);
    assert(!std::memcmp(copy->m_pucPixels, object->m_pucPixels, 10));
    assert(!copy->m_pucPristinePixels && object->IsEqual(copy));
    char* second = nullptr;
    int n = 0;
    assert(input.Save(second, n) && n == size && !std::memcmp(second, bytes, n));
    FnvMemory::Free(second);
    copy->m_pucPixels[5] ^= 1;
    assert(object->IsEqual(copy)); // A983F3 compares exactly one face.
    copy->m_pucPixels[4] ^= 1;
    assert(!object->IsEqual(copy));
    NiViewerStringsArray lines;
    copy->GetViewerStrings(&lines);
    assert(lines.m_usSize == 12 && !std::strcmp(lines.m_pBase[10], "TargetPlatform = NI_DX9"));
    assert(!std::strcmp(lines.m_pBase[11], "--- NiDX9PersistentSrcTextureRendererData ---"));
    for (unsigned i = 0; i < lines.m_usSize; ++i)
        _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[i]));

    FnvTextures::RestoreDefaultLoader();
    assert(input.Load(bytes, size));
    auto* generic = static_cast<Persistent*>(input.GetRootObject(0));
    assert(generic->GetRTTI() == &Persistent::ms_kRTTI && generic->GetStreamableRTTI() == generic->GetRTTI());
    assert(!object->IsEqual(generic) && !std::memcmp(generic->m_pucPixels, "abcdefghij", 10));
    assert(!input.Load(bytes, size - 10) && input.GetObjectCount() == 0);
    FnvMemory::Free(bytes);
}

int main()
{
    NiStream__SDMInit();
    checkVersions();
    RegisterNiStreamFactory();
    NiStream::RegisterObjectLoader("NiPalette", NiPalette_CreateObject);
    for (int i = 0; i < 2; ++i)
    {
        assert(FnvNif::FindFactory(key) == fnv_00a982d0::NiPersistentSrcTextureRendererData_CreateObject);
        FnvTextures::RegisterDX9Loader();
        FnvTextures::RegisterDX9Loader();
        assert(FnvNif::FindFactory(key) == NiPersistentSrcTextureRendererDataLoader);
        checkRoundTrip();
        FnvTextures::RestoreDefaultLoader();
        assert(NiRefObject::ms_lObjectCount == 0);
    }
    NiStream__SDMShutdown();
    assert(!FnvNif::FindFactory(key));
}
