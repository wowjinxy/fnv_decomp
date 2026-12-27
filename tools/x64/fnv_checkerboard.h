#pragma once

class NiPixelData;
class NiPixelFormat;

struct CheckerColor
{
    float r, g, b, a;
    CheckerColor() = default;
    CheckerColor(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
};

NiPixelData* __cdecl CreateCheckerboardTexture(const CheckerColor&, const CheckerColor&,
                                               const NiPixelFormat&, unsigned faces);
void __cdecl ReleasePendingTable();

namespace FnvTexture {
void InitializeFormat();
void ApplyFormat(const NiPixelFormat&);
extern NiPixelFormat activeFormat;
NiPixelData* Cached(unsigned index);
void Store(unsigned index, NiPixelData*);
using Handler = NiPixelData* (__cdecl*)(void*, unsigned);
extern Handler handler;
NiPixelData* __cdecl DefaultTexture(void*, unsigned);
NiPixelData* __cdecl Dispatch(void*, unsigned, int);
}
