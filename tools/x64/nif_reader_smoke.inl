// Exercise the production stream and pixel-data serializers through the reader vtable.
struct NifInput final : NiBinaryStream {
    char* bytes = nullptr;
    int size = 0;
    explicit NifInput(NiStream& output) {
        assert(output.Save(bytes, size) && size > 0);
        m_pfnRead = [](NiBinaryStream* file, void* to, unsigned count, unsigned*, unsigned) {
            auto& in = *static_cast<NifInput*>(file);
            unsigned pos = in.GetPosition();
            assert(pos <= unsigned(in.size));
            unsigned n = (std::min)(count, unsigned(in.size) - pos);
            std::memcpy(to, in.bytes + pos, n);
            return n;
        };
    }
    ~NifInput() override { FnvMemory::Free(bytes); }
};

static void CheckNifReader()
{
    const auto before = NiRefObject::ms_lObjectCount;
#if defined(_M_IX86)
    assert(!NiStream::RegisterObjectLoader("NiPixelData", CreateSpawnedPixelData));
    {
        auto* empty = static_cast<NiPixelData*>(CreateSpawnedPixelData());
        assert(empty->GetRTTI() == &NiPixelData::ms_RTTI && empty->GetRefCount() == 0);
        assert(!empty->m_spPalette.value && !empty->m_pucPixels && !empty->m_puiWidth);
        assert(!empty->m_puiHeight && !empty->m_puiOffsetInBytes);
        assert(!empty->m_uiMipmapLevels && !empty->m_uiPixelStride && !empty->m_uiFaces);
        assert(empty->m_uiRevID == 1);
        empty->IncRefCount();
        empty->DecRefCount();
        assert(NiRefObject::ms_lObjectCount == before);
    }
#else
    assert(!NiStream::RegisterObjectLoader("NiPixelData", []() -> NiObject* { return new NiPixelData; }));
#endif
    assert(!NiStream::RegisterObjectLoader("NiPalette", NiPalette_CreateObject));
    {
        NiNIFImageReader nif;
        NiImageReader* reader = &nif;
        assert(reader->CanReadFile(".NiF") && !reader->CanReadFile(".dds"));
        NiStream out;
        auto* pixels = new NiPixelData(4, 2, FnvPixel::Rgb24, 2, 6);
        out.InsertObject(pixels);
        for (unsigned i = 0; i < pixels->m_puiOffsetInBytes[2] * 6; ++i)
            pixels->m_pucPixels[i] = static_cast<unsigned char>(i);
        NiPixelData dest(1, 1, FnvPixel::Rgba32, 1, 1);
        NifInput first(out);
        auto* loaded = reader->ReadImage(&first, &dest);
        assert(loaded && loaded != &dest && loaded != pixels && loaded->IsEqual(pixels));
        assert(loaded->GetRefCount() == 1 && nif.m_stream.GetRootObject(0) == loaded);
        loaded->IncRefCount();
        NifInput next(out);
        unsigned w = 0, h = 0, faces = 0;
        NiPixelFormat format{};
        bool mip = false;
        assert(reader->ReadHeader(next, w, h, format, mip, faces));
        assert(w == 4 && h == 2 && mip && faces == 6 && format == FnvPixel::Rgb24);
        assert(nif.m_stream.GetRootObject(0)->GetRefCount() == 1);
        assert(loaded->GetRefCount() == 1);
        loaded->DecRefCount();

        auto reject = [&](NifInput& invalid) {
            w = 37; h = 43; mip = false; faces = 99;
            format = FnvPixel::Rgba32;
            assert(!reader->ReadHeader(invalid, w, h, format, mip, faces));
            assert(w == 37 && h == 43 && !mip && faces == 99 && format == FnvPixel::Rgba32);
        };
        NifInput truncated(out);
        --truncated.size;
        reject(truncated);
        assert(nif.m_stream.GetObjectCount() == 0);
        out.InsertObject(new NiPixelData(1, 1, FnvPixel::Rgb24, 1, 1));
        NifInput two(out);
        reject(two);
        assert(nif.m_stream.GetObjectCount() == 2);
        out.ClearTopLevelObjects();
        BmpColor color{};
        out.InsertObject(new NiPalette(false, 1, &color));
        NifInput wrong(out);
        reject(wrong);
        assert(nif.m_stream.GetObjectCount() == 1);
    }
    NiStream::UnregisterObjectLoader("NiPixelData");
    NiStream::UnregisterObjectLoader("NiPalette");
    assert(before == NiRefObject::ms_lObjectCount);
}
