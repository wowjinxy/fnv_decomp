// Use the generated Win32 converter and the game pixel storage/allocator.
static void CheckTextureCodec()
{
    using F = NiPixelFormat;
    const unsigned baseline = NiRefObject::ms_lObjectCount;
    PixelDataExpander codec;
    assert(!codec.decodeA && codec.decodeB && !codec.cursor && !codec.stride);
    for (unsigned i = 0; i < 256; ++i) {
        assert(codec.table[i].first == (i & 15) * 17);
        assert(codec.table[i].second == (i >> 4) * 17);
    }
    for (auto format : {F::FORMAT_DXT1, F::FORMAT_DXT3, F::FORMAT_DXT5}) {
        F compressed = FnvPixel::Rgba32;
        compressed.m_eFormat = format;
        compressed.m_ucBitsPerPixel = format == F::FORMAT_DXT1 ? 4 : 8;
        NiPixelData source(5, 6, compressed, 3, 2);
        // 5x6: full, right, bottom and corner blocks. Then 2x3 and 1x1.
        const unsigned bytes = format == F::FORMAT_DXT1 ? 8 : 16;
        assert(source.m_puiOffsetInBytes[3] == bytes * 6);
        const unsigned char selectors[] = {0x88, 0xc6, 0xfa}; // 0..7
        for (unsigned block = 0; block < 12; ++block) {
            unsigned char* p = source.m_pucPixels + bytes * block;
            if (format == F::FORMAT_DXT3) {
                memset(p, 0x2f, 8);
                p += 8;
            } else if (format == F::FORMAT_DXT5) {
                p[0] = block < 6 ? 210 : 10;
                p[1] = block < 6 ? 0 : 110;
                memcpy(p + 2, selectors, 3);
                memcpy(p + 5, selectors, 3);
                p += 8;
            }
            p[0] = static_cast<unsigned char>(block);
            p[1] = 0;
            p[2] = p[3] = 255;
            memset(p + 4, 0xe4, 4); // endpoint 0, endpoint 1, interpolants
        }
        unsigned char saved[192];
        memcpy(saved, source.m_pucPixels, bytes * 12);
        auto* image = codec.ExpandPixelData(source);
        assert(image && !image->GetRefCount() && !source.GetRefCount());
        assert(image->m_uiFaces == 2 && image->m_uiMipmapLevels == 3);
        assert(image->m_kPixelFormat == FnvPixel::Rgba32);
        assert(codec.cursor == source.m_pucPixels + bytes * 12 && codec.stride == 4);
        assert(!memcmp(saved, source.m_pucPixels, bytes * 12));
        for (unsigned face = 0; face < 2; ++face) {
            const unsigned char alpha[2][8] = {
                {210, 0, 180, 150, 120, 90, 60, 30},
                {10, 110, 30, 50, 70, 90, 0, 255}};
            for (unsigned m = 0; m < 3; ++m) {
                unsigned w = source.GetWidth(m), h = source.GetHeight(m);
                assert(image->GetWidth(m) == w && image->GetHeight(m) == h);
                for (unsigned y = 0; y < h; ++y) for (unsigned x = 0; x < w; ++x) {
                    unsigned block = 6 * face + (m ? m + 3 : (y / 4) * 2 + x / 4);
                    const unsigned char* px = image->GetPixels(m, face) + (w*y + x) * 4;
                    const unsigned lo[] = {0, (block >> 3) & 0xfe, block * 8};
                    const unsigned hi[] = {248, 254, 248};
                    unsigned k = x % 4;
                    for (unsigned c = 0; c < 3; ++c) {
                        unsigned a = lo[c], b = hi[c];
                        unsigned value = k == 0 ? a : k == 1 ? b : format == F::FORMAT_DXT1 ?
                            (a + b)/2 : k == 2 ? (2*a + b)/3 : (a + 2*b)/3;
                        assert(px[c] == value);
                    }
                    assert(px[3] == (format == F::FORMAT_DXT1 ? (k == 3 ? 0 : 255) :
                        format == F::FORMAT_DXT3 ? (k % 2 ? 34 : 255) : alpha[face][4*(y%2) + k]));
                }
            }
        }
        delete image;
    }
    // Reuse the same codec after DXT5: DXT1 must clear the alpha callback.
    {
        F fmt = FnvPixel::Rgba32;
        fmt.m_eFormat = F::FORMAT_DXT1;
        fmt.m_ucBitsPerPixel = 4;
        NiPixelData source(4, 4, fmt, 1, 1);
        unsigned char* p = source.GetPixels(0, 0);
        p[0] = p[1] = 255;
        p[2] = p[3] = 0;
        memset(p + 4, 0xe4, 4);
        auto* image = codec.ExpandPixelData(source);
        const unsigned char row[] = {248,254,248,255, 0,0,0,255, 165,169,165,255, 82,84,82,255};
        assert(!codec.decodeA && !memcmp(image->GetPixels(0, 0), row, sizeof(row)));
        delete image;
        p[2] = p[3] = 255;
        image = codec.ExpandPixelData(source);
        const unsigned char clear[] = {248,254,248,0};
        assert(!memcmp(image->GetPixels(0, 0) + 12, clear, sizeof(clear)));
        delete image;
        fmt.m_eFormat = F::FORMAT_DXT5;
        fmt.m_ucBitsPerPixel = 8;
        NiPixelData alpha(4, 4, fmt, 1, 1);
        p = alpha.GetPixels(0, 0);
        memset(p, 0, 16);
        p[0] = p[1] = 99;
        p[2] = 6 | (7 << 3);
        image = codec.ExpandPixelData(alpha);
        assert(image->m_pucPixels[3] == 0 && image->m_pucPixels[7] == 255);
        delete image;
    }
    NiPixelData plain(1, 1, FnvPixel::Rgb24, 1, 1);
    const auto previous = codec;
    assert(!codec.ExpandPixelData(plain));
    assert(!memcmp(&previous, &codec, sizeof(codec)));
    assert(NiRefObject::ms_lObjectCount == baseline + 1);
}
