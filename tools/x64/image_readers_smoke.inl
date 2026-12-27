struct ReaderInput : TgaInput {
    void Seek(int offset) override {
        assert(offset >= 0 && m_uiAbsoluteCurrentPos + offset <= size);
        m_uiAbsoluteCurrentPos += offset;
    }
    void SetEndianSwap(bool swap) override { assert(!swap); }
    void Put(unsigned offset, unsigned value) {
        assert(offset + 4 <= sizeof(data));
        std::memcpy(data + offset, &value, 4);
    }
};

static void CheckPalettes()
{
    assert(!palettes.first && !palettes.last);
    const BmpColor colors[] = {{11,22,33,44}, {55,66,77,88}};
    const unsigned live = NiRefObject::ms_lObjectCount;
    NiPalette a(true, 2, colors);
    auto* b = static_cast<NiPalette*>(NiPalette_CreateObject());
    NiPalette c(a);
    assert(b && b->m_uiRevID == 1 && !b->m_uiEntries && !b->m_pkPalette);
    assert(palettes.first == &a && palettes.last == &c && a.m_pkNext == b && c.m_pkPrev == b);
    assert(c.m_pkPalette != a.m_pkPalette && !std::memcmp(c.m_pkPalette, colors, sizeof(colors)));
    assert(a.IsEqual(&c) && !a.IsEqual(b));
    c.m_pkPalette[1].r++;
    c.m_pkPalette[0].g++;
    assert(a.IsEqual(&c)); // 00A8AF6F compares only byte zero
    c.m_pkPalette[0].r++;
    assert(!a.IsEqual(&c));
    auto* entries = c.m_pkPalette;
    c.m_uiRevID = 7;
    c = c;
    assert(c.m_uiRevID == 7);
    c = a;
    assert(c.m_pkPalette == entries && c.m_uiRevID == 1 && !std::memcmp(entries, colors, sizeof(colors)));
    *b = a;
    assert(b->m_uiEntries == 2 && b->m_bAlpha && b->m_pkPalette != a.m_pkPalette && b->IsEqual(&a));
    b->NiRefObject::IncRefCount();
    b->NiRefObject::DecRefCount();
    assert(a.m_pkNext == &c && c.m_pkPrev == &a && NiRefObject::ms_lObjectCount == live + 2);
}

static void CheckReaderDispatch()
{
    CheckPalettes();
    assert(!palettes.first && !palettes.last);
    FnvReaders::List readers{};
    auto check = [&](NiImageReader* reader, const char* ext, ReaderInput& input, unsigned start, bool flag) {
        FnvReaders::Push(readers, reader);
        assert(IsExtensionSupported(reader, ext) && !IsExtensionSupported(reader, ".xyz"));
        unsigned width = 0, height = 0, faces = 0;
        bool mipmaps = !flag;
        NiPixelFormat format;
        const unsigned char bgr[] = {3,2,1,6,5,4};
        const unsigned char rgb[] = {1,2,3,4,5,6};
        std::memcpy(input.data + start, bgr, sizeof(bgr));
        assert(ReadImageHeader(reader, &input, width, height, format, mipmaps, faces));
        assert(width == 2 && height == 1 && faces == 1 && mipmaps == flag);
        input.m_uiAbsoluteCurrentPos = 0;
        auto* image = ReadImageFile(reader, input, nullptr);
        assert(image && image->GetSizeInBytes(0) == sizeof(rgb));
        assert(!image->m_spPalette.value);
        assert(!std::memcmp(image->m_pucPixels, rgb, sizeof(rgb)));
        input.m_uiAbsoluteCurrentPos = 0;
        image->m_pucPixels[0] = 0;
        assert(ReadImageFile(reader, input, image) == image);
        assert(!std::memcmp(image->m_pucPixels, rgb, sizeof(rgb)));
        delete image;
    };
    ReaderInput bmp;
    bmp.size = 62;
    bmp.Put(0, 0x4d42); bmp.Put(2, bmp.size); bmp.Put(10, 54);
    bmp.Put(14, 40); bmp.Put(18, 2); bmp.Put(22, 1); bmp.Put(26, 0x180001);
    auto* bitmap = FnvReaders::CreateBmp();
    check(bitmap, ".BMP", bmp, 54, true);
    bmp.size = 66;
    bmp.Put(2, bmp.size); bmp.Put(10, 62); bmp.Put(46, 2);
    bmp.Put(54, 0x00010203); bmp.Put(58, 0x00040506);
    for (unsigned depth : {4u, 8u}) {
        bmp.m_uiAbsoluteCurrentPos = 0;
        bmp.Put(26, (depth << 16) | 1);
        bmp.Put(62, depth == 4 ? 0x10 : 1);
        auto* pixels = ReadImageFile(bitmap, bmp, nullptr);
        assert(pixels && pixels->m_pucPixels[0] == 1 && pixels->m_pucPixels[1] == 0);
        auto* pal = static_cast<NiPalette*>(pixels->m_spPalette.value);
        const unsigned char rgba[] = {1,2,3,255,4,5,6,255};
        assert(pal && pal->m_uiEntries == 256 && !pal->m_bAlpha);
        assert(!std::memcmp(pal->m_pkPalette, rgba, sizeof(rgba)));
        assert(bmp.GetPosition() == bmp.size);
        delete pixels;
        assert(!palettes.first && !palettes.last);
    }
    ReaderInput dds;
    dds.size = 134;
    dds.Put(0, 0x20534444); dds.Put(4, 124); dds.Put(8, 0x1007);
    dds.Put(12, 1); dds.Put(16, 2); dds.Put(76, 32); dds.Put(80, 0x40);
    dds.Put(88, 24); dds.Put(92, 0xff0000); dds.Put(96, 0xff00);
    dds.Put(100, 255); dds.Put(108, 0x1000);
    check(FnvReaders::CreateDds(), ".dds", dds, 128, false);
    ReaderInput tga;
    tga.size = 24;
    tga.data[2] = 2; tga.data[12] = 2; tga.data[14] = 1;
    tga.data[16] = 24; tga.data[17] = 0x20;
    auto& r = *static_cast<ClsReader*>(FnvReaders::CreateTga());
    check(&r, ".Targa", tga, 18, false);
    tga.m_uiAbsoluteCurrentPos = 0;
    tga.data[1] = 1; tga.data[2] = 1; tga.data[5] = 2; tga.data[7] = 24;
    tga.data[16] = 8; tga.data[24] = 1; tga.data[25] = 0;
    tga.size = 26;
    auto* indexed = ReadImageFile(&r, tga, nullptr);
    assert(indexed && indexed->m_pucPixels[0] == 1 && indexed->m_pucPixels[1] == 0);
    auto* colors = static_cast<NiPalette*>(indexed->m_spPalette.value);
    assert(colors && colors->m_uiEntries == 2 && colors == palettes.first && colors == palettes.last);
    assert(r.m_buffer && r.palette && (void*)colors->m_pkPalette != r.palette);
    FnvReaders::Clear(readers);
    const unsigned char expected[] = {1,2,3,255,4,5,6,255};
    assert(!std::memcmp(colors->m_pkPalette, expected, sizeof(expected)));
    delete indexed;
    assert(!palettes.first && !palettes.last);
}
