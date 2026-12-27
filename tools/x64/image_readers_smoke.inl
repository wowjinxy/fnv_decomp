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

static void CheckReaderDispatch()
{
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
    check(FnvReaders::CreateBmp(), ".BMP", bmp, 54, true);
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
    tga.m_uiAbsoluteCurrentPos = 18;
    FnvTga::ReadPalette(&tga, 2, 24, r.inputCapacity, r.m_buffer, r.paletteCapacity, r.palette);
    assert(r.m_buffer && r.palette);
    FnvReaders::Clear(readers);
}
