#pragma once
#include <cstddef>

class NiPixelData;

// PC 00A8BD20. Embedded in NiDevImageConverter, not a separate allocation.
class PixelDataExpander
{
public:
    PixelDataExpander();
    NiPixelData* ExpandPixelData(const NiPixelData&) throw();

    using Decoder = void (PixelDataExpander::*)(unsigned char*);
    struct Pair { unsigned char first, second; };
    Decoder decodeA, decodeB;
    const unsigned char* cursor;
    unsigned stride;
    Pair table[256];

private:
    unsigned short ReadWord()
    {
        unsigned short value = (cursor[1] << 8) | cursor[0];
        cursor += 2;
        return value;
    }
    void DecodeToOutput(unsigned char*);
    void DecodeAlphaBlock(unsigned char*);
    void DecodeBlockColors(unsigned char*);
    void DecodePaletteBlock(unsigned char*);
    void CopyGeneratedRows(unsigned char*, unsigned, unsigned);
};

static_assert(sizeof(PixelDataExpander) == 0x210);
static_assert(offsetof(PixelDataExpander, decodeB) == 4);
static_assert(offsetof(PixelDataExpander, cursor) == 8);
static_assert(offsetof(PixelDataExpander, stride) == 12);
static_assert(offsetof(PixelDataExpander, table) == 16);
