#pragma once
#include <stddef.h>
#include "NiImageReader.h"
#include "NiPixelFormat.h"
class NiBinaryStream;
class NiPixelData;

// 0109F4B0 slots 2 and 3 share the row converter and packet state.
struct ClsReader : NiImageReader
{
    unsigned char b100, b101, b102;
    unsigned short w104, w106;
    unsigned char b108;
    unsigned short w10a, w10c, w10e, w110;
    unsigned char b112, b113, b114, b115, b116, b117, b118;
    NiPixelFormat m_eFormat;
    unsigned inputCapacity;
    unsigned char* m_buffer;
    unsigned paletteCapacity;
    unsigned char* palette;
    using Converter = void (ClsReader::*)(const unsigned char*, unsigned char*);
    Converter m_fn170;
    unsigned run;
    unsigned char repeat;
    unsigned char value[4];

    void PackedIndices(const unsigned char*, unsigned char*);
    void ByteIndices(const unsigned char*, unsigned char*);
    void Gray(const unsigned char*, unsigned char*);
    void PackedRgb(const unsigned char*, unsigned char*);
    void PaletteRgb(const unsigned char*, unsigned char*);
    void PaletteRgba(const unsigned char*, unsigned char*);
    void Bgr(const unsigned char*, unsigned char*);
    void Bgra(const unsigned char*, unsigned char*);
    void Decode(NiBinaryStream&, unsigned char*, unsigned);
    void ReadPixels(NiBinaryStream*);
    ClsReader();
    ~ClsReader() override;
    bool CanReadFile(const char*) const override;
    NiPixelData* ReadImage(NiBinaryStream*, NiPixelData*) override;
    bool ReadHeader(NiBinaryStream&, unsigned&, unsigned&, NiPixelFormat&, bool&, unsigned&) override;
};

static_assert(sizeof(ClsReader::Converter) == 4 && sizeof(ClsReader) == 0x180);
static_assert(offsetof(ClsReader, w104) == 0x104 && offsetof(ClsReader, w10e) == 0x10e);
static_assert(offsetof(ClsReader, b114) == 0x114 && offsetof(ClsReader, m_eFormat) == 0x11c);
static_assert(offsetof(ClsReader, run) == 0x174 && offsetof(ClsReader, repeat) == 0x178);
static_assert(offsetof(ClsReader, value) == 0x179);
