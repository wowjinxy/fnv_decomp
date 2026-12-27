#include <initializer_list>
// Exercise the production header and row methods directly. Reader vtable
// wiring is a separate dependency: an unexpected virtual call must fail.
void NiImageReader::vfn_0() { std::abort(); }
void NiImageReader::vf01() { std::abort(); }
void NiImageReader::vf02() { std::abort(); }
void NiImageReader::vf03() { std::abort(); }

struct TgaInput : NiBinaryStream {
    unsigned char data[48] = {};
    unsigned size = 18;
    TgaInput() {
        m_pfnRead = [](NiBinaryStream* stream, void* dst, unsigned n, unsigned* width, unsigned count) -> unsigned {
            TgaInput& input = *static_cast<TgaInput*>(stream);
            assert(count == 1 && (*width == 1 || *width == 2));
            assert(input.m_uiAbsoluteCurrentPos + n <= input.size);
            std::memcpy(dst, input.data + input.m_uiAbsoluteCurrentPos, n);
            return n;
        };
    }
};

static void CheckTgaRows()
{
    ClsReader reader;
    unsigned char palette[] = {4, 5, 6, 7, 11, 12, 13, 14};
    reader.palette = palette;
    TgaInput file;
    auto header = [&](int kind, int depth, int width, int paletteBits) {
        file.m_uiAbsoluteCurrentPos = 0;
        file.data[1] = paletteBits != 0;
        file.data[2] = kind;
        file.data[3] = 2;
        file.data[4] = 1;
        file.data[5] = 2;
        file.data[7] = paletteBits;
        file.data[12] = width;
        file.data[14] = 2;
        file.data[16] = depth;
        int w, h, faces;
        unsigned char mip = 1;
        NiPixelFormat fmt;
        if (!reader.NiTGAReader_ReadHeader(&file, &w, &h, &fmt, &mip, &faces))
            return false;
        assert(file.GetPosition() == 18 && w == width && h == 2 && !mip && faces == 1);
        assert(reader.run == 0 && !reader.repeat && reader.b118 == (kind > 8));
        return true;
    };
    auto row = [&](const unsigned char* src, std::initializer_list<unsigned char> expected) {
        unsigned char result[12];
        std::memset(result, 0xcc, sizeof(result));
        (reader.*reader.m_fn170)(src, result + 1);
        assert(!std::memcmp(result + 1, expected.begin(), expected.size()));
        assert(result[0] == 0xcc && result[expected.size()+1] == 0xcc);
    };
    unsigned char pixels[] = {3,1,2,1,4,5,6,7};
    for (int rle : {0,8}) {
        assert(!header(2+rle, 4, 5, 0));
        assert(header(1+rle, 4, 5, 24)); row(pixels, {1,255});
        assert(header(1+rle, 8, 3, 24)); row(pixels, {1,255,0});
        assert(header(3+rle, 8, 2, 0)); row(pixels, {3,3,3,1,1,1});
        assert(header(1+rle, 16, 2, 24)); row(pixels, {11,12,13,4,5,6});
        assert(header(1+rle, 16, 2, 32)); row(pixels, {11,12,13,14,4,5,6,7});
        assert(header(2+rle, 24, 2, 0)); row(pixels, {2,1,3,5,4,1});
        assert(header(2+rle, 32, 2, 0)); row(pixels, {2,1,3,1,6,5,4,7});
        const unsigned char packed[] = {255,255,0,0x80};
        for (int bits : {15,16}) {
            assert(header(2+rle, bits, 2, 0));
            row(packed, {248,248,248,0,0,0});
        }
    }
    assert(header(10, 24, 2, 0));
    const unsigned char packets[] = {0x82,1,2,3, 0,4,5,6};
    file.size += sizeof(packets);
    std::memcpy(file.data + 18, packets, sizeof(packets));
    unsigned char buffer[6];
    reader.Decode(file, buffer, sizeof(buffer));
    assert(reader.run == 1 && reader.repeat && file.GetPosition() == 22);
    row(buffer, {3,2,1,3,2,1});
    reader.Decode(file, buffer, sizeof(buffer));
    assert(!reader.run && !reader.repeat && file.GetPosition() == file.size);
    row(buffer, {3,2,1,6,5,4});
    ::DeleteCriticalSection(reinterpret_cast<FnvImageLock*>(reader.m_kReadCriticalSection));
}
